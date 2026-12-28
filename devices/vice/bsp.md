# VICE bitstream processor behaviour

This page says how the bitstream processor's (BSP) stream input, immediates, compares, negation and stream output
behave, as far as the shipped programs show. It rests on shipped code, and on the design specification where it says so. The instruction encoding is in
`retools/tools/ucode/isa/vice.toml`, summarised under [instruction fields](microcode.md#bitstream-processor-instruction-fields).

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

Inferred: after a reset the first 32 bits the BSP reads are not stream data. A model should return anything (zero) for
the first two 16-bit gets and the buffer's first halfword for the third. What the chip puts in those 32 bits is
unknown; every program throws them away.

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
- The DV decoders' MSP programs write 4 then 0 to the register at offset `0x168` (selector 13; `dvcntsc.mex`
  `0x2100`-`0x2110`), then write `BSP_CTL_STAT` with bits 2, 4 and 5 (`0x34`) cleared, and again with them set and
  bit 1 cleared (`0x2118`-`0x2134`), before they start the input DMA. They leave the three bits set, and the BSP then
  reads its stream. `dfjpeg.bex` makes the same `0x168` write itself (`0x3a`, `0x3e`).

Inferred: a set bit 2 does not hold the input in reset; the reset is a transition or clears itself. Unknown: which of
these writes empties the window, and whether `BSP_HALT_RESET` alone leaves it as the `BSP_CTL_STAT` pulse does: no
program reads the stream after only one of them. A model should treat either reset the same way.

## Eight-bit immediates

| Instruction | Immediate | Rating and basis |
|---|---|---|
| `ADDI` | unsigned | established: the DV decoders add `0x80` six times to the block pointer from `0x8800` (`dvcntsc.bex` `0x238`), and their MSP reads the blocks upward at `0x8880`, `0x8900` and on (`dvcntsc.mex` `0x2184`, `0x21e0` onward). Sign extension would write downward |
| `CMPI` | unsigned | established: `mpeg1dec.bex` `0x00b4` compares the byte after a start code with `0xb0` and takes `lt` for a slice ([why](#cmpi-and-ordering)) |
| `ANDI` | unknown | the one immediate with bit 7 set (`mpeg1dec.bex` `0x28`) is applied to an 8-bit value, so both readings agree. [`ANDI` writes no register](#andi-writes-no-register) |
| `LDI_l`, `LDI_h` | a byte, no extension | established: the programs build halfwords from the two in either order |
| load and store offsets | unknown | no program uses one of `0x80` or more |

In the nine programs the only `ADDI` immediate with the top bit set is `0x80`. Besides the DV sites it appears in the
MPEG decoders (`mpeg1dec.bex` `0x1ea`, `0x1ec`, `0x5e4`, `0x738`); at `0x738` an `LDI_h` overwrites the high byte, so
that one shows nothing.

## ANDI writes no register

Established: `ANDI rD,imm` sets the condition flags from `rD AND imm` and leaves `rD` as it was. The word has one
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

Registers are 16 bits. Established: `CMPI` zero-extends its immediate. `mpeg1dec.bex` `0x00b4` (`mpeg2dec.bex` `0x009e`)
branches on `lt` against `0xb0` to tell slice start codes, `0x01` to `0xaf`, from the higher header codes. With the
immediate sign-extended to `0xffb0`, a signed compare would find no slice and an unsigned one would take every header
for a slice.

Established: `CMPI` is an unsigned 8-bit compare of the register's low byte ([VICE design specification](vice.md),
p. 184), so `lt` and `ge` after it order unsigned.

Unknown: whether `lt` and `ge` after the 16-bit `CMP` order their operands as signed or unsigned; a fitted part would
settle it. At every `lt` or `ge` compare examined the operands are small non-negative numbers (block and picture-type counts, coefficient positions, macroblock addresses,
motion values). After a logical or arithmetic instruction `ge` does test the result's sign (`mpeg1dec.bex` `0x064c`,
`0x064e`), which says nothing about how a compare sets it.

## NEG and ABS

Established: `NEG` does not take its operand from `rS`. It writes to `rD` the negative of the register in bits 2:0
(`rT`). Every `NEG` in the shipped programs has 0 in bits 5:3 and the same register in `rD` and `rT`, so no program
tells `rT` from `rD` as the source; a model should read `rT`. The disassembler prints all three fields, so `0x6c41`
lists as `NEG r1,r0,r1`.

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

The `vicedx` copies are identical, and no other `.bex` file uses `NEG`. No program uses `ABS`; that its operand is also
`rT` is inferred from `NEG`.

## Stream output and flush

Only `cjpeg.bex` and `cjpeg_luma.bex` produce a stream; their code from `0x70` to `0x10c` is identical. They end it so:

1. `byte_align` (`0x78`), four packs of sixteen one bits, then set and clear bit 2 of `status_cntl` (`0x8c`-`0x9e`).
2. Read the output halfword count at offset `0x128` and pack `0xFFFF` until it is 3 modulo 4 (`0xa6`-`0xcc`).
3. Pack `FFD9` and four zero halfwords (`0xd4`-`0xdc`).
4. Wait for bit 8 of `status_cntl` (`0xe0`-`0xe6`).
5. Write `0x0200` to `DMA_CTL_CH2` (`0xf2`) and wait for bit 0 of `DMA_STAT_CH2` (`0xfc`-`0x106`).

Inferred: output leaves the BSP in groups of four halfwords, so the program pads until nothing is short of a group, and
the write of `0x0200` moves what the output FIFO still holds to memory and ends the channel. A model should have every
packed halfword in memory by the time `DMA_STAT_CH2` bit 0 reads 1 after that write. Unknown: when earlier halfwords
reach memory during the job (no program looks), and whether a group short of four would ever drain.
[Padding before the end marker](microcode.md#padding-before-the-end-marker) covers what the count excludes.

## Bytes after the last packed halfword

Unknown: whether the channel writes anything past the last halfword the BSP packed. The programs end with zero
halfwords of their own, the signal processor returns only a byte count, and the converter reads nothing beyond it, so
no shipped software depends on it. Routes tried: the two encoder programs, `cjpeg.mex` and the converter's receive
path. A model should leave the memory untouched.
