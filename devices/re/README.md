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

## Open engine questions: the answer so far and what would settle each

Each line gives the answer the evidence supports and, for an unknown, the one thing that would settle it. Where it
says "no shipped software or published source depends on it", the routes tried are listed on the linked page. What
would settle every item marked "chip description" is the same: a CRIME hardware description (its design source) or a
later revision of the 1.5 draft specification that fills in the sections the held copy marks "TBD" (7.3.7.6, 7.3.7.7,
7.3.7.13, the texel look-up and filtering chapters, and the sentence cut off at PDF page 206).

**Register encodings and store widths**

- Vertex.GL coordinate grade (13.6 on PDF 166, 13.4 on PDF 197) and bits above 18: the 13.6 reading is the one the
  IRIX driver is built for (window position plus a bias of 4096, scaled by 64, so bits 18:0 hold `(x + 4096) * 64`);
  the float and integer forms differ only in the high bits, which are the float's exponent or the shifted constant.
  Whether the chip masks bits 31:19 or only tolerates them is unknown, chip description
  ([opengl.md](../../software/opengl/opengl.md), [pixel-arithmetic.md](pixel-arithmetic.md#vertex-position-the-136-field)).
- Store widths: the specification makes `ScrMask`, `Scissor`, `Texture.format`, the texture s and t start and slope
  registers and `Depth.Zs`, `dzdx` and `dzdy` 64-bit and every other pixel-pipeline register 32-bit. IRIX writes
  `Depth.func`, `Primitive`, `DrawMode`, `StencilMode` and the colour registers with 32-bit stores, and the 64-bit
  registers with doubleword stores
  ([table of store widths](../../software/opengl/opengl.md#store-widths-shipped-code-uses); established from the
  shipped library, software expectation for the chip).
- `Depth.func` bits 31:28 are reserved. The driver's own words put zeros there;
  whether the chip ignores or clears them is unknown, chip description
  ([pixel-arithmetic.md](pixel-arithmetic.md#the-depth-buffer-and-the-test)). `Blend.func` bits 31:12 are reserved
  and shipped code leaves stack contents in them; ignoring them is inferred, an approximation for a model
  ([refused-states.md](refused-states.md#blendfunc-bits-3112)).
- Engine `+0x4004`: the status word is the upper word of the doubleword at `+0x4000`; IRIX defines nothing at
  `+0x4004` and every shipped read is a 32-bit load at `+0x4000`, with the start-pointer register at `+0x4008`. What a
  4-byte read of `+0x4004` returns is unknown: no shipped software or published source depends on it
  ([memory.md](memory.md), [interface-buffer.md](interface-buffer.md)). A refusal there is a model choice; nothing
  says the register is write-only.
- `WinOffset` for GL drawing: the kernel loads `origin - 0x1000` into both halves for every GL window, the library
  biases vertices by 4096, and a primitive lands where it should only if the offset applies to GL vertices, so the
  offset applying to them is the software expectation. Its application to rectangles is unknown beyond that
  ([opengl.md](../../software/opengl/opengl.md), [de-2d-drawing.md](de-2d-drawing.md)).
- Depth aperture at `0x12000000`: how an offset maps onto the tiled depth buffer is unknown, chip description (the
  specification names the aperture and not its address translation; [memory.md](memory.md)).
- Little-endian processor byte rule (lane-based or address-invariant): both candidate rules and what each predicts are
  in [memory.md](memory.md#candidate-rules-and-what-each-predicts). Unknown: no shipped software or published source
  depends on it, since every shipped O2 system runs big-endian. The CRIME 1.1 specification's treatment of the
  `Big_Endian` pin would settle it.

**Clip ID and states the model refuses**

- ClipMode bit 11 `enCid` enables the clip-ID test; bit 10 is `cidMapSel` and selects one of two 256-column halves of
  the clip-ID plane (the IRIX header names the map-1 value; the specification repeats the bit 11 text, so the bit
  10 reading is a software expectation). Unknown: whether the lookup is window-relative or screen-relative, and how
  bit 10 applies per primitive; chip description ([clip-id.md](clip-id.md), [refused-states.md](refused-states.md)).
- Accepted draw states beyond the model's refusals: shipped IRIX uses only the states listed in
  [refused-states.md](refused-states.md); everything else is unknown, chip description.

**Pixel arithmetic** (all unknown unless noted; no shipped software or published source depends on any of them;
pages: [pixel-arithmetic.md](pixel-arithmetic.md), [refused-states.md](refused-states.md), [memory.md](memory.md))

- Dither: bit 8 enables it and bit 9 selects the logic operation (established, IRIX header). The matrix, its index
  origin, per-channel offsets, rounding, and the 16-bit-in-32 split buffers (formats 0x226 to 0x228) are unknown, chip
  description. The software renderer's table is an approximation only.
- Blending: the source factor 12 (alpha saturate) product width and rounding, the 16-bit blend arithmetic and the
  environment colour scale (255 or 256) are unknown, chip description. The driver never sends the no-destination-alpha
  case to the engine.
- Fog: the factor is 9.12 fixed point and the rounding of the blend with the fog colour is unknown, as is the stepper
  width beyond 12 fraction bits; fog on lines and points, spans and rectangles with coverage is likewise unknown.
- Alpha test: the function and reference fields are in the `AlphaTest` word (function in bits 11:8, reference in 7:0);
  the order against texture and blend, the alpha source, function codes 8 to 15 and whether a failed alpha test
  holds back depth and stencil writes are unknown, chip description. OpenGL conformance is the software expectation
  that it does hold them back. Coverage with the alpha test (bit 13) is unknown.
- Stencil: increment and decrement saturation, the operation on depth failure with stencil disabled, and operation
  codes 6 to 15 are unknown, chip description.
- Texture: texel widening from 5-, 4- and 1-bit channels (software narrows by truncation and reads back as full scale
  at the top code), level-of-detail precision, mip fraction weights, bilinear rounding, the zero-Q neighbour case, the
  texture-function alpha equations (decal on single-channel texel kinds 5 to 8, modulate, blend, replace) and whether
  a GL point is textured by the engine (the library issues it; the level of detail it gets is unknown) are all unknown,
  chip description. The Q stepper width and its overflow past the specification's signed 18.12 are unknown; the
  model's refusal at plus or minus 2^58 is its own choice.
- Transfer engine corner cases (columns differing inside a 32-byte word, linear to tiled copy, overlapping copies,
  byte masks outside the rectangle): unknown, chip description ([mte.md](../mte/mte.md)).
