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
  same adder serves rectangles as they are a vertex pair. The halves are signed 16-bit numbers (inferred,
  [de-2d-drawing.md](de-2d-drawing.md)). Whether the sum wraps at 13 or 16 bits is unknown. Test: a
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
  the screen-mask setter writes it with the map-1 drawing (**established**, [clip-id.md](clip-id.md)). The plane holds
  one bit per pixel and no register holds an ID to compare, so the pixel's bit is the pass flag (inferred). It is built
  in screen coordinates (established) and read at the pixel's final screen position (inferred). The
  same ClipMode word accompanies every primitive kind the shipped user draws, so the bit applies per draw, not per
  primitive kind (inferred). Unknown: whether a pixel passes where the table entry is zero
  ([a zero entry](clip-id.md#a-zero-entry)). Test: enable bit 11 over a row group whose entry is zero and draw.
- States an emulator may not model: [who issues them](refused-states.md#who-issues-the-refused-combinations) lists
  what IRIX 6.5.30 draws (textured points, lines and rectangles, fog on every primitive, state carried into pixel
  transfers among them), so a model that drops those breaks stock programs (**established** for what the library
  writes). What the chip does with values no shipped builder writes is **unknown**; a CRIME hardware description would
  settle it.

**Pixel arithmetic**

- Dither: bit 8 enables dither and bit 9 the logic operation (**established**, IRIX header). The matrix and the
  arithmetic for a flat colour are **established** from a measurement on a real O2 reported by the iris emulator's
  author ([pixel-arithmetic.md](pixel-arithmetic.md#dither)). Still **unknown**: whether the index is screen or
  window relative, how a shaded colour enters, and the 16-bit-in-32 split buffers (BufMode `0x226` and `0x227`).
  Settler for the index: the same threshold sweep in a window whose origin is not a multiple of 4.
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
  **established** (library software test and driver mapping), and the operation codes, compare order and DECR stopping
  at zero are also **established** from real-O2 readbacks ([pixel-arithmetic.md](pixel-arithmetic.md#stencil)). Unknown:
  operation codes 6 to 15, INCR at the maximum on the chip, and the chip's order when stencil and depth outcomes combine.
  Settler: the stencil section of a later specification revision (the held copy marks it TBD, PDF 214); test: run each
  code 6 to 15 as the pass operation on a stencil byte of `0x55` and read the byte back, then draw one fragment that
  passes stencil and fails depth and one that fails stencil, with a different operation in each of the three fields, and
  see which operation changed the byte.
- Texture: the tile layout, stepper scales and the half-unit adjustment are established. Texel widening: the library
  reads a narrow channel back by dividing by the channel maximum and narrows by truncation, so it treats the top code
  as full scale (**established**, library read-back only); the chip's widening rule is unknown. Test: sample a
  5-bit red texel of `0x10` with nearest filtering and replace; replicating the high bits gives `0x84`, scaling by 255
  over 31 gives `0x83`, zero fill gives `0x80`. Textured point: the library issues primitive-0 draws with texture on and
  relies on them (**established**); that the chip textures a point as it does a triangle fragment is only
  **inferred**; the level of detail and the footprint of a wide point are unknown. Test: draw a width-1 textured point
  twice, once with stale large slopes and once with zero slopes, and compare the texel read. Level of detail in
  sixteenths, 4-bit bilinear weights and texel truncation have been read back from a real O2
  ([pixel-arithmetic.md](pixel-arithmetic.md#texel-filtering)). Unknown: the texture-function alpha equations (modulate,
  blend, replace and decal; the texture-application section 7.3.7.8 gives only "modulated or blended"), decal on
  single-channel kinds 5 to 8 (the library's consistency test lets decal reach only RGB and RGBA textures except in the
  antialiased path), the few filtering cases the measurements miss, the zero-Q neighbour, and the Q stepper width and
  overflow. Tests: a Q start of 2^17 and of 2^18 in the register map's 18.12 units (raw words 2^29 and 2^30; the driver
  writes 2^29 for q = 1) with zero slope shows where the stepper wraps; a luminance-alpha texel under decal at alpha
  `0x80` gives the formula.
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

Last read at 87cda10 on 2026-12-28, against the QEMU `sgi-origami` model at 6692f5c26240: 3 gaps fixed (the clip-ID
lookup position, the duplicated stencil answer and the claim that no stock guest issues a refused state). No question
left on this page was found that shipped software could answer.

Hardware-only gaps that remain are those under [open engine questions](#open-engine-questions-what-the-software-settles-and-what-it-leaves)
and in the [reset section](#reset-ordering-errors-and-wiring): register power-on values, buffer overrun, renderer
interrupt timing, vertex and WinOffset overflow, the depth aperture, the little-endian byte rule, pixel rounding and
widening, texture application and Q width, slanted-line and edge-tie pixels, stipple carry and wrap, transfer-engine corner cases and what a zero clip-ID entry passes.

Where the chip is unknown or the model is narrower than the chip, the model chooses as follows. A reviewer should treat
each as the model's choice, not a finding. Refusals and drawing rules describe the legacy engine unless iris is named.

- A rectangle with any Primitive bit outside 17:16 set is refused, though the o32 stipple span writer leaves stack
  contents there. Slanted lines interpolate by flooring, a rule no source gives.
- Little-endian CPU: it takes the address-invariant rule; the working reading here is the lane rule.
- The legacy engine skips texture on points, rectangles and unsmoothed lines, any fog factor but one on points, lines
  and rectangles, and pixel transfers carrying fog, texture, depth or stencil. The iris engine draws a textured
  unsmoothed line and draws the other cases without the missing stage. IRIX issues all of them.
- Anti-aliased lines wider than the library's 64 are drawn as 64; two details of the coverage table follow iris.
- Fog on a triangle rounds the channel to nearest over 256 and wraps its stepper at 21 bits.
- Dither indexes the measured matrix by frame-buffer position and applies the flat-colour half step to shaded and
  textured colour.
- Source blend factor 12 is `min(As, 1 - Ad)` on colour with alpha unchanged. Blend arithmetic is exact, with
  saturating add and subtract.
- An ARGB1555 alpha bit is set from alpha one half up.
- The alpha test runs before depth and stencil; coverage with the alpha test is refused.
- Stencil increment and decrement saturate, codes 6 to 15 are refused and a disabled depth test takes the pass
  operation.
- Decal on texel kinds 5 to 8 keeps the fragment for alpha textures and applies OpenGL's RGBA rule for the others.
- Level of detail comes from one-pixel finite differences and is skipped when both filters are the same non-mipmap one.
  Q is stepped in 64 bits, and a zero Q skips the draw.
- Smooth-colour steppers wrap at 21 bits. Depth steps the low 38 bits of its words and clamps the 24-bit result.
- A line's depth start is anchored at the first endpoint's 1/64 position, a GL line stipple restarts at its starting
  index, and a GL triangle owns samples on its top and left edges.
- Depth-tag (bit 24) clears are modelled from the driver's use.
- BufMode bits 31:13 are ignored.
- Depth.func bits 31:28 are accepted only all clear or all set, though they are stack leftovers in the library and can
  hold any value ([pixel-arithmetic.md](pixel-arithmetic.md)), so a stock guest can be refused.
- Double-pixel select 1 is the upper half, as software expects; bits 15:12 of a smooth 12-bit index are stored as zero.
- A command starts only from the registers the model knows as a command's last, not from every START alias.
- A clip-ID entry of zero clips and logs (the iris engine draws the pixel), and a tile number keeps 15 bits.
- The legacy engine's interface buffer never fills and reads level 0, and the legacy profile returns 1 for a read of
  `+0x400`. The iris engine queues writes, waits on a full buffer and drops a write that finds it still full.
- Renderer interrupts: once `+0x400` is written, the levels follow the buffer level and engine idle. An engine with no
  queue therefore asserts empty and idle at once and never full.
- The high CPU alias is taken as the upper half of the full window.
