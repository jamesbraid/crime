# re

CRIME rendering engine interface buffer, translation tables, pixel pipeline registers and status.

Source: published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings.

Also called: the rendering engine, RE, the O2 drawing engine, the 2D and 3D engine inside CRIME, the interface buffer or FIFO (the command ring in front of it) and the pixel pipeline.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

Source keys on these pages: [spec] is the CRIME 1.5 draft specification (revision 0.3, 2 June 1997; Library file `o2-CRIME-spec.pdf`), cited by PDF page, and [gbe-spec] is the GBE 1.1 specification ([gbe.md](../gbe/gbe.md) lists its keys). Where a settler below names "the CRIME 1.1 specification" or "a CRIME hardware description", no such document is held.

## Pages

- [Rendering engine: ordinary 2D drawing](de-2d-drawing.md)
- [Rendering TLB formats](memory.md) (the page also carries the CRIME interrupt, ECC, address-window and byte-order notes that the rendering engine depends on)
- [Clip-ID plane and the ClipMode clip-ID test](clip-id.md)
- [Interface buffer: +0x4008, +0x408, the status word and a full buffer](interface-buffer.md)
- [Pixel arithmetic: depth, blending and texel filtering](pixel-arithmetic.md)
- [Rendering states an emulator may refuse: dither, clip-ID and the rest](refused-states.md)
- [CRIME_RE.h, the annotated header](CRIME_RE.h)

## Where to find

- The START alias that commits a primitive (offset `0x800`), the 64-entry interface buffer, input 26 when it fills and the `+0x408` reset: [Interface buffer](interface-buffer.md).
- What an invalid or missing TLB entry does, tile-entry layout and the no-ECC alias: [Rendering TLB formats](memory.md).
- CRIME 1.1 against 1.5, the revision code and the CPU module's mode bits: [the revision code section](memory.md#control-watchdog-time-ecc-enable-and-revision-code) and [the CRIME page](../crime/README.md#where-the-cpu-modules-mode-bits-and-byte-order-come-from).
- Ordered write sequences for fills, copies, lines and pixel pushes: [Command sequences for a 2D driver](de-2d-drawing.md#command-sequences-for-a-2d-driver).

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
touches, with what would settle that part. A settler is a document and, where one is named, the test whose result
would decide the question. The documents are a CRIME hardware description, or a later revision of the 1.5 draft
specification that fills the sections the held copy marks "TBD" (7.3.7.6, 7.3.7.7, 7.3.7.13, the texel look-up and
filtering chapters, and the sentence cut off at PDF page 206). The test is stated so that it can be run on any model
or description of the chip, whichever is available.

**Register encodings and store widths**

- Vertex.GL coordinate: bits 18:0 are an unsigned 13.6 value holding `x + 4096` (**established**: every shipped
  writer in the library and the kernel uses it, and the 13.4 reading in the GL-mode text is not what any of them uses;
  the chip's own reading is not shown by a hardware source). Bits 31:19 differ in the three shipped writers (float
  exponent bits, a shifted constant, zero) and the driver works, so the engine ignores or tolerates at least those
  patterns (**established**, [opengl.md](../../software/opengl/opengl.md#vertexgl-bits-above-18)).
  Unknown: whether it masks or merely tolerates, and any other pattern. Test: write a vertex whose bit 31 is set and
  one whose bit 19 is set beside the same x and y; if the drawn pixel moves the bits are decoded, if not they are masked.
- Store widths (**established**, shipped library): Depth.func, Primitive, DrawMode, StencilMode and the colour
  registers take 32-bit stores; `ScrMask`, `Scissor`, Texture.format, the texture s and t start and slope registers
  and Depth.Zs, dzdx and dzdy take 64-bit stores
  ([table](../../software/opengl/opengl.md#store-widths-shipped-code-uses), N32 library of 6.5.30).
- Depth.func bits 31:28 are reserved and shipped words put zeros there. Unknown: whether the chip ignores or clears
  them if set. Test: store `0xf0000000` ORed into a Depth.func word that selects ALWAYS and another that selects NEVER,
  then draw a covered pixel with each; a changed result means the nibble is decoded, an unchanged one means it is
  ignored, and reading the register back (if it can be read) shows whether it is cleared.
- Blend.func bits 31:12 and AlphaTest bits 31:12: shipped code leaves stale stack contents in them and works, so the
  engine tolerates nonzero reserved bits there (**established**,
  [refused-states.md](refused-states.md#blendfunc-bits-3112)).
- Offsets `+0x4000`, `+0x4004`, `+0x4008` and `+0x408` here and below are from the rendering register base, physical `0x15000000` (established, CRIME 1.5 specification PDF 162-163, Figure 7-3; see [the interface buffer page](interface-buffer.md)), so the status word is at `0x15004000`.
- Engine `+0x4004`: IRIX's register header lays the status word at `+0x4000` (the set-start-pointer register at
  `+0x4008`) and puts an explicit padding word in the other half of every 32-bit register's doubleword, so `+0x4004`
  is padding as far as software goes (**established**; every shipped read is a 32-bit load at `+0x4000`).
  What a 4-byte read there returns, and whether it has a side effect, is **unknown**: nothing reads it. A refusal by a
  model is a model choice. The held specification draws only the status word in that 4 KiB bank (PDF 162-163) and gives
  no decode, so a settler is a CRIME hardware description or the test of a 4-byte
  read at `+0x4004` after an idle engine and again with queued work, comparing it with the doubleword read at `+0x4000`.
- WinOffset in GL mode: the kernel loads `origin - 0x1000` into both halves for every GL window and the library biases
  vertices by 4096, so the offset applies to GL vertices (**established**, inferred for the silicon); the
  same adder serves rectangles as they are a vertex pair. Whether it wraps at 13 or 16 bits is unknown. Test: a
  window origin that makes the sum exceed 8191 and one that exceeds 65535, each with one visible pixel.
- Per-context set-up order for GL drawing (**established** as software order, [opengl.md](../../software/opengl/opengl.md),
  [context.md](../../software/kernel/context.md)): when the kernel first switches a client in it loads the tile
  tables, then the global registers in this order (BufMode and the draw buffers, ClipMode, DrawMode, the five screen
  masks, WinOffset source and destination, logic op, colour mask, then the scissor and, per flag, fog colour, blend,
  alpha test, depth and stencil words), then the non-global registers. Only after that does the library run its own
  first make-current writes: scissor with the 4096 bias, DrawMode, BufMode words, stencil, depth, blend and alpha-test
  words. The kernel sets WinOffset to the window origin minus 4096 and the screen masks in frame-buffer coordinates, so
  the library never writes WinOffset or a screen mask.
- Little-endian processor byte rule (lane-based or address-invariant): both candidate rules and what each predicts are
  in [memory.md](memory.md#candidate-rules-and-what-each-predicts). No IRIX or PROM code runs the O2 little-endian
  and no held source states the rule, so it stays **unknown**. The held 1.5 draft's `Big_Endian` pin text, status bit and
  "Remove Support for Little Endian" line are already read and say nothing about the data path
  ([memory.md](memory.md#cpu-access-widths-and-a-little-endian-processor)). Settler: a CRIME hardware description (VHDL or a
  silicon note on the pin), or the source of an operating system that ran an O2 little-endian. Test: a little-endian `lw` at `+0x4004`
  against `+0x4000` with the engine idle (bit 28 set, bits 24:18 clear), as in the status-word section of the memory page.
- Depth aperture at `0x12000000`: no shipped kernel, library or PROM code touches it (searched in the 6.5.7 source's
  address headers and the 6.5.30 binaries), so the offset-to-tile mapping is **unknown**. The held specification's only text is the address-map sentence (PDF 47) that
  calls the region linear access to the current 2048 by 2048 by 32-bit buffer ([memory.md](memory.md#what-no-shipped-software-depends-on-apertures-and-the-high-alias)),
  which gives no mapping. Settler: a CRIME hardware description. Test: draw a depth gradient, then read 32-bit words at
  increasing aperture offsets (4, 512, 8192 and so on) and see which pixels they hold; where the gradient steps give the
  tile width and row pitch.

**Clip ID and states the model refuses**

- ClipMode bit 11 `enCid` enables the clip-ID test; bit 10 is `cidMapSel`, named `CM_CID_MAP_1` in the IRIX header, and
  the screen-mask setter writes it with the map-1 drawing (**established**, [clip-id.md](clip-id.md)). The
  same ClipMode word accompanies every primitive kind the shipped user draws, so the bit applies per draw, not per
  primitive kind (inferred). Unknown: window- against screen-relative lookup. Test: set a window origin that is not
  the screen origin, fill the clip-ID plane with a column ramp and draw with the ID that matches only a column
  measured from the window or only one measured from the screen.
- States the chip accepts beyond the model's refusals: shipped IRIX issues only the states listed in
  [refused-states.md](refused-states.md), and a model refusing outside them stops no shipped guest. States outside
  that list are unknown.

**Pixel arithmetic**

- Dither: bit 8 enables dither and bit 9 the logic operation (**established**, IRIX header). The matrix and the
  arithmetic for a flat colour are **established** from a measurement on a real O2 reported by the iris emulator's
  author ([pixel-arithmetic.md](pixel-arithmetic.md#dither)). Still **unknown**: whether the index is screen or
  window relative, how a shaded colour enters, and the 16-bit-in-32 split buffers (BufMode `0x226` and `0x227`).
  Settler for the index: the same threshold sweep in a window whose origin is not a multiple of 4.
- Stencil: the operation codes, the compare order and DECR stopping at zero are **established** from real-O2 readbacks
  ([pixel-arithmetic.md](pixel-arithmetic.md#stencil)); INCR at the maximum and the depth-fail case are not measured.
- Blend: the equation and factor codes are established from the driver. SRC_ALPHA_SATURATE (source code 12) is sent
  unchanged with alpha and rewritten to ZERO without destination alpha, so a conformant engine computes
  `min(As, 1 - Ad)` (**established**: OpenGL's formula carried over, no CRIME source shows it). Unknown:
  product width and rounding, whether a factor of 255 is exactly one, and whether ADD and SUBTRACT saturate. The
  environment colour scale (255 or 256) is likewise unknown. Settler: the sentence cut off at PDF page 206; test:
  blend source `0x80` with factor `0xff` (the result is `0x80` if 255 is exactly one, `0x7f` otherwise) and with factor
  `0x80` (`0x40` or `0x41` by the rounding), and ADD of `0xc0` and `0xc0` (`0xff` if it saturates, `0x80` if it wraps).
- Fog: factor, stepper, 1.8 factor with the increment above 128, and the blend `Fc + f * (Cr - Fc)` are **established**
  ([spec] and the library); the rounding of the product is at most one in a channel from any other choice and is
  unknown. Fog on spans and rectangles carrying coverage is unknown. Settler: the fog section of a later specification
  revision; test: fog a flat fragment of `0xff` toward a fog colour of `0x00` at factor `0x80` (`0x7f` or `0x80` shows
  the rounding), then fog a half-covered antialiased point and a rectangle with coverage and compare each with the same
  primitive without fog.
- Alpha test: function in bits 11:8, reference in 7:0, codes 0 to 7 (**established**); it runs after texture and
  coverage and before blend (inferred); a failed fragment leaves colour, depth and stencil alone (**established**: OpenGL requires it and the library never compensates). Unknown: function codes 8 to 15, coverage
  with the alpha test (bit 13, which no shipped code sets), fog on spans and rectangles that carry coverage, and how the
  chip holds back depth and stencil. Settler: sections 7.3.7.10 to 7.3.7.12 of a later specification; test: a
  half-covered antialiased point with alpha reference `0x80` under each of bit 13 set and clear, with a fog start of
  half, read back, compared with a plain point; code 8 to 15: draw with each and see whether the fragment passes.
- Stencil: operation and comparison codes, field order, comparison operand order and INCR and DECR saturation are
  **established** (library software test and driver mapping). Unknown: operation codes 6 to 15, the chip's
  own order when stencil and depth outcomes combine. Settler: the stencil section of a later specification revision (the
  held copy marks it TBD, PDF 214); test: run each code 6 to 15 as the pass operation on a stencil byte of `0x55` and
  read the byte back, then draw one fragment that passes stencil and fails depth and one that fails stencil, with a
  different operation in each of the three fields, and see which operation changed the byte.
- Texture: the tile layout, stepper scales and the half-unit adjustment are established. Texel widening: the library
  reads a narrow channel back by dividing by the channel maximum and narrows by truncation, so it treats the top code
  as full scale (**established**, library read-back only); the chip's widening rule is unknown. Test: sample a
  5-bit red texel of `0x10` with nearest filtering and replace; replicating the high bits gives `0x84`, scaling by 255
  over 31 gives `0x83`, zero fill gives `0x80`. Textured point: the library issues primitive-0 draws with texture on and
  relies on them (**established**); that the chip textures a point as it does a triangle fragment is only
  **inferred**; the level of detail and the footprint of a wide point are unknown. Test: draw a width-1 textured point
  twice, once with stale large slopes and once with zero slopes, and compare the texel read. Unknown, with the sections
  7.3.7.6 to 7.3.7.8 and the texel look-up and filtering chapters as the settler: level-of-detail precision, mip fraction
  weights, bilinear rounding, the zero-Q neighbour, the texture-function alpha equations (modulate, blend, replace and
  decal; the texture-application section 7.3.7.8 is the one that gives only "modulated or blended"), decal on
  single-channel kinds 5 to 8 (the library's consistency test lets decal reach only RGB and RGBA textures except in the
  antialiased path), and the Q stepper width and overflow. Tests: a mip chain of flat distinct colours drawn at ratios
  1.0, 1.25 and 1.5 gives the level and the weight; a Q start of 2^17 and of 2^18 in the register map's 18.12 units (raw words 2^29 and 2^30; the driver writes
  2^29 for q = 1) with zero slope shows where the stepper wraps; a luminance-alpha texel under decal at alpha `0x80` gives the formula.
- Transfer engine: the IRIX kernel's hardware-copy layer uses the engine for a copy only when source and destination
  agree in their low five address bits, so a copy whose columns differ inside a 32-byte word is a case software avoids
  (**established**, see [mte.md](../mte/mte.md)). Every other corner case is **unknown**, each with a test:
  a copy at source offset 0 and destination offset 8 inside a 32-byte word with a byte ramp; a forward-overlapping copy
  (destination 16 bytes above the source, 64 bytes long) read back; a linear-to-tiled copy of one tile row; a byte mask
  that sets bits for bytes outside the rectangle.

**Interface buffer, completion and coherence**

- Whether a CPU read of any CRIME register drains queued engine work is **unknown**: every shipped wait reads the status
  word, so none depends on a drain from another register. The held specification's interface-buffer text (PDF 185-186) covers only the stall and interrupt levels and
  describes no read path. Settler: a CRIME hardware description; test: queue a long fill, then read the interrupt-status register and the status word back to back and see whether
  the idle bit is already set at the first read.
- GBE scan-out and texture reads (software only): the kernel writes back the CPU-written GBE tile lists before display
  reads them, and cleans the data and instruction caches over a tile list before the engine uses it
  ([renderer-poll-sites.md](../../software/renderer-poll-sites.md#cache-handling-around-memory-the-engine-writes),
  [memory.md](memory.md)). Scan-out and texture-read timing against engine writes, and the R5000's cached against
  uncached views of one line, are unknown. Settler: the CRIME 1.1 specification; test: an engine write of a known
  pattern to a line the CPU holds dirty and cached, then a CPU read before and after an invalidate, and a scan-out of
  the same line in the same frame.
- CRIME renderer timing and the input-25 compare sense: unknown ([when the renderer inputs assert](memory.md#renderer-interrupts-when-inputs-22-to-27-assert-and-what-clears-them) gives the inferred sense). The held specification (PDF 185-186) says only that the host
  can enable the interface-buffer empty interrupt and names no compare sense or timing. Settler: a CRIME hardware description; test:
  program the empty threshold to N, queue entries until the level equals N and then N - 1, and see at which level
  input 25 asserts.

Each bullet above carries its own rating; this list has no single rating.

## Reset, ordering, errors and wiring

Source keys as in [memory.md](memory.md): **[spec]** is the CRIME 1.5 draft specification (revision 0.3, 2 June 1997, a design document; shipped parts may differ).

- Reset values: the specification's rendering register tables have no reset column, and the kernel never reads a rendering register before writing it, so no register's power-on value is known except by the writes initialisation makes afterwards ([initialisation](../../software/kernel/reset.md#initialisation-kcrime_initcrimeinithw)). The write to `+0x408` is inferred to return the interface-buffer control word to its unprogrammed value and empty the queue ([the reset at +0x408](interface-buffer.md#the-reset-at-0x408)).
- Error behaviour, established ([spec] PDF 137, [memory.md](memory.md#validity-and-misses)): a request through an invalid translation entry is flagged to the memory controller, which drops the access. Kernel recovery from a stalled or overflowed buffer is in [error recovery](../../software/kernel/reset.md#error-recovery-kcrimecrimeerror), and a full buffer is described in [what a CPU sees](interface-buffer.md#what-a-cpu-sees-when-the-buffer-fills). Hardware behaviour when the ring overruns is unknown there, with the routes tried ([the ring](interface-buffer.md#the-ring-and-the-status-word)). A CRIME hardware description's interface-buffer chapter would settle it; so would this test: stall the engine with a large primitive, queue 70 fills of distinct colours behind it, then read which colours reach the frame buffer and whether the level field passes 64.
- Ordering, established: one 32-bit store to a register's offset plus `0x800` commits a command, registers keep their values across commits, and no command list lives in RAM; the software's view of the ring is 64 entries ([commit model](interface-buffer.md#commit-model-one-register-write-starts-a-command-no-ram-command-list)); the idle word needs bit 28 set and the level field zero ([status word](interface-buffer.md#the-status-idle-word-and-the-level-field)).
- Board wiring, established ([spec], [memory.md](memory.md#inputs-irix-registers)): the engine is inside CRIME, so there is no separate bus attachment; its interrupt outputs are CRIME inputs 22 to 27 (idle, full and empty, as edges on 24 to 22 and levels on 27 to 25; IRIX uses only the empty and full levels, inputs 25 and 26) and the kernel reaches it through the CRIME window ([address spaces](registers.md#address-spaces)).
- Errata and driver workarounds: CRIME's limit on speculative R10000 loads is the workaround recorded in [the speculative-load section](memory.md#speculative-load-workaround-the-juice-limit); no rendering erratum list is held. Unknown: whether CRIME revisions differ in the engine; would be settled by a later specification revision or a comparison of captures from two CRIME revisions.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [Address spaces](registers.md#address-spaces) |
| reset values | Unknown: the power-on value of the rendering registers and the effect of the `+0x408` reset on the translation tables; would be settled by a CRIME hardware description or a register dump taken straight after reset ([reset section](#reset-ordering-errors-and-wiring)) |
| bring-up sequence | Established (IRIX kernel code, not a hardware source): [Initialisation](../../software/kernel/reset.md#initialisation-kcrime_initcrimeinithw) and [Command sequences for a 2D driver](de-2d-drawing.md#command-sequences-for-a-2d-driver) |
| interrupts | Established for the inputs IRIX registers: [Interface buffer, full-buffer view](interface-buffer.md#what-a-cpu-sees-when-the-buffer-fills) and [inputs IRIX registers](memory.md#inputs-irix-registers) |
| DMA and descriptor formats | [Rendering TLB formats](memory.md#details) and [the interface-buffer ring](interface-buffer.md#the-ring-and-the-status-word) |
| byte order | [CPU access widths and a little-endian processor](memory.md#cpu-access-widths-and-a-little-endian-processor) |
| error behaviour | [Reset, ordering, errors and wiring](#reset-ordering-errors-and-wiring), [validity and misses](memory.md#validity-and-misses) and [states an emulator may refuse](refused-states.md#answers-in-brief) |
| timing and ordering | [Reset, ordering, errors and wiring](#reset-ordering-errors-and-wiring) and [clipping order](de-2d-drawing.md#clipping-order) |
| revision differences | [Control, watchdog, time, ECC enable and revision code](memory.md#control-watchdog-time-ecc-enable-and-revision-code) |
| software expectations | [Open engine questions](#open-engine-questions-what-the-software-settles-and-what-it-leaves) and [Pixel transfer](../../software/opengl/pixel-transfer.md) |
| pixel formats and arithmetic | [Pixel arithmetic](pixel-arithmetic.md#depth) and [16-bit texel types](memory.md#16-bit-texel-types-4-to-8) |
| algorithms | [Triangles and edge functions](de-2d-drawing.md#triangles-and-edge-functions), [stipple](de-2d-drawing.md#stipple) and [texel filtering](pixel-arithmetic.md#texel-filtering) |
| errata and driver workarounds | [Reset, ordering, errors and wiring](#reset-ordering-errors-and-wiring) |
| board wiring | [Reset, ordering, errors and wiring](#reset-ordering-errors-and-wiring) |

Checklist: complete

## Cold read

Last read at 3b6334b74a9a on 2026-12-24: 2 gaps fixed, 65 hardware-only, 28 model approximations listed below. Partial: only the passages changed since daca8752314c were re-read.

- Little-endian CPU: the model takes the address-invariant rule; the page's working reading is the lane rule, and the chip is unknown.
- Texture on a point, line or rectangle is refused; the library issues textured points, lines and wide-point rectangles and relies on them, and the page infers the chip draws them.
- Fog, texture, alpha test, depth or stencil on a colour pixel transfer is refused; the library leaves those enables on for glDrawPixels and glCopyPixels, and the page infers the chip applies them.
- A 32-bit linear RGB (pixel type 1) source is read with red in the first byte; the page infers that software expects an unused byte, then red, green and blue.
- Dither uses a fixed 4 by 4 matrix with its own rounding; the chip's matrix and flat-colour arithmetic are measured ([pixel-arithmetic.md](pixel-arithmetic.md#dither)) and differ from the library's software table.
- Fog: only a factor of one on points, lines and rectangles; the product is floored (which a ramp measured on a real O2 excludes, [pixel-arithmetic.md](pixel-arithmetic.md#fog)) and the stepper wraps at 21 bits; the chip's rounding and the fog-on-span cases are unknown.
- Source blend factor 12 is `min(As, 1 - Ad)` on colour with alpha unchanged; the chip's formula and rounding are unknown.
- Alpha test runs before depth and stencil, and coverage with the alpha test is refused; the chip's order is unknown.
- Stencil increment and decrement saturate and codes 6 to 15 are refused; the page rates saturation established from the library's software test only.
- Clip-ID table: IRIX's entries carry bit 15 and its unused entries are zero; what a plane test does through a zero entry is unknown ([clip-id.md](clip-id.md#a-zero-entry)).
- Interface buffer: the buffer never fills, level reads 0, and under the legacy software profile a read of `+0x400` returns 1; the power-on and after-write values are unknown.
- Renderer interrupts: the default engine raises none of inputs 22 to 27; with `x-engine=iris` it pulses only the latched idle and empty inputs (24 and 22). The page infers that input 25 asserts once the level is at or below the empty field.
- Smooth-colour steppers wrap modulo 2^21, and depth is stepped exactly, clamped to 24 bits and refused past a fixed range; the chip's widths and overflow behaviour are unknown.
- Texture and blend arithmetic is exact-rational with saturating ADD and SUBTRACT and round-to-nearest; 16-bit pixels truncate to 5 bits. The chip's rounding is unknown.
- An ARGB1555 pixel's alpha bit is set when alpha is at least one half; the chip's threshold is unknown.
- Decal on texel kinds 5 to 8 uses the OpenGL RGBA decal on expanded texels; the chip's decal arithmetic is unknown.
- Level of detail comes from one-pixel finite differences; the chip's derivation is unknown.
- Q is stepped exactly in 64 bits and a zero Q is refused; the chip's width and zero-Q result are unknown.
- Double-pixel select 0 draws the last byte and select 1 the first; shipped software expects the same ([which half](refused-states.md#which-half)); the chip is unmeasured.
- BufMode bits 31:13 are ignored; the chip's reading of them is unknown.
- Depth.func bits 31:28 are accepted only when all clear or all set; the chip's reading is unknown.
- Depth-tag (bit 24) generation-clear semantics are modelled from the driver's use; what the chip does with the bit is unknown.
- A disabled depth test takes the stencil pass operation; the chip's rule is unknown.
- A line's depth start is anchored at the first endpoint's 1/64 position; the chip's anchor is unknown.
- ClipMode bit 11 is accepted only over an empty mask 0, where it draws nothing, and bit 10 is then ignored; any other bit 11 command is refused, and the chip's behaviour is unknown.
- The per-primitive DrawMode masks refuse a smoothed line with depth, stencil or texture, which the library issues; what the chip does with it is unknown.
- A 12-bit colour index in a 16-bit pixel is stored in the low 16 bits; the chip's placement is unknown.
- The high CPU alias is taken as the upper half of the full window; which agent answers it is unknown.
