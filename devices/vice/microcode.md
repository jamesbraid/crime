# VICE microcode: program files, instruction encodings and table formats

This page adds to [vice.md](vice.md) what the shipped programs of the media signal processor (MSP) and bitstream
processor (BSP) show about their instruction encodings and the BSP's table formats, which the held design specification
prints only in part. Source key: **[vice]** is the *VICE Design
Specification*, 099-0123-003, version 1.0 (page numbers are PDF pages). The machine-readable tables are
`retools/tools/ucode/isa/vice.toml`, and this disassembles a `.mex` or `.bex` program from them:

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
even values, and `rs.mex` loads elements 0, 2, 4 and so on and reads them back as consecutive halfwords. Unknown:
whether `MFC2` sign-extends the halfword; no program examined depends on it.

Inferred: `CFC2` and `CTC2` register 0 is `VCC` and register 1 is `VCO`. The converters' programs read register 0
straight after `VGE`. `BlendAddAndClamp.mex` (`0x2000`-`0x2034`) reads register 1 after `VADDC`, keeps the low eight
bits (the carries) and writes them to register 0 as a select mask. `__glDoBlendSourceSAT.mex` (`0x20b8`-`0x20d4`)
writes `0x0f` or `0xf0` to register 0 to pick one of two pixels. `VCE` 2 follows the order of the specification and no
program uses it.

Inferred: bit order in `VCC` runs against lane numbers. `__glDoBlendSourceSAT.mex` tests bits 0 and 4 (`0x2070`-`0x2080`)
for the two alpha values, which sit in lanes 3 and 7. Bit *i* for lane `7 - i` fits, and so does bit *i* for lane
`i ^ 3`; one program cannot separate them.

## Vector loads and stores

Established ([vice] pp. 145-149): loads are primary opcode `0x32` (`LWC2`) and stores `0x3a` (`SWC2`), with base
(25:21), `vt` (20:16), type (15:11), element (10:7, a byte offset into the register) and offset (6:0). The offset is
signed (inferred) and scaled by the access size.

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
| 15 | | | 16 | store (`vcopy.mex`, `vrgb.mex`) |

The scales of 16 for codes 4, 10 and 13 agree with how the programs step their base registers against the offsets:
`djpeg.mex` stores eight registers with `SHV` 16 bytes apart and then adds 1 to the base for the odd bytes, and
`STV` uses offsets 0 to 7 and then adds `0x80`. All the scales are inferred except the 16 that [vice] p. 149 gives
for `LRV` and `SRV`.

Inferred: `LTV` puts halfword `k = (element / 2 + i) mod 8` of the line into lane *i* of register `vt + k`, and `SWV`
stores the single register `vt`, rotated left by the element's byte offset. `djpeg.mex` and `cjpeg.mex` load eight rows
with `LTV` into `v24` to `v31` and store each with `SWV` at elements 0, 2, .. 14, and with these two rules the block
comes out transposed. The specification (p. 149) instead describes `SWV` as a read across eight registers, under which
it would not.

Inferred: `LRV` loads the bytes of the quadword below the effective address and not the byte at it, although p. 149
says "inclusive". The programs pair `LQV` at an address with `LRV` 16 bytes on to load an unaligned quadword.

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

Unknown: `LPV`, `SPV`, `LXV`, `SXV`, `SBV`, `SSV`, `SLV` and `SAV` occur in no program. The programs clamp before
`SUV` and `SFV`, so what those stores do with a negative or over-range lane is unknown.

Inferred: store type 15 behaves as a quadword store in `vcopy.mex` (`0x2458` on), which uses it at offsets 7 to 13
straight after `SQV` at offsets 0 to 6 from the same base. How it differs from `SQV` is unknown.

## Vector computation

Established ([vice] pp. 150-165): the word is `COP2` (`0x12`), bit 25 set, element (24:21), `vt` (20:16), `vs`
(15:11), `vd` (10:6), function (5:0). The element field selects the operand as the specification's table 72 describes,
and the operations' arithmetic, rounding and clamping are those of pp. 151-165 except as noted below.

### Element selectors

Inferred, from the programs, for the multiply, add and logical operations:

| Element | Second operand |
|---|---|
| 0 | `vt` lane for lane |
| 4 to 7 | lane `e - 4` of each group of four, repeated over that group (`[7]` spreads the two alphas of two pixels) |
| 8 to 15 | lane `e - 8` of `vt` to all eight lanes |

Unknown: 1, 2 and 3 as selectors; no multiply or add in any program uses them. Some operations read the field
otherwise: for `VSAW`, `VSUM` and `VSAC` it picks an accumulator third, and for `VADDB` and `VACCB` it is a rounding
shift. `VADDB` with element 1 forms `(a + b + 1) >> 1`.

### Accumulator

Inferred: each halfword lane has a 48-bit accumulator of three 16-bit thirds, high, middle and low.

- `VSAW` element 0, 1 or 2 names high, middle or low. It reads that third into `vd` and writes it from `vs`; the
  OpenGL `gcnvK` programs save and restore all three.
- `VACC` adds `vs + vt` into the accumulator at the middle third (bits 31:16) and returns the running result in `vd`.
- `VMUDN` then `VMADH` form a 16.16 scaled product, and `VMADH` returns accumulator bits 31:16 (`accum.mex`
  `0x20fc`-`0x2138`).
- `VSAD` sets the low third to `|vs - vt|` and `VSAC` adds to it. `VSUM` with element *n* sums third *n* over the eight
  lanes; the total is read from lane 7, and the other lanes are unknown.
- `VMULQ` places its product from accumulator bit 16, so a following `VMACF` adds fraction bits (`accum.mex`).

Unknown: the accumulator's width and layout for the byte operations.

Inferred: the function codes below. The specification gives the names and behaviour but its opcode appendix is
missing. "Used" codes occur in the programs where the named operation fits (for example `VMULF` with a colour matrix,
`VSAD` in the DV encoder's block measurement, `VMULB` and `VMACB` in the resize filter, whose byte coefficients sum to
256). OpenGL's programs add uses of codes 1, 6, 20 and 42. "Order" codes occur in no program and are placed by the numbering of the Nintendo 64's Reality Signal Processor
(RSP), a related MIPS vector unit; the specification's listing order does not give these numbers.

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
| 12 | `VMADL` | order | 37 | `VCH` | used |
| 13 | `VMADM` | order | 38 | merge on `VCC` | used |
| 14 | `VMADN` | order | 39 | `VMRG` | order |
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

Inferred: code 38 is a select, `vd = VCC bit ? vs : vt`, not the RSP's `VCR`. `BlendAddAndClamp.mex` (`0x203c`) uses it
with the `VADDC` carries to replace overflowed lanes with all ones, and `__glDoBlendSourceSAT.mex` (`0x20c4`) picks a
pixel with a constant mask. So the RSP numbering does not hold for codes 36 to 39. The sgi-retools disassembler still
prints `VCR` for 38 and `VCH` for 37.

Inferred: `VADDC` wraps and sets the low eight bits of `VCO` to the carries. `VLT` and `VGE` return the smaller or the
larger operand and set `VCC` (`BlendClamp.mex` `0x2000`; `VGE` against zero clamps negatives). `VSUC` subtracts and
accumulates.

Inferred, what the programs fix (addresses in the `vicetre` builds):

- `VMULF`, `VMACF`, `VADD`, `VACC`: `djpeg.mex` (`0x2770`-`0x2860`) converts YCbCr to RGB with exactly the BT.601
  factors, for example 1.596 = `VACC` (1) plus `VMACF` by 19529/32768 (0.596). So the fraction product is `a * b >> 15`
  in the result, not the right shift that p. 158 prints, and these adds accumulate at bits 31:16.
- `VMULQ`, `VMACQ`: the result sits in bits 15:4 (12-bit value times 16). `mpeg1dec.mex` shifts the DC term left 4
  before putting it in a `VMULQ` result, and `mpeg2dec.mex` does mismatch control on bit 4. `VMACQ` appears only in
  the MPEG-1 program, straight after `VMULQ`, as MPEG-1 oddification needs.
- `VSAW` both reads and writes the accumulator: `mpeg2dec.mex` (`0x23c0`) loads a parity vector into the middle third
  and sums it with `VSUM`.
- `VADDB`, `VACCB` with element 2 form the rounded four-sample average `(a + b + c + d + 2) >> 2` for motion
  compensation.
- `VMULB`, `VMACB`: `rs.mex` uses coefficients that sum to 256, so the byte result is the accumulator shifted right 8.
  The specification does not say which bits are written or whether they are rounded.

Unknown: whether code 37 is `VCH`, `VCR` or `VCL`; all clip to a signed range on p. 163. The one
use, `djpeg.mex` and `djfif.mex`, clips to `0x3f80` and adds `0x4000`: a two's complement clip gives output bytes 1 to
255 and `VCR`'s one's complement clip gives 0 to 255. A JPEG decode compared bytewise on hardware or against SGI's
software decoder would settle it. The programs also cannot tell `VRNDP` from `VRNDN` beyond one least significant bit,
so their order rests on the listing and the RSP.

Unknown: whether `VMACF` rounds on every accumulation, as p. 158 says, or only `VMULF` does, as on the RSP. The two
differ in the last bit.

Unknown: the codes 46 to 49 and 54 to 63, and where `VSUMB`, `VSACB`, `VRND` and `VRNDB` sit. No program uses them, so
no shipped software depends on the answer. A model can report a reserved instruction for them.

## Decode check

Established: all 28261 instruction words of the 32 programs decode, with no undecoded word.
This shows the tables cover every encoding the programs use. It does not show that each name is right.

Established: in the OpenGL programs the only words the tables do not cover are the 21 type 15 stores in each of
`vcopy.mex` and `vrgb.mex`.

It also decodes all 12768 words of the 18 `.bex` files.

## Bitstream processor instruction fields

A `.bex` file is 16-bit big-endian instructions with no header, loaded from instruction address 0 (inferred: offset 0
is executable start-up code, and every relative branch target lies inside its file). Bits 15:14 pick the format: A `10`,
B `00`, C `01`, D `11`. The opcode lists and their behaviour are those of Appendix C ([vice] pp. 414-430,
[summary](vice.md#bitstream-processor-instruction-set)); the columns below, which the appendix's diagrams garble, are
inferred from the programs. Opcodes are numbered as the appendix lists them.

| Format | Opcode bits | Other fields |
|---|---|---|
| A, loads, stores, immediates | 13:11 | register 10:8, offset or immediate 7:0 |
| B, compare and branch | 13:11 | register or condition 10:8, immediate or signed offset 7:0, `JR` target register 2:0 |
| C, arithmetic and copies | 13:10 | extension 9, `rD` 8:6, `rS` 5:3, `rT` 2:0 |
| D, bitstream | 13:10 | `q` 9, `p` 8, `rD` 8:6 |

- Branch offsets count instructions from the delay slot, so the target is the branch address plus 2 plus twice the
  offset. Loops in all programs close on their poll or load instruction.
- Conditions 0 to 7 are equal, not equal, greater or equal, less than, `EXT0`, `EXT1`, `EXT2` and always.
- The extension bit turns `ADD` into `ADDC`.
- `LLOADH` loads `rD` from the address in `rT`, and `LSTOREH` stores `rS` to the address in `rT`. The specification
  writes these operands as `rD, rS` and `rS, rT`. The programs' register polls and DMA starts only work this way.
- `COPYTO` takes its source from `rS` and names the alternate register in bit 9 followed by 8:6. `COPYFROM` writes
  `rD` and names the alternate register in bit 9 followed by 5:3. Alternate registers are numbered 0 to 15 as the
  appendix lists them, `rPage` first and `status_cntl` last.
- In format D, `getBits` and `probeBits` hold the bit count minus one in 3:0; `getBits` with a register count takes it
  from `rT`; `generic_lookup_pack` names `rT`; `pack_bitstream` holds the length minus one in 7:4 and `rT` in 2:0;
  `load_code_pack` holds a byte offset from `rPage` in 7:0.
- `ShiftStream`, `load_code_pack_H261` and `ABS` occur in no program; their fields follow the pattern (inferred).

The programs reach the chip registers at the host offsets (`0x1c0` for `DMA_CTL_CH2`, `0x1f0` and `0x1f8` for the two
mailboxes) and data RAM at `0x8000` (inferred from the addresses they build). Each program's offsets `0x00c` and `0x010`
hold `BREAK`, which are the specification's bitstream-error and escape interrupt entry points ([vice] p. 185).

## Bitstream processor table formats

A `.btbl` file is a list of 32-bit big-endian words, each holding one 22-bit table entry in its low bits.

### Decode tables

The table is made of 16-entry nodes; node *n* starts at entry `16n`. A lookup takes the next four bits of the stream as
the index into a node. Established, by the check below for the JPEG fields:

| Bits | Field |
|---|---|
| 15 | leaf: the search ends here |
| 12:11 | on a leaf, the number of the four bits consumed, minus one |
| 10:0 | on a non-leaf, the number of the next node; on a leaf, the value |

A JPEG leaf value holds the size category in bits 9:5 and the zero run in bits 3:0 (DC codes have run 0). This differs
from the specification's run-length figure ([vice] p. 188), which puts the run in 10:6 and the length in 5:0.
Bit 13 on a leaf is the specification's stop bit (inferred: it is set on the end-of-block entry).

`djpeg.btbl` (672 words) has the luma DC tree at node 0, chroma DC at node 3, luma AC at node 6 and chroma AC at node
23. Established: [vice_dis.py](../../software/ucode/vice_dis.py) `--tables cjpeg.btbl djpeg.btbl` takes every Huffman code of the encode table (both DC
sets and both AC sets) and walks the decode table; each ends on a leaf of exactly the code's length and size category.

Inferred: in `m1tabs.btbl` and `m2tabs.btbl` (1264 words each) the leaf of a run-level table holds the run in bits 4:0
and the level magnitude in 9:5, and the sign follows in the stream. Node 0 of `m1tabs.btbl` decodes the MPEG
macroblock address increment codes, and node 42 the first run-level codes of MPEG-1's coefficient table. The other
node roots are not mapped.

### Encode table

`cjpeg.btbl` (544 words) is two blocks of 272 words, luma then chroma. Within a block, word `15 - size` for sizes 0 to
11 is the DC code of that size category, and word `16 + 16 run + size` is the AC code for a run and size.

| Bits | Field |
|---|---|
| 21 | entry valid |
| 20:16 | code length |
| 15:0 | code, right justified |

Established: the check above confirms the codes against the decode table. The specification calls the code left
justified ([vice] pp. 188-189), and only the luma end-of-block entry is (`0x24a000`). Words with bit 21 clear are
filler.

Unknown: the H.261 table format in practice, since no held program or table is for H.261.
