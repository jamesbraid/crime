# Which OpenGL calls run a VICE program

Which calls and state make the O2 OpenGL library run microcode on the VICE signal processor, and when it uses the CPU instead. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

Addresses are in the o32 `usr/gfx/arch/IP32CRM/libGLcore.so` of IRIX 6.5.30 (SHA-256 `f3a2f0f865030e72...`), read with Ghidra. The N32 build in `IP32CRM32/` names the same functions and program files (established, its symbol and string tables); its code was not compared (unknown). `gc+N` is a byte offset into the GL context. Program names are files in `/usr/gfx/ucode/CRM/vasm/`, except `accum.mex` one directory up; the environment variable `VICEUCODEDIR` replaces the `vasm` directory (established, `vice_gfxfile` `0xda3bd40`). The program name table is at `0xda4fae8` (established). The programs themselves were read only for [the colour table parameters](#colour-table-parameters) and [the 7x7 filter layouts](#7x7-general-filters-of-two-or-three-components).

## When VICE is used at all

- Established: the hardware inventory must list VICE (`gc+0x80f4` not -1; `crmScanVice`, `GetBoardInfo`) and `GL_NOVICE` must be unset. `__glCrmPickPixelProcs` (`0xda95275c`) tests both for pixel paths, `MakeCurrentRead` (`0xd9440d4`) for accumulation.
- Established: pixel paths open `/dev/vice` on first use (`viceInitDev` `0xda3bbb0`). Every VICE image must be at least 16 wide and 8 high (`viceSetIter` `0xda4152c`); width is rounded up to 16 and height to 8.
- Inferred: transfer operations reach VICE only in an RGB visual (`gc+0xc94`). Two further flags at `gc+0x773c` and `gc+0x7740` can also suppress it; what sets them is unknown.
- Inferred: `viceCheckRequest` (`0xda40e54`) collects the enabled operations in `gc+0x7de8` and those VICE can do in `gc+0x7de4`. Unless the two are equal, the whole transfer runs on the CPU. There is no split between the two.

## Calls, programs, guards

"Ops" below are the transfer operations in the rows from scale and bias to minmax. "Generic" is the CPU implementation (`__glGenericPick*`). Unless a row says otherwise, ops apply to `glDrawPixels` with `GL_RGB` or `GL_LUMINANCE` bytes or `GL_RGBA`/`GL_ABGR_EXT` bytes or `UNSIGNED_INT_8_8_8_8`; `glReadPixels` with `GL_RGBA`/`GL_ABGR_EXT` in those types or 5_5_5_1; `glCopyPixels` of RGBA; and texture loads.

| GL call or state | Programs | Guard | Otherwise |
|---|---|---|---|
| `glDrawPixels(GL_RGB, GL_UNSIGNED_BYTE)`, no ops | `vrgb.mex` if rows are packed, else `main.mex`, `rgbpbb` | inferred: a packed image under 16384 bytes a chunk is refused and drawn generic (`viceRGBtoRGBA` `0xda3e2b0`) | established: CPU conversion to RGBA then CRIME without VICE; inferred: generic if the VICE draw returns failure |
| `glDrawPixels(GL_LUMINANCE, GL_UNSIGNED_BYTE)`, no ops | `main.mex`, `L2RGBAbb` | established: 16x8 only | same as the RGB row |
| copy of user memory in any VICE draw | `vcopy.mex` | inferred: packed rows, at least 16384 bytes (`__vcopy` `0xda3c4a0`) | established: `bcopy` on the CPU |
| colour scale or bias not 1 and 0; post-convolution and post-colour-matrix scale or bias | `csbp*`; `csbip*` when a scale is outside [-1, 1] | inferred: some non-integral large scales and two large stages are refused (`ScaleInRange` `0xda40ba8`, `__viceSetHCoef` `0xda3ebb0`) | generic |
| `GL_COLOR_TABLE_SGI`, `GL_POST_CONVOLUTION_COLOR_TABLE_SGI`, `GL_POST_COLOR_MATRIX_COLOR_TABLE_SGI` | `clt*` | established: at most 256 entries; table format RGBA, luminance-alpha or luminance | generic |
| `GL_SEPARABLE_2D_EXT` | `cnv{3,5,7}*`; `cnvL*` for one channel | established: 3x3, 5x5 or 7x7; every coefficient in [-1, 1] (`FilterInRange` `0xda40934`) | generic |
| `GL_CONVOLUTION_2D_EXT` | `gcnvK{3,5}*`, `gcnv7*`, `gcnvK7*` (7x7 with a four-component filter); `gcnvL*` for one channel | established: same sizes and range | generic |
| colour matrix not identity | `cmm*` | established: every element in [-1, 1] (`MatrixInRange` `0xda40ac8`) | generic |
| `GL_HISTOGRAM_EXT` | `hstpbb` or `hstphb` | established: width 1 to 256 | generic |
| `GL_MINMAX_EXT` | `mnm*`; with histogram on, computed from the histogram instead | inferred: ignored beside a sink histogram | generic |
| `glAccum`, `glClear(GL_ACCUM_BUFFER_BIT)` | `accum.mex` | established: visual has accumulation bits, render mode `GL_RENDER`; inferred: a state bit (`gc+0x7d58` bit 20) forces CPU | established: CPU accumulation if opening, allocating or running fails (`__glcrmim_Accum` `0xd939554`, `InitVICE` `0xd937850`) |
| `glTexImage1D/2D`, `glTexSubImage*`, `glCopyTex*` with ops | the op programs, through `viceCopyImage` | inferred: internal format `GL_RGBA8` from `GL_RGBA` bytes, at least 16x8, `GLCRMTEXNOVICE` unset (`crmCheckFastTexStore` `0xd9762bc`, `crmTexSubImageStore` `0xd976668`) | generic |
| `glCopyPixels` or `glCopyTex*` from a 16-bit drawable | op programs, `main.mex` | inferred: see below | generic |
| `glCopyPixels` between 16-bit drawables of different formats | `__glDMAcopy`; with blending `__glDMAset` or `__glDMAsetstr`, `__glDoBlendSource*`, `__glDoBlendDest*`, `BlendAdd`, `BlendClamp` | inferred (`viceCopySPBuffer` `0xda3add0`, `__viceMapSPBufCode` `0xda3a260`, table `0xda4fa80`); not gated by `GL_NOVICE` | unknown |

No VICE program (inferred, from the pickers `__glCrmPickDrawPixels` `0xd9532b4`, `__glCrmPickReadPixels` `0xd95420c`, `__glCrmPickCopyPixels` `0xd954d1c`): `GL_RGBA` or `GL_ABGR_EXT` draws, reads and copies with no ops (CRIME moves them); pixel zoom itself (CRIME zooms the VICE output, and no zoom program exists); 1D convolution; `GL_MAP_COLOR` (forces generic); `GL_SHORT`, float, colour-index, depth, stencil and `GL_LUMINANCE_ALPHA` draws; RGB or luminance `glReadPixels`, which with ops runs generic.

## How a chain is built

Established (`__viceSetHCoef`): one job holds `main.mex` plus one program per stage, in the order RGB or luminance expansion (`rgbpbb`, `L2RGBA*`), scale and bias, colour table, convolution, post-convolution scale and bias, post-convolution table, colour matrix, post-matrix scale and bias, post-matrix table, histogram, minmax. Luminance can stay one channel through the chain and expand last (`viceLateLumaConvert` `0xda4194c`). A chain is refused at 12 or more programs, or a program that would pass 4 KiB of instructions (`__viceMapCode` `0xda3e804`). Inferred from the loaders: the `bb`, `bh`, `hb`, `hh` endings (after `p` for packed) name a stage's input and output element width, so a lone stage uses `bb` and a chain uses `bh`, `hh`, `hb`; `bu` and `hu` are variants chosen by a context word of unknown meaning. The loader never picks `gcnv3*` or `gcnv5*` (`__viceLoadGCNVCode` `0xda37ed4`).

`viceCheckRequest` also refuses more than two tables plus histograms, or more than 2048 units of table storage, where each costs entries times components, a histogram twice that, and a wide 2D filter adds 512 (inferred).

## Colour table parameters

The `clt*` programs take one (multiplier, address) halfword pair per channel from offset `0x50` of the `0x90`-byte second parameter block. Nothing in the path reads a VICE or CRIME register: every input is GL state or a constant.

- Established (`__viceSetHCoef` `0xda3ebb0`): it clears the block's first 160 bytes (`0xda3ec14`) and points the first table's pairs at `+0x50` (`0xda3ec5c`).
- Established (`__viceSetHTableParam` `0xda37550`): the multiplier is `width / 256 * 32767` truncated, `0x7fff` for 256 entries. The addresses are the table's running offset plus 0, 1, 2, 3 for `GL_RGBA`. `GL_LUMINANCE` and `GL_LUMINANCE_ALPHA` zero the multipliers and repeat offsets for the channels they do not index; the first pair's multiplier is always set.
- Established (`__viceSetHCoef` `0xda40464`-`0xda404cc`): the tables' data RAM base, `0x9700` less their total size (and less the area counted at program block `+0x4e`, when in use), is then added to the four addresses, so one 256-entry RGBA table gives `0x9300`-`0x9303`.
- Established (`cltpbb.mex`, SHA-256 begins `26311240c90ab447`, `0x2018`-`0x2060`): `VMULU` takes only the first pair's multiplier, for all channels. `main.mex` (`0x2338`-`0x23a0`) copies `0x90` bytes to data RAM `0x8700` and `0x8f00`, where the program reads `+0x50` (inferred: the source is this block).
- Established (`__viceSetHTableParam` `0xda37570`-`0xda375a0`; the N32 build does the same): it chooses the case by the table's internal format as the application passed it (table `+8`), and writes nothing for any other value than `GL_RGBA`, `GL_LUMINANCE` and `GL_LUMINANCE_ALPHA`. `__glLoadColorTableParams` (`0xd9cd0bc`) stores a sized format such as `GL_RGBA8` there unchanged and puts the base format at `+0x48`, which is what `viceCheckRequest` tests. So a sized RGBA, luminance or luminance-alpha table still runs on VICE, with all four pairs left at (0, base).
- Inferred: a real O2 then reads the table's first byte for every channel of every pixel. This is a library bug, not a model fault: (0, `0x9300`) four times is the correct block for a `GL_RGBA8` table of 256 entries. An unsized `GL_RGBA` table gets the pairs above. No output from a real machine was found to compare.

## 7x7 general filters of two or three components

The loader and the coefficient writer test the filter differently, so a `GL_RGB` or `GL_LUMINANCE_ALPHA` 7x7 filter on a colour image gets a program that cannot read its coefficients.

- Established (`__viceLoadGCNVCode` `0xda37ed4`): for width 7 it loads `gcnvL7*` when the image has one channel, `gcnvK7*` when the image and the filter both have four, and otherwise `gcnv7*` (`0xda37f4c`-`0xda37f78`; program names from the table at `0xda4fae8`).
- Established (`viceConvolve` `0xda38428`): it writes one weight per tap, transposed, only for a luminance or intensity image or a one-component 7x7 filter (`0xda38d00`-`0xda38d34`). Every other case gets four halfwords per tap, the `gcnvK` layout (`0xda39440`-`0xda39618`), 392 bytes for 7x7 in the `0x1c0` it reserves.
- Established (`__glim_ConvolutionFilter2DEXT` `0xd9d100c`): the filter's component count is that of its internal format, 3 for `GL_RGB`, which the argument check (`0xd9d0a90`) reduces to the base format first. `viceCheckRequest` accepts 7x7 without testing the count (`0xda412d0`-`0xda412dc`).
- Inferred: `gcnv7*` takes those halfwords as single weights, so the filtered image is wrong on a real O2 too. This is a library bug. No output from a real machine was found to compare.

## 16-bit drawables

Inferred: an RGB drawable of GL drawable type 4 whose red size is 16 or green size is 0 (`__glInitSPBuff` `0xda3ba3c`; which GLX call creates type 4 is unknown). Making one current fails without VICE (established, `MakeCurrentRead` returns 0). `GL_LUMINANCE`/`GL_SHORT` draws into it are a plain CPU copy (`viceDrawPixels2` `0xda3d550`), reads from it run a VICE chain, and copies between two of the same format go through `viceCopyPixels`.

## Failure, busy, timeout

- Established: if VICE is missing from the inventory, `/dev/vice` does not open, a program file is missing or a `vice_sequence` or `vice_put` call returns an error, the pixel pickers fall back to the CPU. With `GLCRMPIXDUMP` set, the fallback prints `generic Draw Pixels.`, `generic Read Pixels.` or `generic Copy Pixels - failed CRIME/VICE paths.` (inferred: not every fallback prints).
- Inferred: there is no busy test. The library imports no `vice_dmbuf_recv` or other status call (established, its dynamic symbols), so a program that hangs and is stopped by the driver's timeout cannot start a CPU redraw. Expect stale or wrong pixels. Whether `vice_put` blocks until the job ends, or reports a timeout, is unknown.

## Test set

Run each case twice, with `GL_NOVICE=1` and without, and compare the pixels. Set `GLCRMPIXDUMP` to catch an accidental fallback, and confirm that jobs reached VICE from the emulator's side. Base case: RGB visual, 256x256 unsigned bytes, no depth, stencil, blend, texture or fog. Inferred: VICE's fixed-point results may differ from the CPU's floating point by a few least significant bits even when correct.

1. `glDrawPixels` RGB, packed (`vrgb`); again with `GL_UNPACK_ROW_LENGTH` 300 (`rgbpbb`).
2. `glDrawPixels` luminance (`L2RGBA`).
3. RGBA with `GL_RED_SCALE` 0.5 and a bias (`csbp`), then scale 2.0 (`csbip`).
4. RGBA with each of the three colour tables alone, then scale plus table (two stages).
5. Separable and general 2D filters, sizes 3, 5 and 7, on RGBA and luminance data; general 7x7 with both an RGB and an RGBA filter.
6. A colour matrix that swaps red and blue.
7. Histogram and minmax, each alone and each after a scale; compare `glGetHistogramEXT` and `glGetMinmaxEXT`.
8. One case from 3 and 5 repeated through `glReadPixels`, `glCopyPixels` and `glTexImage2D` (`GL_RGBA8`), then drawn textured.
9. Accumulation: clear, `GL_LOAD`, `GL_ACCUM`, `GL_ADD`, `GL_MULT`, `GL_RETURN`.
10. Sizes 100x37 (rounding) and 1280x1024 with a 7x7 filter (several chunks).
11. If a 16-bit pbuffer can be made: copy between luminance and RGBA pbuffers, with blending off and on. `GL_NOVICE` does not give a CPU reference here; compute it in the test.

## Programs shipped with IRIX 6.5.30

From the undefined symbols of the user-space binaries of one installed 6.5.30 tree (established for the imports; whether a given run reaches VICE is unknown):

- `libil.so` (ImageVision) imports convolution, separable filter, colour table, histogram and minmax calls. `imgview`, `imgworks`, `imgtcl` and `imgcopy` link it. Whether its GL acceleration is on by default is unknown.
- `libfxplugutils.so` (effects plug-ins) imports `glConvolutionFilter2DEXT`.
- `libInventor.so` (under `ivview`), `libvrml.so` and Java 3D's `libJ3D.so` import `glAccum`.
- `/usr/sbin/ipaste` passes `GL_ABGR_EXT` or `GL_RGBA` to `glDrawPixels` and sets no ops, so plain use should not reach VICE (inferred). The pixel formats `mag`, `mediaplayer`, `videoin` and `moviemaker` draw are unknown.
- The tree read had no OpenGL sample demos, so those are unknown.
