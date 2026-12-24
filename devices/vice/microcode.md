# VICE microcode: program files and signal processor instruction encodings

This page adds to [vice.md](vice.md) what the shipped programs of the media signal processor (MSP) show about its
instruction encodings, which the held design specification does not print. Source key: **[vice]** is the *VICE Design
Specification*, 099-0123-003, version 1.0 (page numbers are PDF pages). The machine-readable tables are
[vice_isa.toml](../../software/ucode/vice_isa.toml), and [vice_dis.py](../../software/ucode/vice_dis.py) disassembles a
program from them. The generic microcode decoder in retools reads one fixed field layout per record type and cannot
choose a layout by opcode, so it cannot express this instruction set.

## Program files

Established: the programs are in `var/arch/vicetre/` and `var/arch/vicedx/` of the product `dmedia_eoe.sw.base` for
IP32, on the IRIX 6.5 base foundation disc 1. `usr/lib32/internal/libvice.so` (SHA-256 begins `8c3cbe4632d5f1e8`)
picks the directory from the chip ID in its routine `vice_file` (0x0d002404): `0xe1` takes `/var/arch/vice/`, `0xe2`
takes `/var/arch/vicedx/`, any other value takes `/var/arch/vicetre/`, and the variable `VICEDIR` overrides all three.

Established: a `.mex` file starts with four big-endian words: the load address (`0x2000` in every file), a second
address (also `0x2000`), the number of instruction words, and the size of a data block in units of 16 bytes (zero in
all 32 files). The data block follows the header and the instructions follow the data. The layout of the header words
is how `vice_mload_msp_code` (0x0d002b70) splits the file. Inferred: the second address is the entry point. This
corrects the three-word header reading in [vice.md](vice.md#microcode-shipped-with-the-irix-installation-media):
the fourth word is not an instruction, so the first instruction is at offset 16 and loads at `0x2000`.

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

Unknown: which selector raises the MSP software interrupt (`CFC1 $23` or `CTC1 $31` in the specification); no held
program uses either.

## Vector move instructions

Established ([vice] p. 150): the layout is `COP2`, `rs`, `rt` (20:16), `vs` (15:11), element (10:7), zero. Inferred:
for `MFC2` and `MTC2` the element field is a byte offset, so halfword *k* is encoded as `2k`. The programs use only
even values, and `rs.mex` loads elements 0, 2, 4 and so on and reads them back as consecutive halfwords.

Inferred: `CFC2` register 0 is `VCC`; the programs read it straight after `VGE`, which sets `VCC` and clears `VCO`.
`VCO` 1 and `VCE` 2 follow the order the specification lists them in, and no program uses them. `CTC2` does not occur.

## Vector loads and stores

Established ([vice] pp. 145-149): loads are primary opcode `0x32` (`LWC2`) and stores `0x3a` (`SWC2`), with base
(25:21), `vt` (20:16), type (15:11), element (10:7, a byte offset into the register) and offset (6:0). The offset is
signed (inferred) and scaled by the access size.

Inferred: the type codes follow the order in which section 4.6 describes the operations, with the rest forms at 5.

| Code | Load | Store | Scale | Seen in the programs |
|---|---|---|---|---|
| 0 | `LBV` | `SBV` | 1 | no |
| 1 | `LSV` | `SSV` | 2 | no |
| 2 | `LLV` | `SLV` | 4 | no |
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

The scales of 16 for codes 4, 10 and 13 agree with how the programs step their base registers against the offsets:
`djpeg.mex` stores eight registers with `SHV` 16 bytes apart and then adds 1 to the base for the odd bytes, and
`STV` uses offsets 0 to 7 and then adds `0x80`. All the scales are inferred except the 16 that [vice] p. 149 gives
for `LRV` and `SRV`.

## Vector computation

Established ([vice] pp. 150-165): the word is `COP2` (`0x12`), bit 25 set, element (24:21), `vt` (20:16), `vs`
(15:11), `vd` (10:6), function (5:0). The element field selects the operand as the specification's table 72 describes,
and the operations' arithmetic, rounding and clamping are those of pp. 151-165.

Inferred: the function codes below. The specification gives the names and behaviour but its opcode appendix is
missing. "Used" codes occur in the programs where the named operation fits (for example `VMULF` with a colour matrix,
`VSAD` in the DV encoder's block measurement, `VMULB` and `VMACB` in the resize filter, whose byte coefficients sum to
256). "Order" codes occur in no program and are placed by the specification's listing order.

| Code | Name | Evidence | Code | Name | Evidence |
|---|---|---|---|---|---|
| 0 | `VMULF` | used | 25 | `VSUCB` | order |
| 1 | `VMULU` | order | 26 | `VSAD` | used |
| 2 | `VRNDP` | used | 27 | `VSAC` | used |
| 3 | `VMULQ` | used | 28 | `VSUM` | used |
| 4 | `VMUDL` | order | 29 | `VSAW` | order |
| 5 | `VMUDM` | order | 30 | `VACC` | order |
| 6 | `VMUDN` | order | 31 | `VSUC` | order |
| 7 | `VMUDH` | used | 32 | `VLT` | order |
| 8 | `VMACF` | used | 33 | `VEQ` | order |
| 9 | `VMACU` | order | 34 | `VNE` | order |
| 10 | `VRNDN` | used | 35 | `VGE` | used |
| 11 | `VMACQ` | used | 36 | `VCL` | order |
| 12 | `VMADL` | order | 37 | `VCH` | used |
| 13 | `VMADM` | order | 38 | `VCR` | order |
| 14 | `VMADN` | order | 39 | `VMRG` | order |
| 15 | `VMADH` | used | 40 | `VAND` | order |
| 16 | `VADD` | used | 41 | `VNAND` | order |
| 17 | `VSUB` | used | 42 | `VOR` | order |
| 18 | `VSUT` | order | 43 | `VNOR` | order |
| 19 | `VABS` | used | 44 | `VXOR` | used |
| 20 | `VADDC` | order | 45 | `VXNOR` | order |
| 21 | `VSUBC` | order | 50 | `VMULB` | used |
| 22 | `VADDB` | order | 51 | `VMULBN` | order |
| 23 | `VSUBB` | order | 52 | `VMACB` | used |
| 24 | `VACCB` | order | 53 | `VMSUCB` | order |

`VRNDP` and `VRNDN` take the shift flag in the `vs` field. `VSUM` and `VSAW` take the accumulator third in the element
field.

Unknown: the codes 46 to 49 and 54 to 63, and where `VSUMB`, `VSACB`, `VRND` and `VRNDB` sit. No program uses them, so
no shipped software depends on the answer. A model can report a reserved instruction for them.

## Decode check

Established: `vice_dis.py --check` decodes all 28261 instruction words of the 32 programs with no undecoded word.
This shows the tables cover every encoding the programs use. It does not show that each name is right.

Unknown: the instruction encodings and table formats of the bitstream processor's `.bex` and `.btbl` files are not
covered here.
