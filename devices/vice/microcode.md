# VICE microcode: program files, instruction encodings and table formats

VICE (the product literature's ICE, the O2 imaging and compression engine) runs microcode: `.mex` programs on the signal
processor and `.bex` programs on the bitstream processor. This page adds to [vice.md](vice.md) what the shipped programs
of the media signal processor (MSP) and bitstream processor (BSP) show about their instruction encodings and the BSP's
table formats, which the held design specification prints only in part. Source key: **[vice]** is the *VICE Design
Specification*, 099-0123-003, version 1.0. Page numbers are PDF pages; they match the printed numbers up to page 249.
The machine-readable tables are `retools/tools/ucode/isa/vice.toml`, and this disassembles a `.mex` or `.bex` program
from them:

```sh
retools/tools/ucode/ucodedis.py --isa vice djpeg.mex djpeg.bex
```

## Program files

Established: the programs are in `var/arch/vicetre/` and `var/arch/vicedx/` of the product `dmedia_eoe.sw.base` for
IP32, on the IRIX 6.5 base foundation disc 1. `usr/lib32/internal/libvice.so` (SHA-256 begins `8c3cbe4632d5f1e8`)
picks the directory from the chip ID in its routine `vice_file` (0x0d002404): `0xe1` takes `/var/arch/vice/`, `0xe2`
takes `/var/arch/vicedx/`, any other value takes `/var/arch/vicetre/`, and the variable `VICEDIR` overrides all three.

Established: a `.mex` file starts with four big-endian words: the load address (`0x2000` in every file), a second
address (also `0x2000`), the number of instruction words, and the size of a data block in units of 16 bytes (zero in
all 32 files). The data block follows the header and the instructions follow the data. The layout of the header words
is how `vice_mload_msp_code` (0x0d002b70) splits the file. Inferred: the second address is the entry point. The
fourth word is not an instruction, so the first instruction is at offset 16 and loads at `0x2000`.

Inferred: the signal processor's program counter is the local address, starting at `0x2000`, since the programs'
absolute `j` and `jal` targets are in that range.

SHA-256 of the programs. The six DV programs are identical in the two directories.

| Program | `vicetre` | `vicedx` |
|---|---|---|
| `cjfif.mex` | `54d05dd9911325f95baa9fc3199aedf01cb94717da3ec49f245c8bc00c50d5d6` | `cb2fde4a654e918114eb7a68ed2309198a05b3e15aaa9562ac4c879c7555b625` |
| `cjpeg.mex` | `b8d2d703ae90d4d412d03a3a320964e01da4b86a8c27197eb542e6bfdade928c` | `e42f9edfd13e758b639f23b35557c3edcacd6799184bb39aa766c3cb452f8b99` |
| `cjpeg_luma.mex` | `4cf6d21a0992542429dc706c4f009b21fdddc88e7b7a4ed8d6c9402e8a7aabd9` | `af94765da6c19e3f150eef99156dbc51020c987ea6c3f81e02cbcdfe1ee97d65` |
| `dfjpeg.mex` | `2b57ea15c0268c67696b895f05c3b2ec9e52220c68921d9db4a0bb394315c5f6` | `fa79866377cc4f258a0fbd06854e2b686fc856bc929d306d166f11ea2cbcb415` |
| `djfif.mex` | `fd3bd4f2d1585cdec60db64ace3b303040bc568586056fd12b3f0d71c702eee9` | `09a4bbc65d6c4879d11a548846945d5762551c9bfc143b293617fcf998c5eb29` |
| `djpeg.mex` | `cdc1ab50dff06a8c8ac7284e2e38e836e75e52d7db24932987a273b62ad26340` | `3cffadfeb42c699355827e8f2ee889ff41cd0092ac4786bd9167ef335e2ffd91` |
| `dvcntsc.mex` | `d1c5f3e380f5100130ebc94dad39def433c787cb3aec6b7c2096d43efcc23dfe` | same |
| `dvcpal411.mex` | `53b6fd6cfdf929e4f0f09c73310ac395fd31c2c14ef10cf3b3a1a3a2751d79c0` | same |
| `dvcpal420.mex` | `d48a7b0acde65f92efdc8cda1d914fdc45ec1e2c9ea8ca4f173ad58454c4d213` | same |
| `dvencodentsc.mex` | `10489f20fe0e3caba5c4b2b74126963bc5a249d43d0105a2bb4eb63550ec2a94` | same |
| `dvencodepal411.mex` | `a1bed49530c00959a025fd0acecefb685dcf3048666a8d174580dc3ee0da9e29` | same |
| `dvencodepal420.mex` | `5f18474a4152daf128a2c0798aba69e29bb5b05b71ed6f637a9a511fc26f5e4f` | same |
| `mpeg1dec.mex` | `24ad04b9a904128c6da70c28873491c6f0afa433d3f706188d129e05947456f0` | `5eecca121b46c331bc52aaf22eebb026ef83562581a59e4df71084aef720d0f5` |
| `mpeg2dec.mex` | `fb827ade708806471bce99fc63ae265c8f9d9fa182e31af2645215bb40b038dd` | `f184abe63b2e4c86e6fa42bee6ce5284d4f4cfcb0b9c980a4f64d17d441b93db` |
| `mpeg2dec_fld.mex` | `fb827ade708806471bce99fc63ae265c8f9d9fa182e31af2645215bb40b038dd` | `f184abe63b2e4c86e6fa42bee6ce5284d4f4cfcb0b9c980a4f64d17d441b93db` |
| `rs.mex` | `0f80da508033746ea1af2b404f90cc1e1512fdfec3546597a635a15142495645` | `ad08df283d7cf201ee1f0924bf084eae909d9b766cbe62fa094143bfdacc5b43` |

## Revision B programs load every vector register twice

Established: in each of the ten programs that differ between the directories, the `vicedx` build repeats every vector
load instruction, immediately and unchanged, and the `vicetre` build issues it once. For example `djpeg.mex` has 92
vector loads for revision C and 184 for revision B. Stores are not repeated. Inferred: a workaround for a vector load
fault in revision B. Unknown: why the six DV programs, which also load vectors, are not treated this way; no held
source describes the fault. A model can execute the repeated load normally.

## Scalar instructions

Established: all 32 programs decode with the MIPS I values for the primary opcodes `SPECIAL` (0), `REGIMM` (1), `j`,
`jal`, `beq`, `bne`, `blez`, `bgtz`, `addi`, `addiu`, `slti`, `andi`, `ori`, `xori`, `lui`, `lb`, `lh`, `lw`, `lbu`,
`lhu`, `sb`, `sh`, `sw`, and with the MIPS I `SPECIAL` function codes. The control flow and address arithmetic that
result are coherent. Inferred: mnemonics of the specification's list that no program uses have their MIPS I values.

### Halfword access at addresses 2 mod 4

Established as what the software requires: `cjpeg.mex` `0x209c` is `sh s7,2(s2)` with `s2` = `0x8000` (set at
`0x2008`-`0x200c`), a store of `0x7641` to data RAM `0x8002`. It is one of a table of halfword constants at
`0x8000`-`0x8026` that `LQV` loads at `0x2158`-`0x2160` and the transform then uses. `djpeg.mex` `0x2140` stores at the
same offset, and `mpeg2dec.mex` `0x21c0` loads a halfword from `0x80fe` with `lh`. A model must complete an aligned
halfword access at either half of a word.

### Signed overflow

Established: they raise no exception, since the eight exception codes include none for overflow ([vice] pp. 27-29).
Unknown: whether `add`, `addi` and `sub` wrap or saturate on signed overflow; a fitted part would settle it. The
programs use them beside `addu` and `addiu`, and no code found depends on either answer (a partial search, not a
proof). One place can overflow in normal use: `dfjpeg.mex` negates `MSP_COUNT` at `0x200c`-`0x2010` and adds the later count at
`0x2e18`-`0x2e24` with `add`, which overflows if the free-running counter crosses `0x7fffffff` during a job. A model
should wrap.

## DMA descriptors as the programs use them

A set is eight registers. The programs' writes are read here as flags, system address high and low, width, stride,
lines, internal address and second internal address for registers 0 to 7 of set 0, 8 to 15 of set 1 and so on, with
`MTC3` for channel 1 and `CTC3` for channel 2 (inferred).

### The DV decoders read their input address after clearing it

Established (`dvcntsc.mex`, SHA-256 begins `d1c5f3e380f51001`): word 0 of data RAM holds the input address at entry
([jobs](jobs.md#dv)), and the program clears that word before it reads it.

- `0x2020`-`0x2034`: `s7` = `0x8000`, then `lw s1,4(s7)` saves the output address. Word 0 is not saved.
- `0x2074`-`0x208c`: `v0` = `0x30`, `v1` = 0, `a0` = `0x8000`; `SQV $v30,0(a0)` (`0xe89e2000`: offset 0, element 0)
  with `addi v1,v1,1`, `bne v1,v0,0x2080` and `addi a0,a0,16` in the delay slot. `$v30` is zero from the `VXOR` of it
  with itself at `0x2018`. This clears `0x8000`-`0x82ff`; the two loops that follow clear the same span at `0x8800` and
  `0x9000`. The body runs before the first test, so no reading of the branch or its delay slot spares `0x8000`.
- `0x20c0`: `lw v0,0(s7)`, the only load of `0x8000` in the program. `0x20c4`-`0x20d4` write its halves to channel 2
  set 0 as the system address (registers 2 and 1). The set is internal address `0x7800`, width and stride `0xf1e0`, 2
  lines, flags `0xa060`; `0x2140` starts it with `0x11`.

`dvcpal411.mex` (`53b6fd6cfdf929e4`) has the same order at the same addresses, with 3 lines of `0xc000`.
`dvcpal420.mex` (`d48a7b0acde65f92`) has it at `0x2058` (save), `0x20a4` (first clear store) and `0x20e4` (load), also
3 lines of `0xc000`.

Established: nothing puts the address back. The driver (`vice.o`, SHA-256 `9233b1b5217a67f4`) writes data RAM for a job
at `0x25d8`-`0x263c`, before it starts the processors, and the program polls only `BSP_OUT_BOX` (`0x2154`) and
`DMA_STAT` (`0x218c`) afterwards, both after the start at `0x2140`. So the loaded word is 0 and the transfer starts at
system address 0.

Inferred: system address 0 reaches translation entry 0, where the driver maps the input buffer, as `0x00800000` does.
The shipped decoders would otherwise read no input. The entry index is then address bits 22:16, and the two transfers
run through entries 0-1 (NTSC, `0x1e3c0` bytes) and 0-2 (PAL, `0x24000` bytes). Unknown: whether bit 23 and above are
ignored for every address below `0x00800000`; no other transfer examined uses one. No run on hardware has been observed.

### Where the other programs' system addresses come from

Established: the JPEG, resize and DV encoder programs take theirs from parameter words that hold `0x00800000`,
`0x00c00000` plus the header length, or `0x00fe0000` ([jobs](jobs.md#how-a-buffer-becomes-a-job)), plus offsets. The DV
encoders read words 0 and 1 (`0x2084`, `0x208c`) and clear nothing first. `dfjpeg.mex` (`fa79866377cc4f25`) writes
address 0 to channel 1 set 3 (`0x2078`-`0x207c`) under fill flags `0xb000` (inferred: a fill reads no memory). The
eight OpenGL programs that write address registers load them from arguments or data RAM; none builds one from a
constant. Inferred: the N32 `libGLcore.so` (`b33ef449a0ffa93a`) forms those words as `0x00800000 + (entry << 16) +
offset` (`0xd9399d4`-`0xd9399e8`, `0xd939c9c`, `0xd93a718`). Unknown: the addresses in the MPEG decoders' further
buffer words and in OpenGL paths not read.

### The bitstream output drain

Established: the signal processor builds it, not the host. `cjpeg.mex` `0x2020`-`0x2060` writes channel 2 set 0:
internal address `0x7000`; lines `((w9 - 1) >> 16) + 1`, the parameter word 9 (output buffer size) rounded up to 64 KB
units; system address from parameter word 1; width 0; stride 0; flags `0x8060`; then `DMA_CTL_CH2` = `0x11`. An output
at `0x00c002c0` with three lines is a buffer of up to 196608 bytes.

The line count is a capacity, not the length, and the transfer is not expected to run it out. `cjpeg.bex` (SHA-256
`8e8770374bd6eab42db64a14837c55cfc86df045502a4eb3544cb3492151ee12`) ends the stream and the channel itself:

1. `0x0078`-`0x00cc`: aligns and pads so that the stream ends on a group of four halfwords
   ([below](#padding-before-the-end-marker)).
2. `0x00ce`-`0x00dc`: packs `FFD9` and four zero halfwords.
3. `0x00e0`-`0x00e6`: waits for bit 8 of `status_cntl`.
4. `0x00ea`-`0x00f2`: writes `0x0200` (flush) to `DMA_CTL_CH2`.
5. `0x00f4` on: polls `DMA_STAT_CH2` until bit 0 is set, then tells the signal processor through `BSP_OUT_BOX`.

The signal processor then reads the output count (selector 5), doubles it and returns it as the size (`cjpeg.mex`
`0x299c`-`0x29f0`). So a model should push out what the output FIFO holds on flush, end the channel with `DMA_STAT`
bit 0 set, and not wait for the descriptor's full count. Inferred: the flush ends the channel. Unknown: whether the
channel writes anything to memory past the last packed halfword.

### Padding before the end marker

Established: the code from `0x0070` to `0x010c` is identical in `cjpeg_luma.bex`, so this applies to both programs.

1. `0x0078`: `byte_align`. `0x0084`-`0x008a`: four packs of 16 one bits, with the instruction's `q` bit set.
2. `0x008c`-`0x009e`: sets and then clears bit 2 of `status_cntl`. Inferred: this drops the part of a halfword still
   in the packer, so the stream so far is whole halfwords.
3. `0x00a2`-`0x00aa`: reads `BSP_OUT_COUNT` (`0x128`) twice. `0x00b0`-`0x00ba`: computes `k = 3 - (count mod 4)`, the
   first read giving the count rounded down to four and the second the count.
4. `0x00bc`-`0x00cc`: a ladder of branches and delay slots packs exactly `k` halfwords of `0xFFFF`.
5. `0x00d4`: packs `FFD9`. `0x00d6`-`0x00dc`: packs four zero halfwords.

Established: the ladder packs 0 to 3 halfwords. Inferred (the count includes halfwords still in the write buffer;
otherwise the arithmetic would serve no purpose): that leaves the count at 3 mod 4, `FFD9` completes a group of four and
the zeros are one more whole group, so nothing is left over at the bit 8 poll.

Inferred: the count the signal processor then reads does not include those four zero halfwords. The job returns twice
that count as the size, and the decoder [refuses a buffer](jobs.md#why-dmicsend-says-bad-lengthdata) whose last byte
other than `0xff` is not `0xd9`. So the value read at the end should count up to and including `FFD9`. One rule that
gives this and the right `k` (inferred, not the only possible one): the packer holds back a stage of four halfwords that
are not yet counted, and setting `status_cntl` bit 2 empties it. Then the four `0xFFFF` of step 1 push out the last
data and are dropped by step 2, and the four zeros push out the fill and `FFD9` and stay uncounted. Unknown: how the
chip does it. A returned size and the tail of the buffer from a real encode would test it.

A buffer that drains only whole groups of four is therefore enough for this program. Unknown: whether bit 8 means "no
complete group waiting" or a partial group drains by itself; the program never leaves one, so it cannot tell. In a
model, the count read after step 2 must give the stream's length mod 4 in halfwords. A count that moves only when a
group drains to memory always reads 0 mod 4, the program then adds three halfwords every time, and `FFD9` and part of
the zeros can be left in the buffer.

`0x0200` is the only flush value in the shipped programs (`cjpeg.bex` and `cjpeg_luma.bex`): no go bit and no
set-pointer bit, written over a control register that holds `0x0011` (established). The driver does not use flush.

### Zero width and zero line count

- Established from the arithmetic: a width of 0 is a 65536 byte line in the FIFO transfers. `djpeg.mex`
  `0x2060`-`0x2114` and `dfjpeg.mex` `0x2094`-`0x20f4` split a length into `length >> 16` lines of width 0 and a
  second set for `length & 0xffff` bytes, which starts `(length >> 16) << 16` bytes further on. Stride 0 beside it is
  taken as contiguous lines (inferred).
- In the uses examined, a `0x8000` flags word without skip does not mean "no data": the set carries a width and line
  count written by the program (`dvencodentsc.mex` `0x2024`-`0x203c`, `rs.mex`, OpenGL's copy and set programs), and
  the drain above is a `0x8060` set with data. So halt means stop after this set's transfer (inferred).
- Unknown: what a zero width or line count does outside a FIFO transfer. No shipped program found relies on it.

### Skip with halt

A decoder that feeds `length` bytes to the bitstream processor builds channel 2 as follows (`djpeg.mex`
`0x2068`-`0x2114`; `dfjpeg.mex` and the MPEG decoders do the same):

| Length | Set 0 flags | Set 1 flags |
|---|---|---|
| under 64 KB, not zero | `0x4000` (skip) | `0xa060` (remainder, halt) |
| over 64 KB with a remainder | `0x2060` (lines) | `0xa060` |
| an exact multiple of 64 KB | `0x2060` | `0xc000` (skip, halt) |

Inferred: skip alone moves to the next set, and `0xc000` transfers nothing and stops the channel there; the program
writes no set 2, so it cannot expect the channel to run on. Both bits apply, neither overrides the other. No poll of
`DMA_STAT_CH2` for this chain was found in the JPEG decoders. With `dfjpeg.mex`, which rounds the length up to 16
first, only a length that is an exact multiple of 64 KB reaches `0xc000`. OpenGL's `main.mex` (SHA-256 begins
`fe54daacc30d0d90`) also writes `0xc000`, at `0x20d0`, to a set whose width and lines it never wrote.

### Rewriting the set in use

Unknown: whether a running transfer sees a write to its own set or only the next load does. The converter programs
examined poll `DMA_STAT` bit 0 before they rewrite a channel's sets (for example `cjpeg.mex` `0x2334`-`0x2348`), and no
program was found that writes a set whose transfer is certainly still running (a linear reading, not a trace of every
path). A model can copy a set when it loads it.

### `DMA_STAT` bit 0 before any start

Every status poll in the converters' signal-processor programs waits for bit 0 to be **set**: read `$17` or `$25`, `and`
with 1, branch back on equal. In `djpeg.mex` it is `0x2714`-`0x2728` (`cfc1 zero,$17`, a discarded read; `cfc1 v1,$17`;
`ori t9,zero,1`; `and v1,v1,t9`; `beq v1,zero,0x2714`). No program waits for the bit to clear.

`djpeg.mex` reaches that poll before it has started channel 1 (established): from entry to `0x2714` it writes only
channel 2's descriptors and control (`0x2074`-`0x2110`), no branch skips ahead, and its one channel 1 start is at
`0x2b90`. `djpeg.bex` reaches only the two mailboxes, and the driver loads code and tables with processor stores. The
same holds on the first pass of `djfif.mex` (poll `0x2708`, start `0x2bb0`), the DV decoders (`dvcntsc.mex` poll
`0x218c`, starts in routines called later) and `rs.mex` (poll `0x20f4`, start `0x2128`).

So when such a job starts, channel 1 is as the last thing before it left it:

- after any earlier job: the driver's [stop sequence](boot.md#stopping-and-resetting-the-dma-channels), which ends with
  reset (8) and release (0) on both channels;
- before the first job since power-on: never written by this driver, whose only `DMA_CTL` writes are in that sequence.

Inferred (these shipped converters would otherwise hang): **bit 0 reads 1 whenever the channel has no transfer in
progress**, including after power-on and after reset release with nothing transferred. A start clears it until the
transfer ends. A reset therefore does not leave it clear. The driver fits: it writes stop only to a channel whose bit 0
is clear, so under this rule it stops only a running channel. No program or driver path needs the bit clear on an idle
channel. Unknown: whether the hardware sets the bit on reset or derives it from the channel not running, and whether
firmware uses the channel before IRIX does; the two readings give a program the same value.

The specification's reset value for `DMA_STAT`, `0x10`, has bit 0 clear and so conflicts with the programs. A model
should reset both `DMA_STAT` registers to `0x11`, set bit 0 again on reset release, on a halt and on a stop, and clear it
when go starts a transfer.

## Addresses below 0x00800000

The DV decoders start input DMA at system address 0
([why](#the-dv-decoders-read-their-input-address-after-clearing-it)).

Inferred: more than address 0 reaches translation entries. The NTSC transfer runs from 0 to `0x1e3bf` and the PAL one
to `0x23fff` (`dvcntsc.mex` `d1c5f3e380f51001` `0x20d8`-`0x20e8`; `dvcpal411.mex` `53b6fd6cfdf929e4`, the same
addresses), so those addresses translate as `0x00800000` onward does, through entries 0 to 2. Unknown: everything
from `0x00030000` to `0x007fffff`; no shipped program or driver path uses an address there.

Unknown: what a transfer does when its entry is missing. The driver (`vice.o` `9233b1b5217a67f4`) writes a zero entry
for every unmapped page (`vice_updatetlb` `0x2660`) and enables no DMA interrupt: it writes `0x7c` to `VICE_INT_EN`
(`0x252c`). Its handler does test `VICE_INT` against `0x102`, to run the DMA stop sequence (`0x29b8`-`0x29cc`) and to
write the causes to `VICE_INT_RESET` again after stopping the chip (`0x2ae0`-`0x2b08`), but the code does not
say which fault each bit is. No program tests for a fault. A model should report the access and not guess a result.

## DMA_STAT after an error

Unknown: whether `DMA_STAT` bit 0 reads 1 when a transfer halts on an error. What the shipped code tests:

- The converters' MSP programs, the MPEG BSP programs and `cjpeg.bex` wait for bit 0 to be set and test nothing else.
- OpenGL's `vcopy.mex` (`be24e55302187817`, `0x24ac`-`0x24f0`), `vrgb.mex` (`298465d5cf9b4e15`, `0x2468`-`0x24d8`) and
  `main.mex` (`fe54daacc30d0d90`, `0x26ec`-`0x2714`) wait only while bit 2 is set and bit 0 is clear. Inferred: bit 2
  says a transfer is outstanding. What it reads on an idle or halted channel is unknown.
- The driver writes stop only to a channel with bit 0 clear, then waits for bits 11:8 to read 1
  (`vice.o` `0x1ff8`-`0x2060`). No shipped code reads any other value of that field or an error bit.

So neither answer breaks a program. With bit 0 set the program runs on with a short transfer; with it clear the job
spins until the driver's timeout. Reading bit 0 as "no transfer in progress"
([before any start](#dma_stat-bit-0-before-any-start)) would set it, which is an extrapolation.

## Stride bit 15

Established: the stride is the distance from one line's start to the next. `mpeg1dec.bex` (`f3991587d247a4a8`,
`0x158`-`0x176`) fetches lines 16 bytes wide with the picture width as stride, and `rs.mex` (`0f80da508033746e`,
`0x2054`-`0x2060`) lines of `0x10` with `0x500`.

Inferred: bit 15 is part of the value, not a sign or a flag. The only constants with it set are the DV decoders' input
transfers, `0xf1e0` for NTSC and `0xc000` for PAL, each equal to the width, reading a packed buffer upward from
address 0 (`dvcntsc.mex` `0x20d8`-`0x20e0`, `dvcpal411.mex` the same addresses). A negative stride would put the
second line below the buffer. A model should take the stride as unsigned.

Unknown: whether `libGLcore.so` ever passes a negative row step for OpenGL's programs to load as a stride
(`main.mex` takes some from data RAM). Tracing how it fills those parameter words would settle it.

## VMACF rounding

Unknown: whether `VMACF` adds its own `0x8000`, as `VMULF` does. No shipped program or driver compares a result of the
chip with an expected value, and the constants read allow either: the
[multiply chains](#multiply-forms-as-the-programs-use-them) start from `VMULF` or a `VADD`, and a difference is at most
the last bit per term. Routes tried: the colour, quantiser and DCT chains of the converters' programs, not every
chain in the MPEG, DV and OpenGL programs. Add none.

## Coprocessor moves and register selectors

Established ([vice] table 70, p. 127): the `rs` field selects `MFC` 0, `CFC` 2, `MTC` 4, `CTC` 6. The programs use
coprocessor 1 and 3 (primary opcodes `0x11`, `0x13`) for the chip registers and descriptors and coprocessor 2
(`0x12`) for the vector unit.

Established: `CFC1`/`CTC1` selector *n* is the host register at offset `0x100 + 8n` ([vice] table 6). The programs
write 7 or 3 to selector 0 (data RAM bank enables), start a DMA channel through selector 16 (`DMA_CTL_CH1`) or 24
(`DMA_CTL_CH2`), poll selectors 17 and 25 (the two `DMA_STAT`), write selector 30 (`BSP_IN_BOX`) and read selector 31
(`BSP_OUT_BOX`, testing bit 15).

Inferred: the descriptors of channel 1 are written with `MTC3` and those of channel 2 with `CTC3`. Across the
programs, each start of channel 1 follows `MTC3` writes and each start of channel 2 follows `CTC3` writes. This
settles the conflict between the address map and the common-bus section of the specification
([open points](vice.md#conflicts-and-open-points)) in favour of the map: channel 2 is not reached through `CTC1`.

The write that raises the MSP software interrupt is selector 23 by the selector formula (inferred). The driver's host store to `0x1bc` is established ([boot.md](boot.md#the-trigger-write)). No held program uses either form, so the processor's own form stays unknown.

## OpenGL's signal-processor programs

Established: besides the converters' programs, O2 OpenGL ships 121 signal-processor `.mex` programs in
`/usr/gfx/ucode/CRM/` (`accum.mex` and 120 files under `vasm/`; `eoe.sw.gfx` on the IRIX 6.5 Foundation 1 CD). They
have no bitstream-processor halves. Addresses below that name one of them are in these builds:

| Program | SHA-256 |
|---|---|
| `accum.mex` | `d9a7fe1362ee0be5f0bc3355ea72ec5539808f4d9372d18108937fc656a15123` |
| `vasm/BlendAddAndClamp.mex` | `873b9ec01363bf1b73f056a136bdcfcc0116b9dc34591ccf1a55e0b257cf02bd` |
| `vasm/BlendClamp.mex` | `457261441cd69a44d221dea19b82b383dbbc2c6f16dae9781b68366b3d37ac86` |
| `vasm/__glDoBlendSourceSAT.mex` | `2741e5a16d5439b08d8d7991adcabbfa5f76c374c9d8ce97328ec3ba74fece05` |
| `vasm/vcopy.mex` | `be24e55302187817b1d0f4fe0d5722ee616dde7a0666ab04f1c316df4e4965f2` |

## Vector move instructions

Established ([vice] p. 150): the layout is `COP2`, `rs`, `rt` (20:16), `vs` (15:11), element (10:7), zero. Inferred:
for `MFC2` and `MTC2` the element field is a byte offset, so halfword *k* is encoded as `2k`. The programs use only
even values, and `rs.mex` loads elements 0, 2, 4 and so on and reads them back as consecutive halfwords. Established as
specification text ([vice] p. 150): `MFC2` sign-extends the halfword to 32 bits and `MTC2` stores the low 16 bits of
`rt`. No program examined depends on the sign.

Inferred: `CFC2` and `CTC2` register 0 is `VCC` and register 1 is `VCO`. The converters' programs read register 0
straight after `VGE`. `BlendAddAndClamp.mex` (`0x2000`-`0x2034`) reads register 1 after `VADDC`, keeps the low eight
bits (the carries) and writes them to register 0 as a select mask. `__glDoBlendSourceSAT.mex` (`0x20b8`-`0x20d4`)
writes `0x0f` or `0xf0` to register 0 to pick one of two pixels. `VCE` 2 follows the order of the specification and no
program uses it.

The order of the bits within `VCC` and `VCO` is under [vector computation](#vector-computation).

## Vector loads and stores

Established ([vice] pp. 145-149): loads are primary opcode `0x32` (`LWC2`) and stores `0x3a` (`SWC2`), with base
(25:21), `vt` (20:16), type (15:11), element (10:7, a byte offset into the register) and offset (6:0). The offset is
[unsigned](#the-offset-field) and scaled by the access size.

Inferred: the type codes follow the order in which section 4.6 describes the operations, with the rest forms at 5.

| Code | Load | Store | Scale | Seen in the programs |
|---|---|---|---|---|
| 0 | `LBV` | `SBV` | 1 | load (OpenGL) |
| 1 | `LSV` | `SSV` | 2 | load (OpenGL) |
| 2 | `LLV` | `SLV` | 4 | load (OpenGL) |
| 3 | `LDV` | `SDV` | 8 | load |
| 4 | `LQV` | `SQV` | 16 | load and store |
| 5 | `LRV` | `SRV` | 16 | load |
| 6 | `LPV` | `SPV` | 8 | no |
| 7 | `LUV` | `SUV` | 8 | load and store |
| 8 | `LXV` | `SXV` | 8 | no |
| 9 | `LZV` | `SZV` | 8 | load |
| 10 | `LHV` | `SHV` | 16 | load and store of every other byte, at odd and even addresses |
| 11 | `LFV` | `SFV` | 16 | load and store of every fourth byte, elements 0 and 8 |
| 12 | `LAV` | `SAV` | 16 | load of every other halfword, elements 0 and 8 |
| 13 | `LTV` | `STV` | 16 | diagonal load and store across eight registers |
| 14 | `LTWV` | `SWV` | 16 | store |
| 15 | | `ST15` | 16 | store (`vcopy.mex`, `vrgb.mex`); [below](#store-type-15) |

The scales of 16 for codes 4, 10 and 13 agree with how the programs step their base registers against the offsets:
`djpeg.mex` stores eight registers with `SHV` 16 bytes apart and then adds 1 to the base for the odd bytes, and
`STV` uses offsets 0 to 7 and then adds `0x80`. All the scales are inferred except the 16 that [vice] p. 149 gives
for `LRV` and `SRV`.

### The offset field

Established as what the software requires: the seven-bit field is 0 to 127, and the address is `base + field * scale`.
`ucodedis.py` still prints it as signed, so add 128 times the scale to a negative offset in its listing. Two programs
store data at a known address and read it back through a field of 64 or more:

| Program | Data stored | Load | Unsigned | Signed | Signed, wrapped in the bank |
|---|---|---|---|---|---|
| `dfjpeg` | `dfjpeg.bex` (SHA-256 `23b19731b754f9dc4a6bbddff0988c42c3c7e46eb6e349eb200167baf4b86ba5`) puts the two quantisation tables at `0x9700`-`0x97ff` (`0x0060`-`0x029e`) | `dfjpeg.mex` (`2b57ea15c0268c67`) `0x2290` `LQV`, base `0x9000`, field 112 | `0x9700` | `0x8f00`, another bank | `0x9700` |
| `cjfif` | `cjfif.mex` (`54d05dd9911325f9`) `0x2240`-`0x225c` stores four BT.601 factors at `0x8200`-`0x8207` | `0x2270` `LDV`, base `0x8000`, field 64 | `0x8200` | `0x7e00` | `0x8600` |

The multiplies at `0x23b4`-`0x2420` of `cjfif.mex` take the four halfwords it loads as the luma factors and the first
Cb factor, so only the unsigned reading works. It also rules out a signed field that wraps inside the 2 KB bank. For a
quadword access the two readings cannot be told apart, since 128 steps of 16 bytes are one bank; `LDV` steps by 8.

Every load and store in the programs with a field of 64 or more (addresses and hashes are of the `vicetre` builds; the
`vicedx` ones repeat the loads):

| Program and addresses | Base | Field | Readings that work |
|---|---|---|---|
| `dfjpeg.mex` `0x2290`, `0x229c`-`0x22a4`: scales the tables and copies them to offset `0x700` of all three banks | `0x9000`, `0x8000`, `0x8800`, plus up to `0xf0` | 112 | unsigned or wrapped |
| `dfjpeg.mex` `0x2308`-`0x2440` (luma) and `0x278c`-`0x2974` (chroma): the inverse transform reads them | start of the current bank | 112 to 127 | unsigned or wrapped |
| `cjfif.mex` `0x2270` | `0x8000` | 64 | unsigned |
| OpenGL `main.mex` (`fe54daacc30d0d90`) `0x2278`-`0x22e4`: `SQV` clears a quadword, then `sh` fills halfwords of it, `0x7b0`-`0x7de` above the same base | `0x8000`, `0x8800` | 123 to 125 | unsigned or wrapped |
| OpenGL `L2RGBAbb`, `bh`, `hb`, `hh` `0x2004`-`0x200c`: loads those three quadwords | the same | 123 to 125 | unsigned or wrapped |
| OpenGL `gcnv7pbb`, `pbh`, `phb`, `phh`: saves and reloads three registers | the same | 121, 122, 127 | any that keeps the pairs together; signed leaves data RAM from `0x8000` |

No access needs a signed field.

Unknown: what an access does when `field * scale` carries it past the end of the base's bank. No such access was found:
none of the sites above, and none while running the converters' scalar code on sample parameter blocks. That run
reaches only part of the MPEG decoders, lacks the data behind one base pointer of the DV decoders, and leaves out OpenGL.
Carrying on into the next bank and wrapping to the start of this one both fit the programs.

The 16-bit offsets of scalar loads and stores are another matter. All 1157 of them in the 144 distinct `.mex` files lie
between 0 and `0x7ff`, so no program tells a signed offset from an unsigned one. Sign extension, as in MIPS I, is
inferred.

### Store type 15

It has no published name; `ST15` is the label `ucodedis.py` prints. Of the 153 `.mex` files in IRIX 6.5.30's
`eoe` and `dmedia_eoe` products (both release disc sets), only `vasm/vcopy.mex` and `vasm/vrgb.mex` use it, 21 times
each, and none loads with type 15 (established, every code word scanned). Whether the chip has a load form is unknown:
no shipped software depends on it.

Established (those two programs): every use stores element 0 of `$v15`-`$v21` to seven consecutive quadwords, from
base `0x8000`, `0x8800` or `0x9000`, at offsets 7 to 13 in `vcopy.mex` (`0x23bc`-`0x23dc`, `0x2458`-`0x2470`,
`0x2478`-`0x2490`) and 0 to 6 in `vrgb.mex` (`0x23e4`-`0x2404`, `0x2408`-`0x2420`, `0x2428`-`0x2440`). Each lane is a
byte loaded with `LZV` and multiplied by 16 with `VMUDH`.

Established as what the software requires: a lane `0x00p0` reads back as the halfword `0xp000`, with `p` from 0 to 15,
in lane order. The programs use each halfword as the low half of a DMA system address:

- `vrgb.mex` (`0x202c`-`0x2030`) takes `(halfword & 0xf000) + 0x1000` as the end of the 4 KiB page;
- both add the offset within the page, bits 11:4, to the first halfword (`vcopy.mex` `0x2494`-`0x249c`, `vrgb.mex`
  `0x2444`-`0x244c`), so bits 11:0 of a stored halfword are zero.

The byte is the page's 4 KiB position in its 64 KiB block: the driver computes it as the frame number's low four bits
(`vice.o` `vice_put_vaddr` `0x39a0`-`0x39dc`, [jobs](jobs.md#the-addresses-in-the-entries-are-processor-physical-addresses)).
That these are the bytes the two programs load is inferred. A quadword store (`SQV`) would leave `0x00p0` and address
the wrong page.

Unknown: whether the instruction swaps the two bytes of each lane or shifts the lane left by 8. With `p` below 16 the
high byte of every lane is zero, so no shipped use tells them apart, and a model may do either. No use has a nonzero
element or an unaligned address, so what those do is also unknown.

### LTV and STV

Both move one 16-byte line and one halfword from each of eight registers. Write `b = vt & ~7` for the group's first
register and `h = element / 2`. For each `i` from 0 to 7:

| Form | Rule | Rating |
|---|---|---|
| `LTV` | lane `i` of register `b + (h + i) mod 8` takes line halfword `(h + i) mod 8` | inferred |
| `STV` | line halfword `i` takes lane `i` of register `b + (h + i) mod 8` | inferred |

The line halfword `n` is at the effective address plus `2n`. The register number wraps inside the group of eight; the
address does not wrap, since the address is a line start.

- `LTV` with `SWV`: `cjpeg.mex` `0x2270`-`0x22b0` loads eight lines with `LTV $v24[(16 - 2r) mod 16]` and stores
  `v24 + k` with `SWV` at element `2k`. With the `LTV` rule the eight stored lines are the transpose of the eight loaded.
- `STV` with `LTV`: `dvencodentsc.mex` `0x244c`-`0x24c4` stores line `r` with `STV $v(r)[2r]` and reads it straight back
  with `LTV $v0[(16 - 2r) mod 16]`, between the two passes of its transform (also `0x238c`-`0x2404`,
  `0x250c`-`0x2584`). The pair has to leave register `k` lane `j` holding what register `j` lane `k` held. Given the
  `LTV` rule, only the `STV` rule above does that. `cjpeg.mex` `0x26c8`-`0x2700` and `0x2928`-`0x2960` store with
  `STV $v8[2r]` and load the blocks with `LTV` at `0x28d4`-`0x290c`, and the same rule fits.
- The group base: the DV programs name `v0 + r` in `STV` together with element `2r`, so the low three bits of `vt` are
  not added to the element (inferred; adding them gives no transpose). Whether they are ignored or merged by OR makes
  no difference to any program. Every `LTV`, and every other `STV`, names a multiple of 8.
- Only even elements occur. Not reached: odd elements.
- Every `STV` and `LTV` address the programs were read to build is a multiple of 16. Not reached: what address bits 2:0
  (or 3:0) do. A model should log an unaligned address and treat the line as starting at the address with bits 3:0
  clear.
- OpenGL's programs use neither instruction.

`SWV` stores the single register `vt`, rotated left by the element's byte offset (inferred, from the pair above and the
same code in `djpeg.mex`). The specification (p. 149) instead describes `SWV` as a read across eight registers, under
which the block would not come out transposed.

Inferred: `LRV` loads the bytes of the quadword below the effective address and not the byte at it, although p. 149
says "inclusive". The programs pair `LQV` at an address with `LRV` 16 bytes on to load an unaligned quadword. So with
`n` the address mod 16, `LQV` fills register bytes 0 to `15 - n`, `LRV` fills bytes `16 - n` to 15 from the start of
its quadword, and `LRV` at an aligned address loads nothing. `SRV`, which no program uses, is taken to store those
same register bytes to the same memory bytes (inferred from the pair).

Inferred, byte lanes. The element field is a byte offset into the register and byte `2k` is the high byte of lane *k*.
"`<< 7`" means the byte sits in bits 14:7 of the lane, so a full-scale byte is `0x7f80`.

| Types | Memory | Register |
|---|---|---|
| `LBV`, `LSV`, `LLV` | 1, 2 or 4 bytes | the same bytes from the element onward; `accum.mex` uses `LSV`, the blend programs `LBV` into low bytes and `LLV` at elements 0, 4, 8 and 12 |
| `LZV`, `SZV` | 8 bytes | one per lane in bits 7:0, zero-extended; a store keeps the low byte (`vcopy.mex`, `accum.mex`) |
| `LUV`, `SUV` | 8 bytes | one per lane, `<< 7`; `cjpeg.mex` subtracts `0x4000` to level-shift |
| `LHV`, `SHV` | bytes at offsets 0, 2 .. 14 | lanes 0 to 7, `<< 7` |
| `LFV`, `SFV` | bytes at offsets 0, 4, 8, 12 | four lanes from `element / 2`, `<< 7`; elements 0 and 8 only |
| `LAV` | halfwords at offsets 0, 4, 8, 12 | four lanes from `element / 2`; elements 0 and 8 only |

The specification gives the types no program uses ([vice] pp. 145-149), established as specification text:

| Types | Memory | Register |
|---|---|---|
| `LPV`, `SPV` | 8 consecutive bytes | the high byte of each lane; a load zeroes the low byte |
| `LXV` | 8 consecutive bytes | one per lane, sign-extended |
| `SXV`, `SZV` | 8 consecutive bytes | the low byte of each lane |
| `SBV`, `SSV`, `SLV`, `SDV` | 1, 2, 4 or 8 consecutive bytes | the same bytes of the register from the element byte onward |
| `SAV` | 4 alternate halfwords | the four high or four low lanes, chosen by the element |

`SUV`, `SHV` and `SFV` store bits 14:7 of the lane and do not clamp: clamping applies only to results written to a
register ([vice] pp. 148, 152), so a negative lane comes out as its raw bits 14:7.

The specification limits the element field of loads to the values that keep the data inside the register ([vice] p. 136,
established as specification text): `LBV` any byte; `LSV` even bytes; `LLV` 0, 4, 8 or 12; `LDV` and `LFV` 0 or 8;
`LQV`, `LPV`, `LUV`, `LXV`, `LZV`, `LHV` and `LTWV` 0 only. An access smaller than a quadword that crosses a quadword
boundary still moves in one access; a quadword access moves only the bytes from the address to the end of the
quadword, and the Rest forms move the others (pp. 133, 145-147; byte marks p. 135).

Conflict: the byte-mark table for `SAV` (p. 135) marks bytes 2, 3, 6, 7, 10, 11, 14 and 15 at address 0 and bytes 0, 1,
4, 5, 8, 9, 12 and 13 at address 2, where p. 149 says the halfwords start at the effective address. No program uses
`SAV`, so which holds is unknown.

## Vector computation

Established ([vice] pp. 150-165): the word is `COP2` (`0x12`), bit 25 set, element (24:21), `vt` (20:16), `vs`
(15:11), `vd` (10:6), function (5:0). The element field selects the operand as the specification's table 72 describes,
and the operations' arithmetic, rounding and clamping are those of pp. 151-165 except as noted below.

### Element selectors

Established as specification text ([vice] p. 151, table 72); the programs agree for every value they use.

| Element | Second operand |
|---|---|
| 0 | `vt` lane for lane |
| 2, 3 | lane `e - 2` of each pair of lanes, repeated over that pair |
| 4 to 7 | lane `e - 4` of each group of four, repeated over that group (`[7]` spreads the two alphas of two pixels) |
| 8 to 15 | lane `e - 8` of `vt` to all eight lanes |

The table gives no meaning for element 1, and no multiply or add in any program uses 1, 2 or 3 (unknown for 1; a model
that reads it as the whole vector is approximating). Some
operations read the field otherwise: for `VSAW` and `VSUM` it picks an accumulator third (0 high, 1 middle, 2 low;
p. 157), and for the byte add, subtract and sum operations it is a right shift of 0 to 7 (pp. 154-155).

### Accumulator

Established as specification text:

- Each of the eight halfword lanes has a 48-bit accumulator ([vice] pp. 144, 153). `VSAW` element 0, 1 or 2 names its
  high, middle or low third (p. 157).
- A byte operation uses two 18-bit accumulators per lane, one for each byte, held in the same storage as the 48-bit
  one. `VADDB`, `VSUBB`, `VMULB` and `VMULBN` initialise bits 17:16, which are visible only through a right shift.
  Mixing byte and halfword accumulating instructions leaves the accumulators undefined (p. 154). A footnote on p. 156
  calls the accumulator of a byte product 16 bits, which the 18-bit statement contradicts.
- Halfword add and subtract place their result at bits 31:16 (pp. 152-153).

Unknown: where the two byte accumulators sit within the 48 bits, and what a non-accumulating halfword add leaves in
bits 15:0 and 47:32. No shipped program depends on either; none reads a byte-operation accumulator with `VSAW`.

Byte operands are unsigned (established: [vice] pp. 144, 154, and `rs.mex` `0x2400`-`0x2420` loads the filter taps
32, 128, 96 and 57, 142, 57, which sum to 256 only as unsigned bytes).

`VSAD` and `VSAC` keep one sum per halfword lane, the two bytes' absolute differences added, in the low third, and
write `vs` to `vd`; the element field is unused ([vice] p. 155; the low third is established from the DV encoders,
which follow them with `VSUM` element 2: `dvencodentsc.mex` `0x20f8`-`0x2130`). Established: all 48 `VSAD` and `VSAC`
words in the shipped programs have element 0. Byte adds use element 1 or 2 only (`VADDB`, `VACCB`; no program has
`VSUBB` or `VSUCB`), so no shipped program fixes the rounding for an element of 8 or more. `VSUM` element 0, 1 or 2 takes the
high, middle or low third of all eight lanes and writes the signed-clamped total to lane 7, which the program reads
with `MFC2` element 14. Unknown: what the other seven lanes of `VSUM`'s `vd` get. [vice] p. 241 lists a `vsum2`
regression that fails on revision 1 silicon without giving a cause.

Inferred, from the programs: `VSAW` reads a third into `vd` and writes it from `vs` (the OpenGL `gcnvK` programs save
and restore all three); `VMUDN` then `VMADH` form a 16.16 scaled product and `VMADH` returns bits 31:16 (`accum.mex`
`0x20fc`-`0x2138`); `VSUM` sums one third over the eight lanes and the total is read from lane 7; `VMULQ` places its
product from bit 16, so a following `VMACF` adds fraction bits (`accum.mex`). These agree with pp. 157-159.

### Multiply forms as the programs use them

This section rests on the shipped programs, JPEG, JFIF and MPEG standards and BT.601 alone; the next one gives the
specification's account. `ACC` is one lane's accumulator, bit 0 lowest. "Slice 31:16" is what `VSAW` and `VSUM` element
1 name, 15:0 element 2 and the top slice element 0. "Not reached" means no shipped program gets there, so nothing
depends on it. The first table is the model to build; the second rates each claim and names what depends on it.

| Form | What it does to `ACC` | What `vd` receives | Who uses it |
|---|---|---|---|
| `VMULF` | replaced by `2 * vs * vt + 0x8000` | `ACC >> 16`, signed clamp | all converters except `rs.mex`; OpenGL |
| `VMACF` | adds `2 * vs * vt`, plus an unknown rounding term | `ACC >> 16`, signed clamp | the same |
| `VMUDH` | replaced by `(vs * vt) << 16` | `ACC >> 16`, signed clamp | the JPEG, MPEG and DV decoders and the JPEG encoders; OpenGL |
| `VMADH` | adds `(vs * vt) << 16` | `ACC >> 16`, signed clamp | `djpeg`, `djfif`; OpenGL |
| `VRNDP`, `VRNDN` | add `vt << 16`, one when `ACC` is not negative, the other when it is negative | `ACC >> 16`, signed clamp | `djpeg`, `djfif` |
| `VMULQ` | replaced by `(vs * vt) << 16`, plus `31 << 16` if the product is negative | `ACC[47:21]` clamped to -2048..2047, times 16 | `mpeg1dec`, `mpeg2dec`, `mpeg2dec_fld`; `accum` |
| `VMACQ` | moves an even, nonzero 12-bit result one step toward zero | as `VMULQ` | `mpeg1dec` |
| `VMUDN` | unsigned `vs` by signed `vt` ([next section](#arithmetic-of-each-operation)); product at bit 0 | bits 15:0; not used on its own | `accum` |
| `VMULB`, `VMACB` | two accumulators per lane, one per byte: replaced by, or adds, `a * b` | each byte `ACC >> 8`, 0..255 | `rs` |
| `VMULU` | as `VMULF` (unknown) | unsigned clamp (unknown) | OpenGL blend and colour-table programs |

| Point | Rating and basis |
|---|---|
| `VMULF` and `VMACF` give `a * b >> 15` | inferred: the DCT constants are Q15 cosines and `djpeg.mex` uses the BT.601 factors |
| `VADD` replaces `ACC` with its result at slice 31:16, `VACC` adds there, and `VMACF` adds on top | inferred: `djpeg.mex` `0x2770`-`0x2860` builds `1.164 Y + 1.596 Cr`, `1.164 Y - 0.391 Cb - 0.813 Cr` and `1.164 Y + 2.018 Cb` only this way |
| `VMULF` rounds by adding half | inferred: `cjpeg.mex` quantises by `VMULF` with a reciprocal table (`0x27d0`-`0x27fc`) and stores the result with no bias (`0x2808`-`0x2840`); the table holds `0x4000 / q` ([jobs](jobs.md#parameter-block-1)). Rounding down would turn every small negative coefficient into -1. All three JPEG encoders depend on it |
| Whether ties round up or away from zero | unknown; no program depends on it. Add `0x8000`, which rounds ties up |
| Whether each `VMACF` adds another `0x8000` | unknown. It changes at most the last bit per term: output bit exactness in the DCT, colour and OpenGL programs, nothing else. Choosing none keeps one rounding per chain |
| `VMACF` clamps `vd` signed, and `ACC` holds more than the clamped range | inferred: `djpeg.mex` red and blue exceed 32767 for bright saturated pixels and are then only clamped below (`0x27b0`); a wrap would make them black. `djpeg`, `djfif` depend on it |
| `VMUDH`, `VMADH` place the product at slice 31:16 | inferred: in `djpeg.mex` `0x2680`-`0x26f0` `VRNDP` and `VRNDN` then add 63 and 64 from `v11` to values with seven fraction bits |
| `VMUDH`, `VMADH` clamp signed | inferred: the final inverse DCT sum (`0x2690`) has no other overflow guard before the pixel clip. Only extreme blocks reach it |
| `VRNDP` and `VRNDN` shift `vt` by 16 when the `vs` field is 1 | inferred: unshifted, 63 and 64 could not change `vd` |
| Which of the two takes the negative case | unknown beyond the names; swapping them changes one result bit at most in `djpeg`, `djfif` |
| `VMULQ` divides the product by 32 toward zero, saturates and leaves the value in bits 15:4 | inferred from the MPEG inverse quantiser: `mpeg1dec.mex` `0x2368` shifts the DC term left 4 into the result, and `mpeg2dec.mex` `0x23bc`-`0x23e0` does mismatch control on bit 4. The MPEG decoders depend on it |
| The `VMACQ` rule | inferred from MPEG-1 oddification; `mpeg1dec.mex` `0x2354` follows `VMULQ` with the same registers |
| `VMULQ` keeps its negative rounding term in `ACC`, where `VMACQ` or `VMACF` reads it | inferred: MPEG-1 inverse quantisation is exact only so. For a product of -64 the standard gives -1, which `VMACQ` reaches from a stored -64 + 31; from a bare -64 it gives -2, and for a product of -1 it gives -1 for 0. Every product in `mpeg1dec.mex` is even, so `31` never leaves a multiple of 32 for `VMACQ` to misread. `mpeg2dec` reads only `vd` and agrees either way |
| `accum.mex` under a negative scale | inferred from the row above: its `VMACF` after `VMULQ` carries the 31 into `vd`. No shipped software fixes the value |
| The clamp of `VMULQ` and `VMACQ` covers all of `ACC[47:21]` | inferred: MPEG products reach about 252000 after the shift, and the standards saturate them. This clamp, lane for lane (element 0), is the programs' only coefficient saturation; `VMACQ` applies it after oddification, as MPEG-1 orders the two, and `mpeg2dec` before its mismatch parity |
| `VMUDN`'s `vt` is signed, as the specification says | established for the host's values: `libGLcore.so` (`b33ef449a0ffa93a`) writes an accumulation scale `s` as `trunc((s - trunc(s)) * 32768)` at parameter word `0x14` and `trunc(s)` at `0x18` (`0xd93988c`-`0xd9399c8`, `0xd939bcc`-`0xd939cc0`), and `accum.mex` uses their low halves as `vt` (`0x2028`, `0x202c`). The fraction is negative for a negative fractional scale, which an unsigned `vt` would get wrong |
| Any clamp on `VMUDN`'s low half | unknown; `accum.mex` does not read it |
| `VMULB`, `VMACB` scale by 1/256 | inferred: `rs.mex` filter taps sum to 256. Its rounding is unknown (truncate); the clamp is not reached, since unsigned taps summing to 256 cannot exceed 255 |
| `-32768 * -32768` in `VMULF` or `VMACF` | not reached in the constants read. Clamp to 32767 |
| Contents of slices 15:0 and 47:32 after a multiply | not reached by the converters. `VSAW` reads them only in OpenGL programs that save and restore them |
| Accumulator width above bit 47, and overflow of `ACC` itself | not reached |

`VSAW` element 1 and `VSUM` element 1 name the same slice (`mpeg2dec.mex` `0x23c0`-`0x23d0`, inferred from the parity
it computes), and `VSUM` element 2 holds the `VSAD` sums in the DV encoders (inferred).

### Arithmetic of each operation

Established as specification text ([vice] pp. 152-164), except where a row or the notes below say otherwise. "Signed"
clamps to -32768 to 32767, "unsigned" to 0 to 65535, "byte" to 0 to 255 per byte. Clamping applies only to what is
written to `vd`, never to the accumulator (p. 152). `ACC` is one lane's accumulator, `e` the element field.

| Operation | Accumulator | Rounding | Clamp | `vd` receives |
|---|---|---|---|---|
| `VMULF` | replaced by the fraction product plus `0x8000` | half up at bit 15 | signed | `ACC[31:16]` |
| `VMULU` | as `VMULF` | half up at bit 15 | unsigned | `ACC[31:16]` |
| `VMACF` | adds the fraction product plus `0x8000` | on every accumulation | signed | `ACC[31:16]` |
| `VMACU` | adds the fraction product | none | unsigned | `ACC[31:16]` |
| `VMULQ` | replaced by `vs * vt << 16`, then rounded in place | [as the programs fix it](#multiply-forms-as-the-programs-use-them) | 12-bit signed | bits 36:21 |
| `VMACQ` | if bit 21 is 0 and bits 47:21 are not zero: subtract `32 << 16` when positive, add `31 << 16` when negative | none | 12-bit signed | bits 36:21 |
| `VRNDP`, `VRNDN` | adds `vt` (`vt << 16` when the `vs` field is 1) only if positive, or only if negative | none | signed | the sum; bits 31:16 (inferred) |
| `VRND` | adds `vt` or `vt << 16` | none | signed | the sum; bits 31:16 (inferred) |
| `VMUDL`, `VMADL` | unsigned by unsigned, shifted right 16; replace or add | none | signed | `ACC[15:0]` |
| `VMUDM`, `VMADM` | signed `vs` by unsigned `vt`; replace or add | none | signed | `ACC[31:16]` |
| `VMUDN`, `VMADN` | unsigned `vs` by signed `vt`; replace or add | none | signed | `ACC[15:0]` |
| `VMUDH`, `VMADH` | signed by signed, shifted left 16; replace or add | none | signed | `ACC[31:16]` |
| `VADD`, `VSUB`, `VSUT`, `VABS` | replaced by the result at bits 31:16 | none | signed | the clamped result |
| `VACC`, `VSUC` | adds the sum or difference at bits 31:16 | none | signed | the clamped total |
| `VADDC`, `VSUBC` | unknown | none | none | the wrapped result; carry or borrow to `VCO` |
| `VLT`, `VEQ`, `VNE`, `VGE`, `VCL`, `VCR`, `VCH`, `VMRG` | unknown | none | none | the selected or clipped operand |
| `VAND`, `VNAND`, `VOR`, `VNOR`, `VXOR`, `VXNOR` | loaded with the result | none | none | the result |
| `VADDB`, `VSUBB` | replaced by `a ± b + 2^(e-1)` per byte | `2^(e-1)` | byte, after shifting right `e` | both bytes |
| `VACCB`, `VSUCB` | adds `a ± b` per byte | none | byte, after shifting right `e` | both bytes |
| `VSAD`, `VSAC` | replaced by, or adds, the sum of the two byte absolute differences | none | none stated | `vs` unchanged |
| `VSUMB`, `VSACB` | replaced by, or adds, the sum of the two byte sums | none | byte, after shifting right `e` (inferred to apply to the sum) | the sum |
| `VMULB`, `VMULBN` | replaced by the byte product, or its negation | none | byte | see below |
| `VMACB`, `VMSUCB` | adds or subtracts the byte product | none | byte | see below |
| `VRNDB` | each byte accumulator plus `2^(e-1)`, shifted right `e`, written back | `2^(e-1)` | byte | both bytes |
| `VSUM` | reads one third of all eight lanes | none | signed | the total, in lane 7 |
| `VSAW` | the third is replaced by `vs` | none | none | the old third |

Notes:

- `VADD`, `VSUB`, `VSUT`, `VACC` and `VSUC` take `VCO`'s carry bits as carry or borrow in and then clear `VCO` (p. 151).
  `VSUT` computes `vt - vs`. `VABS` negates `vt` where `vs` is negative ([vice] p. 153); the case `vs = 0` is
  unknown. All 48 `VABS` words in the shipped programs name one register as `vs` and `vt`, so zero gives zero either
  way.
- A zero shift in `VADDB` or `VSUBB` is taken to add no rounding term (inferred).
- Conflict: p. 158 says the fraction product is shifted right one bit before the `0x8000` is added. The shipped programs
  need `a * b >> 15` in `vd` (the BT.601 factors below), so that sentence has the shift direction wrong. The shipped
  programs win; the same sentence is the only source for `VMACF` rounding on every accumulation. `VMACU`'s entry
  drops the rounding clause, which reads as deliberate.
- Conflict: `VMULQ` and `VMACQ` pass bits 36:21 as a 12-bit value (p. 159), and the programs find it in bits 15:4 of
  `vd`. Inferred: the hardware writes the 12-bit value times 16, and the clamp also sees the bits above 36.
- Conflict: the text of `VMADM` and `VMADN` says "without accumulation" (p. 161) against their names; it is taken as a
  copy error (inferred). Unknown: how the clamp of the `ACC[15:0]` results of `VMUDL`, `VMADL`, `VMUDN` and `VMADN`
  decides an overflow (p. 159 says the clamp hardware works on bits 31:16). Only `accum.mex` uses one of them, and no
  dependence on an overflow is known. A model may write `0x0000` or `0xFFFF` when bits 47:31 are not one sign
  extension, as the related Nintendo 64 unit does; that choice is borrowed, not known for this chip.
- `VMULB` and `VMACB`: the specification states no scaling for the multiply forms. `rs.mex` uses coefficients that
  sum to 256, so `vd` is inferred to receive the accumulator shifted right 8, clamped.
- `VSAD` and `VSAC` are byte operations (p. 155).
- A saturating result also sets a bit in a `VCL` register (pp. 143-144, 152), which no move instruction is listed
  as reading.

Inferred: the function codes below. The specification gives the names and behaviour but its opcode appendix is
missing. "Used" codes occur in the programs where the named operation fits (for example `VMULF` with a colour matrix,
`VSAD` in the DV encoder's block measurement, `VMULB` and `VMACB` in the resize filter, whose byte coefficients sum to
256). OpenGL's programs add uses of codes 1, 6, 20 and 42. "Order" codes occur in no program: most are placed by the
numbering of the Nintendo 64's Reality Signal Processor (RSP), a related MIPS vector unit, and 36 and 39 by the
specification's own order of listing (below).

| Code | Name | Evidence | Code | Name | Evidence |
|---|---|---|---|---|---|
| 0 | `VMULF` | used | 25 | `VSUCB` | order |
| 1 | `VMULU` | used | 26 | `VSAD` | used |
| 2 | `VRNDP` | used | 27 | `VSAC` | used |
| 3 | `VMULQ` | used | 28 | `VSUM` | used |
| 4 | `VMUDL` | order | 29 | `VSAW` | used |
| 5 | `VMUDM` | order | 30 | `VACC` | used |
| 6 | `VMUDN` | used | 31 | `VSUC` | used |
| 7 | `VMUDH` | used | 32 | `VLT` | used |
| 8 | `VMACF` | used | 33 | `VEQ` | order |
| 9 | `VMACU` | order | 34 | `VNE` | order |
| 10 | `VRNDN` | used | 35 | `VGE` | used |
| 11 | `VMACQ` | used | 36 | `VCL` | order |
| 12 | `VMADL` | order | 37 | `VCR` | used |
| 13 | `VMADM` | order | 38 | `VMRG` | used |
| 14 | `VMADN` | order | 39 | `VCH` | order |
| 15 | `VMADH` | used | 40 | `VAND` | used |
| 16 | `VADD` | used | 41 | `VNAND` | order |
| 17 | `VSUB` | used | 42 | `VOR` | used |
| 18 | `VSUT` | order | 43 | `VNOR` | order |
| 19 | `VABS` | used | 44 | `VXOR` | used |
| 20 | `VADDC` | used | 45 | `VXNOR` | order |
| 21 | `VSUBC` | order | 50 | `VMULB` | used |
| 22 | `VADDB` | used | 51 | `VMULBN` | order |
| 23 | `VSUBB` | order | 52 | `VMACB` | used |
| 24 | `VACCB` | used | 53 | `VMSUCB` | order |

`VRNDP` and `VRNDN` take the shift flag in the `vs` field.

Inferred: codes 32 to 39 follow the order in which [vice] pp. 162-163 lists the select operations, leaving out the two
it marks as deleted: `VLT`, `VEQ`, `VNE`, `VGE`, `VCL`, `VCR`, `VMRG`, `VCH`. Three things agree with this order.
The programs' uses of 32 and 35 fit `VLT` and `VGE`. Code 38 is a select, `vd = VCC bit ? vs : vt`
(`BlendAddAndClamp.mex` `0x203c` replaces overflowed lanes with all ones using the `VADDC` carries, and
`__glDoBlendSourceSAT.mex` `0x20c4` picks a pixel with a constant mask). And 37 is used alone as a single-precision
clip, which p. 152 gives to `VCL` or `VCR`, not `VCH`: `djpeg.mex` and `djfif.mex` clip to `0x3f80` and add `0x4000`,
which yields output bytes 0 to 255 with `VCR`'s one's complement lower bound and 1 to 255 with `VCL`'s two's
complement one. The RSP numbers 36 to 39 as `VCL`, `VCH`, `VCR`, `VMRG`, which the use of 38 rules out. 36 and 39
rest on the listing order alone.

Established as specification text ([vice] pp. 151-152, 162-163), the flags:

- `VCO` holds a not-equal bit for each lane in bits 15:8 and a carry or borrow bit in bits 7:0. Slice 0 uses bits 15
  and 7, slice 7 bits 8 and 0, and `VCC`'s compare bits run the same way (slice 0 in bit 7). So bit `7 - i` belongs to
  lane `i` (inferred for slice equal to lane; it fits `__glDoBlendSourceSAT.mex`).
- `VLT`, `VEQ`, `VNE` and `VGE` set their slice's `VCC` compare bit when true and clear the high byte, clear `VCO`, take
  `vs` into `vd` when true and `vt` otherwise, and read `VCO` for the second half of a double-precision compare.
  Unknown: how they combine the two `VCO` bits with the comparison, since [vice] pp. 160 and 162-163 give no formula.
  Revision history for the specification or a result from a chip would settle it. No shipped `.mex` program runs a
  select while `VCO` holds a carry or borrow (a linear reading of each file), so a model's choice is safe; the RSP's
  rule is the obvious one to borrow.
- `VMRG` takes `vs` where the `VCC` bit is set and `vt` elsewhere, and does not change `VCC`.
- For the clips, `VCC`'s low byte holds the direction and the high byte whether `vs` was out of range. `VCL` clips to a
  two's complement range and `VCR` to a one's complement range; both clear `VCO` and `VCE`. `VCH` is the first half of
  a double-precision clip, with its sign bits in `VCO` and its flag in `VCE`, and `VCL` finishes it.
- Conflict: the per-operation text on p. 163 stores `vs` when `vs >= vt`, which would not clip. The DJPEG use clamps at
  the upper bound, so the hardware writes `vt` there (inferred).

Unknown: the flag values `VCL` and `VCH` leave. No shipped program, codec or OpenGL, uses either; every clip is a
`VCR`. The text intends `VCH` to set, per lane, the direction and out-of-range bits of `VCC`, "signs differ" and "not
equal" in `VCO`, and `VCE` when the signs differ and `vs + vt` is -1, and `VCL` to consume and clear `VCO` and `VCE`
([vice] pp. 151-152, 163), but its per-operation pseudocode contradicts itself. A model's choice there is a
guess.

Inferred: `VADDC` wraps and sets the low eight bits of `VCO` to the carries. `VLT` and `VGE` return the smaller or the
larger operand and set `VCC` (`BlendClamp.mex` `0x2000`; `VGE` against zero clamps negatives). `VSUC` subtracts and
accumulates.

Inferred, what the programs fix (addresses in the `vicetre` builds):

- `VMULF`, `VMACF`, `VADD`, `VACC`: `djpeg.mex` (`0x2770`-`0x2860`) converts YCbCr to RGB with exactly the BT.601
  factors, for example 1.596 = `VACC` (1) plus `VMACF` by 19529/32768 (0.596). So the fraction product is
  `a * b >> 15` in the result, and these adds accumulate at bits 31:16.
- `VMULQ`, `VMACQ`: the result sits in bits 15:4 (12-bit value times 16). `mpeg1dec.mex` shifts the DC term left 4
  before putting it in a `VMULQ` result, and `mpeg2dec.mex` does mismatch control on bit 4. `VMACQ` appears only in
  the MPEG-1 program, straight after `VMULQ`, as MPEG-1 oddification needs.
- `VSAW` both reads and writes the accumulator: `mpeg2dec.mex` (`0x23c0`) loads a parity vector into the middle third
  and sums it with `VSUM`.
- `VADDB`, `VACCB` with element 2 form the rounded four-sample average `(a + b + c + d + 2) >> 2` for motion
  compensation.

Unknown: the vector function codes 46 to 49 and 54 to 63 (these are not bitstream processor codes), and where `VSUMB`, `VSACB`, `VRND` and `VRNDB` sit. No program uses them, so
no shipped software depends on the answer. A model can report a reserved instruction for them. The programs cannot
tell `VRNDP` from `VRNDN` beyond one least significant bit, so their order rests on the listing and the RSP.

## Decode check

Established: all 28261 instruction words of the 32 programs decode, with no undecoded word.
This shows the tables cover every encoding the programs use. It does not show that each name is right.

Established: all 43834 signal-processor words of the 153 `.mex` files decode, counting type 15 as `ST15`
([store type 15](#store-type-15)).

It also decodes all 12768 words of the 18 `.bex` files.

### Reading a result soon after it is produced

Inferred: a scalar or BSP register result is visible to the next instruction, whatever produced it, in delay slots and after loads too. The chip may get there by forwarding or by stalling, which changes timing only. This replaces a delay-slot rule taken from the specification ([scalar unit](vice.md#scalar-unit)). Vector loads are [the exception](#vector-loads-read-early).

The counts are static producer and reader pairs, following branches and delay slots, in 144 distinct `.mex` files (the two `var/arch/` directories and the OpenGL programs in `usr/gfx/ucode/CRM/` of `eoe.sw.base`) and 8 distinct `.bex` files. Distance 1 is the next instruction. In brackets are the pairs whose produced value is read nowhere later. For vector loads that does not show the reader needs the new value: in a loop the old value's reader is the instruction after the next load.

| Processor | Producer | Distance 1 | Distance 2 |
|---|---|---|---|
| MSP | ALU | 2428 (1967) | 868 (467) |
| MSP | scalar load | 129 (68) | 70 (35) |
| MSP | `MFC2` | 10 (10) | 0 |
| MSP | `CFC2` | 1 (0) | 0 |
| MSP | `CFC1`, `MFC3` and `CFC3`, the chip registers | 23 (23) | 10 (7) |
| MSP | `MTC2`, to a vector register | 5 (4) | 17 (4) |
| MSP | vector load | 236 (213) | 69 (35) |
| MSP | vector computation | 67 (50) | 158 (108) |
| BSP | ALU | 638 (545) | 209 (144) |
| BSP | load | 123 (97) | 150 (126) |
| BSP | `COPYFROM` | 52 (40) | 16 (16) |
| BSP | `getBits`, `probeBits` | 0 | 310 (282) |

Cases that only work with the new value:

- `mpeg1dec.mex` `0x225c`-`0x2264`: `ori v0,zero,0x8064`, `lh v0,0(v0)`, `beq v0,zero`. With the address still in
  `v0` the branch is never taken and the flag is never tested.
- `dfjpeg.mex` `0x2090`-`0x209c`: `andi at,a0,0xf`, `beq`, then `xor a0,a0,at` in the delay slot and `addi a0,a0,0x10`,
  which rounds `a0` up to 16. With the old `at`, `0x81`, the result is not a multiple of 16.

What the programs never or hardly do, so the chip's behaviour there is unknown:

- BSP: no instruction reads a `getBits` or `probeBits` result at distance 1.
- MSP, at distance 1: no scalar load result is the address of a scalar load; no vector computation's result is
  read by `MFC2`; an `MFC2` result feeds only the ALU.
- `CFC2` has one pair at distance 1, and its value is read again later, so it shows nothing.

### Vector loads read early

Established: a vector computation in the instruction after a vector load can see the register's old value. The one-channel convolution programs need it. In `cnvL3pbb.mex` (SHA-256 begins `e81e45bd7437ef27`), `0x20ac`-`0x20b8` run `VMULF` with `$v16`, `LQV $v17`, `VMACF` with `$v17`, `LRV $v17`. `LQV` and `LRV` are the two halves of one unaligned row, so the `VMACF` must read the previous row, complete, and not the half-loaded new one; the `VMULF` likewise reads the `$v16` loaded before the `LQV` at `0x20a8`. The `cnvL5` and `cnvL7` programs do the same. The `gcnvK5` and `gcnvK7` programs fit: `gcnvK5pbb.mex` (`2df98aaabb3ec96f`) `0x2100`-`0x2140` loads the next filter row into `$v8`-`$v12` while the multiplies still take the current one.

Established: other readers one instruction later need the new value. `gcnv7pbb.mex` (`9c2f6d4cd368f76b`) `0x2204`-`0x2218` loads `$v8` and stores it at once, three times. `L2RGBAbb.mex` (`67ad493d4e5eebb0`) `0x2070`-`0x2074` loads a pixel chunk that the next `VMUDH` must already see, or every eighth pixel comes from the previous chunk; the other three `L2RGBA` programs match.

Inferred: the difference is issue grouping, not a fixed load delay. A computation issued in one group with the load reads the registers before the load writes them; a store cannot share a group with a load, both counting as scalar ([scalar unit](vice.md#scalar-unit)). One grouping fits every adjacent load and computation in the `cnvL`, `gcnv` and `L2RGBA` programs: from each branch target, take two adjacent instructions together when one is a vector computation and the other is not, leave a delay slot alone, and issue `VSAW` alone. A fixed rule that the next computation reads the old value fits everything except `L2RGBA`.

Inferred: `VSAW` issues alone. This rests on the programs only, at three sites: `gcnvK5pbh.mex` (`2a418310a209a65a`) `0x2220`-`0x2228`, `gcnvK5phb.mex` (`8043253c9cb14e3c`) `0x2210`-`0x2218` and `gcnvK7pbb.mex` (`a1d52c428c6771f5`) `0x2138`-`0x2140`. Each runs `VSAW`, `LDV $v8`, then a multiply by `$v8` that needs the old row. If `VSAW` took the load into its group, the multiply would issue a group later and read four lanes of the next row. The sites show only that `VSAW` does not group with a load; grouping it with no scalar instruction at all fits them equally.

Unknown: the pairing rules themselves. A model that does not group instructions should give a vector computation directly after a vector load the old value, and every other reader the new one; only `L2RGBA` then differs from what SGI evidently meant.

### The 7x7 prologues leave `$v12` unloaded

Established: in `gcnv7pbb.mex` (`9c2f6d4cd368f76b`) and `gcnvL7pbb.mex` (`e9bf4d26fc654370`) the prologue loads `$v8`-`$v11` (`0x204c`-`0x2064`) and jumps (`0x2068`) to `0x2104`, which loads `$v13`-`$v15`. The only load of `$v12` in either program is in the second half of the loop, at `0x20fc`, and no instruction computes into it. So the first pass of every outer iteration multiplies a `$v12` it did not load, at `0x2124` (into `$v24`), `0x2150` (`$v25`) and `0x217c` (`$v26`). The `pbh` builds do the same (load at `0x20f8`, uses at `0x2120`, `0x214c`, `0x2178`); the `phb` and `phh` builds load `$v12` before the jump.

Inferred: this is a bug in SGI's programs. After the first outer iteration the register holds the last load of the one before, and on entry whatever an earlier program left, so one tap of those three results is taken from the wrong pixels. No output from a real machine was found to compare.

### Three more results from SGI's filter chains

These are how the shipped library and programs behave, so a model that reproduces them is right. No output from a real machine was found to compare.

- Established (`mnmphb.mex`, `299b8315b3328a80`): the minmax stage that also writes pixels loses its lower clamp. Each `VGE $v24,$v16,$v1[9]` (`0x2040`) is followed by `VLT $v24,$v16,$v1[8]` (`0x2044`), which reads the source again and overwrites the result; `$v25` to `$v27` do the same at `0x2054`-`0x2088`. `cltpbb` and `csbphb` clamp the result register twice. The library picks this program for halfword input and byte output (`__viceLoadMNMCode` `0xda39fec`, `0xda3a090`). Inferred: `SZV` keeps the low byte, so a value below zero comes out near 255.
- Inferred: a luminance draw with an alpha scale below 1.0 comes out with alpha 255, a library bug. Late expansion is correctly refused (`viceLateLumaConvert` `0xda4194c` wants alpha scale 1.0 and alpha bias 0), so `L2RGBAbh` expands first (`0xda3f21c`). It adds an alpha of `0x7fff` (`main.mex` `0x22e8`-`0x22f4`) to channels that are otherwise 0 to 255, and the following `csbphb` scales that halfword: `0x7fff` times 0.75 still stores as 255.
- Inferred: a colour table on a luminance draw changes alpha too, as OpenGL asks of an RGBA table, since a luminance pixel has alpha 1.0 before the transfer operations. `cltphb` clamps its input to 0 to 255 (`0x2050`-`0x2054`), so `0x7fff` reads the last entry. A table with internal format `GL_LUMINANCE` expands last and leaves alpha at 1.0.
- Established (`__viceSetHCoef`): a bias becomes the integer part of `bias * 255 + 0.5`, truncated toward zero (`0xda3f5a8`-`0xda3f680`; `32767` in place of `255` for wider input). A bias of -0.1 is -25.5 before the addition and -25 after, where rounding to nearest could give -26. Inferred: this puts a following colour table's index one high for some pixels.

## Bitstream processor instruction fields

A `.bex` file is 16-bit big-endian instructions with no header, loaded from instruction address 0 (inferred: offset 0
is executable start-up code, and every relative branch target lies inside its file). Bits 15:14 pick the format: A `10`,
B `00`, C `01`, D `11`. The opcode lists and their behaviour are those of Appendix C ([vice] pp. 252-268,
[summary](vice.md#bitstream-processor-instruction-set)); the columns below, which the appendix's diagrams garble, are
inferred from the programs. Opcodes are numbered as the appendix lists them.

| Format | Opcode bits | Other fields |
|---|---|---|
| A, loads, stores, immediates | 13:11 | register 10:8, offset or immediate 7:0 |
| B, compare and branch | 13:11 | register or condition 10:8, immediate or signed offset 7:0, `JR` target register 2:0 |
| C, arithmetic and copies | 13:10 | extension 9, `rD` 8:6, `rS` 5:3, `rT` 2:0 |
| D, bitstream | 13:10 | `q` 9, `p` 8, `rD` 8:6 |

The opcode numbers, and the numbers `COPYTO` and `COPYFROM` give the alternate registers:

| Format | Opcodes from 0 |
|---|---|
| A | `LoadH`, `LoadBl`, `LoadBh`, `StoreH`, `StoreBl`, `StoreBh`, `LDI_l`, `LDI_h` |
| B | `NOP`, `CMPI`, `ANDI`, `B`, `BREAK`, `ADDI`, `JR`, `RESUME` |
| C | `ADD`, `SUB`, `CMP`, `AND`, `OR`, `LSHIFT`, `ARSHIFT`, `MULT`, `XLATE`, `XOR`, `ABS`, `NEG`, `COPYTO`, `COPYFROM`, `LLOADH`, `LSTOREH` |
| D | `getBits`, `probeBits`, `ShiftStream`, `getBits` by register, `generic_lookup_pack`, `leaf_run_level_parse`, `block_run_level_parse`, `load_code_pack_H261`, `generic_leaf_parse`, `block_run_size_parse`, `code_search`, none, `pack_bitstream`, `load_code_pack`, `byte_align` |
| alternate registers | `rPage`, `alpha_h`, `alpha_l`, `beta_h`, `beta_l`, `cmp_h`, `cmp_l`, `mask_h`, `mask_l`, `root_tbl_ptr`, `tbl_res`, `block_data`, `block_address`, `block_ptr`, `acc_run`, `status_cntl` |


- Branch offsets count instructions from the delay slot, so the target is the branch address plus 2 plus twice the
  offset. Loops in all programs close on their poll or load instruction.
- Conditions 0 to 7 are equal, not equal, greater or equal, less than, `EXT0`, `EXT1`, `EXT2` and always.
  [Which status bits the last three test](#ext-conditions) is below.
- The extension bit turns `ADD` into `ADDC`.
- The ALU flags are `status_cntl` bits 15 to 12: negative, zero, carry or borrow, overflow ([vice] p. 178).
  `LSHIFT` shifts by 0 to 15 and `ARSHIFT` by one place (p. 262). `ABS` of `0x8000` is `0x8000`, and its negative flag
  is the sign of the operand, not of the result (pp. 178, 182); no program uses it.
- `MULT` writes the low half of the product to `rD` and the high half to `cmp_h`. Unknown: whether the operands are
  signed. The two places that read `cmp_h` (`mpeg1dec.bex` `0x0722`, `0x0770`) multiply positions by the picture width,
  which are not negative (inferred), so no shipped program depends on it; a result from a chip would settle it.
- Every `RESUME` in the shipped programs is followed by `NOP`s, so whether it has a delay slot does not matter to
  them.
- `LLOADH` loads `rD` from the address in `rT`, and `LSTOREH` stores `rS` to the address in `rT`. The specification
  writes these operands as `rD, rS` and `rS, rT`. The programs' register polls and DMA starts only work this way.
- `COPYTO` takes its source from `rS` and names the alternate register in bit 9 followed by 8:6. `COPYFROM` writes
  `rD` and names the alternate register in bit 9 followed by 5:3. Alternate registers are numbered 0 to 15 as the
  appendix lists them, `rPage` first and `status_cntl` last.
- In format D, `getBits` and `probeBits` hold the bit count minus one in 3:0; `getBits` with a register count takes it
  from `rT`; `generic_lookup_pack` names `rT`; `pack_bitstream` holds the length minus one in 7:4 and `rT` in 2:0;
  `load_code_pack` holds a byte offset from `rPage` in 7:0.
- [`NEG`](bsp.md#neg-and-abs) takes its operand from `rT`, not `rS` (established).
- `ShiftStream`, `load_code_pack_H261` and `ABS` occur in no program; their fields follow the pattern (inferred).

The programs reach the chip registers at the host offsets (`0x1c0` for `DMA_CTL_CH2`, `0x1f0` and `0x1f8` for the two
mailboxes) and data RAM at `0x8000` (inferred from the addresses they build). Offsets `0x00c` and `0x010` are the
specification's bitstream-error and escape entry points ([vice] p. 185). The JPEG programs hold `BREAK` at both;
`mpeg1dec.bex` and `mpeg2dec.bex` hold `BREAK` at `0x00c` and an escape handler at `0x010`; the DV decoders jump to an
error handler at `0x00c` and hold the escape handler at `0x010` (established).

The bitstream programs and tables cited below are the `var/arch/vicetre/` files of the 6.5 base foundation disc 1;
the `vicedx/` copies are byte identical.

| File | SHA-256 |
|---|---|
| `cjpeg.bex` | `8e8770374bd6eab42db64a14837c55cfc86df045502a4eb3544cb3492151ee12` |
| `djpeg.bex` | `16aef871c3246e5db3f97d1d54cf79cda66da547723c64ad347ef1b47eba93bb` |
| `dvcntsc.bex` | `8b6eae20c980e0dd88d77b1efb99f9cf4d78aac2616b97cfac2ad23b92b0e9ca` |
| `dvcpal.bex` | `72590a9fbe88fbefea8238f1706cc652f8ee4aefcef4b362d1df169b60640d56` |
| `mpeg1dec.bex` | `f3991587d247a4a8560a0beabdb91d3f988bb308570aa0d5c517e42df3d3f331` |
| `mpeg2dec.bex`, `mpeg2dec_fld.bex` | `c8013f14d0a9e5e4c1ce5db963da2e4c141862a925fc28713da59fca35706e5b` |
| `cjpeg.btbl` | `7ae5a28343b1e5d6ae82ba0e4ad7b8f5b35a9704c7727c20e7faab58f70202f0` |
| `djpeg.btbl` | `2d027288976b9e8f2b8e6985710bbedec8ea26061d76ee21816484ba2cd0ff61` |
| `m1tabs.btbl` | `70e2008e526adc3e905c0c2b60c5da5534c380e8e4ec80f6ecb6ca60e0936427` |
| `m2tabs.btbl` | `44acedc72c6cdc753ee9edaeb4963776661570ba89ead49e19ee498e67fe5276` |
| `dvcVLC.bin` | `8c65a49c04533b6948c305814d66513172ce3233f6bccbc34e116250302692a2` |

## Bitstream processor lookups and parses

The table walk, leaf fields and bit counts are in [table formats](#bitstream-processor-table-formats). Addresses are
offsets in the named `.bex` file.

### Single-symbol lookup

`generic_leaf_parse` walks the table from node `root_tbl_ptr`, consumes the code, and leaves the leaf's bits 10:0,
sign-extended, in `tbl_res` ([vice] pp. 186, 265). Established: the MPEG motion-code node holds `0x7ff` and `0x7fe`
and `mpeg1dec.bex` multiplies and negates them as -1 and -2 (`0x0632`-`0x0654`). The program reads the result with
`COPYFROM` and tests no flag after it.

### Coefficient parses

- `block_run_level_parse` decodes symbols until a leaf with the stop bit. `leaf_run_level_parse` decodes one.
  `mpeg1dec.bex` `0x0552`-`0x056e` uses the leaf form for the first non-intra coefficient, with its own root and
  `acc_run` -1, then the block form; both carry `q` 1. The intra AC call has `q` 0 (`0x05dc`) (established).
- `acc_run` holds the scan position last written. A symbol with zero run `r` writes position `acc_run + r + 1` and
  leaves that in `acc_run`. Established for the software escape path (`0x0030`-`0x003e`); inferred for the hardware,
  which the initial values of -1 for non-intra and 0 for intra AC agree with.
- The sign follows each run-level code in the stream, 1 for negative (established from the MPEG tables, whose two-bit
  codes are level 1 and end of block). The specification's figure with a sign flag in bit 14 ([vice] p. 187) does not
  match the shipped tables.
- With `q` 1 the stored value is `2 * level + sign(level)`, the non-intra reconstruction term ([vice] pp. 182-183,
  191; established, since the escape handler repeats it in software and skips it when [`EXT2`](#ext-conditions) is
  set for intra macroblocks, `0x0046`-`0x0054` and `0x02e2`-`0x02fe`).
- The value is a signed halfword at `block_ptr + 2 * XLATE(position)` (established for the escape path, inferred for
  the hardware). The block is taken as cleared beforehand; the parse writes only coded positions ([vice] p. 178).
- `block_run_size_parse` decodes a JPEG run and size symbol, reads `size` further bits, applies the JPEG sign
  extension and stores the result at the next position (inferred: `djpeg.bex` adds the DC predictor to the halfword
  at offset 0, `0x033c`-`0x0340`). Each block is one call with `q` 1 and the DC root, then one with `q` 0 and the AC
  root (`0x0322`-`0x032e`), so `q` 1 takes a single symbol into position 0 and leaves `acc_run` 0 (inferred). The
  program then polls status bit 8, write buffer empty, before reading the block.
- Zero run 15 with size 0 (ZRL) advances 16 positions and stores nothing. The AC parse ends on end of block, which
  stores nothing, or on filling position 63 (inferred from the JPEG format). Bits consumed are the code and `size`.
- A leaf with bit 14 set and bit 13 set is an escape: the code is consumed, the instruction is suspended and the
  processor jumps to `0x010`. The handler reads the run and level itself, stores the value, updates `acc_run` and
  issues `RESUME`, and the parse goes on. MPEG-1 reads 6 bits of run and 8 of level, with a further 8 bits when the
  level byte is `0x00` or `0x80` (`mpeg1dec.bex` `0x0010`-`0x005a`; after `0x00` the next byte is the level, after
  `0x80` it is that byte minus 256, at `0x0014`-`0x0026`); MPEG-2 reads 6 and 12 (`mpeg2dec.bex`
  `0x0010`-`0x0044`) (established).
- A leaf with bit 14 set and bit 13 clear is an invalid code and takes the bitstream error entry at `0x00c`
  (inferred: these fill the code space the standards leave unused). JPEG programs stop with `BREAK` there.
- A table walk has no other miss result. Unknown: what `tbl_res`, `acc_run` and the stream position hold after an
  invalid code, and what a run past position 63 does (the DV escape handler tests for it itself). No shipped
  program reads them.

### EXT conditions

Addresses are `mpeg1dec.bex`, then `mpeg2dec.bex`.

Established: condition 6, `EXT2`, tests `status_cntl` (`BSP_CTL_STAT`) bit 9. After the macroblock type lookup,
`0x02e2`-`0x02fe` (`0x02cc`-`0x02e8`) sets bit 9 if type bit 0 (intra) is set and clears it if not. The escape
handler's `B.ext2` at `0x0046` (`0x0030`) skips the `2 * level + sign` step, which only non-intra blocks take: the
intra AC parse has `q` 0 (`0x05dc`, `0x05da`) and the non-intra parses `q` 1. Nothing else changes a bit per
macroblock.

Inferred: condition 4, `EXT0`, tests bit 11 and condition 5, `EXT1`, bit 10, continuing that order. No shipped BSP
program branches on either, with `B` or `JR`, or sets bit 10 or 11 from a constant.

The other writes leave bit 9 to the sequence above. The MPEG programs OR data RAM halfword `0x34` into the register
once, at job start (`0x0062`-`0x006e`, `0x004c`-`0x0058`); the DV decoders' MSP programs keep bits 11 to 9 as
they read them (`dvcntsc.mex` `0x2118`-`0x2134`); the driver writes `0xf4` and `0xc0`; and the JPEG programs branch on
none of the three. The `vicetre` and `vicedx` BSP programs are byte identical.

### Coefficient block order

The block is column-major. The coefficient of horizontal frequency `u` and vertical frequency `v` is halfword `8u + v`
(byte `16u + 2v`), so the eight halfwords of a 16-byte line are one column of the usual picture of a block.

| Scan | Block index at scan positions 0, 1, 2, ... | Rating |
|---|---|---|
| zigzag, bit 1 = 0 | 0, 8, 1, 2, 9, 16, 24, 17, 10, 3 | established |
| MPEG-2 alternate, bit 1 = 1 | 0, 1, 2, 3, 8, 9, 16, 17: the standard's scan with `u` and `v` exchanged | inferred |

This replaces the earlier statement here that `XLATE` returns the raster index `8v + u`, which came from the
specification. The shipped programs contradict it.

| Program | What fixes the order |
|---|---|
| `dfjpeg` | `dfjpeg.bex` stores each quantisation table, read in the file's zigzag order, straight into the column-major zigzag (`0x0088`-`0x0182`, `0x01a4`-`0x029e`), and `dfjpeg.mex` multiplies it element by element onto the block (`0x2784`-`0x2848`). Needs no other rule |
| `djpeg` | `djpeg.bex` stores the tables in raster order (`0x00a4`-`0x019e`, `0x01cc`-`0x02c6`); `djpeg.mex` transposes them with `LTV` and `SWV` (`0x2218`-`0x2278`) before the multiply (`0x254c`-`0x2570`) |
| `djfif.mex` | transposes its table the same way (`0x220c`-`0x228c`) before multiplying (`0x2544`-`0x2560`) |
| `cjpeg`, `cjpeg_luma` | the 63 `load_code_pack` byte offsets (`0x01b2`-`0x0238`) are twice the column-major zigzag, position by position |
| MPEG decoders | the MSP transposes once between the two passes of the inverse transform and stores picture rows, so the lines of its input are columns of the block (inferred: `mpeg1dec.mex` `0x2308`-`0x2488`, `0x25ac`-`0x25e0`) |
| DV decoders | the same transform shape, `dvcntsc.mex` `0x2684`-`0x279c` (inferred); their bitstream programs never write `status_cntl`, so they use the zigzag |

- The DV encoders run no bitstream program, so `XLATE` does not reach them.
- A model therefore returns `8u + v`, the transpose of the raster index. The encoder is unaffected, since
  `load_code_pack` takes its offsets from the program.
- Alternate scan: both scans feed the same MSP transform, so it must use the same layout. No shipped program holds an
  alternate table or an asymmetric constant that would check it directly.
- The MPEG quantiser matrices at data RAM `0x8500` and `0x8580` are multiplied element by element onto the block, so
  the host must supply them column-major (inferred). `mpeg1dec.mex` (`24ad04b9a904128c`, `0x201c`-`0x2054`) fetches
  the 256 bytes of both by DMA from the system address in parameter word 2, one of the application's buffers; a model
  copies them as they are.
- Unknown: how the DV decoders rearrange a 2-4-8 block; it is MSP work and does not change `XLATE`.

### The JPEG decoders do not reload two chroma quantiser rows

`djpeg.mex` and `djfif.mex` keep the current quantisation table, already transposed, in `$v24` to `$v31` and multiply
line `u` of a block (horizontal frequency `u`) by `$v(24+u)`. Each macroblock starts by loading all eight registers from
the luma table. Between blocks only six are reloaded from the current table: `$v30` is not, and `$v26` is loaded only on
the path taken after the last block, where nothing uses it. The chroma table, 0x80 bytes further on, therefore never
reaches `$v26` or `$v30`, and columns 2 and 6 of every Cb and Cr block are multiplied by the luma values.

The reload that should supply one of them is instead a second `LQV $v31` from offset 112. In `djpeg.mex` it is the word
`0xca9f2007` at file offset `0x50c`, instruction address `0x24fc`; `$v31` was already loaded at `0x24b8`. Register and
offset fields agree with each other and with every other row load, so no other reading of the word makes it a load of
`$v30`.

Addresses are instruction addresses in the `vicetre` builds:

| Loads of | `djpeg.mex` | `djfif.mex` |
|---|---|---|
| `$v24` to `$v31`, `LTV`, transposing the tables | `0x2218`-`0x2234` | `0x220c`-`0x2228` |
| `$v26`, `LQV`, macroblock start | `0x242c` | `0x2424` |
| `$v30`, `LQV`, macroblock start (the only one) | `0x2434` | `0x242c` |
| `$v26`, `LQV`, after the last block | `0x24e8` | `0x24e0` |
| second `$v31`, between blocks | `0x24fc` | `0x24f4` |

The `vicedx` builds have the same loads, each [doubled](#revision-b-programs-load-every-vector-register-twice). The
inverse transform is shared by the RGB and YCbCr output paths, so both are affected. `dfjpeg.mex` loads all eight
luma and all eight chroma rows, and the three encoders (`cjpeg.mex`, `cjpeg_luma.mex`, `cjfif.mex`) reload all eight
registers for each block.

Established: SGI's programs contain these loads, so under the [load encoding](#vector-loads-and-stores) above they
dequantise those two chroma columns with the luma table. Inferred: a real O2 shows the same colour error whenever the
two tables differ in those columns; no hardware decode has been compared. A model should run the loads as written.

### Other stream instructions

- Format D's `q` bit on `getBits` and `ShiftStream` turns on JPEG byte swallowing, which drops a `0x00` that follows a
  byte-aligned `0xFF`; `block_run_size_parse` enables swallowing itself, and its `q` bit selects the DC form instead
  ([vice] pp. 182-183). Established as specification text.
- `getBits` and `probeBits` take the low four bits of the instruction plus one, 1 to 16, right justified and zero
  filled; the register form takes `rT[3:0] + 1` (established: `mpeg1dec.bex` `0x0592`-`0x059a` passes size minus
  one for a DC difference of `size` bits).
- `XLATE rD,rS` returns the place in the coefficient block of scan position `rS[5:0]`: zigzag when `BSP_CTL_STAT`
  bit 1 is 0, the alternate scan when 1 ([vice] pp. 179, 181, 193; established: `mpeg2dec.bex` `0x004c`-`0x0058` sets the
  bit from the picture's parameter block and both escape handlers double the result into a halfword address). The
  instruction has no mode operand. The index is [column-major](#coefficient-block-order), not raster.
- `code_search` advances until the next 32 stream bits equal `cmp_h:cmp_l` under `mask_h:mask_l`, and leaves the match
  unconsumed (established: `djpeg.bex` reads the marker and length with `getBits` after it, `0x008e`-`0x009c`). `q` 1
  tests byte-aligned positions only ([vice]). `djpeg.bex` sets `p` 1 only for the search for the start of scan
  (`0x02de`); the specification's appendix calls it byte insertion, which means nothing on input. Unknown: its effect,
  possibly swallowing for what follows. Every `getBits` after that search has `q` 1 and the parses swallow anyway, so no
  shipped program depends on it; a result from a chip on a stream with `FF 00` after the search would settle it. The
  specification raises the code-not-found interrupt after 1024K bits without a match, and gives no entry address for it.
- `load_code_pack_H261` occurs in no shipped program and no H.261 table is held; the VICE converters include none for
  H.261. The specification describes it as `load_code_pack` with H.261 coding and a left-justified code table
  ([vice] pp. 184, 188-189). Behaviour unknown: a model should report it as unimplemented.


## Bitstream processor table formats

A `.btbl` file is a list of 32-bit big-endian words, each holding one 22-bit table entry in its low bits. The words
go in order into the table RAM at chip offset `+0x5000` with 32-bit stores, so word index is entry index
([job start](boot.md); [vice] p. 24 gives 1280 entries of 22 bits). `dvcVLC.bin` (272 words) is the DV decode table.

### Decode tables

The table is made of 16-entry nodes; node *n* starts at entry `16n`, and `root_tbl_ptr` holds the number of the node a
lookup starts at. A lookup takes the next four bits of the stream as the index into a node. A non-leaf always consumes
all four, whatever its bits 12:11 hold. Established, by the check below for the JPEG fields:

| Bits | Field |
|---|---|
| 15 | leaf: the search ends here |
| 14 | on a leaf, exception: escape if bit 13 is set, else bitstream error |
| 13 | on a leaf, stop: the block parse ends |
| 12:11 | on a leaf, the number of the four bits consumed, minus one |
| 10:0 | on a non-leaf, the number of the next node; on a leaf, the value |

Established: in an MPEG coefficient table (`m1tabs.btbl`, `m2tabs.btbl`) the leaf value is the level magnitude in bits
10:5 and the zero run in bits 4:0, and the sign follows in the stream. The walk from node `0x29`, `0x2a` or `0x42`
gives exactly the 111 run and level codes of, in turn, ITU-T H.262 (ISO/IEC 13818-2, 2000) Table B.14 in its
first-coefficient form, Table B.14 in its later form, and Table B.15, with runs 0 to 31 and levels 1 to 40 in both
files. MPEG-1's table is taken to be B.14; ISO/IEC 11172-2 was not read. Six level bits are needed: read as 9:5, the
nine codes for levels 32 to 40 lose their top bit (34 reads as 2). The end-of-block leaves are `0xa861` at node
`0x2a` and `0xb861` at `0x42`; their value is not a run and level.

A JPEG leaf value holds the size category in bits 9:5 and the zero run in bits 3:0 (DC codes have run 0). This differs
from the specification's run-length figure ([vice] p. 188), which puts the run in 10:6 and the length in 5:0.
Bit 13 on a leaf is the specification's stop bit (inferred: it is set on the end-of-block entry and on every DC leaf;
a stop leaf without bit 14 stores nothing in the AC parse). The end-of-block leaves are `0xb902` (luma) and `0xa902`
(chroma) and ZRL has value `0x00f`. Bit 14 alone marks `0xc101`, `0xd901`, `0xd900` and `0xc103` here, and `0xc064`,
`0xc060`, `0xc066`, `0xd860` and `0xd865` in `m1tabs.btbl`; both bits mark `0xe862` (MPEG escape, code `000001`) and
`0xe101` (DV escape). One entry, `0xf860` under `0000 0001 1101` at node 66, has both and is taken as an unused code
(inferred).

`djpeg.btbl` (672 words) has the luma DC tree at node 0, chroma DC at node 3, luma AC at node 6 and chroma AC at node
23. Established: [vice_dis.py](../../software/ucode/vice_dis.py) `--tables cjpeg.btbl djpeg.btbl` takes every Huffman code of the encode table (both DC
sets and both AC sets) and walks the decode table; each ends on a leaf of exactly the code's length and size category.

`m1tabs.btbl` and `m2tabs.btbl` are 1264 words each. The roots `mpeg1dec.bex` sets in `m1tabs.btbl`
(established from the program, the contents from the walk):

| Node | Table | Set at |
|---|---|---|
| `0x00` | macroblock address increment; `0x65` is the escape (add 33), `0x67` stuffing | `0x025a`-`0x0278` |
| `0x07`, `0x08`, `0x0b` | macroblock type for I, P and B pictures | `0x02c6`-`0x02da` |
| `0x0e` | coded block pattern | `0x0528` |
| `0x1c` | motion code, signed | `0x068a` |
| `0x22` | the values 0, 1 and -1 (dual-prime vector, inferred) | `0x0676` |
| `0x23`, `0x26` | DC size, luma and chroma | `0x0578`-`0x0584` |
| `0x29` | first non-intra coefficient (B.14) | `0x0552` |
| `0x2a` | later coefficients (B.14) | `0x0566` |
| parameter halfword `0x33` | intra AC coefficients, chosen by the host | `0x05d0` |

No program loads `0x42` (B.15) as a constant; inferred: the host passes it in halfword `0x33` when a picture selects
that table.

### Encode table

`cjpeg.btbl` (544 words) is two blocks of 272 words, luma then chroma. Within a block, word `15 - size` for sizes 0 to
11 is the DC code of that size category, and word `16 + 16 run + size` is the AC code for a run and size.

| Bits | Field |
|---|---|
| 21 | entry valid |
| 20:16 | code length |
| 15:0 | code, right justified |

`load_code_pack` builds an index from `root_tbl_ptr`, 1 for luma and 18 for chroma in `cjpeg.bex` (`0x0142`-`0x0162`,
established), and a signed coefficient it reads at its byte offset from `rPage`:

- With `p` 0 it codes a DC difference: entry `16 * root_tbl_ptr - 1 - size`, then `size` magnitude bits
  (`0x019a`).
- With `p` 1 it codes one AC coefficient: a zero is counted in `acc_run`, a nonzero uses entry
  `16 * root_tbl_ptr + 16 * run + size` and clears the count (`0x01ae`-`0x022c`). The program calls it for the 63
  positions in zigzag order, at [column-major](#coefficient-block-order) offsets `0x10`, `0x02`, `0x04`, `0x12`,
  `0x20` and on, so the instruction itself does no scan translation.
- A run over 15 emits ZRL from `mask_h` (code, left justified) and `mask_l` (length): `0xff20`, 11 for luma and
  `0xfe80`, 10 for chroma (`0x0146`-`0x0168`). That it is emitted only when a nonzero follows is inferred.

The `p` assignment is the reverse of the specification's ([vice] p. 183); the program wins. Negative magnitudes are
one's complement as JPEG requires (inferred). `generic_lookup_pack rT` emits the entry at `16 * root_tbl_ptr + rT` with
the code left justified; `cjpeg.bex` uses it with `rT` 0 for end of block (`0x0264`, `0x026a`) (inferred that only such
entries suit it). How `rT` enters the index is in doubt: [one path passes 1 where end of block is
wanted](bsp.md#andi-writes-no-register). `q` 1 inserts a zero byte after `0xFF` output.
`pack_bitstream` appends bits 7:4 plus 1 bits from the left of `rT`, and `byte_align` pads to a byte boundary with the
top bits of `cmp_h` ([vice]). Only the two encoders use `byte_align`; unknown whether, with no output pending, it moves
the input to a byte boundary (a result from a chip would settle it, and no shipped program depends on it). The encode
path needs 8 cycles to drain ([vice] p. 191). The output write buffer is four halfwords and drains only when full
([vice] p. 238). `cjpeg.bex` ends its output on a group of four before it waits for bit 8
([padding](#padding-before-the-end-marker)). `BSP_OUT_COUNT` counts halfwords.

Established: the check above confirms the codes against the decode table. The specification calls the code left
justified ([vice] pp. 188-189), and only the luma end-of-block entry is (`0x24a000`). Words with bit 21 clear are
filler.

The H.261 encode entry is in the specification (p. 189): valid bit 21, code size in 20:16, code left justified in
15:0. Unknown: whether the chip reads it so, and the H.261 decode tables beyond the generic node; no held program or
table is for H.261.

## Cold read

Last read at 5ecfa107c532 on 2026-12-28: 9 gaps fixed, 3 software gaps left open, 10 hardware-only and 2 model
differences listed below.

Read against the QEMU model (`hw/misc/sgi-vice-msp.c`, `sgi-vice-bsp.c` and the manual page, `sgi-origami`
b9ee65669ee1).

Software gaps still open, none of which changes how a model is built:

- Whether `libGLcore.so` passes a negative row step as a [stride](#stride-bit-15): trace its fill of the parameter words
  `main.mex` turns into strides.
- The system addresses in the MPEG decoders' other buffer words and in the OpenGL paths not read
  ([where addresses come from](#where-the-other-programs-system-addresses-come-from)): trace `vice.o`'s multi-buffer
  send and those `libGLcore.so` paths.
- How the DV decoders [rearrange a 2-4-8 block](#coefficient-block-order): read the transform in `dvcntsc.mex`.

Model differences:

- `VMUDN` takes `vt` as unsigned; it is signed ([multiply forms](#multiply-forms-as-the-programs-use-them)).
- `ABS` sets the negative flag from the result; the specification gives the operand's sign.

Hardware-only gaps, each settled only by a result from a chip unless another source is named:

- Whether signed overflow of `add`, `addi` and `sub` wraps or saturates.
- A zero width or line count outside a FIFO transfer, a write to the running DMA set, a transfer through a missing
  translation entry, addresses from `0x00030000` to `0x007fffff`, `DMA_STAT` bit 0 after reset or an error, and what a
  flush leaves past the last packed halfword.
- `VMACF`'s rounding, multiply tie rounding, the low-half clamps, accumulator contents the programs do not read and
  the other lanes of `VSUM`.
- The flags of `VCL` and `VCH`, double-precision compares, element selector 1, and the function codes of the unused
  operations (the specification's missing Appendix A would also give these).
- The vector issue pairing rules, and an access that leaves its base's bank.
- Store type 15's byte swap or shift, unaligned `LTV` and `STV`, and `SAV`'s byte marks.
- `MULT`'s signedness, the `p` bit of `code_search` and `byte_align` with nothing pending.
- State after an invalid code or a run past position 63, how `rT` indexes `generic_lookup_pack`, and
  `load_code_pack_H261` with its table format (an H.261 program would also give these).
- Why revision B programs load vectors twice, and why the DV ones do not (a revision B erratum sheet).
- How the returned JPEG size comes out: the packer's uncounted halfwords, and whether bit 8 waits for a partial group.
