<!-- generated from devices/re/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 eebab615071b1c7c12e22e3a832d1e2c783b8922dfcfa76ebbcedf02d99cba63 -->

# O2 CRIME rendering engine: interface buffer, linear TLBs and clip state

CRIME rendering engine interface buffer, translation tables, pixel pipeline registers and status. Also called the rendering engine, RE, the O2 drawing engine, the 2D and 3D engine inside CRIME, the interface buffer or FIFO and the pixel pipeline. Behaviour, the checklist and the cold read are on the unit page, devices/re/README.md. A reset value shown as unknown would be settled by a CRIME hardware description or a register read straight after reset.

Unit `re`, macro prefix `RE`.
Default source: published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| re | byte |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `ib_data` | 0x0 | rw | 64 | 64 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `ib_addr` | 0x200 | rw | 64 | 64 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `ib_ctl` | 0x400 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `ib_reset` | 0x408 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tlb_fb_a` | 0x1000 | rw | 64 | 64 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tlb_fb_b` | 0x1200 | rw | 64 | 64 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tlb_fb_c` | 0x1400 | rw | 64 | 64 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tlb_tex` | 0x1600 | rw | 64 | 28 | re | unknown | established | published CRIME 1.5 draft specification, PDF 164, Table 7-2 |
| `tlb_cid` | 0x16e0 | rw | 64 | 4 | re | unknown | established | published CRIME 1.5 draft specification, PDF 164, Table 7-2 |
| `tlb_lin_a` | 0x1700 | rw | 64 | 16 | re | unknown | established | published CRIME 1.5 draft specification, PDF 164, Table 7-2 |
| `tlb_lin_b` | 0x1780 | rw | 64 | 16 | re | unknown | established | published CRIME 1.5 draft specification, PDF 164, Table 7-2 |
| `bufmode_src` | 0x2000 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `bufmode_dst` | 0x2008 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `clipmode` | 0x2010 | rw | 32 |  | re | unknown | inferred | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `drawmode` | 0x2018 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `scrmask` | 0x2020 | rw | 64 | 5 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `scissor` | 0x2048 | rw | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `winoffset_src` | 0x2050 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `winoffset_dst` | 0x2058 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `primitive` | 0x2060 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `vertex_x` | 0x2070 | w | 32 | 3 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `vertex_gl` | 0x2080 | w | 32 | 6 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `xfer_src_addr` | 0x20a0 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `xfer_src_stride` | 0x20a4 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `xfer_src_xstep` | 0x20a8 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `xfer_src_ystep` | 0x20ac | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `xfer_dst_addr` | 0x20b0 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `xfer_dst_stride` | 0x20b4 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `stipple_mode` | 0x20c0 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `stipple_pattern` | 0x20c4 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `fg_color` | 0x20d0 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `bg_color` | 0x20d8 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_start` | 0x20e0 | w | 32 | 4 | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_drdx` | 0x20f0 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_dgdx` | 0x20f4 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_drdy` | 0x20f8 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_dgdy` | 0x20fc | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_dbdx` | 0x2100 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_dadx` | 0x2104 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_dbdy` | 0x2108 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `shade_dady` | 0x210c | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_mode` | 0x2110 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |
| `tex_format` | 0x2118 | rw | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, PDF 179, Table 7-14 |
| `tex_sqs` | 0x2120 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_tqs` | 0x2128 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_qs` | 0x2130 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_stflags` | 0x2134 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_dsqdx` | 0x2138 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_dsqdy` | 0x2140 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_dtqdx` | 0x2148 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_dtqdy` | 0x2150 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_dqdx` | 0x2158 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_dqdy` | 0x215c | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_border` | 0x2160 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `tex_envcolor` | 0x2168 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `fog_color` | 0x2170 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `fog_fs` | 0x2178 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `fog_dfdx` | 0x2180 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `fog_dfdy` | 0x2188 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `aa_line` | 0x2190 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `aa_cov` | 0x2194 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `alphatest` | 0x2198 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `blend_color` | 0x21a0 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `blend_func` | 0x21a8 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `logicop` | 0x21b0 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `colormask` | 0x21b8 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `depth_func` | 0x21c0 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `depth_zs` | 0x21c8 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `depth_dzdx` | 0x21d0 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings; libGLcore.so N32 b33ef449: rectangle spans (0x0d96b4d0, 0x0d96bb20, 0x0d96c570, 0x0d96c8d0) store the span's depth step times 64 and a zero dz/dy; other depth-tested rectangle writers store zero in both. |
| `depth_dzdy` | 0x21d8 | w | 64 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `stencil_mode` | 0x21e0 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `stencil_mask` | 0x21e8 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `pixpipe_null` | 0x21f0 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `pixpipe_flush` | 0x21f8 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `status` | 0x4000 | r | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `set_startptr` | 0x4008 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |

### Register `ib_data`

The interface buffer holds 64 queued writes. The specification's table
names 128 entries, but its address half sits 512 bytes above the data
half, which leaves room for 64 doublewords of data, and shipped software
walks a ring of 64 (RE_IB_ENTRIES). Each queued write has a data
doubleword and an address doubleword; the address half is decoded below.
The window shares its low offsets with the CRIME CPU-interface registers,
so the rendering engine registers live in their own address space.

Array of 64 registers, stride 8.

### Register `ib_addr`

The shipped IRIX kernel decodes the 64-bit interface-buffer address word in software: register index in bits 39:32, group in 42:40, lane in 44:43, and a marker in bit 45 that its decoder uses as the stop entry.

Array of 64 registers, stride 8.

### Register `ib_ctl`

The specification names this word's thresholds in its interface-buffer section.
Above the stall level, host writes stall for the stall count, given in 66 MHz
cycles. Above the interrupt level, the host receives an interrupt; it then
either polls the status register until the level falls or enables the
buffer-empty interrupt (established, [spec] PDF 185). The specification gives
no bit layout for these thresholds; the IRIX source names the four fields at the
bits below. The specification compares strictly: stall when the entries exceed
the stall level, interrupt when the level rises beyond the interrupt level
(established for the text, [spec] PDF 185 to 186). The shipped IRIX kernel writes the first value 0x0fefff0a (full 127, empty 63, stall 126, count 10), keeps count at 10 in every later control word, and chooses the thresholds by processor module: R10000-family and RM7000 modules get full 20, empty 0 and stall 19; the other R5000-class modules get full 48, empty 24 and stall 47. Shipped software also reads the word: the kernel's overflow handler loads it into its message, and the PROM loads it at two sites and tests bit 0 only (clear names the graphics record revision B, set revision C, and it picks between two timing-table entries); nothing in the PROM writes it. The specification's write-only classification is therefore not what the software assumes. The reset value is unknown, except that bit 0 reads 1 at probe time on every captured board: `gfxinfo` prints revision C on 56 of 56 real O2s, and the kernel derives the letter from this bit (established; see devices/crime/cpu-interface.md). That these reads exist is established from the shipped PROM image and kernel.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:21 | `full` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 20:14 | `empty` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 13:7 | `stall` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 6:0 | `count` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `ib_reset`

The published interface-buffer address map lists the data RAM, the address
RAM and the control word, and no register at the doubleword after the control
word (established, [spec] PDF 163-164, Table 7-1). The public NetBSD driver
does not access that doubleword either. IRIX source names a reset field here,
after the control word and one unused word (established). The effect of a
nonzero store is unknown. See software/kernel/reset.md. The shipped IRIX kernel writes zero here, waits 10 microseconds and rewrites the interface-buffer control word. Whether that control word is ib_ctl is inferred. The writers are the kernel's hardware initialisation, its error recovery, its early initialisation and the diagnostics, each a 32-bit store of zero. In the initialisation, the error recovery and the diagnostics the next engine write is the control word, after the 10 microsecond wait (in the error recovery the store sits in the delay slot of the wait call); the early initialisation follows it with the dual-channel probe and no control-word write. The kernel reloads the translation tables after the initialisation and not after the error recovery, so whether the write clears them is unknown; inferred: it empties the queue and returns the control word to its unprogrammed value.

### Register `tlb_fb_a`

The frame-buffer tables A, B and C each hold 64 doublewords, the texture
table 28 and the clip-ID table 4. Shipped software loads all of them with
64-bit stores. A frame-buffer, texture or clip-ID doubleword holds four
16-bit tile entries, tile column 0 in bits 63:48. The entry is the physical
address of a 64 KiB tile shifted right by 16 (the page number counted in
64 KiB units). The shipped kernel's texture loader sets the top bit of each entry,
while its frame-buffer and clip-ID loaders write the tile number
without it; the diagnostics and the public NetBSD driver set it on
frame-buffer entries. The top bit is inferred to be a valid bit (and
doubles as address bit 31 of the tile). The register index of tile (x, y) in a frame-buffer table is
y * 4 + x / 4. The linear tables further down use 32-bit entries.

Array of 64 registers, stride 8.

### Register `tlb_fb_b`

Array of 64 registers, stride 8.

### Register `tlb_fb_c`

Array of 64 registers, stride 8.

### Register `tlb_tex`

Texture translation entries name 64 KiB tiles (established, [spec] PDF 164, Table 7-2). NetBSD (07004b2a9dac23a1cdd33b76dc45b65be56c6f1f, sys/arch/sgimips/dev/crmfbreg.h:228-262) names this table CRIME_RE_TEX and selects it as a memory-transfer source or destination with buffer selector 3 (MTE_TLB_TEX); the header gives no sampler tile index or mip placement (established).

Array of 28 registers, stride 8.

### Register `tlb_cid`

Clip-ID translation entries name 64 KiB tiles (established, [spec] PDF 164, Table 7-2). The specification gives no entry layout. The one kernel loader packs four 16-bit tile numbers into each doubleword with entry 0 in bits 63:48, stores all four doublewords every time (entries past its count as zero), sets no flag bit in an entry, and writes zero to set_startptr last (established, shipped kernel, devices/re/clip-id.md). Whether the engine ignores or requires bit 15 for this table is unknown.

Array of 4 registers, stride 8.

### Register `tlb_lin_a`

Linear translation entries name 4 KiB pages, not 64 KiB tiles (established, [spec] PDF 164, Table 7-2).

Array of 16 registers, stride 8.

### Register `tlb_lin_b`

Linear translation entries name 4 KiB pages, not 64 KiB tiles (established, [spec] PDF 164, Table 7-2).

Array of 16 registers, stride 8.

### Register `bufmode_src`

The pixel pipeline group starts at the base of its own 4 KiB window. Sizes
and the read/write column are the specification's register table. The
specification lists the vertex and stepper registers as 32 or 64 bits and
shipped software writes adjacent 32-bit registers with one 64-bit store
(the GL vertex pair, for one). The transfer source stride is absent from
the specification's table; the public NetBSD driver writes it and no shipped
IRIX routine was found that does, so it is established. Registers marked w are
written only; the others read back. Global registers apply once the pipe
has drained, non-global ones per primitive ([spec] PDF 164).
Writing any pixel pipeline register with the start-alias bit set commits
the queued state as one primitive (the alias of each register is in the
start alias map, devices/re/interface-buffer.md#start-alias-map-of-the-pixel-pipeline). Writes after that commit do not change
the committed primitive, and committed primitives run in commit order, each
to completion (established, [spec] PDF 186, printed 7-30).

### Register `bufmode_dst`

### Register `clipmode`

The specification's table (established, [spec] PDF 173, Table 7-6) puts the
enable for screen mask 0 at bit 9 and for mask 4 at bit 5, with the
inside-select (scrMaskMode) for mask 0 at bit 4 and for mask 4 at bit 0, and
its register map labels all five screen mask registers "screen mask 0". Both
writers of the word in shipped software pair the registers the other way
round: screen mask register i (counting from the first) goes with enable
bit 5 + i and inside-select bit i, so one rectangle gives 0x21, two give
0x63, up to five giving 0x3ff (established as what software writes: the X
server's screen-mask routine and the kernel's clip validation). The engine is inferred to follow
the software, because the specification's order would make every
one-rectangle window test a stale mask. Bit 11 (clip-ID test) with bit 10 (map
select) is written as 0x800 for map 0 and 0xc00 for map 1 (and as 0x821 or
0xc21 by the kernel for a window with no rectangles but a plane,
established as software writes); the specification repeats the bit 11 text for
bit 10, so what the select does is inferred from the software drawing the
plane at +256 byte columns under bit 10 (devices/re/clip-id.md). The fields
below give the bit ranges only.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `clip_id_test` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 10 | `clip_id_map` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 9:5 | `enable` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 4:0 | `mode` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `drawmode`

With bit 21 (pixel transfer) set, the IRIX OpenGL library also leaves its fog, texture, alpha, blend, depth and stencil enables on for glDrawPixels and glCopyPixels, so it expects the transferred pixels to go through those stages (devices/re/refused-states.md#fog-texture-depth-and-stencil-on-pixel-transfers).

Point and rectangle primitives are always flat shaded, whatever the shade bit (16) says. Their colour is the foreground colour register alone (established, [spec] PDF 200, section 7.3.7.1). Triangles and lines are smooth shaded only when bit 16 is set.

The specification's table gives bit 8 as logic-op enable and bit 9 as dither
(established as what the table says, [spec] PDF 174, Table 7-7). The fields
below follow the IRIX headers, the shipped X module and library, and NetBSD,
which all put dither at bit 8 and logic op at bit 9. The two fields are inferred
for the chip: the X module sets bit 9 on every draw and never bit 8, and still
performs XOR through the LogicOp register, so bit 9 must be the logic-op enable
and the specification's table is a draft error. Evidence and routes are in
devices/re/refused-states.md#which-bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `no_conflict` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 22 | `gl` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 21 | `pixel_xfer` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 20 | `scissor` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 19 | `line_stipple` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 18 | `poly_stipple` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 17 | `opaque_stipple` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 16 | `shade` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15 | `texture` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 14 | `fog` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 13 | `coverage` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 12 | `aa_line` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 11 | `alpha_test` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 10 | `alpha_blend` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 9 | `logic_op` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 8 | `dither` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 7 | `bit_mask` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 6:3 | `byte_mask` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 2 | `depth_test` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 1 | `depth_mask` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 0 | `stencil` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `scrmask`

Screen mask n is one rectangle in framebuffer coordinates, not window
coordinates (established, [spec] PDF 176, Table 7-11). Its fields are the
same as the scissor's. The enable and inside-select bits are in ClipMode.
The register map labels all five rows "screen mask 0". The shipped software
pairs screen mask register i (counting from the first) with enable bit 5 + i
and inside-select bit i, loading a window's clip rectangles into consecutive
registers from the first (inferred for the engine, established as what software writes; see ClipMode).
Enabled inside-select masks combine as a union (inferred); how outside-select
masks combine is unknown, and no shipped software sets one. A CRIME hardware
description would settle it.

Array of 5 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:48 | `min_x` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 47:32 | `min_y` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 31:16 | `max_x` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `max_y` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `scissor`

Scissor rectangle in window coordinates. The minimum edges are inclusive and
the maximum edges exclusive. DrawMode bit 20 enables the test (established,
[spec] PDF 176, Table 7-10).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:48 | `min_x` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 47:32 | `min_y` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 31:16 | `max_x` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `max_y` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `winoffset_src`

Window-to-framebuffer offset for the read window (established, [spec] PDF 175
to 176, Table 7-9, the WinOffset format). The specification does not say
whether the two halves are signed. The kernel writes each half as the window
origin minus 4096 (see software/kernel/context.md), so the sign convention is
unknown; a CRIME hardware description would settle it.

The Y row's description in Table 7-9 repeats the X row's text. The field names
and bit positions give the split, X in bits 31:16 and Y in bits 15:0
(established, [spec] PDF 175 to 176, Table 7-9).

The register map has no renderer register in the one-word gap after this
register, or in the one-word gap between the drawing window-offset register and
the primitive register. The specification does not say what a read or a write
of either gap does (established, [spec] Table 7-3, PDF 165).

A 64-bit store to a window-offset register has no register in its other half.
Inferred: the upper word reaches the register
(devices/re/interface-buffer.md#access-widths-other-than-a-32-bit-store). The
constant-address scan records only 4-byte stores to both registers
(generated/inventory/mmio.jsonl), and the public NetBSD driver uses 32-bit
stores too.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `x` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `y` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `winoffset_dst`

Window-to-framebuffer offset for the drawing window (established, [spec] PDF
175 to 176, Table 7-9). The layout and the sign question are the same as for
the source offset (the read window's register). The store-width question in
that entry applies here too.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `x` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `y` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `primitive`

The specification gives line_width as the subpixel line width divided by two
(established, [spec] PDF 175, Table 7-8). Bits 23:19 are reserved in the
specification. DrawMode bit 19, which enables line stipple, is a separate
control and does not appear in the primitive word.

The unit of the line width is unknown. The specification's six-bit subpixel precision (established, [spec] PDF 159) is listed for OpenGL rasterization, not for X lines. The public NetBSD O2 framebuffer driver's register header calls the field half pixels (inferred, established). Which scale the X engine uses is unknown; a read-back of X lines of known width
on an O2, or a later specification revision, would settle it. See
devices/re/de-2d-drawing.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `op` | established | point=0, line=1, triangle=2, rect=3 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 18 | `line_skip_last` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 17:16 | `edge` | established | lr_bt=0, rl_bt=1, lr_tb=2, rl_tb=3 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `line_width` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `vertex_x`

In X mode the host gives each coordinate as a 16-bit unsigned value, in the range [0, 2^16) (established, [spec] PDF 197). The specification does not say how the two coordinates share a vertex word. The public NetBSD O2 framebuffer driver puts X in bits 31:16 and Y in bits 15:0 (inferred, established). See devices/re/de-2d-drawing.md. The shipped IRIX kernel writes the 16-bit X vertex form for a pixel DMA caller that is bound to the engine.

Array of 3 registers, stride 4.

### Register `vertex_gl`

Table 7-3 lists each GL vertex word as 32 bits, non-global and write-only, in 13.6 fixed point (established, [spec] PDF 166). The GL-mode text on PDF 197 instead gives 13.4 unsigned fixed point over [0, 2^13) (established). The feature list on PDF 159 gives 6-bit subpixel precision, which fits the 13.6 reading. The two engine descriptions conflict. Every shipped library and kernel writer
uses 13.6 holding the coordinate plus 4096 (established for the software,
devices/re/README.md). The chip's own reading is not shown by a hardware
source; a CRIME hardware description would settle it.

Start-alias stores (inferred, established, generated/inventory/mmio.jsonl). The scan records 32-bit stores through the start alias of the x and y words of Vertex.GL[0] and Vertex.GL[1]. It records 64-bit alias stores to Vertex.GL[0].x and Vertex.GL[1].x as well, and no alias store to any Vertex.GL[2] word. The 64-bit alias stores are not explained, so the alias width is unsettled.

Readback extents (inferred, established). The shipped GL readback routine writes inclusive pixel indices, not the half-open edges of the
scissor: the far x is the start x plus the programmed copy width minus one,
and the far y is the start y minus the chunk's row count plus one, each as
(index << 6) & 0x7ffff. A one-row chunk therefore writes equal y words and
still copies one row. Only driver writes show this. How the engine resolves a
fractional edge is unknown. See software/opengl/pixel-transfer.md.

Array of 6 registers, stride 4.

### Register `xfer_src_addr`

Readback source start (inferred, established). The shipped GL readback routine writes the integer part of the start x as the x component and the integer part of the start y as the y component, each masked to 11 bits. Whether that start y is the buffer height minus one minus the window y is unverified. The
equation that combines this packed start with SrcWinOffset is unknown. See
software/opengl/pixel-transfer.md. The shipped IRIX kernel names this word the pixel-transfer screen position, x in bits 26:16 and y in bits 10:0.

### Register `xfer_src_stride`

The specification's register table (Table 7-3, [spec] PDF 166) has no row at this offset. The public NetBSD framebuffer driver names it the transfer source stride and writes 1 to it for a linear 8-bit colour-index upload (established, public NetBSD `crmfb` driver, `crmfb_putchar_aa`; see software/opengl/pixel-transfer.md). No shipped IRIX routine was found that writes it. Its meaning in the engine is inferred from that one driver.

### Register `xfer_src_xstep`

### Register `xfer_src_ystep`

The shipped IRIX kernel writes it for an unbound caller as (zoom - 1) << 28 | (stride + pixel size - width).

### Register `xfer_dst_addr`

### Register `xfer_dst_stride`

Readback row-end increment (inferred, established). With S bytes per
pixel, a programmed copy width C and a scratch row pitch P that exceeds C * S,
the shipped GL readback routine writes S + (P - C * S); otherwise it writes S. The width C is the aligned width, not the requested width: the
routine adds pixels until the row is a multiple of eight bytes, so a
requested width of 15 at four bytes per pixel programs 16. See
software/opengl/pixel-transfer.md.

### Register `stipple_mode`

Stipple sequence state: the starting pattern index, the maximum pattern index,
the starting repeat count and the maximum repeat count (established, [spec]
PDF 177, Table 7-12). The specification's reserved range is 23:20, which
includes bit 20, the top bit of max_index. max_index is therefore inferred
(conflict). The specification does not say what follows max_index. The sequence
wraps, because shipped stippled lines rely on the pattern repeating
(established for the software), and it is inferred to wrap to index 0, not the
starting index. In line stipple each pattern bit holds for max_repeat + 1
pixels (established, measured on an O2 by another project). Unknown: the
repeat count at the wrap, and whether index and count carry to the next
primitive; two stippled lines with no mode write between them would show it
(devices/re/de-2d-drawing.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:24 | `index` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 20:16 | `max_index` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:8 | `repeat` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 7:0 | `max_repeat` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `stipple_pattern`

The specification gives the pattern as one 32-bit word (established, [spec] PDF 166, Table 7-3). It does not say which bit is drawn first or where a glyph row sits in the word. The public NetBSD O2 framebuffer driver places an 8-bit font row at bits 31:24 and a 16-bit row at bits 31:16 (inferred, established), so rows fill the high end of the word. In GL line stipple bit 31 is drawn first
(established, measured on an O2 by another project). For other primitives a
nonzero start index is inferred to count down from bit 31. See
devices/re/de-2d-drawing.md.

### Register `fg_color`

Flat-shaded colour for triangles and lines with DrawMode shade bit 16 clear, and for points and rectangles always. The engine assigns this one value to every fragment (established, [spec] PDF 200, section 7.3.7.1). Colour index flat shading loads an 8-bit index for 8-bit pixels and a 12-bit index for 16-bit and 32-bit pixels. RGBA flat shading loads an RGBA8 value whatever the pixel depth (established, [spec] PDF 200).

### Register `bg_color`

### Register `shade_start`

The R, G, B and A colour starts here, and the eight slope registers after them (Shade.drdx through Shade.dady), are 21-bit two's complement steppers in 9.12 form, with twelve fraction bits (established, [spec] PDF 200-201 and Table 16 on printed page 7-45). The specification does not say which 21 bits of the 32-bit word hold the value. Reading the low 21 bits is inferred; software/opengl/opengl.md notes that the upper bits of the starts are ignored (inferred). One unit is 4096 (twelve fraction bits), so 255.0 is the word 255 times 4096 (established, [spec] PDF 200-201). Colour arithmetic and its clamp are in devices/re/pixel-arithmetic.md.

Table 7-3 marks all twelve shading words as 32-bit, non-global and write-only (established, [spec] PDF 166-167).

Flat shading gives every fragment the foreground colour, so these words do not change flat triangle, line, point or rectangle output (established, [spec] PDF 200).

Each word also has a START alias, which sits 2048 bytes above it. The manual names the START offset without a value. The public NetBSD O2 framebuffer driver supplies 2048 (established, public NetBSD driver; [spec] PDF 186).

Array of 4 registers, stride 4.

### Register `shade_drdx`

### Register `shade_dgdx`

### Register `shade_drdy`

### Register `shade_dgdy`

### Register `shade_dbdx`

### Register `shade_dadx`

### Register `shade_dbdy`

### Register `shade_dady`

### Register `tex_mode`

Texture mode register, 32 bits (established, [spec] PDF 178-179, Table 7-13). Bits 31:25 are reserved. The fields below carry the table's bit ranges and names. Enumerated values are the table's own; encodings it marks reserved have no name here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `tiled` | established |  | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |  |
| 23:20 | `texel_type` | established | rgb=1, rgba=2, rgba4=4, alpha=5, intensity=6, luminance=7, luminance_alpha=8 | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 | The specification draws only the 16-bit A1_RGB5 and RGBA4, the 8-bit-pair LA8 and the 32-bit RGBA8 texels. The shipped library reads and writes the others as: alpha in bits 7:0 of a 16-bit texel (type 5), intensity (6) and luminance (7) in bits 15:8, luminance-alpha as LA8 (luminance high), and RGBA4 with red in 15:12 down to alpha in 3:0 (established for the library, inferred for the engine; devices/re/memory.md). The three non-colour 16-bit types are stored at depth 1 only. |
| 19:18 | `texel_depth` | established | bits16=1, bits32=2 | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 | The shipped OpenGL library treats these two bits as log2 of the bytes per texel. The in-tile byte offset of a subtiled texture does not depend on the depth (devices/re/memory.md). |
| 17:14 | `map_level` | established |  | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |  |
| 13:10 | `max_level` | established |  | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |  |
| 9:7 | `min_filter` | established | nearest=0, linear=1, nearest_mipmap_nearest=2, linear_mipmap_nearest=3, nearest_mipmap_linear=4, linear_mipmap_linear=5 | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |  |
| 6 | `mag_filter` | established | nearest=0, linear=1 | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |  |
| 5:4 | `wrap_s` | established | clamp=0, repeat=1, clamp_to_edge=2, clamp_to_border=3 | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |  |
| 3:2 | `wrap_t` | established | clamp=0, repeat=1, clamp_to_edge=2, clamp_to_border=3 | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |  |
| 1:0 | `func` | established | modulate=0, decal=1, blend=2, replace=3 | published CRIME 1.5 draft specification, PDF 178-179, Table 7-13 |  |

### Register `tex_format`

Texture format word, 64 bits (established, [spec] PDF 179, Table 7-14). Bits 63:48 are reserved. The table names six fields and their bit ranges but gives no description for any of them. The field notes give what the shipped library writes; that the shifts convert a divided coordinate to texels and the masks implement repeat is inferred (devices/re/pixel-arithmetic.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:44 | `u_shift` | established |  | published CRIME 1.5 draft specification, PDF 179, Table 7-14 | The shipped OpenGL library writes 10 minus log2 of the texture width here. |
| 43:40 | `v_shift` | established |  | published CRIME 1.5 draft specification, PDF 179, Table 7-14 | The shipped OpenGL library writes 10 minus log2 of the texture height here. |
| 39:36 | `u_wrap_shift` | established |  | published CRIME 1.5 draft specification, PDF 179, Table 7-14 | The shipped OpenGL library writes log2 of the texture width here. |
| 35:32 | `v_wrap_shift` | established |  | published CRIME 1.5 draft specification, PDF 179, Table 7-14 | The shipped OpenGL library writes log2 of the texture height here. |
| 31:16 | `u_index_mask` | established |  | published CRIME 1.5 draft specification, PDF 179, Table 7-14 | The shipped OpenGL library writes (1 << (log2 width + 4)) - 1 here. |
| 15:0 | `v_index_mask` | established |  | published CRIME 1.5 draft specification, PDF 179, Table 7-14 | The shipped OpenGL library writes (1 << (log2 height + 4)) - 1 here. |

### Register `tex_sqs`

The START alias of this 64-bit word is 2048 bytes above it (established, the NetBSD O2 framebuffer driver's register definitions, `CRIME_DE_START` 0x0800; the specification, PDF 186, names a START_OFFSET without giving its value). Its write width is unknown: the public manual gives no START width for the texture plane words, and the survey of shipped software records no 8-byte START store to any of the 64-bit texture plane words (unknown). A CRIME hardware description would settle it.

### Register `tex_tqs`

### Register `tex_qs`

The textured triangle set-up commits the primitive with a 4-byte write to this word's START alias, which is the last texture write it makes. It writes the other texture words at their ordinary addresses first (inferred, established: the `__glCrmFillTriangle` entry in software/opengl/libglcore.md, whose texture set-up stores the S and T numerators at their ordinary addresses and then this word through its START alias). The public manual does not say which register commits a textured primitive.

### Register `tex_stflags`

tex_stflags sits between tex_qs and tex_dsqdx and is absent from the
specification's register table, which skips from the one to the other.
Shipped software computes one flag per texture coordinate for each textured
triangle from range tests on the vertex values, writes the s flag in bit 0
and the t flag in bit 1 with a 32-bit store, and scales the start and slope
values of a flagged coordinate by 2^39 instead of 2^43. Inferred: a set
flag tells the engine that coordinate's stepper carries four fewer fraction
bits. The layout is established; that meaning is inferred. The driver adds
1.0 to the three vertex values of a coordinate whose wrap mode is not
repeat and flags it when the largest exceeds 7.0 or the smallest is below
-7.0; for repeat it first subtracts floor(min) - 1 and flags when the
largest then exceeds 15.0; a one-dimensional texture never flags t. It
writes the register before the stepper words (established, [binary]
libGLcore __glCrmFillSlowTriangle and the span writers, devices/re/memory.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `t_flag` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 0 | `s_flag` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `tex_dsqdx`

### Register `tex_dsqdy`

### Register `tex_dtqdx`

### Register `tex_dtqdy`

### Register `tex_dqdx`

### Register `tex_dqdy`

### Register `tex_border`

### Register `tex_envcolor`

Texture environment colour. The shipped library writes it, to both register windows, only when the texture environment mode is GL_BLEND, as the four environment floats (already 0 to 255) truncated and packed red in 31:24, green 23:16, blue 15:8 and alpha 7:0, the same packing as tex_border (established, shipped OpenGL library). The engine's BLEND equation is inferred to be OpenGL's; the specification gives none. Rounding and whether the colour is scaled by 255 or 256 are unknown (devices/re/memory.md).

### Register `fog_color`

The shipped IRIX library keeps three 8-bit colour components in bits 31:8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:8 | `rgb` | established |  | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | three 8-bit fog colour components |

### Register `fog_fs`

Initial fog blending factor. The register map gives it as 9.12 two's complement (established, [spec] PDF 169); the prose table on PDF 7-50 calls the same words 1.20 and the two disagree. The shipped library writes the factor (1.0 unfogged) times 255.0 times 4096.0, truncated, which is the 9.12 reading with 0 to 255 in the integer part (established, shipped OpenGL library, point and line routines). The untextured fogged line is parked at a start of 255 in the integer part with both slopes zero. On an O2 a fog ramp reads the factor as the stepper with its 12 fraction bits dropped, clamped to 0 to 255, and excludes a floored product (established, measured by another project). The rounding of the fog mix and the stepper width are unknown; a flat fragment of a middle colour fogged at factor 128 and 129 would settle the rounding (devices/re/pixel-arithmetic.md).

### Register `fog_dfdx`

Fog slope along x, 9.12 two's complement (established, [spec] PDF 169). The shipped library writes the factor difference over the major-axis length times 255.0 times 4096.0 here for an x-major line and zero for a y-major one (established, shipped OpenGL library).

### Register `fog_dfdy`

Fog slope along y, 9.12 two's complement (established, [spec] PDF 169). Written by the shipped library for a y-major line and zero for an x-major one (established, shipped OpenGL library).

### Register `aa_line`

Antialiasing applies only to point and line primitives and only to RGB(A) pixels. It acts on alpha after fogging and before the alpha test. For antialiased lines the specification assumes a line width of two (established, [spec] PDF 206, section 7.3.7.10). The coverage value is a 0.8 fixed-point number, computed from a 128 by 8 slope-and-distance table and a 128 by 4-bit endpoint table, both in ROM (established, [spec] PDF 206-207). The ROM contents are not published. Another project measured the slope-and-distance coverage on an O2; the table is in devices/re/pixel-arithmetic.md. The endpoint ROM is unknown, and reading back line ends on an O2 would settle it.
The register map gives this word as a 2.12 two's complement value for both the slope and the ideal minor coordinate (established, [spec] register map, PDF 169). The antialiasing register table on PDF 180 gives the same bit split but calls both halves 2.14 (established), and the prose on PDF 207 says 2.12. software/opengl/opengl.md reads both halves as 2.14, the precision the driver's arithmetic uses. The shipped library computes both as 2.14 (established for the software); what the chip decodes is unknown, and the minor-axis drift of a long line of known slope would settle it. The bit split below is the one PDF 180 and the driver reads share. The driver reduces the ideal minor coordinate modulo four pixels (inferred, software/opengl/opengl.md). The shipped IRIX library writes the minor-axis slope in bits 31:16 and the start position with 8 fraction bits in bits 15:0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `slope` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `ideal` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `aa_cov`

The register map gives this word as the start and end endpoint coverage values, each a 7-bit value (established, [spec] register map, PDF 169). The published text does not place them within the word. The split below is a software reading (inferred, software/opengl/opengl.md): the driver writes values from 1 to 64, which fit in 7 bits, with the start value in bits 15:8 and the end value in bits 7:0. Because each value is only 7 bits, the same layout also reads as start in bits 14:8 and end in bits 6:0, leaving bits 15 and 7 and everything above bit 16 unspecified; the two readings agree for every value the driver writes. Unknown: whether the hardware ignores or acts on bits 15 and 7; would be settled by a write with those bits set and a line draw.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `start` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 7:0 | `end` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `alphatest`

Alpha test function and reference. Bits 31:12 are reserved in the specification.
The test runs on fragment alpha after antialias coverage and only for RGB(A)
pixels, and it is enabled by DrawMode bit 11. A fragment whose comparison fails
is discarded.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `func` | established | never=0, less=1, equal=2, lequal=3, greater=4, notequal=5, gequal=6, always=7 | published CRIME 1.5 draft specification, PDF page 180 | Comparison function, codes 0 to 7 as in the enum. Codes 8 to 15 have no meaning in the specification's table; their behaviour is unknown, and a draw with each on an O2 would settle it. |
| 7:0 | `ref` | established |  | published CRIME 1.5 draft specification, PDF page 180 | 8-bit reference value that the fragment alpha is compared with. |

### Register `blend_color`

Blend constant colour, read and written as a 32-bit word (established, [spec] register map, PDF 169, which names it "blend RGBA constant color"). The constant-color and constant-alpha factor codes of Blend.func select it. The specification does not draw its per-byte layout. The shipped library packs the four clamped floats, each times 255.0 and truncated, as red in 31:24, green 23:16, blue 15:8 and alpha 7:0 (established, [binary] libGLcore __glCrmPassBlendColor); the engine's reading is inferred to match.

### Register `blend_func`

Blend equation and factors. The source factor table has a SRC_ALPHA_SATURATE row with no factor given, and the destination factor table has no such code (established absence, [spec] Tables 7-20 and 7-21, PDF 208-209). The specification's factor arithmetic therefore omits it. It also gives no clamp for ADD or SUBTRACT. Both are unknown here; an ADD of two channels of 0xc0 read back on an O2 would settle the ADD clamp (devices/re/pixel-arithmetic.md).
Bits 31:12 are reserved in the specification (PDF 180). The shipped library writes them from an uninitialised stack slot (established, [binary] libGLcore __glCrmPassBlendFunc, both ABIs), so only bits 11:0 are defined. That the chip ignores them is inferred, not stated by any source.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `op` | established | add=0, min=1, max=2, subtract=3, reverse_subtract=4 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 7:4 | `src` | established | zero=0, one=1, dst_color=2, one_minus_dst_color=3, src_alpha=4, one_minus_src_alpha=5, dst_alpha=6, one_minus_dst_alpha=7, constant_color=8, one_minus_constant_color=9, constant_alpha=10, one_minus_constant_alpha=11, src_alpha_saturate=12 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 3:0 | `dst` | established | zero=0, one=1, src_color=2, one_minus_src_color=3, src_alpha=4, one_minus_src_alpha=5, dst_alpha=6, one_minus_dst_alpha=7, constant_color=8, one_minus_constant_color=9, constant_alpha=10, one_minus_constant_alpha=11 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `logicop`

The register's own field table is empty in the specification (section 7.3.1.17). The sixteen bitwise operations are listed in Table 7-23 (established, [spec] PDF 210-211, section 7.3.7.14), and devices/re/pixel-arithmetic.md gives them. The operation acts on the source colour after dithering and the destination read from the frame buffer. The numeric code for each operation comes from the drivers, not the specification. The shipped IRIX library writes the GL logic operation code minus GL_CLEAR, a value in 0 to 15.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `code` | inferred | clear=0, and=1, and_reverse=2, copy=3, and_inverted=4, noop=5, xor=6, or=7, nor=8, equiv=9, invert=10, or_reverse=11, copy_inverted=12, or_inverted=13, nand=14, set=15 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `colormask`

A 1 in the mask updates the matching colour bit and a 0 leaves it unchanged. The
engine has no per-bit write, so it does a read-modify-write of the pixel
(established, [spec] PDF 211, section 7.3.7.15). The mask applies to colour-index
and RGB(A) pixels alike. Its use with DrawMode bit 7 is in devices/re/de-2d-drawing.md.

### Register `depth_func`

Depth comparison and clear-depth word. The specification omits the field
encoding: the register map names the register (PDF 169) and its field table is empty (established, [spec] PDF 182). The field layout below is inferred
from the words the shipped driver stores here. Bits 31:28 have no established
meaning.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:25 | `func` | inferred | never=0, less=1, equal=2, lequal=3, greater=4, notequal=5, gequal=6, always=7 | comparison names: published CRIME 1.5 draft specification, Table 7-25, PDF 213 | Depth comparison. The codes follow the GL order from NEVER (0) to ALWAYS (7). The driver writes the GL function minus GL_NEVER. Codes are established, not a measured chip encoding. |
| 24 | `tag_clear` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Lazy depth clear: the stencil byte holds a generation tag, and a pixel whose tag differs from the stencil reference is compared as if it held the clear depth in bits 23:0 (devices/re/pixel-arithmetic.md). Exact per-pixel rules are unknown; a hardware description of the tag mode would settle them. |
| 23:0 | `clear` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Clear depth in 24-bit depth-buffer units, computed by the driver from glClearDepth with truncation (devices/re/pixel-arithmetic.md). |

### Register `depth_zs`

Start depth of a triangle or depth span, a 25.12 two's complement value with
the fraction in the low 12 bits (established, [spec] PDF 169-170 and 212-213).
Written through its start alias, which commits the queued primitive.
The depth derivatives below use the same format.

### Register `depth_dzdx`

Depth step in x, 25.12 two's complement (established, [spec] PDF 169-170).
Written through its start alias, as for the start depth.

### Register `depth_dzdy`

Depth step in y, 25.12 two's complement (established, [spec] PDF 169-170).
Written through its start alias, as for the start depth.

### Register `stencil_mode`

Stencil test and update word. The specification leaves its field table empty
(established, [spec] PDF 182). The field positions below are inferred from the
words the shipped driver stores here. The six operation names are established
from [spec] Table 7-27 (PDF 214), but the specification's stencil section is
marked TBD. Its orientation of the comparison conflicts with the API and the
driver; see devices/re/pixel-arithmetic.md. Written through its start alias.
The driver builds the word as established (the shipped OpenGL library's stencil setter):
reference in 31:24, comparison mask in 23:16, comparison code in 14:12 (the
low three bits of the API function enum, bit 15 clear) and the three
operations in 11:8, 7:4 and 3:0; it writes only operation codes 0 to 5 and
comparison codes 0 to 7. The library's own software test takes LESS as the
masked reference below the masked stored value (API order), LEQUAL, GREATER
and GEQUAL likewise with the reference on the left, and its operation table
saturates increment and decrement; the driver sends both straight to the
engine. Readbacks from a real O2, published by another project, confirm operation
codes 0 to 5 and the reference-first operand order (established,
devices/re/pixel-arithmetic.md). Operation codes 6 to 15, comparison codes 8 to
15 and bit 15 are unknown; drawing with each and reading the stencil byte back
would settle them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `ref` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Stencil reference value, eight bits. |
| 23:16 | `value_mask` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Comparison mask, eight bits, from the API stencil mask. Whether the chip applies it to both operands as the API does is unknown (devices/re/pixel-arithmetic.md). |
| 15:12 | `func` | inferred | never=0, less=1, equal=2, lequal=3, greater=4, notequal=5, gequal=6, always=7 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Stencil comparison. Codes 0 to 7 follow the GL order as for the depth comparison. Established for the order of operands: code 1 (less) passes when the masked reference is below the masked stored value, 3 when it is at most, 4 when it is above and 6 when it is at least. The driver writes bit 15 clear. Codes 8 to 15 have no meaning in any source read here. |
| 11:8 | `fail_op` | inferred | keep=0, zero=1, replace=2, incr=3, decr=4, invert=5 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Stencil update when the stencil test fails. Codes 0 to 5 are the operations below; codes 6 to 15 have no meaning in any source read here (the shipped driver never writes them). Decrement keeps 0 on an O2 (established). That increment keeps the maximum is what the library expects (inferred for the chip); incrementing a stencil of 0xff would settle it. |
| 7:4 | `depth_fail_op` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Stencil update when the stencil test passes and the depth test fails. Same codes as fail_op. Which stored stencil operation the chip applies on a depth failure is not given by the specification (unknown). |
| 3:0 | `pass_op` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Stencil update when both tests pass. Same codes as fail_op. |

### Register `stencil_mask`

Stencil write mask. The driver writes either 0 or 0xff here on its depth path
(inferred). Only bits 7:0 are the mask; bits 31:8 have no established meaning.
Written through its start alias, as for the start depth.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `write_mask` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Stencil write mask, bits 7:0. The driver writes 0 or 0xff here (inferred). The per-bit rule the chip applies is unknown; the API rule is that a set bit permits the stencil update and a clear bit keeps the old bit. |

### Register `pixpipe_null`

The shipped IRIX kernel treats this null pixel-pipeline register as global.

### Register `pixpipe_flush`

The shipped IRIX library writes zero and then polls the idle bit.

### Register `status`

The status register is read with 32-bit loads. Shipped software polls the
combined idle bit (28), reads the interface-buffer fill level from bits
24:18 to count free slots (64 minus the level) and reads the start and write
pointers when saving queued writes on a context switch. The read pointer
(17:12) and the setup and pixel-pipe idle bits (27, 26) are taken from the
public NetBSD driver and no shipped software reads them. Bit 25 is the
memory transfer engine idle bit in the NetBSD driver; the OpenBSD driver
names the same bit ready and never reads it. The kernel's transfer-wait
routine tests bit 25, which fits an idle reading, so the position is
established. The IRIX source names it the memory transfer engine idle bit,
so the meaning is established too. The start field (5:0) is where the
entries not yet committed begin; its meaning is inferred. The specification's
register map lists the status registers as a user-space region, placed after
the MTE registers in the rendering block (established, [spec] PDF 162 and figure 7-3 on PDF 163).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `idle` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 27 | `setup_idle` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 26 | `pixpipe_idle` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 25 | `mte_idle` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 24:18 | `level` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 17:12 | `rd_ptr` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 11:6 | `wr_ptr` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 5:0 | `start` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `set_startptr`

set_startptr sits two doublewords above the status register. Shipped kernel
code stores zero to it with a 32-bit store at 18 sites and never reads it:
after bulk translation-table and register loads, after the clip words in
its clip validation, and after saving the outgoing client's queued writes on a
context switch. The user-mode library and the X server never write it, and
the kernel's own linear-table loads need no such store. The
register's position and its write-zero use are established. The name is the
one the IRIX source tree gives this offset: SET_STARTPTR_REG, the second word
of the status block in its CRIME register layout. The hardware's effect is
unknown. Inferred, weak: it moves the start field of the
status word to the write pointer, which the name fits. A model may accept the
write and change nothing observable (devices/re/interface-buffer.md).

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `BUFMODE` | 32 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `IBADDR_HI` | 32 | inferred | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `LINENT` | 32 | inferred | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `PIXEL_A1_RGB5` | 16 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `PIXEL_RG3_B2` | 8 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `PIXEL_RGBA8` | 32 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `SCRMASK_HI` | 32 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `SCRMASK_LO` | 32 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `TLBTILE` | 32 | inferred | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |

### Word `BUFMODE`

The buffer mode words (source and destination share one layout) pick the
buffer, its TLB and the pixel format. buf_type chooses tiled access
through a frame-buffer table or linear access through a linear table;
buf_depth is the word size in memory and pix_depth the pixel size, which
must not exceed it. ycrcb is valid in the source word only. Shipped
software writes the values in the vectors below; other bits are reserved
(one shipped swap path sets bit 30 as well). The specification's register
tables (established, [spec] PDF 171-172) mark bits 31:13 reserved and give
them no function. They also mark buf_type 3 and 6 and pix_type 4 to 14
reserved, and list only depth values 0 to 2 for buf_depth and pix_depth, so
value 3 of either depth field is not defined. Whether the hardware ignores
bits 31:13 on write or returns them on read is unknown; no shipped software
or published source depends on it. The public NetBSD framebuffer header
(`sys/arch/sgimips/dev/crmfbreg.h`, revision 1.16, commit
`07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`) defines matching low-field
values and no meaning for bit 31, so bit 31 is not a published second
double-pixel control or a workstation-revision identifier (established, absence).
When doublePix is set, doublePixSel says which half of the word is selected (established, [spec] PDF 171-172). The specification ([spec] Tables 7-4 and 7-5, PDF 171-172, and figure 7-5, PDF 188) does not say which value picks which half. Shipped software expects select 1 to be the high-order half (bits 31:16 of a 32-bit word) and select 0, or no doubling, the low-order half (established as software's expectation; binaries and addresses in this field's source and in refused-states.md, which half). Which half is displayed is set by the window's GBE BUF field, not by this word. A 12-bit index is in bits 11:0 of its 16-bit pixel. That the other half is preserved and that write masks apply to the pixel before it is placed are inferred; the chip is unmeasured.
The pixel figure (established, [spec] PDF 188, figure 7-5 in section 7.3.4.3) draws no 32-bit RGB layout. It shows CI8, CI12, RG3_B2, A1_RGB5 and RGBA8 only. For pix_type 1 at 32 bits, software uploading from a linear buffer expects the bytes unused, red, green, blue (inferred, [refused-states.md](refused-states.md#r7-output-formats)). The layout of such a pixel as a linear destination or in a tiled buffer is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12:10 | `buf_type` | established | fb_a=0, fb_b=1, fb_c=2, lin_a=4, lin_b=5 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 9:8 | `buf_depth` | established | bits8=0, bits16=1, bits32=2 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 7:4 | `pix_type` | established | ci=0, rgb=1, rgba=2, abgr=3, ycrcb=15 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 3:2 | `pix_depth` | established | bits8=0, bits16=1, bits32=2 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 1 | `double_pix` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 0 | `double_pix_sel` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings; select 1 = bits 31:16: IRIX 6.5.30 libGLcore.so N32 (sha256 b33ef449) 0x0d942264 and 0x0d944290-0x0d9443f8; crm.so (sha256 4d5bf5d1) 0x518dd0-0x518ed0; crime_retrace.o (sha256 1839b4af) 0x2188-0x2288 |  |

### Word `IBADDR_HI`

ib_addr holds the address half of each queued write. Software decodes its
upper 32 bits (IBADDR_HI, the word at the register's own address in
big-endian layout) as the register's doubleword index within its group, the
group, a byte lane code and one flag bit. IRIX source declares the lane code
as a 2-bit word-write mask and the flag as a start bit (established); which
mask bit is which word is inferred from the replay code. The index is address bits 10:3 and the group
is address bits 14:12 of the register; bit 11, the start alias, is the
address bit left out, so the flag is inferred to mark an entry written
through the start alias. Replay by software writes lane 3 as one
doubleword, lane 2 as the first (upper) data word at the register address,
lane 1 as the second data word four bytes higher, and treats lane 0 as an
error that writes nothing. The lower 32 bits are not decoded by any shipped
software read.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13 | `start_flag` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 12:11 | `lane` | established | none=0, word1=1, word0=2, dword=3 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 10:8 | `group` | established | interface=0, tlb=1, pixel_pipe=2, transfer=3 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 7:0 | `index` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Word `LINENT`

Each doubleword holds two 32-bit page entries, the even page in the upper
word and the odd page in the lower word. Software indexes a table with
address bits 16:13 and stores a page number with its top bit set, which is
inferred to be a valid bit. LINENT describes one such entry.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `valid` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 30:0 | `page` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Word `PIXEL_A1_RGB5`

16-bit RGB(A) colour pixel, named A1_RGB5 in the specification: alpha in bit 15, red in bits 14:10, green in bits 9:5 and blue in bits 4:0 (established, [spec] PDF 188, figure 5 in section 7.3.4.3). The NetBSD crmfb driver describes 16-bit raster operations as 5:5:5 with red at bit 11, green at 6 and blue at 1 (established, public driver). That places the fields differently. The shipped library's 16-bit clear packs alpha into bit 15, red into 14:10, green into 9:5 and blue into 4:0 (established: its four channel slots read as red, green, blue and alpha at the 32-bit packing above; devices/re/refused-states.md), which is the specification's layout. The NetBSD description is the outlier; whether the chip follows the library or NetBSD's header is inferred to be the library, since the specification agrees with it. Its pixel type and depth codes are rgba and bits16 in BUFMODE (inferred, on the same basis as RG3_B2).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `alpha` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 14:10 | `red` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 9:5 | `green` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 4:0 | `blue` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Word `PIXEL_RG3_B2`

8-bit RGB colour pixel, named RG3_B2 (332) in the specification: red in bits 7:5, green in bits 4:2 and blue in bits 1:0, with no alpha field (established, [spec] PDF 188, figure 7-5 in section 7.3.4.3). Its pixel type and depth codes are rgb and bits8 in BUFMODE (inferred: the figure gives the name and depth but does not print the codes).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:5 | `red` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 4:2 | `green` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 1:0 | `blue` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Word `PIXEL_RGBA8`

32-bit RGBA colour pixel, named RGBA8 in the specification (8888): red in bits 31:24, green in bits 23:16, blue in bits 15:8 and alpha in bits 7:0 (established, [spec] PDF 188, figure 5 in section 7.3.4.3). Its pixel type and depth codes are rgba and bits32 in BUFMODE (inferred, on the same basis as RG3_B2).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `red` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 23:16 | `green` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:8 | `blue` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 7:0 | `alpha` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Word `SCRMASK_HI`

Each screen mask is one clip rectangle; the end coordinates are exclusive.
The upper word (SCRMASK_HI, at the register's own address in big-endian
layout) holds the start corner and the lower word (SCRMASK_LO) the end
corner.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `x_start` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `y_start` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Word `SCRMASK_LO`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `x_end` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `y_end` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Word `TLBTILE`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `valid` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 14:0 | `page` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `GL_UNBOUND_BIAS` | 0x21000 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Bias the shipped IRIX kernel removes from coordinates for a caller that is not bound to the engine. |
| `GL_VERTEX_BIAS` | 0x1000 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Bias the shipped IRIX library applies to GL vertex halves in pixel DMA. |
| `IB_ENTRIES` | 0x40 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | shipped software walks the buffer as a ring of 64; the specification text says 128 |
| `LINEAR_WINDOW_MASK` | 0x1ffff | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Mask on the linear source address of a draw; the linear window is 128 KiB. |
| `LIN_TLB_MAX_PAGES` | 0x20 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Most pages a pinned user buffer may have when the shipped IRIX kernel loads it into a linear TLB. |
| `LIN_TLB_REGS` | 0x10 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | doublewords per linear table, two page entries each |
| `PRIM_RECT` | 0x3020000 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Primitive word for rectangles: depth clears and the X server's copies. |
| `PRIM_TRIANGLE` | 0x2000000 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Primitive word the shipped IRIX library writes for triangles; the edge number is ORed in at bit 16. |
| `RENDER_COUNT_INIT` | 0xa | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Count field value in every control word the kernel writes. |
| `RENDER_CTL_INIT` | 0xfefff0a | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | First value the shipped IRIX kernel writes to the interface-buffer control word: full 127, empty 63, stall 126, count 10. |
| `RENDER_R10K_EMPTY` | 0x0 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Empty threshold for R10000-family and RM7000 modules. |
| `RENDER_R10K_FULL` | 0x14 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Full threshold the kernel writes for R10000-family and RM7000 modules. |
| `RENDER_R10K_STALL` | 0x13 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Stall threshold for R10000-family and RM7000 modules. |
| `RENDER_R5K_EMPTY` | 0x18 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Empty threshold for the other R5000-class modules. |
| `RENDER_R5K_FULL` | 0x30 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Full threshold for the other R5000-class modules. |
| `RENDER_R5K_STALL` | 0x2f | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Stall threshold for the other R5000-class modules. |
| `START_ALIAS_BIT` | 0xb | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | address bit that selects the start alias of a register |
| `TEX_MAX_TEXELS` | 0x400 | inferred | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Largest texture dimension the format record leaves room for, from the coordinate scale. |
| `TEX_SUBTILE_CELL_BYTES` | 0x20 | inferred | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Cell size of a subtiled texture, from the shipped library's address stepping. |
| `TILE_PAGES` | 0x10 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Page frames in one 64 KiB tile. The kernel maps tile entry v as frames v << 4 through (v << 4) + 15. |
| `TLB_ENTRIES_PER_REG` | 0x4 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | four 16-bit tile entries in each frame-buffer, texture and clip-ID doubleword |
| `TLB_TILE_SHIFT` | 0x10 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | entry is the physical address >> 16 (64 KiB tiles) |
| `VTX_DEPTH_BASE` | 0x840000 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Integer vertex word for depth clears, (x + 0x21000) << 6, with bit 23 set; the same bias as triangles in bits 18:0 (the triangle form is a binary32 with exponent bits instead). Established, instruction-level read of the depth clear in opengl.md. |
| `VTX_STEP` | 0x40 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Scale applied to a coordinate before it is ORed into a vertex word. |
| `VTX_TRI_BASE` | 0x48040000 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Biased binary32 vertex word for triangles; each step adds 64 times the coordinate. |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `ib_ctl` | 0xfefff0a | vector | count=10, stall=126, empty=63, full=127 |
| `clipmode` | 0x21 | vector | mode=1, enable=1, clip_id_map=0, clip_id_test=0 |
| `clipmode` | 0x63 | vector | mode=3, enable=3 |
| `clipmode` | 0x3ff | vector | mode=31, enable=31 |
| `clipmode` | 0x821 | vector | mode=1, enable=1, clip_id_test=1 |
| `clipmode` | 0xc21 | vector | mode=1, enable=1, clip_id_test=1, clip_id_map=1 |
| `winoffset_src` | 0x10002 | vector | x=1, y=2 |
| `winoffset_dst` | 0x10002 | vector | x=1, y=2 |
| `primitive` | 0x3020000 | vector | op=3, line_skip_last=0, edge=2, line_width=0 |
| `stipple_mode` | 0x2050000 | vector | index=2, max_index=5, repeat=0, max_repeat=0 |
| `tex_mode` | 0x12800d7 | vector | tiled=1, texel_type=2, texel_depth=2, min_filter=1, mag_filter=1, wrap_s=1, wrap_t=1, func=3 |
| `tex_format` | 0xa32100ff0fff | vector | u_shift=10, v_shift=3, u_wrap_shift=2, v_wrap_shift=1, u_index_mask=255, v_index_mask=4095 |
| `aa_line` | 0x10002 | vector | slope=1, ideal=2 |
| `aa_cov` | 0x4040 | vector | start=64, end=64 |
| `BUFMODE` | 0x504 | vector | buf_type=1, buf_depth=1, pix_type=0, pix_depth=1, double_pix=0 |
| `IBADDR_HI` | 0x1a0a | example | index=10, group=2, lane=3, start_flag=0 |
| `LINENT` | 0x80000123 | vector | page=291, valid=1 |
| `PIXEL_RG3_B2` | 0xe3 | vector | red=7, green=0, blue=3 |
