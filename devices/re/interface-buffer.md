# Interface buffer: the register at +0x4008, the reset at +0x408, the status word and a full buffer

What shipped IRIX software expects from the rendering engine's host interface buffer: what its two odd registers do, how it reads the status word, and what the CPU is meant to see as the buffer fills. Register layout is in [registers.md](registers.md) (`ib_data`, `ib_addr`, `ib_ctl`, `ib_reset`, `status`, `set_startptr`); the save and restore code is in [../../software/kernel/context.md](../../software/kernel/context.md), the wait messages in [../../software/kernel/diagnostic-messages.md](../../software/kernel/diagnostic-messages.md), the initialisation order in [../../software/kernel/reset.md](../../software/kernel/reset.md).

Labels: **established**, **inferred** or **unknown** (routes tried listed). Tags: `[binary]` a shipped IRIX 6.5.30 O2 object read here (`crime.a` members, `kernel.o`, `crm.so`, `libGLcore.so`, `ip32prom.image`); `[public]` the CRIME 1.5 specification. Offsets of kernel routines are `.text` offsets in the named archive member.

## Answers

| Question | Answer | Label |
|---|---|---|
| What is `+0x4008` | A write-only word the kernel stores 0 to after bulk register and tile-table loads and after saving a client's queued writes. It must not lose earlier writes. The model-safe behaviour is to accept the write and change nothing observable | established (18 sites, none depends on any other effect), inferred (hardware mechanism) |
| Does it discard queued writes | No evidence supports dropping queued writes, and 12 sites contradict it | inferred, strong (the contradiction), unknown (the mechanism) |
| What `+0x408` clears | Not shown. Every writer stores 0, waits 10 microseconds and rewrites `+0x400`; the TLBs are reloaded afterwards only on the initialisation path | inferred |
| Idle word | Status bit 28 reads 1 when the engine is idle; the kernel also requires the level field, bits 24:18, to be 0; libGLcore requires only bit 28 | established |
| Level field | Bits 24:18, number of queued writes, 7 bits; the kernel treats 65 or more as an overflow | established |
| Full buffer, CPU view | Above the stall level the CPU's stores stall; above the interrupt level input 26 asserts and the kernel sleeps the writer; shipped software never lets the 64-entry ring fill | established (software), `[public]` (hardware text) |

## The ring and the status word

- `[binary]` The kernel treats the ring as 64 entries (`mte_fifo_wait` tests `64 - level >= n`; `crmSavePP` wraps its index at 64; `crmFindPP` wraps at 63 and 0). `[public]` The specification's table says 128 (Table 7-1, PDF 163-164); the data and address halves are 512 bytes apart, which fits 64 doublewords. Established for the software's view.

- `[binary]` Established (IRIX 6.5.30 renderer history-scan object): a boundary-free run of exactly 64 non-global entries is not a positive savable tail. The scan visits the whole ring and returns no tail at the original index, so retaining 64 cells does not show that this code preserves a fully wrapped tail.
- `[binary]` The status word `+0x4000` is read with 32-bit loads in every shipped use. Fields as software uses them: `level` bits 24:18, `rd_ptr` 17:12 (not read by shipped software), `wr_ptr` 11:6, `start` 5:0. `crmSavePP` (`crime.o` +0x2ff8) computes `(bits 11:6) - (bits 5:0)`, adds 64 if negative, and saves that many entries starting at index `bits 5:0`. Established. The entries are read from the ring RAM: the address half with a 64-bit load at `+0x200 + 8 i` (`crmSavePP`) or two 32-bit loads (`crmFindPP`), the data half as two 32-bit loads at `+8 i` and `+8 i + 4` (`crmSavePP`). A model that serves both reads must give both widths the same bytes. Established.
- `[binary]` Established, not re-read here: the backward scan of retired address history in the kernel's history-scan object (4,244 bytes, SHA-256 `761feae31d6f6d83da2f473ce6e24eb13f27dbd0a6d7d1d1be63d96b60bcf904`, held in the 228,420-byte kernel archive `bbea587ce476a475461f8d0147d651ffc4aec7d39e6da61d33435dc9650e182a`) is reported to start with two native 32-bit reads at `+0x3f8` and `+0x3fc`, the address half of slot 63. It can run even when the start and write fields are equal. These show how software decodes and orders the entries, not the physical entry wiring.
- `[binary]` Reads of `+0x400` exist in shipped code: `crimeFifoFullHandler` loads it into the argument of its `Cfifo Overflow` message (`crime.o` +0x344), and `ip32prom.image` loads it at image offsets `0x15894` (run-time `0x8100c594`, the timing choice) and `0x38c54` (`0x8102f954`, the routine that names the graphics record `SGI-CRM, Rev B` or `Rev C`). Both test only bit 0 of the result and nothing in the PROM stores to the offset: bit 0 clear gives revision B (flag byte 1) and set gives revision C (flag byte 2), and in the timing choice it picks one of two timing-table entries for each matched monitor-flag bit (the PROM page in the chips repository, section "Rendering-engine control word"). So the control word is readable on at least some paths although the specification lists it as write-only, and the PROM treats its bit 0 as a board-revision discriminator. Established that the loads exist and what they select; what bit 0 means in hardware is unknown (it is the lowest bit of the stall-cycle count field under the inferred layout below, and the kernel's first control word `0x0fefff0a` has it clear). Routes tried: the PROM routines read in full at the two sites, the kernel (reads it only in the overflow message), the specification (write-only). Established: `gfxinfo` on 56 of 56 real O2s prints `CRM revision C`, which the kernel computes as `'A'` plus the ID revision nibble (1) plus bit 0 of this word read at probe time ([the CRIME CPU-interface notes](../crime/cpu-interface.md#id-timer-and-access-widths)), and the PROM, which never writes the word, names the same boards revision C by the same bit. So bit 0 reads 1 on every captured board before the kernel's first control-word write (inferred for the timing: the probe precedes `crimeInitHW`). A model that returns zero here makes IRIX report revision B, which no capture shows. What a read returns after a write, and what bit 0 means in hardware, are unknown; a read of the word after the kernel's first write, on a board with a known `gfxinfo` line, would settle the first, and the CRIME hardware description the second.

What the specification leaves undefined for the status register:
The specification places the rendering status register set at `0x15004000` (PDF 163, printed 7-7), describes rendering registers as 32 or 64 bits (PDF 162, printed 7-6) and says software can poll the interface-buffer level in Status (PDF 185-186, printed 7-29 to 7-30). It does not define a Status reset word or any read effect. The rendering chapter calls its CRIME 1.1 description incomplete and only anticipates no change for CRIME 1.5 (PDF 157, printed 7-1). NetBSD `sys/arch/sgimips/dev/crmfbreg.h` lines 420-437 name Status at offset `0x4000` with the four idle bits at 28-25, buffer level 24-18, read pointer 17-12, write pointer 11-6 and buffer start 5-0, and `crmfb.c` lines 270-275 map the rendering base at `0x15000000` and lines 853-859 poll overall idle with a 32-bit read. NetBSD also reports a 64-entry buffer on one O2 where the manual describes 128 (`crmfbreg.h` lines 430-435); that report does not identify the chip revision. These show what the driver expects, not the reset state or read effects of any fitted chip.
Rating: established (NetBSD `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`); reset word and read effects unknown, would be settled by a status read of a freshly reset fitted part.

## Access widths other than a 32-bit store

This covers the pixel-pipeline and transfer-engine registers (`+0x2000` to `+0x3fff`), whose writes are queued in this buffer, and loads from the engine. No shipped software makes an 8- or 16-bit access to them: the constant-address scan ([mmio.jsonl](../../generated/inventory/mmio.jsonl)) has only 4- and 8-byte accesses, and the listings of the kernel graphics objects, the N32 libGLcore CRIME units and the X module have no byte, halfword or unaligned-word store at an engine offset.

- Misaligned `lh`, `lw`, `ld`, `sh`, `sw` and `sd` never reach CRIME: the processor takes an Address Error exception. Established (MIPS R10000 User's Manual 2.0, printed page 340, PDF 370). The processor can still send 1 to 8 byte requests (printed page 98, PDF 128), from byte, halfword and unaligned-word instructions.
- A queued write records which 32-bit halves of its doubleword were written, as a 2-bit mask, and has no byte mask. Established (IRIX source, the layout of the buffer's address half), matching the lane code software replays ([context.md](../../software/kernel/context.md#saving-and-replaying-uncommitted-writes)).
- 8- and 16-bit stores: unknown. The buffer cannot keep which bytes were written, so the engine does not merge them later (inferred); whether it takes the whole 32-bit half from the bus, drops the store or does something else is not shown. A CRIME hardware description, or a byte store to a readable register followed by a word load, would settle it.
- 64-bit stores: over two adjacent 32-bit registers they write both, the upper word to the lower offset, as in the GL vertex pairs and the antialias pair, whose start alias commits them ([opengl.md](../../software/opengl/opengl.md#store-widths-shipped-code-uses)). Established as shipped use. On a 32-bit register with no register in the other half (every transfer-engine register), the upper word reaches the register and the lower word goes nowhere. Inferred from the pair rule.
- Loads: 8-, 16- and 64-bit loads of a 32-bit register are unknown (no shipped software or published source makes one; the specification asks, with a question mark, whether these addresses take doubleword operations only, PDF 113). A load of a write-only register completes with data and no bus error (inferred: [spec] Table 5-1, PDF 93, answers every uncached read with data, and the control word, write-only in the specification, is read by the kernel and PROM). The value is unknown apart from bit 0 of the control word. A load of each write-only register after a known store would settle it.
- Writes being posted does not settle any of this. The R10000 gets no response to an uncached write, so no width can raise a bus error on a store ([CPU interface](../crime/cpu-interface.md#processor-requests-and-completion)), which says nothing about what the register receives.

## Commit model: one register write starts a command, no RAM command list

Asked as "is there a doorbell, and does the engine take its commands and data from RAM". Also searched as: command list, descriptor, DMA ring, START, kick.

- Established ([spec] PDF 186; [de-2d-drawing.md](de-2d-drawing.md#rules-that-apply-to-every-sequence); [mte.md](../mte/mte.md)): the trigger is a single 32-bit store to any register's offset plus `0x800` (the start alias). It commits one primitive, one transfer-engine operation or one pixel-pipe flush, with the registers as written. Later writes do not change it, and commits run in order. This holds for pixel-pipe drawing and for every memory-transfer-engine fill and copy.
- Established (the shipped writers in the same pages, and the kernel and library listings in [renderer-poll-sites.md](../../software/renderer-poll-sites.md#register-writes-between-a-render-command-and-the-read-of-its-result)): there is no RAM-resident command path. Every parameter, vertex, colour and the commit itself arrive as register stores into the interface buffer, a 64-entry ring inside the chip, not host memory. No shipped code builds a descriptor, a command list or a pointer-plus-length for the engine in RAM, and the kernel's "pixel DMA" ioctl is a loop of register writes (linear-table load, vertex pair, source or destination address through the start alias; see [pixel-transfer.md](../../software/opengl/pixel-transfer.md#kernel-pixel-dma)). The specification, as held, describes none either. Descriptor memory exists only for the separate video engine (VICE), which libGLcore reaches through `viceDrawPixels` and `viceReadPixels`, and for MACE DMA; neither is the rendering engine, so a doorbell-plus-descriptor pattern does not apply to CRIME's engine.
- Established (translation tables: [memory.md](memory.md); the kernel loads physical tile numbers and pinned page numbers): pixel data lives in host RAM and is read and written in place. Colour, depth and stencil are 64 KiB tiles in main memory named by the three frame-buffer translation groups, textures are read from tiles named by the texture table, and host images and kernel clears or copies go through the two linear tables of pinned pages. No staging copy is made. Inferred: the engine's own state (registers, interface buffer, translation tables) is on chip.
- State set by many writes before the commit: established that registers persist across commits, so a primitive uses whatever earlier writes left in every register it does not rewrite (the point routine in [refused-states.md](refused-states.md) leaves the texture slopes from the last primitive). Global registers (modes, clip, window offsets, tables, masks, flush) take effect only after all earlier work has been written out; non-global ones (vertices, primitive, source address, stipple) take effect as soon as the front of the pipeline is idle, so a mode write queued behind a commit never alters it. A client switch must save and replay the queued, uncommitted writes ([context.md](../../software/kernel/context.md#saving-and-replaying-uncommitted-writes)), which a one-shot RAM command list would not need.

## Start alias map of the pixel pipeline

Established ([spec] PDF 186; the public NetBSD O2 framebuffer driver's `CRIME_DE_START`, `0x800`): the host commits a primitive by making its last register write at that register's offset plus `0x800`. The specification gives no per-register list of aliases and names no register that has none, so the table below is the rule applied to every pixel-pipeline register of [registers.md](registers.md), not a list the manual prints. A register at offset `0x2xxx` is committed through `0x2xxx + 0x800`, which is `0x28xx` or `0x29xx` for this group (`0x2800` to `0x29fc`).

Which aliases shipped software writes is a smaller set and is recorded on the register entries: the vertex words, the transfer source address, the depth start and slope words, the stencil words and the null word are written through their alias by the shipped X module, kernel or library (established; see the register entries for the routines). The other aliases are not recorded as written by any shipped routine. Established ([spec] PDF 186, "its last register write"): the store through the alias is that register's own last write, so it supplies the register's value as well as committing. Unknown: whether the hardware commits on an alias store to every register in the table, including the registers the specification lists as global; the rule says it does and nothing contradicts it, no shipped software or published source depends on it. Routes tried: the specification (PDF 164 and 186), the NetBSD driver, and the writers cited on the register entries. The alias width is also unknown for the 64-bit words ([registers.md](registers.md#register-tex_sqs)).

| Register | Offset | START alias | Width |
|---|---|---|---|
| `bufmode_src` (BufMode.src) | `0x2000` | `0x2800` | 32 |
| `bufmode_dst` (BufMode.dst) | `0x2008` | `0x2808` | 32 |
| `clipmode` (ClipMode) | `0x2010` | `0x2810` | 32 |
| `drawmode` (DrawMode) | `0x2018` | `0x2818` | 32 |
| `scrmask` (ScrMask[0..4]) | `0x2020` to `0x2040` by 8 | `0x2820` to `0x2840` by 8 | 64 |
| `scissor` (Scissor) | `0x2048` | `0x2848` | 64 |
| `winoffset_src` (WinOffset.src) | `0x2050` | `0x2850` | 32 |
| `winoffset_dst` (WinOffset.dst) | `0x2058` | `0x2858` | 32 |
| `primitive` (Primitive) | `0x2060` | `0x2860` | 32 |
| `vertex_x` (Vertex.X[0..2]) | `0x2070` to `0x2078` by 4 | `0x2870` to `0x2878` by 4 | 32 |
| `vertex_gl` (Vertex.GL[0..2] x and y) | `0x2080` to `0x2094` by 4 | `0x2880` to `0x2894` by 4 | 32 |
| `xfer_src_addr` (PixelXfer.src.addr) | `0x20a0` | `0x28a0` | 32 |
| `xfer_src_stride` (source stride (NetBSD name; no manual row)) | `0x20a4` | `0x28a4` | 32 |
| `xfer_src_xstep` (PixelXfer.src.xStep) | `0x20a8` | `0x28a8` | 32 |
| `xfer_src_ystep` (PixelXfer.src.yStep) | `0x20ac` | `0x28ac` | 32 |
| `xfer_dst_addr` (PixelXfer.dst.linAddr) | `0x20b0` | `0x28b0` | 32 |
| `xfer_dst_stride` (PixelXfer.dst.linStride) | `0x20b4` | `0x28b4` | 32 |
| `stipple_mode` (Stipple.mode) | `0x20c0` | `0x28c0` | 32 |
| `stipple_pattern` (Stipple.pattern) | `0x20c4` | `0x28c4` | 32 |
| `fg_color` (Shade.fgColor) | `0x20d0` | `0x28d0` | 32 |
| `bg_color` (Shade.bgColor) | `0x20d8` | `0x28d8` | 32 |
| `shade_start` | `0x20e0` to `0x20ec` by 4 | `0x28e0` to `0x28ec` by 4 | 32 |
| `shade_drdx` | `0x20f0` | `0x28f0` | 32 |
| `shade_dgdx` | `0x20f4` | `0x28f4` | 32 |
| `shade_drdy` | `0x20f8` | `0x28f8` | 32 |
| `shade_dgdy` | `0x20fc` | `0x28fc` | 32 |
| `shade_dbdx` | `0x2100` | `0x2900` | 32 |
| `shade_dadx` | `0x2104` | `0x2904` | 32 |
| `shade_dbdy` | `0x2108` | `0x2908` | 32 |
| `shade_dady` | `0x210c` | `0x290c` | 32 |
| `tex_mode` | `0x2110` | `0x2910` | 32 |
| `tex_format` | `0x2118` | `0x2918` | 64 |
| `tex_sqs` | `0x2120` | `0x2920` | 64 |
| `tex_tqs` | `0x2128` | `0x2928` | 64 |
| `tex_qs` | `0x2130` | `0x2930` | 32 |
| `tex_stflags` | `0x2134` | `0x2934` | 32 |
| `tex_dsqdx` | `0x2138` | `0x2938` | 64 |
| `tex_dsqdy` | `0x2140` | `0x2940` | 64 |
| `tex_dtqdx` | `0x2148` | `0x2948` | 64 |
| `tex_dtqdy` | `0x2150` | `0x2950` | 64 |
| `tex_dqdx` | `0x2158` | `0x2958` | 32 |
| `tex_dqdy` | `0x215c` | `0x295c` | 32 |
| `tex_border` | `0x2160` | `0x2960` | 32 |
| `tex_envcolor` | `0x2168` | `0x2968` | 32 |
| `fog_color` | `0x2170` | `0x2970` | 32 |
| `fog_fs` | `0x2178` | `0x2978` | 32 |
| `fog_dfdx` | `0x2180` | `0x2980` | 32 |
| `fog_dfdy` | `0x2188` | `0x2988` | 32 |
| `aa_line` | `0x2190` | `0x2990` | 32 |
| `aa_cov` | `0x2194` | `0x2994` | 32 |
| `alphatest` | `0x2198` | `0x2998` | 32 |
| `blend_color` | `0x21a0` | `0x29a0` | 32 |
| `blend_func` | `0x21a8` | `0x29a8` | 32 |
| `logicop` | `0x21b0` | `0x29b0` | 32 |
| `colormask` | `0x21b8` | `0x29b8` | 32 |
| `depth_func` | `0x21c0` | `0x29c0` | 32 |
| `depth_zs` | `0x21c8` | `0x29c8` | 64 |
| `depth_dzdx` | `0x21d0` | `0x29d0` | 64 |
| `depth_dzdy` | `0x21d8` | `0x29d8` | 64 |
| `stencil_mode` | `0x21e0` | `0x29e0` | 32 |
| `stencil_mask` | `0x21e8` | `0x29e8` | 32 |
| `pixpipe_null` | `0x21f0` | `0x29f0` | 32 |
| `pixpipe_flush` | `0x21f8` | `0x29f8` | 32 |

## The register at +0x4008

- `[binary]` Every store to `+0x4008` in the held kernel is a 32-bit store of zero: 18 sites, listed with what precedes each. `crimeInitHW` (`crime_init.o`): four times, after each batch of eight frame-buffer TLB indices (preceded by `crmFifoWait` for room), after the linear TLB clear and after the texture TLB clear. `crmLoadTlbABC` (`crime_tiles.o`): twice, after loading the frame-buffer tables. `crmValidateDrawable`: twice, once after its table loads and once after `crmLoadTexTlb`. `crmLoadCidTlb`: once, after the clip-ID table ([clip-id.md](clip-id.md)). `crime_load_linear_tlb`: twice, after the linear table. `crimePixelDma` (`crime_dma.o`): once, after it rewrites ClipMode. `crimeValidateClip` (`crime.o`): once, after storing ClipMode, the screen masks and the window offsets and before replaying the client's saved writes. `crimePcxSwap`: twice, once before `crmIdleWait` and once after loading the incoming client's global and non-global registers from its shadow. `crmSavePP`: once, after it has copied the queued entries out. `crimeRestore`: once, after the linear tables are restored and before saved writes are replayed. `crimePrivate`: once, after `crmLoadTexTlb`. Established, each site read.
- `[binary]` In 12 of the 18 sites the stores just before it are tile-table or register loads the kernel needs in effect (`crmLoadTlbABC`, `crmValidateDrawable`, `crmLoadCidTlb`, `crime_load_linear_tlb`, `crimePixelDma`, `crimeValidateClip`, the second `crimePcxSwap` site, `crimeRestore`, `crimePrivate`). The four `crimeInitHW` sites follow table clears, which are moot only if the tables already reset to zero (unknown). The remaining two are in the save path (`crmSavePP` and the first `crimePcxSwap` site, which follows it). A write that dropped queued entries would remove the table loads and register restores that precede the twelve, so the kernel would not work. Inferred, strong: a contradiction of any reading in which the write discards writes already made.
- `[binary]` Writes also take effect without it: `mte_set_tlb` and `mte_copy` (`kernel.o`) load the linear tables and start copies with no store to `+0x4008` at all. Established (no store to the offset anywhere in `kernel.o`). So a register write needs neither this store nor any other to be applied, and the register is not a commit.
- `[binary]` Whatever the hardware does, the saved-entries bookkeeping explains where the kernel wants it. `crmSavePP` and `crmFindPP` treat the entries between the status `start` and `wr_ptr` fields as the client's not-yet-committed writes. Writing the register after a bulk load by the kernel itself, or right after the save, keeps the kernel's own writes from being counted as the next client's pending state, and in `crimePcxSwap` it precedes the wait for the level to reach zero. Inferred: the write moves the `start` field to the write pointer. This fits all 18 sites and is not shown by any one of them.
- `[public]` No public source read for this page names the register (the specification's address map has no entry at the offset; NetBSD was not re-read here). The user-mode libraries and the X module never write it ([opengl.md](../../software/opengl/opengl.md): libGLcore; `crm.so` has no store to the offset). Established as absences.
- Model-safe behaviour: accept the 32-bit write, apply earlier register writes as usual, and if the model keeps queue pointers set `start` to the write pointer. A model that applies every register write immediately can treat the write as having no effect. With that model the kernel's save path finds `start` equal to `wr_ptr` and level 0, calls `crmFindPP`, and `crmFindPP` reads ring entry 63; a zeroed ring entry reads as a write to an offset below `0x2000`, which it treats as a stop (global register write), so it returns "nothing to save". Established by tracing the routine against a zeroed ring.
- Unknown: the hardware's own effect on the queue pointers (whether `start` follows the write pointer, the read pointer, or nothing) and whether reading the register returns anything. No shipped software reads it. Routes tried: all 18 sites, the diagnostics ([reset.md](../../software/kernel/reset.md)), the specification (silent), NetBSD, the PROM (no store with this offset: its engine accesses are the two loads of `+0x400` above). A hardware read is not needed to settle what a guest does.

The public NetBSD O2 framebuffer driver (revision 07004b2a9dac23a1cdd33b76dc45b65be56c6f1f, `sys/arch/sgimips/dev/crmfbreg.h` and `crmfb.c`) defines no offset `+0x400`, `+0x408` or `+0x4008`; its only interface-buffer-related definitions are the status word at `+0x4000` (CRIME_DE_STATUS) and its fields. Verified by grepping both files. So neither the control word nor the two odd registers has a public driver user. Rating: established (absence in the named files).

## The reset at +0x408

- `[binary]` The writers of `+0x408` are `crimeInitHW`, `crimeError`, `crime_earlyinit` (`crime.o`) and the diagnostics ([reset.md](../../software/kernel/reset.md)), each a 32-bit store of 0. In `crimeInitHW`, `crimeError` and the diagnostics the write comes first, a delay of 10 microseconds follows (in `crimeError` the store sits in the delay slot of the `us_delay(10)` call), and the next engine write is the interface-buffer control word. In `crime_earlyinit` the store comes straight after the display back end is probed and stopped and is followed by the dual-channel probe, with no wait and no control-word write nearby; `crimeInitHW` runs later and programs the control word. Established.

- `[binary]` Established (IRIX 6.5.30 objects): the `+0x408` zero stores sit at offset `0x54` in the renderer initialization routine, and at offsets `0x3a0` (early initialization) and `0x2c` (error recovery) in the renderer context object.
- `[binary]` After `crimeInitHW` the TLBs are cleared and reloaded, so nothing shows what the reset does to them. After `crimeError` they are not touched: `crimeError` ends after rewriting `+0x400`, the callers (`crmSavePP`, `crimePcxSwap`, `crimeEmptyWaitTimeout`) return, and the next drawable validation reloads a frame-buffer table only when the drawable's incarnation counter differs from the loaded one, which nothing in `crimeError` changes ([memory.md](memory.md)). Inferred: a reset that cleared the TLBs would leave the screen unrenderable after a timeout, so the reset leaves TLB contents alone or the recovery is incomplete. Weak.
- Inferred, strengthened by one fact: the reset returns the control word to its unprogrammed value, since the three writers that wait reprogram it at once, and it empties the queue, since `crimeError` is the recovery from a queue that will not drain and it does nothing else to the queue. The new fact is `crimeError`'s ordering: reset, 10 microsecond wait, control word, no wait for idle. Unknown: whether the pixel pipeline, the transfer engine registers or the pointers in the status word change. Routes tried: all writers, their following writes, the specification, NetBSD, PROM (no store), MAME. Nothing shipped reads a register before writing it after the reset.
- Model-safe behaviour: on a write, empty the queue (pointers and level to 0, ring RAM to zero), set the control word to its reset value (unknown: the first shipped value is the all-thresholds-off word `0x0fefff0a`, which software writes immediately after), and leave the TLBs and pixel-pipeline registers as they are.

What would settle the role of `+0x408`: queue several primitives with a high stall level, write 0 to `+0x408`, then read the engine status word at `+0x4000` (fill level bits 24:18) and compare the drawn frame; repeat after a tile-table write to see whether the tables survive, and read `+0x400` back before and after to see whether the control word returns to its unprogrammed value. Rating: unknown (a proposed discriminating test; no result exists).

Besides the kernel writers, the IRIX diagnostic `ide.IP32` also writes zero to `+0x408`, and no shipped IRIX object reads `+0x408` or writes a non-zero value to it. `gfxinit` holds no constant `0x408` store; whether it builds the address another way, as `ide.IP32` does, was not checked and is unknown. Rating: established (disassembly of the held IRIX 6.5.30 objects).

Public sources with no use of the interface-buffer control or `+0x408`: the NetBSD O2 framebuffer driver (revision 07004b2a9dac23a1cdd33b76dc45b65be56c6f1f; verified, it defines only the status word at `+0x4000`); Linux `drivers/video/fbdev/gbefb.c` and `arch/mips/include/asm/ip32/crime.h` (revision db2ddb87143519e20a95aa36c60b36107b736a58; GBE and system registers only, not this block). Rating: established (absence).

## Nonzero writes to +0x408 and +0x4008

IRIX source names `+0x408` as a reset field of the interface-buffer block and `+0x4008` as a set-start-pointer register, and gives neither a value or a field layout. Established (IRIX source). Every writer found stores 0 to both. What a nonzero store does, at either offset, is unknown: ignored, treated like zero, or (for `+0x4008`) loaded into the status `start` field are all open. No shipped software or published source depends on it. Routes tried: the writers listed above, the IRIX source definitions and their users, and the specification, which lists neither register. A CRIME hardware description would settle it, as would a nonzero store followed by a status read.

## The status idle word and the level field

- `[binary]` Readers of the status word and what each requires, all 32-bit loads:
  - `crmIdleWait` (`crime.o` +0x2dbc): polls every microsecond until bit 28 is set **and** bits 24:18 are 0, giving up after the passed number of microseconds and returning 1 (callers: `0xf4240` in `crimePcxSwap`, `0x1000` in `crimeInitHW`, `0x7a120` in `crimePixelDma`). Established.
  - `crmFifoWait`, `mte_fifo_wait`: level only. `mte_fifo_wait` needs `64 - level >= n`. `crmFifoWait` needs level at or below a target held in a kernel word minus `n`; the poll is capped at 100 microseconds before it sleeps on input 25 (messages: [diagnostic-messages.md](../../software/kernel/diagnostic-messages.md)). Established.
  - `crimeFifoFullHandler`: reads input 26's bit in the CRIME interrupt status (`0x14000010` bit 26) then the level field and loops up to 100 microseconds until the level is below the full threshold in the kernel's copy of the control word. Established.
  - libGLcore `__glCrmFlushAndConfirm`: writes 0 to `+0x21f8` then loops, with no limit, until status bit 28 is 1. `crm_pick` does the same before it writes `+0x21f0` when that write would clear bit 0. Established. The X module reads no status word.
  - Bits 27 and 26 are not read by shipped software; bit 25 is tested by `mte_spin`, which can never take effect (the test is compiled to a constant). Established. [reset.md](../../software/kernel/reset.md) has the details.
- Model-safe behaviour: bit 28 reads 1 whenever the model has no work in flight and the queue is empty, and reads 1 with level 0 at reset. A model that runs primitives to completion at the commit write and reports idle at once satisfies every poll above, but it must set bit 28 before libGLcore's unbounded loop and before `crmIdleWait`'s timeout (1 microsecond per step). Bits 27:25 should read as idle (1) when idle. Inferred for the bit meanings below 28, established for bit 28.
- `[binary]` The kernel regards a level of 65 or more as overflow (message `Cfifo Overflow! Current level at %d (ctl 0x%x)` printed with `level - 1`), so the field can read above 64 if the ring is overrun. What the ring contents are then is unknown.

- Established (CRIME 1.5 specification, revision 0.3, PDF 162-163, Figure 7-3): the rendering-engine address space is five 4 KiB sets from base `0x15000000`: interface buffer registers at `+0x0` and TLB registers at `+0x1000`, both marked kernel space; pixel-pipe registers at `+0x2000`, MTE registers at `+0x3000` and the status registers at `+0x4000`, all marked user space. The status bank is therefore one 4 KiB window (`+0x4000` to `+0x4fff`) in which the specification defines no register other than the status word at `+0x4000`, and none at `+0x4008`.
- Established (same document, PDF 157, section 7.1): the chapter's overview says it is "to be updated to more completely describe the CRIME 1.1 Rendering Engine functionality" and that no changes to the rendering engine are anticipated for 1.5. The rendering chapter is a draft, so a register or field it omits is not evidence the hardware lacks it.
- Established (public NetBSD `sys/arch/sgimips/dev/crmfbreg.h` lines 420 to 441, revision `07004b2a9dac23a1cdd33b76dc45b65be56c6f1f`): the driver names the word at `+0x4000` with idle bits 28 (all idle), 27 (setup idle), 26 (pixel-pipe idle), 25 (MTE idle), level bits 24:18, read pointer 17:12, write pointer 11:6 and buffer start 5:0. Its `crmfb_make_room` (`crmfb.c` lines 885 to 907) reads the word with a 32-bit load and counts free slots as `60 - level`; a comment on `CRIME_DE_LEVEL_MAX` (`0x3f`) says the manual claims a 128-deep pipeline but "in reality it seems to be 64, at least on my O2", possibly 128 on later boards. Rating: established; the 64 against 128 remark is the driver author's unverified observation, which supports the 64-entry ring that the shipped kernel assumes.
- Established (public OpenBSD SGI revision `2df91d80c104636deeef8124252ddd5951b55fbf`, `sys/arch/sgi/dev/gbereg.h` lines 178 to 181 and `gbe.c` lines 827 to 838): the driver names the word `RE_PP_STATUS` at `+0x4000`, defines bit 28 as idle and bit 25 as "ready", and waits for idle by reading the word with a 32-bit load every microsecond, giving up after 100000 reads.

- Unknown: whether any register other than the status word and `+0x4008` exists in `+0x4000` to `+0x4fff`, and what a read or write of the unassigned words does. No published or shipped source depends on it. Routes tried: the specification (PDF 162 to 164, 170, 184 to 186: only the status word is drawn, the pixel-pipe flush is at `+0x21f8` and the MTE flush at `+0x3078`, neither in this bank), NetBSD `crmfbreg.h` and `crmfb.c`, OpenBSD `gbereg.h` and `gbe.c`, Linux `drivers/video/fbdev/gbefb.c` and `arch/mips/include/asm/ip32/crime.h` (none defines a status-bank control, interrupt control or `+0x4008`); no further software route. Would be settled by a manufacturer description of the status block.

## What a CPU sees when the buffer fills

- `[public]` Above the control word's stall level, the host interface stalls CPU writes to the engine for the stall cycle count, in 66 MHz cycles; above the interrupt level an interrupt is raised, which the handler either clears by polling the level or by enabling the empty interrupt (PDF 185 to 186). The specification gives no bit positions for these fields.
- `[binary]` The kernel's four threshold words build the control word as `count | stall << 7 | empty << 14 | full << 21` (`crimeError` shows the shifts in one place, `crimeInitHW` writes the same layout; 7-bit fields). First value `0x0fefff0a` (full 127, empty 63, stall 126, count 10): no stall or interrupt can occur below a level of 126. Then, by CPU module, full 20, empty 0, stall 19 (R10000 family and RM7000) or full 48, empty 24, stall 47 (R5000 class). Established. Reading full as the interrupt level and stall as the stall level, count as the stall cycle count (10 cycles of 66 MHz), fits the specification's three names; that mapping is inferred, as the specification gives no layout.
- `[binary]` Hence, on that mapping, the host interface stalls writes for 10 cycles of 66 MHz when the level is above 19 (or 47) and the full interrupt (input 26) asserts at 20 (or 48); `crimeFifoFullHandler` raises the full threshold to `level + 1` so the interrupt does not stay asserted, sleeps the writing thread, sets the empty threshold from `crmFifoWait`'s target when a waiter exists, and restores the full threshold in `crimeFifoEmptyHandler` (input 25). Established from the handlers' stores; the stall cycle semantics are the specification's.
- `[binary]` libGLcore and the X module never read the level. They write at full speed and rely on the stall; neither contains code that retries a store. Established ([opengl.md](../../software/opengl/opengl.md)). So the CPU-visible effect of fullness in a stock run is bus stall time and, above the interrupt level, scheduling delay. No bus error, dropped write or special read value appears in any shipped path.
- Model-safe behaviour for a model with no queue timing: never stall, never raise input 26, report level 0, and leave the interrupt inputs 25 to 27 deasserted. With an instantaneous model the kernel never waits. A model that does keep a queue must give a reader of the status word a level at or below 64 and may delay stores. If it raises input 26, `crimeFifoFullHandler` checks the interrupt bit and the level and counts the interrupt as spurious when the bit is clear.
- Unknown: the hardware's behaviour when the ring overruns (entries lost, stored over, or stores stalled indefinitely). Routes tried: the kernel's overflow message (names the condition, does not describe the data), libGLcore and X module (never reach it), the specification (silent). No shipped software depends on it.

## Checks against the shipped code

Read against the 6.5.30 kernel objects and `ip32prom.image`.

- Confirmed: 18 stores of 32-bit zero to `+0x4008` in `crime.a` (`crime.o` 6, `crime_init.o` 4, `crime_tiles.o` 5, `crime_dma.o` 3) and none in `kernel.o`; `crimeValidateClip` stores it after ClipMode, the five screen masks and the two window words (`0x23e4`, in the delay slot of the branch that follows); `crmLoadCidTlb` stores it last. Stores of zero to `+0x408`: `crime.o` at `0x5204` and `0x5800`, `crime_init.o` at `0xbe4`, none in `kernel.o`.
- Confirmed: `crmIdleWait` (`crime.o` `0x2dbc`) polls until status bit 28 is set and bits 24:18 are 0, with `us_delay(1)` between polls; `crmSavePP` (`0x2ff8`) takes `wr_ptr` from bits 11:6 and `start` from bits 5:0; `crimeFifoFullHandler` loads `+0x400` at `0x344`.
- Confirmed: the specification's Table 7-1 lists the data RAM, the address RAM at `+0x200` and the write-only control word at `+0x400` with no register at `+0x408` or `+0x4008`; its 128-entry count conflicts with the 512-byte spacing.
- Grade: "established (the contradiction)" for the former name `ib_discard` rests on the reasoning that the kernel's table loads are queued writes a discard would drop. That is an inference about the hardware's queueing, not an observation, and the page's own model-safe behaviour (accept the write, change nothing) is the sound reading. Treat the contradiction as inferred, strong.
- Not re-checked: `rd_ptr` bits 17:12 being unread by shipped software, the `mte_fifo_wait` and `crmFifoWait` thresholds, the control-word field layout, the `crimeError` delay-slot ordering and the interrupt-handler details.
