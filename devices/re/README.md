# re

CRIME rendering engine interface buffer, translation tables, pixel pipeline registers and status.

Source: published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [Rendering engine: ordinary 2D drawing](de-2d-drawing.md)
- [Rendering TLB formats](memory.md)
- [Clip-ID plane and the ClipMode clip-ID test](clip-id.md)
- [Interface buffer: +0x4008, +0x408, the status word and a full buffer](interface-buffer.md)
- [Pixel arithmetic: depth, blending and texel filtering](pixel-arithmetic.md)
- [Rendering states an emulator may refuse: dither, clip-ID and the rest](refused-states.md)
- [CRIME_RE.h, the annotated header](CRIME_RE.h)

## Used by

- [Context save and restore (IRIX 6.5.30, O2)](../../software/kernel/context.md)
- [Functions by role](../../software/kernel/functions.md)
- [Graphics ioctl interface (IRIX 6.5.30, O2)](../../software/kernel/ioctls.md)
- [Rendering engine initialisation and error recovery, and the kernel's use of the memory transfer engine](../../software/kernel/reset.md)
- [The o32 OpenGL driver (`IP32CRM`): routines whose code differs from the N32 build](../../software/opengl/libglcore-o32.md)
- [libGLcore internal routines by unit](../../software/opengl/libglcore.md)
- [libGLcore to CRIME command stream](../../software/opengl/opengl.md)
- [Pixel transfer: DrawPixels, ReadPixels and the kernel pixel DMA](../../software/opengl/pixel-transfer.md)
- [X module functions by role](../../software/xsgi/xmodule.md)

## Open engine questions: what the software settles and what it leaves

Each line gives the answer shipped software supports, graded, and then only the part no held software or source
touches, with what would settle that part. "Chip description" means a CRIME hardware description or a later revision
of the 1.5 draft specification that fills the sections the held copy marks "TBD" (7.3.7.6, 7.3.7.7, 7.3.7.13, the texel
look-up and filtering chapters, and the sentence cut off at PDF page 206).

**Register encodings and store widths**

- Vertex.GL coordinate: bits 18:0 are an unsigned 13.6 value holding `x + 4096` (**established** from the library
  and the kernel; the 13.4 reading in the GL-mode text is not what any shipped writer uses). Bits 31:19 differ in the
  three shipped writers (float exponent bits, a shifted constant, zero) and the driver works, so the engine ignores or
  tolerates at least those patterns (**software expectation**,
  [opengl.md](../../software/opengl/opengl.md#vertexgl-bits-above-18)). Remainder, unknown: whether it masks or merely
  tolerates, and any other pattern; chip description.
- Store widths (**established**, shipped library): Depth.func, Primitive, DrawMode, StencilMode and the colour
  registers take 32-bit stores; `ScrMask`, `Scissor`, Texture.format, the texture s and t start and slope registers
  and Depth.Zs, dzdx and dzdy take 64-bit stores
  ([table](../../software/opengl/opengl.md#store-widths-shipped-code-uses)).
- Depth.func bits 31:28 are reserved and shipped words put zeros there. Unknown: whether the chip ignores or clears
  them if set; no shipped software sets them. Chip description.
- Blend.func bits 31:12 and AlphaTest bits 31:12: shipped code leaves stale stack contents in them and works, so the
  engine tolerates nonzero reserved bits there (**software expectation**,
  [refused-states.md](refused-states.md#blendfunc-bits-3112)).
- Engine `+0x4004`: IRIX's register header lays the status word at `+0x4000` (the set-start-pointer register at
  `+0x4008`) and puts an explicit padding word in the other half of every 32-bit register's doubleword, so `+0x4004`
  is padding as far as software goes (**software expectation**; every shipped read is a 32-bit load at `+0x4000`).
  What a real chip returns for a 4-byte read there is unknown: nothing reads it. A refusal by a model is a model
  choice, not a finding that the register is write-only.
- WinOffset in GL mode: the kernel loads `origin - 0x1000` into both halves for every GL window and the library biases
  vertices by 4096, so the offset applies to GL vertices (**software expectation**, inferred for the silicon); the
  same adder serves rectangles as they are a vertex pair. Whether it wraps at 13 or 16 bits is unknown, chip
  description ([opengl.md](../../software/opengl/opengl.md), [de-2d-drawing.md](de-2d-drawing.md)).
- Little-endian processor byte rule (lane-based or address-invariant): both candidate rules and what each predicts are
  in [memory.md](memory.md#candidate-rules-and-what-each-predicts). No IRIX or PROM code runs the O2 little-endian
  and no held source states the rule, so it stays **unknown**. Would be settled by the CRIME 1.1 specification's
  `Big_Endian` pin text or the source of an operating system that ran an O2 little-endian.
- Depth aperture at `0x12000000`: no shipped kernel, library or PROM code touches it (searched in the 6.5.7 source's
  address headers and the 6.5.30 binaries), so the offset-to-tile mapping is **unknown**. Chip description.

**Clip ID and states the model refuses**

- ClipMode bit 11 `enCid` enables the clip-ID test; bit 10 is `cidMapSel`, named `CM_CID_MAP_1` in the IRIX header, and
  the screen-mask setter writes it with the map-1 drawing (**software expectation**, [clip-id.md](clip-id.md)). The
  same ClipMode word accompanies every primitive kind the shipped user draws, so the bit applies per draw, not per
  primitive kind (inferred). Unknown: window- against screen-relative lookup; chip description.
- States the chip accepts beyond the model's refusals: shipped IRIX issues only the states listed in
  [refused-states.md](refused-states.md), and a model refusing outside them stops no shipped guest. States outside
  that list are unknown.

**Pixel arithmetic**

- Dither: bit 8 enables dither and bit 9 the logic operation (**established**, IRIX header). IRIX expects a channel
  that is already a multiple of the destination step to pass unchanged (**software expectation**, the clear routine).
  The engine's matrix, index origin, rounding and the 16-bit-in-32 split buffers (formats 0x226 to 0x228) are
  **unknown**: the only matrix in IRIX is the library's software table, which is a candidate and not the chip's.
  Chip description.
- Blend: the equation and factor codes are established from the driver. SRC_ALPHA_SATURATE (source code 12) is sent
  unchanged with alpha and rewritten to ZERO without destination alpha, so a conformant engine computes
  `min(As, 1 - Ad)` (**software expectation**); no destination alpha never reaches the engine. Unknown: product width
  and rounding, whether a factor of 255 is exactly one, and whether ADD and SUBTRACT saturate. The environment colour
  scale (255 or 256) is likewise unknown. Chip description.
- Fog: factor, stepper, 1.8 factor with the increment above 128, and the blend `Fc + f * (Cr - Fc)` are **established**
  ([spec] and the library); the rounding of the product is at most one in a channel from any other choice and is
  unknown. Fog on spans and rectangles carrying coverage is unknown.
- Alpha test: function in bits 11:8, reference in 7:0, codes 0 to 7 (**established**); it runs after texture and
  coverage and before blend (inferred); a failed fragment leaves colour, depth and stencil alone (**software
  expectation**: OpenGL requires it and the library never compensates). Unknown: function codes 8 to 15, coverage
  with the alpha test (bit 13, which no shipped code sets), how the chip holds back depth and stencil.
- Stencil: operation and comparison codes, field order, comparison operand order and INCR and DECR saturation are
  **software expectation** (library software test and driver mapping). Unknown: operation codes 6 to 15, the chip's
  own order when stencil and depth outcomes combine.
- Texture: the tile layout, stepper scales and the half-unit adjustment are established; texel widening treats the top
  code of each narrow channel as full scale (**software expectation**, the library's read-back); the 16-bit types 4 to
  8, the library's decal substitution for replace on antialiased draws, and the textured point (issued by the library
  and relied on, **software expectation**) are in [memory.md](memory.md) and [refused-states.md](refused-states.md).
  Unknown: level-of-detail precision, mip fraction weights, bilinear rounding, the zero-Q neighbour, the
  texture-function alpha equations and decal on single-channel kinds 5 to 8 (the library's consistency test only lets
  decal reach RGB and RGBA textures except in the antialiased path), the level a textured point uses, the Q stepper
  width and its overflow. Chip description; the model's refusal at plus or minus 2^58 is its own choice.
- Transfer engine: the IRIX kernel's hardware-copy layer uses the engine for a copy only when source and destination
  agree in their low five address bits, so a copy whose columns differ inside a 32-byte word is a case software avoids
  (**software expectation**, see [mte.md](../mte/mte.md)). Overlapping copies, linear to tiled copies and byte masks
  outside the rectangle remain unknown; chip description.
