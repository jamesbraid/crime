# VICE bitstream processor behaviour

The bitstream processor (BSP) is VICE's variable-length (Huffman) coder and decoder, the part behind JPEG, MPEG and DV
on the O2. This page says how its stream input, immediates, compares, negation and stream output behave, from the
shipped programs and the VICE design specification, **[vice]** as on the [VICE page](vice.md). The registers, with
their reset and halt bits, are [on that page](vice.md#bitstream-processor-and-mailboxes), and the instruction encoding
is in `retools/tools/ucode/isa/vice.toml`, summarised under [instruction fields](microcode.md#bitstream-processor-instruction-fields).

Programs are the `var/arch/vicetre/` files of the IRIX 6.5 base foundation disc 1 unless a line says otherwise; `.bex`
addresses are BSP instruction addresses, `.mex` addresses are signal processor (MSP) addresses.

| File | SHA-256 begins |
|---|---|
| `dvcntsc.bex`, `dvcpal.bex` | `8b6eae20c980e0dd`, `72590a9fbe88fbef` |
| `djpeg.bex`, `dfjpeg.bex` | `16aef871c3246e5d`, `23b19731b754f9dc` |
| `mpeg1dec.bex`, `mpeg2dec.bex` | `f3991587d247a4a8`, `c8013f14d0a9e5e4` |
| `cjpeg.bex`, `cjpeg_luma.bex` | `8e8770374bd6eab4`, `b6a505ce182c7ad9` |
| `dvcntsc.mex`, `dvcpal411.mex`, `dvcpal420.mex` | `d1c5f3e380f51001`, `53b6fd6cfdf929e4`, `d48a7b0acde65f92` |
| driver `vice.o` | `9233b1b5217a67f4` |
| converter `usr/lib32/dmedia/imageconverters/vicedv.so` | `3d67eba7bbd57f0c` |

## The input window after a reset

Inferred: after a reset the first 32 bits the BSP reads are what the `alpha` register held before. The bitstream
buffer is `alpha` (the head, which `getBits` reads) and `beta` behind it, and the valid-bit count is of `beta` alone:
a get of more bits than `beta` holds shifts what it has, fetches the next 32-bit word from the input FIFO and shifts the
rest ([vice] PDF 193-195). With the count at zero, the first 32 bits shifted out are `alpha`'s old contents and the
stream follows. A model should return anything (zero) for the first two 16-bit gets and the buffer's first halfword for
the third; every program throws the 32 bits away. Unknown: what `alpha` holds after a chip reset; only a read on real
hardware would tell.

| Program | What it does before using the stream | What it fixes |
|---|---|---|
| `dvcntsc.bex` | `getBits` 16 at `0x1c0` and `0x1c6`; the next get (`0x1ee`) is stored as the macroblock position | exactly 32 bits |
| `dvcpal.bex` | the same at `0x1cc`, `0x1d2` and `0x1fa` | exactly 32 bits |
| `djpeg.bex`, `dfjpeg.bex` | two gets of 16 (`0x7a`, `0x7c`; `0x4a`, `0x4c`), then a byte-aligned marker search | not the count |
| `mpeg1dec.bex`, `mpeg2dec.bex` | one get of 16 (`0x94`, `0x7e`), then a bit-wise search for `00 00 01` | not the count |

The DV count rests on the buffer itself starting with the macroblock position. The converter builds it that way:
its caller passes `qparsemain` the
mapped start of the buffer (`vicedv.so` `0x6934ba0`-`0x6934bb8`, `0x6935608`-`0x6935620`), `qparsemain` (`0x69388c4`)
points its bit packer at the start of the output buffer with nothing queued, and
`decodesegment` (`0x69381a8`) queues a 16-bit header word first for each macroblock. The MSP programs read it from
system address 0 ([why](microcode.md#the-dv-decoders-read-their-input-address-after-clearing-it)).

The JPEG searches would skip junk of any whole number of bytes, and would also survive discarding the start-of-image
marker if there were no junk, so they neither confirm nor contradict 32. The MPEG search likewise absorbs whatever the
one get leaves.

### Which reset this follows

Established: every job that uses the BSP gets both of the driver's resets before it starts: `BSP_HALT_RESET` 3 then 2
(`vice.o` `0x23d8`, `0x2410`), then `BSP_CTL_STAT` `0xf4` and `0xc0` (`0x2444`, `0x2480`). Some add their own:

- `djpeg.bex` (`0x54`-`0x66`) and `dfjpeg.bex` (`0x1e`-`0x30`) set and clear bit 2 of `status_cntl` before the two gets.
- The DV decoders' MSP programs write 4 then 0 to `BSP_FIFO_CTL_STAT` (offset `0x168`, selector 13; `dvcntsc.mex`
  `0x2100`-`0x2110`), then write `BSP_CTL_STAT` with bits 2, 4 and 5 (`0x34`) cleared, and again with them set and
  bit 1 cleared (`0x2118`-`0x2134`), before they start the input DMA. `dfjpeg.bex` makes the same `0x168` write itself
  (`0x3a`, `0x3e`).

Established ([vice]): these reset different things.

- `BSP_CTL_STAT` bit 2 is edge triggered: a change from 1 to 0 zeroes the valid-bit count, two cycles later (PDF 179,
  190). Leaving it set does not hold the input in reset.
- `BSP_HALT_RESET` bit 0 resets the write buffer, the encode pipe and the decoding state machine (PDF 32, 180). On
  revision A silicon it misses one multi-state state machine ([silicon errata](vice.md#silicon-errata)).
- `BSP_FIFO_CTL_STAT` bit 2 empties the input FIFO (PDF 32, 62). Neither of the other two is said to.

Unknown: whether `BSP_HALT_RESET` alone zeroes the valid-bit count. No program reads the stream after only one of the
two resets, so a model can treat them alike; only real hardware would tell.

Established ([vice] PDF 179, 185): two input faults have their own interrupts, an input FIFO left empty for 2048 or
4096 cycles and a `code_search` that finds nothing in 128 KB. Both are masked at reset, and the driver's `0xc0` leaves
them masked. Unknown: their entry addresses, which the specification leaves blank; no shipped software needs them.

## Eight-bit immediates

No immediate is sign-extended. Established:

| Instruction | Immediate | Basis |
|---|---|---|
| `ADDI` | zero-extended, added to all 16 bits | [vice] PDF 184, 190; the DV decoders add `0x80` six times to the block pointer from `0x8800` (`dvcntsc.bex` `0x238`) and their MSP reads the blocks upward at `0x8880`, `0x8900` and on (`dvcntsc.mex` `0x2184`, `0x21e0` onward) |
| `CMPI` | unsigned, compared with the low byte of `rS`; the high byte is taken as zero | [vice] PDF 184, 255; `mpeg1dec.bex` `0x00b4` takes start codes below `0xb0` as slices |
| `ANDI` | unsigned, ANDed with the low byte of `rS`; the high byte is ignored | [vice] PDF 184, 255 |
| `LDI_l`, `LDI_h` | one byte of the register, no extension | [vice] PDF 180; the programs build halfwords from the two in either order |
| load and store offsets | unsigned, 0 to 255, counted in halfwords for `LoadH` and `StoreH` and in bytes for the rest | [vice] PDF 252-254; no program uses one of `0x80` or more |

## ANDI writes no register

Established: `ANDI rD,imm` sets the condition flags from `rD AND imm` and leaves `rD` as it was, as [vice] PDF 257
also shows. The word has one
register field, bits 10:8, laid out as in `CMPI` (which only reads it) and `ADDI` (which writes it), so the encoding
does not decide this; the MPEG decoders do. Addresses are `mpeg1dec.bex`, then `mpeg2dec.bex`
(`mpeg2dec_fld.bex` is the same file as the latter).

| `ANDI` at | What reads the register afterwards, and needs it unmasked |
|---|---|
| `0x0028`, no MPEG-2 counterpart | `r7` is the 8-bit escape level. The `ANDI` tests its sign and `0x004a` doubles the level |
| `0x00f8`, `0x00e2` | `r5` is the macroblock address. The `ANDI` picks a block buffer by its parity; `0x010e` (`0x00f8`) compares the whole address with the count |
| `0x033e`, `0x0328` | `r1`, the macroblock type, is ORed with the DCT type bit at `0x034c` (`0x0336`) and the result is stored as the new type |
| `0x034e`, `0x0338` | that type, in `r0`, is stored in the delay slot (`0x0352`, `0x033c`) and tested again at `0x035a` (`0x0344`) |
| `0x035a`, `0x0344` and `0x0372`, `0x035c` | the next `ANDI` tests another bit of the same type: `8` after `1`, then `4` after `8` |
| `0x051c`, `0x051a` | `0x0522` (`0x0520`) tests a second bit of `r3` |
| `0x0546`, `0x0544` | `r2` is the coded block pattern, shifted by the `ADD` before the `ANDI` once per block; masking it would lose the later blocks |

The other MPEG uses decide nothing, because no later read depends on the difference: `0x011c`, `0x02e2`, `0x030a`,
`0x0376`, `0x03e2`, `0x0424`, `0x043a`, `0x0458`, `0x04b6`, `0x04c0`, `0x0522` and `0x054c` (`mpeg2dec.bex` `0x0106`,
`0x02cc`, `0x02f4`, `0x0360`, `0x03cc`, `0x0422`, `0x0438`, `0x0456`, `0x04b4`, `0x04be`, `0x0520` and `0x054a`). The
DV, JPEG decoder and `dfjpeg.bex` programs have no `ANDI`.

The one use in `cjpeg.bex` and `cjpeg_luma.bex`, `0x0258`, cuts the other way if
[`generic_lookup_pack`](microcode.md#encode-table) indexes by the whole of `rT`. It copies the block counter (3 and 2
luma, 1 Cb, 0 Cr) to `r6`, tests bit 1, zeroes `r6` on the luma path (`0x025e`, `0x0260`) and on the chroma path passes
`r6` to `generic_lookup_pack` as it stands (`0x026a`). With `r6` unmasked, Cb would look up entry 289, the run 0 size 1
code, instead of 288, end of block. `cjpeg_luma.bex` never takes the chroma path. So either the lookup does not use
all of `rT`, or SGI's colour encoder ends every Cb block wrongly; the second is not credible but no output from a real
machine has been checked. Unknown: how `rT` enters the index. A model can stand in entry
`16 * root_tbl_ptr`, end of block, which is what each shipped call is for.

## CMPI and ordering

Registers are 16 bits. Established: `CMPI` is an 8-bit unsigned compare ([vice] PDF 184), so `lt` and `ge` after it
order the two bytes as unsigned. `mpeg1dec.bex` `0x00b4` (`mpeg2dec.bex` `0x009e`) depends on it: it branches on `lt`
against `0xb0` to tell slice start codes, `0x01` to `0xaf`, from the higher header codes.

Established: `lt` and `ge` read the sign of the last result, not the carry. `mpeg1dec.bex` halves a signed value toward zero
with `ADDI r0,0`, `B.ge` over an `ADDI r0,1`, then `ARSHIFT` (`0x0746`-`0x074e`, again at `0x0752`), and tests a sign
with `OR r0,r0,r0` and `B.ge` (`0x064c`). Inferred: after `CMP` they therefore order the operands as signed. Unknown:
whether the overflow flag is folded in, which matters only when the subtraction overflows. Every `CMP` that a `lt` or
`ge` follows compares small non-negative numbers (block and picture-type counts, coefficient positions, macroblock
addresses, motion values), so only real hardware would tell.

### Which instructions set the flags

Established: [vice] marks `ADD`, `ADDC`, `SUB`, `CMP`, `AND`, `OR`, `XOR`, `ABS` and `NEG` as setting the condition
codes (PDF 181-182), and `CMPI` and `ANDI` set them too (PDF 257). The programs branch on the result of `ADDI`, as
above. The specification says nothing of `LSHIFT`, `ARSHIFT`, `MULT` or `XLATE`, and no shipped branch has one of them
between it and the instruction whose flags it tests. Unknown: whether those four change the flags, and what the negative
flag holds after `ANDI` (bit 7 or bit 15 of the result); no program depends on either, so only real hardware would tell.

## NEG and ABS

Established: `NEG` and `ABS` take their operand from the register in bits 2:0 (`rT`) and write `rD`; the specification
writes both as `rD,rT` ([vice] PDF 261). Every `NEG` in the shipped programs has 0 in bits 5:3 and the same register in
`rD` and `rT`. The disassembler prints all three fields, so `0x6c41` lists as `NEG r1,r0,r1`. The programs' uses agree:

- DV escape amplitude: an 8-bit magnitude goes to `r1` and its sign bit to `r0` (`dvcntsc.bex` `0x10c`, `0x114`). The
  `NEG` at `0x120` runs only when `r0` is 1 and its `r1` is stored as the coefficient (`0x144`). Negating `r0` would
  give -1 and discard the magnitude.
- MPEG motion vectors: `mpeg1dec.bex` `0x0652` and `mpeg2dec.bex` `0x0650` negate the residual in `r6` when the motion
  code in `r0` is negative, then add it to `r0`. Negating `r0` would cancel the code to zero.

| Program | Addresses of `NEG` | Word |
|---|---|---|
| `dvcntsc.bex` | `0x0120` | `0x6c41` |
| `dvcpal.bex` | `0x0122` | `0x6c41` |
| `mpeg1dec.bex` | `0x0652`, `0x06b4` | `0x6d86` (`r6`) |
| `mpeg1dec.bex` | `0x066c` | `0x6c41` |
| `mpeg1dec.bex` | `0x06d2` | `0x6c00` (`r0`) |
| `mpeg2dec.bex`, `mpeg2dec_fld.bex` | `0x0650`, `0x06b2` | `0x6d86` |
| `mpeg2dec.bex`, `mpeg2dec_fld.bex` | `0x066a` | `0x6c41` |
| `mpeg2dec.bex`, `mpeg2dec_fld.bex` | `0x06d0` | `0x6c00` |

The `vicedx` copies are identical, and no other `.bex` file uses `NEG`. No program uses `ABS`. Established ([vice] PDF
181-182, 190): after `ABS` the negative flag is the sign of the operand, not of the result, and the absolute value of
`0x8000` is `0x8000`.

## Stream output and flush

Only `cjpeg.bex` and `cjpeg_luma.bex` produce a stream; their code from `0x70` to `0x10c` is identical. They end it so:

1. `byte_align` (`0x78`), four packs of sixteen one bits, then set and clear bit 2 of `status_cntl` (`0x8c`-`0x9e`).
2. Read the output halfword count at offset `0x128` and pack `0xFFFF` until it is 3 modulo 4 (`0xa6`-`0xcc`).
3. Pack `FFD9` and four zero halfwords (`0xd4`-`0xdc`).
4. Wait for bit 8 of `status_cntl` (`0xe0`-`0xe6`).
5. Write `0x0200` to `DMA_CTL_CH2` (`0xf2`) and wait for bit 0 of `DMA_STAT_CH2` (`0xfc`-`0x106`).

Output passes from a write buffer of four halfwords to the 64-byte FIFO that DMA empties ([vice] PDF 174, 193).
Established for revision A silicon ([silicon errata](vice.md#silicon-errata)): the write buffer empties only when full,
so a stream that is not a multiple of 8 bytes leaves its tail there until more is packed, and software pads. Inferred:
revisions B and C do the same, since the same encoder pads on both. Unknown: whether they fixed it, or the other revision
A output bug, a stray `0x00` at the start of a picture that follows one ending in `0xFF`; no shipped program would
notice.

Established ([vice] PDF 64): writing `DMA_CTL` bit 9 (`0x0200`) for a transfer from the BSP output buffer empties that
buffer into memory before the channel reports done. A model should have every packed halfword of complete groups in
memory by the time `DMA_STAT_CH2` bit 0 reads 1 after that write. Unknown: when earlier groups reach memory during the
job; no program looks, so a model may move them whenever the channel has data.
[Padding before the end marker](microcode.md#padding-before-the-end-marker) covers what the count excludes.

## Bytes after the last packed halfword

Inferred: the channel writes nothing past the last group. The FIFO receives only whole groups of 8 bytes, and the bus
carries any length from 1 to 8 bytes, so a flush has no partial unit to fill out. A model should leave the memory
beyond untouched. No shipped software depends on it: the programs end with zero halfwords of their own, the signal
processor returns only a byte count and the converter reads nothing beyond it. A real encode into a buffer filled with
a known pattern would settle it.

## Cold read

Last read at 829cb86b74b8 on 2026-12-28, against the QEMU model at b9ee65669ee1: 12 gaps fixed, 8 hardware-only, 2 places
where the model differs from this page.

The model differs here; no shipped program reaches either:

- The negative flag after `ABS` comes from the result, not from the operand.
- A flush drains a partial write buffer and the uncounted stage to memory; on revision A silicon a partial group stays
  in the write buffer.

Left for real hardware:

- What `alpha` holds after a chip reset.
- Whether `BSP_HALT_RESET` alone zeroes the valid-bit count.
- How `rT` enters the `generic_lookup_pack` index; a colour JPEG from an O2's compressor would show it at the end of a Cb
  block.
- Whether `lt` and `ge` after `CMP` fold in the overflow flag.
- Whether the shifts, `MULT` and `XLATE` change the flags, and the negative flag after `ANDI`.
- Whether revisions B and C fixed the write-buffer and byte-stuffer bugs.
- When output reaches memory during a job, and that nothing is written past the last group.
- The entry addresses of the FIFO-empty and code-not-found interrupts.
