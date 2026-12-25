# Rendering engine: ordinary 2D drawing

What the CRIME rendering engine does for points, lines, rectangles, stipple
and tiled copies, as far as the published CRIME 1.5 specification and the
drivers pin it down. Registers and fields are in [devices/re/registers.toml](registers.toml)
and [devices/re/registers.md](registers.md). This page covers the behaviour the
fields do not show.

Source: the CRIME 1.5 Specification, revision 0.3, 2 June 1997, a copy of which
is in [references/documents/specs/crime-1.5-specification.pdf](../../references/documents/specs/crime-1.5-specification.pdf)
(SHA-256 `5420aa06a28f0a696e79512b03bf7cc9ebd5f0bbcd432ac2c79daaa9bf48c925`).
[spec] page numbers are PDF pages. Labels are established, inferred and
unknown as in [AGENTS.md](../../AGENTS.md). "Established (software)" means what shipped
software or a public driver writes or assumes, not what the chip does; a choice a model
has to make where no source decides is advice, not a finding.

## Coordinates

- Established ([spec] PDF 175 to 176): the scissor rectangle is in window
  coordinates, with inclusive minimum edges and exclusive maximum edges, and
  DrawMode bit 20 enables it.
- Established ([spec] PDF 176): the screen masks are in framebuffer
  coordinates, with the same edge rules.
- Established ([spec] PDF 175 to 176): the WinOffset registers translate from
  window-relative to framebuffer-relative coordinates. Their x value is in bits
  31:16 and y in bits 15:0.
- Established in [software/kernel/context.md](../../software/kernel/context.md): the kernel writes the drawing
  window's offset to `0x2058` and the read window's offset to `0x2050`. It
  writes each half as the window origin minus 0x1000.
- Unknown: whether the WinOffset halves are signed. The specification does not
  say, and the 0x1000 bias in the kernel does not settle it.
- Established ([spec] PDF 197): in X mode each vertex coordinate is a 16-bit
  unsigned value in the range [0, 2^16). The origin is the upper-left corner
  (PDF 198), as above.
- Inferred (from software): the NetBSD driver packs X into bits 31:16
  of each X vertex word and Y into bits 15:0 (NetBSD `sys/arch/sgimips/dev/crmfb.c`
  lines 1493 and 1509). The specification does not state this packing, so that
  the chip splits the word the same way is inferred.
- Established (IRIX 6.5.30 `crm.so` `0x57ad50`): the X server's triangle
  routine does not clip or range-check vertices. It adds the drawable origin and
  keeps the low 16 bits of each result, so a negative coordinate reaches the
  engine as its two's complement (-5 as `0xfffb`) and a sum above 65535 wraps.
  Pixels outside the window are left to the screen masks.
- Unknown: how the engine reads such a word. The specification's range is
  unsigned (PDF 197), which would put -5 at 65531 and stretch the triangle across
  the clip rectangle. The server's code expects a signed reading (inferred:
  off-screen vertices are ordinary X input and nothing guards them), but that
  expectation could be a driver bug. A published read-back or screenshot of a
  triangle crossing the screen's left edge would settle it. A vertex inside the
  16-bit range but off the screen is legal by the specification, and clipping
  removes its pixels.

The specification's Table 7-9 (PDF pages 175-176) gives each window-offset register as 32 bits, X in bits 31:16 and Y in bits 15:0; the description cell of the Y row repeats the X text, so the field name and bit positions are what identify the split. Neither coordinate's signedness is stated. Registers `+0x2050` and `+0x2058` are eight bytes apart, so an eight-byte store at `+0x2050` covers `+0x2050` to `+0x2057` and is not a pair of the two registers; no renderer register is assigned at `+0x2054` or `+0x205c`, and the specification does not describe their read or write behaviour. Rating: established for the layout (PDF 175-176) and for the gap in the map; inferred for the X/Y split, which rests on field names; unknown for padding behaviour (no shipped software depends on it: every shipped store is a 32-bit store to one register or a doubleword to an adjacent pair, [memory.md](memory.md#cpu-access-widths-and-a-little-endian-processor)).

## Primitives

- Established ([spec] PDF 175): the primitive opcode is 0 for a point, 1 for a
  line and 3 for a rectangle. Opcode 2 is a triangle.
- Established ([spec] PDF 175): for a line, primitive bit 18 skips the last
  endpoint pixel. The line width field is the subpixel width divided by two.
- Established ([spec] PDF 175): for a rectangle, bits 17:16 give the traversal
  order: left to right or right to left, and bottom to top or top to bottom.
  The specification does not say whether this order sets the result of a copy
  whose source and destination overlap. Established: it does. The
  PROM's bitmap move, the X module's copy and NetBSD all pick the walk (and
  NetBSD the transfer engine's step sign) from the relative position of source
  and destination ("Screen-to-screen copy" below), which a driver would not do
  if the engine buffered the whole source first. That each source pixel is read
  after the earlier destination pixels are written, in the stated order, is
  inferred. Unknown: how far reads run ahead of writes inside the pipeline. No
  shipped software depends on it, because the walk it picks writes only behind
  the read position.
- Established ([spec] PDF 200): points and rectangles are always flat shaded.
  Their colour comes from the foreground register (`Shade.fgColor`); the only
  other colour is `Shade.bgColor` for the zero bits of an opaque stipple (below).
- Unknown: how a point or a line is rasterized. The geometric primitives
  section is marked "TBD" (PDF 195), and its point and line subsections
  (headings on PDF 195, and a line-traversal figure on PDF 196) have no body text. The text gives no rule for
  sample positions, endpoints or width. The unit of the line width field is
  also unknown; see [devices/re/registers.toml](registers.toml) under `primitive`.
  No shipped software depends on the exact pixels beyond the thin solid lines,
  dashes, spans and rectangles of the sequences below. The one software route
  left is the stand-alone diagnostics, which draw points, lines and rectangles
  and compare a frame-buffer CRC. Read 2026-12-21 in `ide.IP32` (the held copy
  under `root/sbin/stand`): the one expected-CRC routine (`0xa00d5d94`) holds four
  constants for a 1280 by 1024 screen (`0x1dee`, `0x9f8b`, `0xe992`, `0x6bf7`, picked
  by a mask value of 1, 2, 4 or 8) and otherwise computes the CRC in loops over 256
  values per axis (a ramp, inferred), so what it expects is a whole-screen pattern, not
  the pixels one point, line or rectangle covers. The Primitive stores found in the binary (`+0x2060`,
  13 sites) are in the clear and copy helpers. No per-draw expected value was
  found, so the route is closed for the thin-line pixel rule (established for those
  routines; the rest of the binary was not read line by line).

The manual gives Primitive bit 18 meaning only for lines (it skips the last endpoint of an X-mode line). It assigns the bit no effect for a rectangle. Whether the engine ignores the bit on a rectangle, or reads it for some other purpose, is not stated.
Source: [spec] PDF 175, Table 7-8.
Rating: established that the manual is silent for rectangles; Unknown: what bit 18 does on a rectangle; would be settled by a hardware run of one rectangle with the bit set and clear and a comparison of the written pixels (shipped rectangle writers all write it clear, `0x03000000 | edge << 16`).

Established (public NetBSD `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`, `crmfbreg.h:274-388`, and public OpenBSD SGI `2df91d80c104636deeef8124252ddd5951b55fbf`, `sys/arch/sgi/dev/gbereg.h:148-159`): both headers name the triangle opcode (2), the GL enable, the coordinate-register offsets and the start offset `0x800`; OpenBSD names the three X vertex registers. NetBSD's framebuffer driver only writes packed integer X-mode coordinates, so neither source shows raw GL coordinate transport.

### GL points and lines on a real O2

Source: the iris emulator author's notes on a sweep of GL readbacks against a real O2, `clanker/devices/o2-points-take-fg-and-floor.md`, `clanker/devices/o2-line-stipple-repeat-and-fog-mix.md` and `clanker/testing/o2-image-sweep-against-the-real-o2.md` with `test/gltest/glprim.c` and `test/gltest/imgsweep.sh`, iris commit `d2388417d2424498dee3f9f86c4e2f2630c0ff62` (public, `github.com/techomancer/iris`). "Established (measured)" means the author reports seeing it on the machine; we hold no raw captures and cannot recheck it.

- Established (measured): a GL point is drawn in the foreground colour although DrawMode still has the shade bit and the shade starts are stale, as the specification's flat-point rule says.
- Established (measured): a size-1 point at a y word of 4191.984 lands in row 4191 (bias included), so that coordinate is not rounded to the nearest row.
- Inferred (the note's rule): a point covers the pixel its coordinates fall in, taking the floor on both axes. The x axis and exact whole coordinates are not reported as tested. The note's "line ends round" comes with no method.

## Triangles and edge functions

- Established ([spec] PDF 190, equations 2 and 3): the rasterizer evaluates a
  linear edge function `E(x,y) = A*x + B*y + C`, with `A = dy` and `B = -dx`,
  where `dx` and `dy` are the edge's end-minus-start differences. A one-pixel
  step in x or y adds or subtracts A or B, so the value at each sample comes
  from the value at the previous one.
- Established ([spec] PDF 191): E is positive on one side of an edge and
  negative on the other, and points with E = 0 are assigned to the positive
  side.
- Conflict ([spec] PDF 191 to 193): PDF 192 says the edges of a clockwise
  convex polygon bound its interior on the negative side. It then says a point
  is inside when every edge function is at least zero, which is the positive
  side. Figure 7-10 (PDF 193) labels the triangle interior with negative edge
  values. Which sign the engine tests is not settled, and no shipped software
  depends on it: the driver sorts the three vertices by y and sends triangles
  of both windings, telling the engine which through the edge type in Primitive
  bits 17:16 (bit 0 is "area negative"; [opengl.md](../../software/opengl/opengl.md#triangle-set-up-vertex-order-edge-type-start-vertex)). So
  the driver does not rely on the engine deriving the winding from the sign
  of the edge function (established).
- Established ([spec] PDF 191, figure 7-8; PDF 198): the edge-function
  figure draws x increasing to the right and y downward. The framebuffer
  origin is the upper-left corner in both X and GL mode, and pixels are
  sampled at their upper-left corner (PDF 198). The specification leaves
  conversion of the OpenGL viewport to that orientation to the host.
- Unknown: the specification gives no rule for which triangle owns a sample on
  a shared edge. The traversal figure (figure 7-11, PDF 194) has no annotations,
  and the sections on PDF 191, 193 and 195 are marked "TBD". For X mode the
  answer below is inferred from the X server; no GL-mode rule follows from it.
- Established ([spec] PDF 197): in the primitive list of section 7.3.6.1, the
  triangle item is a heading with no body text. The GL-mode coordinate format
  on the same page is in [devices/re/registers.toml](registers.toml) under `vertex_gl`.

### Which edge pixels an X-mode triangle draws

This applies to DrawMode bit 22 clear. A sample is the pixel's integer
coordinate (its upper-left corner, [spec] PDF 198).

- Inferred (engine): a sample strictly inside is drawn. A sample exactly on an
  edge is drawn when the interior lies to its right (larger x); on a horizontal
  edge, when the interior lies below (larger y). This is the top-left rule. The
  reasoning is in the three software facts that follow: the X server hands the
  engine unadjusted vertices, computes the same triangle with this rule when it
  does not use the engine's triangle, and serves a protocol that requires it. No
  source read here observes the chip.
- Established (the protocol): the X Window System Protocol, X11, request
  `CreateGC` (the fill-rule text that `FillPoly` follows), draws a boundary
  pixel only if the interior is immediately to its right, and a pixel on a
  horizontal edge only if the interior is immediately below (copy at
  `x.org/releases/current/doc/xproto/x11protocol.html`, SHA-256
  `ef66b4aef805ddbf9e9e8575123fe74e74156c79f5f6e43f3fd7e6bffcd8d7c0`).
- Established (IRIX 6.5.30 `crm.so`, SHA-256
  `4d5bf5d105b6afbb94300385daebf2b72b84f4454190fc081652131c92615b7a`): the
  polygon fill (`0x441990`) sends a three-point polygon with one to five clip
  rectangles to the hardware triangle routine (`0x57ad50`). That routine adds the
  drawable origin, sorts the vertices by y and writes them unchanged otherwise:
  no half-pixel offset and no widened edge. The top and middle vertices go to
  `+0x2070` and the bottom one to `+0x2078`. Primitive is `0x02000000` with bit
  17 set when the top x is less than the bottom x, and bit 16 set when the
  middle vertex is left of the edge from top to bottom. Nothing is drawn for
  collinear vertices. Writing the foreground at `+0x28d0` starts the triangle
  and `PixPipeFlush` follows; no outline or second pass is drawn.
- Established (same binary): the hardware routine declines a triangle 51 or more
  rows tall when the logic op is copy. The triangle then goes to another
  routine; the software one (`0x56ad50`, taken for a triangle wholly inside the
  clip) walks the edges with the X.org polygon edge stepper (`BRESINITPGON`,
  X.org server 21.1.13 `mi/miscanfill.h`) and draws each row from the left edge
  to one pixel short of the right edge, for rows from the top y to one short of
  the bottom y. Those are the pixels of the rule above, so the server draws the
  same shape by either path only if the engine follows it. A second route, a
  transfer-engine triangle fill (`0x578260`), was not read for its edge rule.

For the diamond radio button's triangle (408,546), (412,550), (408,554), the rule
gives 16 pixels: x = 408 at y = 547, 408 to 409 at 548, 408 to 410 at 549, 408 to
411 at 550, 408 to 410 at 551, 408 to 409 at 552 and 408 at 553. Rows 546 and 554
get none. Including every edge sample would give 25.

The server does not rely on the rule between triangles of its own making: it
writes the triangle primitive only for a three-point polygon, and polygons of
four or more points take other paths. Abutting polygons from separate requests
rely on the protocol rule to avoid drawing a pixel twice, which matters for XOR.
Unknown: what the chip does on a tie, and in particular whether bits 17:16 take
part. The specification, the X server and its protocol were read; published
output from a real O2 showing a filled triangle's edge pixels would settle it.

- Unknown: the order in which a line or polygon stipple (DrawMode bit 19 or 18)
  steps across a flat triangle's spans: per pixel or per span, aligned to the
  screen, or counted from a vertex. The specification gives only the
  `Stipple.mode` fields (PDF 177, table 7-12), and no shipped software read here
  stipples a triangle. The X server's triangle routine (`crm.so` `0x57ad50`,
  established) writes neither `Stipple.mode` nor `Stipple.pattern`. The GL
  library draws a polygon-stippled triangle with a stencil mask it lays down in
  32 by 32 tiles ([opengl.md](../../software/opengl/opengl.md), the
  `__glCrmUpdatePolyStipple` upload), not with the stipple unit (inferred). A
  real O2's output for a stippled triangle with a known pattern would settle it.

### Which edge pixels a GL triangle draws

This applies to DrawMode bit 22 set. Coordinates here are screen coordinates
relative to the window, x to the right and y down, with the library's 4096 bias
removed. Pixel (i, r) is sampled at the integer point (i, r).

- Unknown (engine): which side of an exact edge owns a sample. The
  specification gives only the E = 0 statement and the conflicting signs above,
  calls Primitive bits 17:16 a traversal direction (PDF 174, table 7-7) and
  does not say whether ties depend on it. The X-mode top-left rule above comes
  from the X server's expectation and does not carry over. (DrawMode bits 17
  and 16 are a different field: opaque stipple and smooth shading.)
- Established (IRIX 6.5.30 N32 `libGLcore.so`, SHA-256
  `b33ef449a0ffa93afd9242bc331eeb81111e22e81e3d8b7f1b6045c666cc9492`): a
  vertex at GL window coordinates (xw, yw), in a window H rows high, is sent as
  x = xw - 0.5 and y = H - 0.5 - yw - 1/64, each rounded to 1/64 pixel by the
  single-precision addition of the bias (`CheckViewport` `0x0d9438f0`;
  `__glMipsClipCheckFrustum` adds it). The 1/64 is the context word at +3676,
  which `__glSoftResetContext` computes at `0x0d9ce16c` to `0x0d9ce1b4` as the
  smallest halving of 1.0 that still changes 135168.0; round to nearest or
  toward zero gives 1/64. The set-up routines write these values unchanged.
  The engine therefore samples the GL triangle 1/64 pixel below each pixel
  centre.
- Inferred (from that transform): ties happen with ordinary GL input. A
  vertical edge at xw = i + 0.5, or within 1/128 of it, lands on a sample
  column, so the engine's rule decides it. A horizontal edge ties only when yw
  is within 1/128 of j + 0.5 - 1/64. A 45 degree diagonal through pixel centres
  misses the shifted samples, so for two triangles split along it those pixels
  go to the one below (in GL terms) whatever the chip's rule is. Some slopes
  still pass through a sample, for example 64 pixels across and 2 down. Integer
  GL vertices put vertical and horizontal edges half a pixel from the samples.
- Inferred: the library's software triangle filler for states the engine cannot
  draw (`__glCrmFillSlowTriangle` `0x0d949390`, with `__glSnapXLeft`
  `0x0d9fbfa0` and `__glSnapXRight` `0x0d9fc100`) is no guide to the chip. It
  owns bottom and right ties, but it samples the same coordinates at
  (i + 0.5, r + 0.5), half a pixel from the engine's samples.

For engine vertices (1,1), (5,1), (1,5) all three edges pass through samples,
and nothing read says which of those the chip draws.
The library does not send these for a GL triangle on pixel centres: GL vertices
(1.5, H - 1.5), (5.5, H - 1.5), (1.5, H - 5.5) arrive as (1, 63/64),
(5, 63/64), (1, 4 + 63/64). The top and diagonal edges then miss every sample.
If the chip owns a left edge the triangle is x >= 1, y >= 1, x + y <= 5 (10
pixels); if not, x >= 2 with the other two bounds (6 pixels).

The iris emulator's comparison of GL pictures with a real O2 (iris commit
`d2388417d2424498dee3f9f86c4e2f2630c0ff62`,
`clanker/testing/o2-image-sweep-against-the-real-o2.md`) does not settle this.
Its triangle engine takes a sample on a bottom or right edge and not on a top or
left one (`Edges::new` in `src/dev/crime/re/tri.rs`, whose comment says the
opposite), but none of the orthographic scenes in `test/gltest/imgsweep.sh`
puts a sample exactly on an outline edge: with the transform above and the
128 by 128 window the script uses, we computed no exact hit on any quad,
triangle, strip, fan or lit fan outline, the clipped and viewport cases
included. A matching picture there is the same under either rule. The
perspective cases were not computed, and no scene was built to tie. Unknown,
therefore, as before.

No capture from real hardware was found. The Library's file and mail search was
down, so the search covered the stored specifications and reports, SGI's
*OpenGL on Silicon Graphics Systems* (007-2392-002 and -003) and one web search.
A readback from an O2 of one GL triangle with a vertical left edge and one with
a vertical right edge, both at xw = i + 0.5, would settle the common case; a
horizontal edge at yw = j + 0.5 - 1/64 would settle the other.

## Stipple

- Established ([spec] PDF 177): the stipple mode word holds a starting index
  from 0 to 31, a repeat count from 0 to 255, a maximum index and a maximum
  repeat count.
- Inferred (conflict): the maximum index is in bits 20:16. The printed reserved
  range is 23:20, which overlaps bit 20. The layout above keeps bit 20 as part of
  the maximum index.
- What the sequence does after the maximum index: the specification does not
  give that rule. Established: it wraps, because shipped stippled
  lines run up to 127 pixels at maximum index 31 (the limit is below) and rely
  on the pattern repeating. Inferred: it wraps to index 0, not back to the
  start index (reasoning below); the two agree at start index 0. Unknown: what
  a nonzero repeat count does at the wrap; the writers read here program the
  repeat fields as zero (`0x001f0000` and the PROM's start-index form).
- Unknown: whether the sequence position carries over from one command to the
  next. The kernel saves the pattern register at a context switch
  ([software/kernel/context.md](../../software/kernel/context.md)), but nothing read so far shows that the
  sequence position is saved too.
- Established (CRIME 1.5 register map, PDF 166, `Shade.bgColor` at `+0x20d8`,
  "background color for opaque stippling"; `crmDrawOpaqueMonoImage` loads it
  and sets DrawMode bit 17): with opaque stipple on, a zero pattern bit is drawn
  in `Shade.bgColor`. Inferred: with it off, a zero bit draws nothing (the
  transparent twin `crmDrawMonoImage` loads no background).
- Inferred (from software): the NetBSD driver writes the stipple mode as
  `0x001f0000` (NetBSD `sys/arch/sgimips/dev/crmfb.c` line 1481). That sets the
  maximum index to 31 in bits 20:16, which matches the inferred reading above. Its header
  gives the same field shifts (`crmfbreg.h` lines 393 and 394).
- Inferred (from software): for each glyph row, the driver places an
  8-bit row at bits 31:24 and a 16-bit row at bits 31:16 of the pattern
  (`crmfb.c` lines 1491 and 1507), so the row sits at the high end of the word.
  Which bit is drawn first is inferred, not stated by the specification: the PROM's bitmap routine (start index 16, a 16-bit row in bits 15:0) and NetBSD (start index 0, the row at the top of the word) both work only if the start index counts down from bit 31, so the first pixel drawn uses bit `31 - start index` (see "Pushing host pixels to the screen" below).

- Established (same module, tiled and repeated one-bit pattern fills): software fills a span or rectangle row with a repeating one-bit pattern by setting DrawMode bit 19 (line stipple), staging both end vertices, writing Stipple.mode with the starting index K set to the horizontal pattern phase (the pattern x offset modulo the pattern width, 0 to 31) and the maximum index M set to the pattern width minus 1, choosing foreground and background through DrawMode bit 17 (opaque), and writing the 32-bit pattern word through its start alias (`+0x28c4`), which commits the line. The pattern row for each scan line is chosen by software and written per line ("streamed" rows).

- Inferred: after index M the sequence wraps to index 0, not back to the starting index K. Reasoning: the tiled-pattern software above starts at K equal to the phase and sets M to the width minus 1; a span longer than the remaining pattern suffix (M - K + 1 samples) draws the pattern correctly only if the sequence continues with indices 0 to M, because wrapping back to K would repeat only the suffix and lose the prefix of the pattern. No capture or published description of the counter exists. This resolves the "Unknown: what the sequence does after the maximum index" as inferred, not established.
- Established (measured, source under "GL points and lines on a real O2" above): each pattern bit, bit 31 of `Stipple.pattern` first, holds for `maxRepeat + 1` pixels. The driver loads `glLineStipple`'s factor minus 1 as `maxRepeat` and the 16-bit pattern bit-reversed into both halves of the word. The measured case is `glprim --linestipple 2,0x0f0f` on two separate lines.
- Inferred, contradicting the restart reading in the next line for strips: the position carries over to the next primitive until the mode word is written again. The model writes index and count back to `Stipple.mode`, and the driver loads the mode once per strip, which OpenGL's stipple continuity needs. The sweep has no stippled strip, so the carry-over was not measured. The wrap after `maxIndex` is not discriminated either: a pattern repeated in both halves looks the same wrapping at 15 or 31.
- Inferred (not a measurement): one pattern bit is consumed per sample along the line's major axis (per rectangle pixel in traversal order for polygon stipple, continuing across row ends, which nothing shipped exercises: [polygon stipple](#what-indexes-the-polygon-stipple)), each bit used `max_repeat + 1` times (the repeat count steps from the starting repeat to the maximum, then the index advances), the sample bit is `pattern[31 - index]`, and the counters restart from the programmed K and repeat at every command with no write-back (the last point is doubted above for GL strips). Limitation: the specification gives no counter, repeat or carry-over rule; whether the position carries between commands is unknown (see "Unknown: whether the sequence position carries over"). Adjacent dashed segments that rely on carry-over are not covered.

Unknown: whether the stipple sequence position (index and repeat counters) is written back to the Stipple.mode register at the end of a primitive, and whether it carries from one primitive to the next. What software does: the shipped o32 line routines (`__glCrmDepthLine` `0xd936dc0`, `__glCrmFlatColorLine` `0xd94aaf0`, `__glCrmSmoothRGBLine` `0xd9368a4`) send Stipple.pattern and Stipple.mode once when a context flag byte (+0x7498) is clear and then set that flag, and an x-major stippled line whose major-axis difference is 127 or more takes a different routine; the flat colour line is drawn in pieces of at most 127 pixels. No routine in 6.5.30 reads the mode register back. Rating: established for the sends and the 127-pixel limit (already in `software/opengl/libglcore-o32.md`); unknown for chip behaviour; would be settled by a hardware run issuing two stippled lines with no mode rewrite in between and comparing the second line's phase.

Unknown: the endpoint relationship in NetBSD's streamed glyph path. The public NetBSD driver (`sys/arch/sgimips/dev/crmfb.c` at revision `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`, lines 1442-1516, as cited) draws each glyph row as a one-pixel-tall rectangle with polygon stipple (DrawMode bit 18) and writes the end X as `x + width`. Other writers of the X rectangle use inclusive ends (see "Rectangle ends are inclusive in both engines" under the command sequences), which would draw `width + 1` pixels. Whether the engine stops the stipple run at the pattern, and whether NetBSD's glyphs are one pixel wider than their font, is unknown. Rating: unknown; would be settled by a read-back of the pixels NetBSD's `crmfb_putchar` draws on an O2, or by the PROM and X-module end arithmetic for the same primitive.

Public software places no pattern-phase writeback: NetBSD's glyph path rewrites Stipple.pattern for every row and Stipple.mode is written once with `0x001f0000` (start index 0, maximum index 31, repeat 0), so a stipple run is always started from the programmed index. Rating: established (NetBSD, cited above). Unknown: chip behaviour for a run longer than 32 pattern bits, for a non-zero repeat count and for a start index above zero with a smaller maximum. The specification's table 7-12 field ranges (start index 28:24, maximum index 20:16, repeat 15:8, maximum repeat 7:0, each 0 to 31 or 0 to 255) match `devices/re/registers.toml`.

Unknown: whether the chip ignores a Primitive word's bits 23:18 and 15:0 on a rectangle (opcode 3). The shipped stipple uploader leaves them as stack contents; the specification marks 23:19 reserved and gives bit 18 as the X-line skip-last control and bits 15:0 as the line width. Rating: unknown; software depends on the chip ignoring them (inferred), would be settled by a hardware run that writes nonzero line-only bits with a rectangle.

The shipped one-row stipple writer (the o32 `libGLcore.so` `__glCrmDumpStippledFlatSpan`, and NetBSD's per-row glyph write) programs Stipple.mode as `0x001f0000` (start index 0, maximum index 31, repeat 0) and issues a new 32-bit pattern word before every rectangle of at most 32 pixels. A piece of exactly 32 pixels uses each of the 32 pattern bits once, so it behaves the same whether the chip restarts from the start index at every primitive or wraps from index 31 to 0 and continues from where the previous primitive stopped. The software therefore does not discriminate between the two readings, and it never reads the sequence position back.
Source: o32 `libGLcore.so` `__glCrmDumpStippledFlatSpan` at `0xd96e850` (already described in `software/opengl/libglcore-o32.md`); NetBSD `sys/arch/sgimips/dev/crmfb.c` line 1481 and already in `de-2d-drawing.md`).
Rating: established for the programmed values; Unknown for the chip (carry-over and wrap-around rule); would be settled by a hardware run issuing two stippled rectangles of 5 and 5 pixels with the same pattern and mode and comparing the second run's bits.

### What indexes the polygon stipple

- Established (N32 `libGLcore.so`): GL triangles do not set DrawMode bit 18.
  They take the 32 x 32 pattern from the stencil byte, which the library loads
  per drawable
  ([opengl.md](../../software/opengl/opengl.md#fog), `__glCrmUpdatePolyStipple`),
  so the engine sees an ordinary stencil test.
- Established (same library): when that path is unavailable (for example the
  program has the stencil test on) the library draws one-row rectangles of at most 32 pixels
  with bit 18, Stipple.mode `0x001f0000` and one pattern word each
  (`__glCrmDumpStippledFlatSpan`; the other stippled spans, `glBitmap` and
  stippled pixel spans are also one row per word). For polygon spans
  `__glStippleSpan` (`0x0d9ff080`) picks the row from the window y and rotates
  the word left by the span's x modulo 32, so bit 31 is the span's first
  pixel.
- Inferred (strong): the engine counts the pattern from the primitive's first
  pixel, starting at the Stipple.mode index, and not from the screen x. A
  screen-indexed engine would apply the x shift twice. No shipped software draws
  a polygon-stippled rectangle of more than one row or a triangle with bit 18,
  so what happens at a row change, and on a triangle, is unknown.

## Logic operation and plane masks

- Inferred (drivers): the 16 logic operations use the codes 0 to 15 in the GL
  order, from clear (0) to set (15). The field list in
  [devices/re/registers.toml](registers.toml) gives the names. The specification's field
  table for the register is empty.
- Conflict, settled to the drivers' reading: the specification puts logic-op
  enable at DrawMode bit 8 and dither at bit 9. The drivers use the reverse.
  The IRIX source headers give the drivers' bit positions, and the X server's
  use of the logic-op bit settles the chip to the same reading (inferred, see
  [refused-states.md](refused-states.md#which-bit)). The pipeline order in
  [devices/re/pixel-arithmetic.md](pixel-arithmetic.md) follows the drivers.
- Established ([spec] PDF 211, section 7.3.7.15): the ColorMask register is the
  colour plane mask. A 1 updates the matching bit of the colour buffer and a 0
  leaves it as it was. The chip has no per-bit write, so the masking is a
  read-modify-write of the pixel.

- Established (public NetBSD `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`, `sys/arch/sgimips/dev/crmfb.c:1256-1357,1418-1438,1554-1581` and `crmfbreg.h:227-429`): the driver uses logic-op value 3 for a copy and value 12 for an inverting copy, the latter on its self-copying cursor. Its rectangle copy walks in reverse X when the source is left of a right-shifted destination and in reverse Y when the source is above a down-shifted destination, and its tiled scroll picks a row step of +1 or -1 to match the vertical overlap.
- Established (the same driver): its alpha-channel write programs DrawMode byte enable `0x08` (one lane) with a 32-bit destination buffer word that selects 8-bit colour-index pixels and a linear 8-bit colour-index source, a mixed-depth transfer. This describes what the software does, not how the chip buffers or places the lanes.
- Unknown: the specification prints no numeric logic-op values, no complete byte-enable lane map and no access order for fragments discarded by X-mode clipping; the values above are the public driver's.

## Clipping order

- Established ([spec] PDF 173): each screen mask has an enable bit and a mode
  bit. A mode bit of 1 passes pixels inside the mask, and 0 passes pixels
  outside it.
- Conflict, settled by the shipped software as an expectation: the
  specification's ClipMode table (PDF 173, Table 7-6) puts the enable for mask 0
  at bit 9 and for mask 4 at bit 5, with the inside-select for mask 0 at bit 4
  and for mask 4 at bit 0, and its register map labels all five ScrMask rows
  "screen mask 0". Both writers of the word in shipped software pair the
  registers the other way round: the register at `+0x2020` goes with enable bit
  5 and inside-select bit 0, `+0x2028` with bits 6 and 1, up to `+0x2040` with
  bits 9 and 4. Established as what shipped software writes: the X server's
  `crmSetSmask` (`crm.so` `0x58a930`) stores one to five masks from `+0x2020`
  upward (count 1 writes only `+0x2020`) and then ClipMode from a six-entry
  table at `0x5a2400` (`0x0`, `0x21`, `0x63`, `0xe7`, `0x1ef`, `0x3ff`), and the
  kernel's `crimeValidateClip` (`crime.o` `0x21b0`, ClipMode store at `0x23a4`)
  builds the same words for the same registers. libGLcore never writes ClipMode
  or a screen mask (no store to `+0x2010`, `+0x2020` to `+0x2040` or their start
  aliases in the N32 disassembly, the o32 build not scanned; the kernel's swap
  code writes ClipMode 0).
- Inferred (engine behaviour): the engine pairs the bits as the software does.
  With the specification's order a one-rectangle window would enable mask 4 (the
  register at `+0x2040`, which neither writer touched for a count of 1) and
  test pixels against a stale rectangle, so every single-rectangle window
  would fail. The spec table's numbering therefore runs opposite to the
  register order, or its bit labels are mirrored; an emulator that follows the
  register order of the shipped software (enable bit `5 + i` and inside-select
  bit `i` for the register at `+0x2020 + 8i`) matches both writers. No shipped
  code distinguishes the two orders for any word with a gap (an enabled mask
  above a disabled one), so the whole inference rests on the contiguous words
  the software writes.
- Inferred (combination): enabled masks combine as a
  union for the inside-select case. A window's clip list is a set of
  non-overlapping rectangles, the X server and kernel load up to five of them
  as separate masks with every inside-select bit set, and the window must
  show every rectangle; an intersection of masks would draw nothing for two
  disjoint rectangles. Windows with more than five rectangles take the clip-ID
  plane (ClipMode bit 11, words `0x800` and `0xc00`) only on a CRIME whose
  revision byte is not 1 ([refused-states.md](refused-states.md#clipmode-bit-11)). Unknown: how
  outside-select (mode bit 0) masks combine, with each other and with inside
  ones; no shipped software sets one.

- Established (public NetBSD `crmfbreg.h` lines 339 to 352): the public driver's header names ClipMode bit 11 `DE_CLIPMODE_ENABLE`, bits 9 down to 5 `DE_CLIPMODE_MASK0_EN` to `MASK4_EN` and bits 4 down to 0 `DE_CLIPMODE_MASK0_IN` to `MASK4_IN`, and names the registers at `+0x2020` to `+0x2040` `SCRMASK0` to `SCRMASK4`. That pairs the register at `+0x2020` with enable bit 9 and inside-select bit 4, which is the specification's numbering and the reverse of the pairing both IRIX writers use (register `+0x2020` with enable bit 5 and inside-select bit 0). The driver's only write of the word is zero (`crmfb.c` line 1109); it never enables a mask, so it does not test either pairing. This is a naming difference in the driver's header, not evidence for the engine.

## Command sequences for a 2D driver

The sequences a driver writes for a solid fill, a screen-to-screen copy, a thin line and a host-to-screen push, with the writes in order, what commits them, and what it waits for. Sources, in rank order: the IRIX 6.5.7 stand-alone graphics library (its textport and start-up code, the PROM's console), its diagnostics (the render-engine command routines), the 6.5.7 kernel's transfer-engine copy and zero routines, the X module and kernel readings in [xmodule.md](../../software/xsgi/xmodule.md), [mte.md](../mte/mte.md) and [pixel-transfer.md](../../software/opengl/pixel-transfer.md), and NetBSD `sys/arch/sgimips/dev/crmfb.c` (revision `07004b2a9dac`). Register names are those of [registers.md](registers.md). Labels as above.

### Rules that apply to every sequence

- Established ([spec] PDF 164-170, table 7-3, and PDF 183-184, table 7-15; PDF 186): a register is global or non-global. A write to a global register (`BufMode.src/dst`, `ClipMode`, `DrawMode`, `ScrMask`, `Scissor`, `WinOffset`, `Shade.bgColor`, `LogicOp`, `ColorMask`, `AlphaTest` (the specification's Table 7-3 lists it as a 32-bit global register, PDF 169), `PixPipeFlush`, and the transfer engine's `mode`, `byteMask`, `fgValue`, `src0/1`, the Y steps, `flush`) is applied only after the pixels already in the pipeline have been written. A write to a non-global register (`Primitive`, the vertices, `PixelXfer`, `Stipple`, `Shade.fgColor`, `MTE.dst0/dst1/stippleMask`) is applied as soon as the front of the pipeline is idle. So a driver does not wait for idle between primitives to change the mode, the colour or the clip; the interface buffer keeps the writes in order.
- Established ([spec] PDF 186; the shipped writers below): a write to any register at its offset plus `0x800` (the start alias) is the commit. The primitive runs with the registers as written, later writes do not change it, and committed primitives run in commit order. Shipped code commits with the last vertex (NetBSD, the diagnostics), with a write to `PixPipeNull` (`+0x21f0 | 0x800`, the PROM), with the source address of a transfer (`+0x20a0 | 0x800`, the PROM and libGLcore), or with the transfer engine's last address or mode (`MTE.dst1`, `MTE.mode`). Which register is the commit is the driver's choice; the primitive must be fully specified before it.
- Established (the shipped writers): the X-mode vertex word is `(x << 16) | y`, both 16-bit, origin at the top left, end vertices inclusive. A rectangle's two vertices are two opposite corners, and the primitive's edge field (bits 17:16: 0 left-right bottom-top, 1 right-left bottom-top, 2 left-right top-bottom, 3 right-left top-bottom) names the order the engine walks them (`0x03020000` is a rectangle, left to right, top to bottom). The PROM flips every `y` (`ypmax - y`) because its console works in a bottom-left origin; a driver with a top-left origin does not.
- Established (the PROM, the diagnostics, the X module, the kernel): the usual `DrawMode` words are `0x2f8` (colour mask, logic op, byte mask `0xf`), `0xf8` (colour mask and byte mask, no logic op: the PROM's first clear in `initFramebuffer` and the X module's `crmValidateVisual`), `0x2002f8` (the same plus transfer, for a copy), `0x200278` (transfer and logic op without the colour mask: the kernel's swap copy and the X module's MTE-assisted copy sequence). `LogicOp` is written to `3` (copy) when bit 9 is set, and `ColorMask` to `0xffffffff`. The transfer bit is bit 21, the logic-op enable bit 9 and the colour-mask enable bit 7, as shipped code writes them, against the specification's table which swaps 8 and 9 ([devices/re/CRIME_RE.h](CRIME_RE.h)).
- Established (`BufMode` words shipped code writes): 8-bit colour index in tiles A `0x000` (the console), 16-bit tiles A `0x104` (kernel swap, X module: raw 16-bit words, type colour index) or `0x124` (NetBSD: RGBA type), 32-bit RGBA tiles A `0x228` (kernel, X module, NetBSD), tiles B at 32 bits `0x628` (source of a swap). A fill or copy that only moves bits uses the same word for source and destination.
- Established (NetBSD `crmfb_setup_video`, the kernel's swap copy in [mte.md](../mte/mte.md)): `ClipMode`, `WinOffset.src` and `WinOffset.dst` are written as 0 for drawing in frame-buffer coordinates, and `ColorMask` as `0xffffffff`. The PROM's initialisation clears both window offsets with doubleword stores of zero (6.5.7 source, the stand-alone O2 graphics start-up code), so they are zero for every shipped drawing path.
- Established (the PROM): a colour narrower than 32 bits is replicated across the word before it goes to `Shade.fgColor` or `MTE.fgValue` (the PROM does it for 8-bit colours; a 16-bit colour in both halves is inferred). At 32 bits the pixel is `(r << 24) | (g << 16) | (b << 8) | a` for the RGBA type (NetBSD `crmfb_setup_palette`).
- Established (the stand-alone library's register macros and the inventory): a register is stored with one 32-bit store, and adjacent pairs (the two X vertices, the two GL vertices, `ScrMask`, the translation tables) with one doubleword. [memory.md](memory.md#cpu-access-widths-and-a-little-endian-processor) has the exact list and what a little-endian processor does differently: it flips the half or uses the doubleword, never swaps the value under the lane reading, and reads the machine's rule first.
- Established (the kernel, the PROM, the diagnostics, NetBSD): wait for room in the interface buffer by reading the status word (`+0x4000`, a 32-bit load) and checking `level` (bits 24:18) against the room the next group needs; the buffer holds 64 entries as shipped code counts them ([interface-buffer.md](interface-buffer.md)). libGLcore reads only the idle bit and the X module reads no status word at all: both write at full speed and rely on the stall (interface-buffer.md, "The status idle word and the level field"). The PROM waits for `level < 10` before every primitive (a static it never changes); the diagnostics wait for `< 20` at four sites and `< 10` at one. NetBSD waits until `60 - level` exceeds the number of writes it is about to queue. A driver that does not check can stall the processor on a full buffer ([interface-buffer.md](interface-buffer.md), "What a CPU sees when the buffer fills") and gains nothing.
- Established as the shipped finish: after the last primitive of a batch, store `0` to `PixPipeFlush` (`+0x21f8`) and, after a transfer-engine batch, to `MTE.flush` (`+0x3078`), then poll status bit 28 for idle (and `level` 0 where the kernel does, `crmIdleWait`). libGLcore, the diagnostics and the kernel's copy and clear routines end this way, and the X module issues both flush stores without the poll; the PROM's console flushes after every primitive and waits only for room before the next. What the flush adds to the ordering the interface buffer already provides is unknown (the specification calls it "pipeline flush command"); what the idle poll gives is established: all queued primitives have been written to memory, so a CPU read after it (with the cache invalidation [memory.md](memory.md#who-keeps-the-cpu-caches-coherent-with-rendering-and-display-writes) describes) or a GBE scan sees the result. The PROM's own idle macro tests bit 27 or bit 25, not bit 28, and so returns on either; do not copy it.
- Established as NetBSD's practice only: it waits for full idle before it writes `BufMode` after the buffer mode changed (`crmfb_src_mode`, `crmfb_make_room`: "writes to `DE_MODE_*` only take effect when the engine is idle"). The specification's global-register rule above makes that wait unnecessary; the IRIX writers never idle for it. Inferred: the NetBSD wait is a conservative choice.

The manual's register table lists AlphaTest (`+0x2198`), Blend.constColor (`+0x21a0`) and Blend.func (`+0x21a8`) as 32-bit read/write global registers, so a write to any of them is applied only after the pixels already in the pipeline have been written, and the interface buffer keeps it ordered with primitives.
Source: [spec] PDF 169 (register table), PDF 164 to 170 and 186 (the global versus non-global rule above).
Rating: established (PDF 169 marks all three as 32-bit read/write global registers).

### Solid fill

| Step | Pixel pipeline (rectangle) | Transfer engine (rectangle) |
|---|---|---|
| Set-up, once per target | `BufMode.dst` for the target; `DrawMode = 0x2f8`; `LogicOp = 3`; `ColorMask = 0xffffffff`; `ClipMode = 0` or the clip words ([clip-id.md](clip-id.md)) | `MTE.mode` = clear op (bit 11 clear), destination tile table in bits 4:2 (0 for tiles A) and the depth field in bits 9:8; the two ECC bits (1 source, 0 destination) are set for host memory by the kernel and for tiles by NetBSD (destination), and clear in the X module's tile copies, and their effect is unknown; `MTE.byteMask = 0xffffffff`; `MTE.dstYStep = 1` |
| Per rectangle | `Shade.fgColor` = colour (replicated); `Primitive = 0x03020000` (or `0x03000000 \| edge << 16`); `Vertex.X[0] = (x0 << 16) \| y0`; `Vertex.X[1] = (x1 << 16) \| y1`, last write at `+0x2074 \| 0x800`, or both vertices as one doubleword at `+0x2070 \| 0x800` | `MTE.fgValue` = colour (replicated); `MTE.dst0 = (xbyte0 << 16) \| y0`; `MTE.dst1 = (xbyte1 << 16) \| y1` at `+0x3038 \| 0x800`; the column is a byte column (`x << 0/1/2` for 8/16/32 bits) and `xbyte1` is the last byte, `((x1 + 1) << shift) - 1` |
| Finish | `PixPipeFlush = 0`, poll idle | `MTE.flush = 0`, poll idle |
| Sources | PROM `CrmTpSboxfi`, `initFramebuffer` (clear), diagnostics `crmClearFramebuffer`; X module `crmSolidPolyFillRect` | NetBSD `crmfb_fill_rect`; X module `crmSolidPolyFillRect` (large fills); kernel `mte_zero` (linear buffers) |
| Grade | established | established; the 256-byte column alignment the X module keeps is its choice, NetBSD fills any rectangle ([mte.md](../mte/mte.md)) |

Rectangle ends are inclusive in both engines. The PROM picks the edge order from the vertices (left to right, bottom to top when its first vertex has the larger `y` after its flip, else top to bottom). A fill writes every pixel once, so the order should not change the result and `0x03020000` is enough (inferred). Clip with the five screen masks and the clip-ID plane exactly as the X module does ([Clipping order](#clipping-order) above, [clip-id.md](clip-id.md)); a driver without clip regions writes `ClipMode = 0` and `ScrMask` is not read.

- Established (CRIME 1.5 specification, revision 0.3, PDF 200, section 7.3.7.1): for colour-index flat shading the foreground colour register takes the colour index least-significant-bit aligned, so a CI8 index occupies bits 7:0 and a CI12 index bits 11:0 of the word. The pixel-depth field of the destination BufMode (not the storage-word depth) picks which: 8-bit pixel depth takes a CI8 value, 16-bit or 32-bit pixel depth takes a CI12 value. An 8-bit index stored in a 32-bit word therefore uses the CI8 form, and the index is the foreground's low eight bits.
- Established (N32 `libGLcore.so` `__glCrmFlatColorLine`, `0x0d94cae0`, colour-index branch at `0x0d94cda0`): a flat colour-index GL line writes the vertex's index truncated to an integer, unshifted, through `+0x28d0`, so bits 31:24 of the foreground are zero and the index is in the low bits, as for triangles. `__glCrmDownloadCurrentColor` (`0x0d942aa0`) does the same for the current index. A smooth index is stepped on the alpha stepper instead ([spec] PDF 201; [opengl.md](../../software/opengl/opengl.md)).
- Where an index sits in a wider buffer word, GL drawing. Established as the library's expectation (N32 `libGLcore.so` `ReadCISpan`, `software/opengl/asm/CRIME/crm_ci.s`): the routine has the engine write pixels to a host buffer through a destination BufMode, then picks the index up on the CPU. From a 32-bit word it reads an 8-bit index at byte offset 3 and a 12-bit index as the halfword at offset 2, masked to 12 bits; from a 16-bit word with the select bit clear it reads an 8-bit index at offset 1. So the index is in the low bits of the word, the byte at the highest address on this big-endian machine.
- Established (`__glCrmPassColorMask`, `0x0d940bc0`): for a colour-index visual the library enables all four bytes in DrawMode (none when the index mask is zero) and, for a partial index mask, writes the mask unshifted to ColorMask `+0x21b8` with DrawMode bit 7. It does not select a byte lane itself.
- Inferred: a tiled frame buffer places the index the same way, since BufMode's pixel depth and word depth mean the same for linear and tiled buffers. The two pixels of a doubled 16-bit word are in bits 7:0 (select 0) and 15:8 (select 1), as for the halves of a doubled 32-bit word ([which half](refused-states.md#which-half)). Unknown: what the engine leaves in the other bytes of a 32-bit word holding an 8-bit index when all byte enables are set; the library reads only the index byte, and only a hardware measurement would settle it.

### Screen-to-screen copy

| Step | Pixel pipeline transfer | Transfer engine copy |
|---|---|---|
| Set-up | `BufMode.src` and `BufMode.dst` the same word; `DrawMode = 0x2002f8`; `LogicOp = 3`; `ColorMask = 0xffffffff`; `PixelXfer.src.xStep = 1` and `yStep = 1` (counted in pixels for a frame-buffer source), or the 64-bit store `0x0000000100000001` to `+0x20a8` | `MTE.mode` = copy (bit 11), source tile table in bits 7:5, destination in bits 4:2, ECC bits as above (`0x800` for tiles A to tiles A with the ECC bits clear, `0x820` for B to A); `MTE.byteMask = 0xffffffff`; `MTE.srcYStep` and `dstYStep` = `+1` for a downward walk, `-1` for an upward one |
| Choice of walk | Destination right of the source (`xdst > xsrc`): right to left; destination below the source (`ydst > ysrc`, top-left origin): bottom to top; otherwise left to right and top to bottom. Pick the edge order for `Primitive` accordingly | Same rule on rows; NetBSD negates the Y step and swaps the start and end rows for a bottom-to-top copy, and keeps source and destination columns equal |
| Per rectangle | `Primitive = 0x03000000 \| edge << 16`; `Vertex.X[0]` the destination corner the walk starts at, `Vertex.X[1]` the opposite corner (both inclusive), as one doubleword at `+0x2070`; then write `PixelXfer.src.addr = (xs << 16) \| ys`, the source pixel that corresponds to the first vertex, at `+0x20a0 \| 0x800` | `MTE.src0 = (xb0 << 16) \| y0`; `MTE.src1 = (xb1 << 16) \| y1`; `MTE.dst0`; `MTE.dst1` at `+0x3038 \| 0x800` |
| Finish | `PixPipeFlush = 0`, poll idle | `MTE.flush = 0`, poll idle |
| Sources | PROM `CrmTpBmove` (all four walks), NetBSD `crmfb_bitblt`, X module `crmCopyRect`, libGLcore `crmCopyPixelsXfer` | NetBSD `crmfb_scroll`, X module copy sequence and kernel `crmSwapBufd` ([mte.md](../mte/mte.md)) |
| Grade | established as shipped practice; that the walk follows the edge order and not the step sign is inferred ([pixel-transfer.md](../../software/opengl/pixel-transfer.md), "Overlapping copies") | established; overlapping copies in one buffer are NetBSD's `-1` step only, unknown for the X module |

Established (held IRIX 6.5.30 X graphics module `crm.so`, 1,861,396 bytes, SHA-256 `4d5bf5d105b6afbb94300385daebf2b72b84f4454190fc081652131c92615b7a`): its tiled-copy routines choose one of four traversal directions from the relative position of source and destination, so the order in which an overlapping copy visits pixels matters to the result.

The PROM's four cases: `ydst > ysrc` with `xdst > xsrc` uses right-to-left, bottom-to-top, first vertex the destination's lower right corner and source the pixel `(xe - xoff, ye - yoff)` that lies under it; `ydst > ysrc` with `xdst <= xsrc` uses left-to-right, bottom-to-top; the two `ydst <= ysrc` cases use top-to-bottom. A copy between a tile table and itself needs the walk rule; a copy between two different tables (A to B) does not.

### Thin line

| Step | Pixel pipeline line |
|---|---|
| Set-up | `BufMode.dst`; `DrawMode = 0x2f8`; `LogicOp = 3`; `ColorMask = 0xffffffff`; `Shade.fgColor` = colour |
| Per line | `Primitive = 0x01000020` (line, the width field `0x20` the shipped "zero width"); `Vertex.X[0] = (x0 << 16) \| y0`; `Vertex.X[1] = (x1 << 16) \| y1` committed at `+0x2074 \| 0x800`; the X module writes `0x01040020`, bit 18 set to skip the last pixel so that joined segments do not draw their shared end twice |
| Finish | `PixPipeFlush = 0`, poll idle |
| Dashes and stipples | `DrawMode` bit 19 (line stipple) plus `Stipple.mode` and `Stipple.pattern` before the commit; see form 2 of "Pushing host pixels to the screen" below |
| Sources | diagnostics `crmREDrawLine` and `crmREDrawPoint` (point: `Primitive = 0`, one vertex at `+0x2070 \| 0x800`), PROM `CrmTpDrawbitmap`, X module `crmLineSS`, `crmSegmentSS`, `crmPolyPoint` |
| Grade | established as shipped practice; inferred: the width field is in 1/64 pixel units divided by two, so `0x20` is one pixel (the `Vertex.GL` coordinates carry six fraction bits, `<< 6`, in [pixel-transfer.md](../../software/opengl/pixel-transfer.md); the specification gives the unit as "subpixel width / 2" and prints no subpixel size; NetBSD's header comment says half pixels, which would make `0x20` sixteen pixels wide, but no NetBSD code writes a width, so the comment is a guess) |

Unknown, and open for any claim that hardware lines match a software rasteriser: which pixels a line covers (the specification's point and line subsections are empty, [Primitives](#primitives) above), whether both end pixels are always drawn when bit 18 is clear (every shipped use is built on that), and what the width field does above `0x20`. Shipped code uses hardware lines for thin solid lines and dashes only, and the X module sends wide lines to its software path. A driver that needs pixel-exact lines draws them in software and uses the engine for fills and copies.

### Pushing host pixels to the screen

The engine has no host-addressable pixel port; a host push is either a transfer from host memory or a stipple fed row by row. There are three forms.

1. **Colour pixels from host memory, through a linear table.** Established (kernel `crime_load_linear_tlb`, libGLcore `crmDrawPixelsXfer`, the X module's `crmDrawImage`, [pixel-transfer.md](../../software/opengl/pixel-transfer.md)). Pin the host pages and load linear table A with up to 32 pages (128 KiB window), the first page an even one, each entry the page frame with bit 31 set, as one doubleword per two pages: even page in bits 63:32. Then: `BufMode.src` = linear A (`0x1000` for the buffer type) with the host buffer's pixel size and type; `BufMode.dst` the screen; `DrawMode` with the transfer bit (`0x2002f8` in the X module's `crmDrawImage`); `Primitive = 0x03020000`; `PixelXfer.src.xStep` = pixel size in bytes; `PixelXfer.src.yStep` = pitch minus the row's bytes plus one pixel, masked to 17 bits; the destination rectangle as the two X-mode vertices (one doubleword at `+0x2070`, the kernel's form); commit with the byte offset inside the window (low 17 bits) at `PixelXfer.src.addr \| 0x800`. A rectangle is split into chunks of whole rows of at most `0x20000` bytes, reloading the table per chunk. Finish with the flush and the idle poll before the pages are unpinned. Grade: established as shipped practice. The pixel word the engine reads from the window is the buffer's pixel type: 32-bit RGBA is `0xRRGGBBAA` and the alpha byte stays in the destination if the byte mask excludes it. The specification prints RGBA8 as `R G B A` from bit 31 down and gives no layout for pixel types RGB (1) or ABGR (3), so whether either matches a Windows `0x00RRGGBB` word is unknown. With RGBA the CPU first shifts each pixel left by 8; 8-bit indices and 5-5-5 pixels (bit 15 unused) need no conversion. Under the lane reading of [memory.md](memory.md#cpu-access-widths-and-a-little-endian-processor) a little-endian host buffer has its pixels permuted inside each doubleword, so the engine cannot read a mirror written with narrow stores; the push buffer is written as doublewords, which is the same work as the CPU storing straight into the tiles. That is inferred and decides whether this form is worth having on a little-endian host.
2. **One-bit images and glyphs, row by row through the stipple.** Established (PROM `CrmTpDrawbitmap`, NetBSD `crmfb_putchar`, X module `crmDrawMonoImage` and `crmDrawOpaqueMonoImage`). For each row: write `Stipple.pattern` (`+0x20c4`), then the line or rectangle primitive across the row (one pixel tall), commit at `Vertex.X[1] \| 0x800`. Set-up: `DrawMode` with line stipple (bit 19, the PROM's line) or polygon stipple (bit 18, NetBSD's rectangle) plus opaque stipple (bit 17) when the background is drawn; `Shade.fgColor`, and `Shade.bgColor` for the opaque case; `Stipple.mode = 0x001f0000` (maximum index 31, start index 0; the PROM's bitmaps of up to 16 pixels use maximum 31 and start index 16 with the row in bits 15:0). The pattern is 32 bits: a row of up to 32 pixels per primitive, wider rows in chunks of 16 or 32 (the PROM). The leftmost pixel is bit 31 for start index 0 and bit 15 for start index 16 in both writers, so the index counts down from bit 31 and the leftmost pixel is drawn first (established that two independent writers agree, inferred for the chip: the specification does not say). Grade: established as shipped practice.
3. **The CPU stores straight into the tiles.** Established (Linux `gbefb` draws into the mapped tiles with the generic frame-buffer routines; the PROM's `clearTile` zeroes a test tile): the tiles are ordinary memory, so any pixel can be written by the processor. The cache must be written back before the display sees it ([memory.md](memory.md#who-keeps-the-cpu-caches-coherent-with-rendering-and-display-writes)), and the processor must not read tile memory that the engine wrote without the invalidation and the idle poll. A little-endian processor stores doublewords as in [gbe.md](../gbe/gbe.md#tile-and-pixel-layout-by-depth-and-what-a-little-endian-processor-stores).

Unknown: the specification reserves primitive opcodes 4 to 255 ([spec] PDF 175), and the IRIX 6.5.7 stand-alone header names opcode 4 `flush` without any software in that tree or the 6.5.30 binaries issuing it; whether the chip accepts it is unknown (no shipped software or published source depends on it). Routes tried: the stand-alone library, the kernel source, `crm.so` and `crime.a` stores to `+0x2060`, the specification, NetBSD.

- Established (held IRIX 6.5.30 X graphics module `crm.so`, 1,861,396 bytes, SHA-256 `4d5bf5d105b6afbb94300385daebf2b72b84f4454190fc081652131c92615b7a`): the span routines draw a span as a horizontal line (Primitive bit 18 set so the final end-point pixel is skipped, line width field `0x20`) whose programmed right end vertex x is one past the last pixel to draw. For a span reaching the right edge of the 2048-pixel framebuffer the programmed right x is 2048 while the last pixel drawn is x = 2047, so a vertex x of 2048 occurs in shipped use; the 16-bit unsigned X-mode range ([spec] PDF 197) allows it. Points and polylines in the same module keep the drawable's destination BufMode and program the destination window offset (`+0x2058`) with the drawable origin, then clip with the screen masks. Rating: established.

## What is not here

Stipple wrap-around beyond the inferred rule above and the copy ordering rules for the X module's overlapping copies appear in no published source and no capture. They stay unknown here.

## Screen-mask and ClipMode order in the shipped writers

Read against `crm.so` and `crime.o` (6.5.30).

- Confirmed: the six-entry table at `crm.so` `0x5a2400` holds `0x0`, `0x21`, `0x63`, `0xe7`, `0x1ef`, `0x3ff`, and the pointer `crmSetSmask` loads (`gp - 0x724c`) reaches it at table base plus `0x140`, indexed by the mask count.
- Confirmed: `crmSetSmask` (`crm.so` `0x58a930`) stores one to five 64-bit masks, highest first, at `+0x2040`, `+0x2038`, `+0x2030`, `+0x2028` and `+0x2020`, falling through by count (count 1 writes `+0x2020` only), then the ClipMode word at `+0x2010`; each store has a twin at the start alias.
- Confirmed: `crimeValidateClip` (`crime.o` `0x21b0`) starts the ClipMode accumulator at `0x21` and ORs in `0x21 << i` per rectangle, stores the word at `0x23a4` and the masks at `+0x2020` to `+0x2040` in index order, with the rectangle's own bounds in each. The pairing (register `+0x2020 + 8i` with enable bit `5 + i` and inside-select bit `i`) holds in both writers.
- Grade: both writers are shipped software, so "established as what software writes" is right and the engine's behaviour stays inferred, as the page says. The union reading for inside-select masks is inferred from disjoint clip lists, which is sound. The specification's register map prints all five rows as "screen mask 0" (checked in the PDF text), which supports a labelling defect in the specification, not an engine fact.
- Checked: that libGLcore never writes ClipMode or a screen mask. A scan of the N32 disassembly for stores at these offsets finds 23, all into library memory: two in a texture-image repack routine and 21 in the map-evaluator work table. The base of each is traced in [opengl.md](../../software/opengl/opengl.md#window-and-context-set-up-before-the-first-gl-draw).
