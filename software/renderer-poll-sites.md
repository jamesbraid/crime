# What the shipped O2 software does while the renderer is busy: every poll site and what a late completion changes

Where the IRIX 6.5.30 O2 kernel, OpenGL driver and X module read the renderer status word, wait for interface-buffer room, issue flush commands, wait on interrupts, count delays and handle caches around memory the renderer writes, and what each does if the renderer shows busy for a while and finishes later than a model that completes everything at the commit write. Register layout is in [devices/re/registers.md](../devices/re/registers.md); the status word, the ring and the control word are in [devices/re/interface-buffer.md](../devices/re/interface-buffer.md); initialisation and recovery are in [kernel/reset.md](kernel/reset.md).

Labels: **established** (the instructions were read at the cited address), **inferred** (a reasoned reading, with the reasoning), **unknown** (routes tried listed). Every row is a **software expectation**: what the shipped binary does, not what the chip does. Kernel addresses are offsets in the named archive member's `.text` as `objdump -dr` prints them for the relocatable object (`crime.a(crime.o)` and the other `crime.a` members, `kernel.o`, `os.a(startup.o)`, `os.a(probe.o)`). User-space addresses are virtual addresses in the shared object. The two libGLcore builds are `usr/gfx/arch/IP32CRM/libGLcore.so` (o32 ABI, ELF flags `0x30000003`, SHA-256 `f3a2f0f865030e7271df3ccebe6099dc4b832cbdf7ce87fcab38cdaee2667837`) and `usr/gfx/arch/IP32CRM32/libGLcore.so` (N32, flags `0x30000022`, SHA-256 `b33ef449a0ffa93afd9242bc331eeb81111e22e81e3d8b7f1b6045c666cc9492`). The X module is `usr/lib/X11/dyDDX/crm.so` (SHA-256 `4d5bf5d105b6afbb94300385daebf2b72b84f4454190fc081652131c92615b7a`); `crime.a` is `bbea587c...182a` and `kernel.o` `ebf09eea...3b6`, from the same root. Read from the 6.5.30 O2 root, instructions only, no hardware and no guest run. Static libGLcore routine names are the ones in [opengl readings](opengl/readings/usr-gfx-arch-IP32CRM-libGLcore.so.md); the objects themselves carry only exported names.

## How the list was bounded

- Status register reads: every load with immediate offset 16384 (`+0x4000` from the engine base) in every IP32boot object (`crime.a` members, `kernel.o`, `gfx.o`, `rrm.o`, `mace.o`, `mvp.o`, `a3_dd.o`) and in both libGLcore builds, `crm.so`, `glx.so`, both `libGL.so` and `Xsgi`; plus every `addiu`/`ori` that builds 0x4000. Nineteen loads hit, all listed below. The two libGLcore builds have nothing else at that offset. A status address built some other way (a pointer already advanced by 0x4000 before the load) would be missed; the kernel keeps one engine base and adds immediates, and the user libraries keep one mapping pointer and add immediates, so none was expected and none was seen.
- Callers: for each waiting routine, every relocation to it in the IP32boot objects (kernel) and every load of its GOT slot or `bgezall` to it (libGLcore).
- Spin loops on anything else: a scan of every backward branch whose loop body is 10 instructions or fewer, holds a load and holds no call or store, in the kernel graphics objects, both libGLcore builds, `crm.so`, `glx.so` and both `libGL.so`. Only list, table and span-array walks came back. This scan missed the GBE colour-map FIFO wait in `crm.so` (its loops are 12 instructions long), which a pattern search for the mask and threshold found; loops longer than the scan window can still hide others. Not read: the body of `Xsgi` beyond its imports, `mvp.o` and the VICE libraries (a different engine), and the `ide`/`gfxinit` diagnostics.
- Not traced: the PROM and the diagnostics (not shipped-OS paths), `crime_i2c.o` (monitor I2C, no renderer), what the VICE engine does with the descriptors the OpenGL VICE pixel path hands it.

## Sites

Status word fields as software uses them: bit 28 idle; bits 24:18 level (queued writes); bits 11:6 and 5:0 the write and start pointers. Names of the control-word fields are in [interface-buffer.md](../devices/re/interface-buffer.md). "Late" means the model shows busy (bit 28 clear, level above 0) for some time after a commit and finishes afterwards. Effects: nothing, delays, hangs, corrupts, panics.

### Status word reads

| Image and address | Kind | What the caller does with the bits | Late-completion effect |
|---|---|---|---|
| `crmIdleWait` (`crime.o` 0x2dbc), read at 0x2de8 | poll, bounded | Loops until bit 28 is set and level is 0; the first read comes before any delay, then `us_delay(1)` per round. At the count it prints a warning (`.rodata+0x140`) and returns 1. Callers below | delays; at expiry the caller's error path (see the timeout table) |
| `crmFifoWait` (`crime.o` 0x2b94), read at 0x2c0c | poll, bounded, then sleeps | Level only: waits until level is at or below `ib_full - n` (a kernel word minus the count). Polls with `us_delay(1)`, capped at 100 rounds when the timeout is larger, but only while the halfword at `crimeBoards+0x3c` is zero (0x2bbc, zeroed at `crimeInitialize` 0x580; when it is nonzero the full count runs and the routine returns 1 without the sleep, 0x2c4c-0x2c58); then writes the empty threshold (bits 20:14 of the control word at `+0x400`, `flushbus`), enables CRIME input 25 and sleeps on it with a kernel timeout of `100 + 100 * whole seconds of the remaining timeout` ticks (1 s plus 1 s per second at a 100 Hz clock; the clock rate was not checked). On timeout prints `crime fifo timeout after 0x%x us` and returns 1 | delays up to the cap; past it the empty interrupt must arrive or the wait runs to the timeout; hangs the thread that long, then the caller's error path |
| `crimeFifoFullHandler` (`crime.o` 0x1a8), reads at 0x1b4, 0x220, 0x28c | interrupt handler, once per interrupt | On input 26: reads level (above 64 prints `Cfifo Overflow` with the control word read from `+0x400`, 0x344); reads the CRIME interrupt status (`0xb4000010`, bit 26) at 0x1d8; spins up to 100 rounds for level below the full threshold; if still full, raises the full threshold to level + 1, writes it, sleeps the thread on input 25 with a 200-tick timeout | nothing while the level stays below the full threshold (20 on R10000 and RM7000, 48 on R5000); a model that raises input 26 must report a level at or above it |
| `crmSavePP` (`crime.o` 0x2ff8), read at 0x3000 | test once | Takes write pointer (11:6) and start (5:0); the entries between are the outgoing client's unreplayed writes. If equal it calls `crmFindPP`. Otherwise `crmFifoWait` for an empty buffer (0x3048, 1 s), then copies those ring entries (address half at ring `+0x200 + 8i`, data half at `+8i`) to the client's save area and stores 0 to `+0x4008` (0x30cc). A wait timeout calls `crimeError` (0x305c) and saves nothing | corrupts if the pointer fields disagree with the ring contents; delays up to 1 s while the buffer drains |
| `crimeRetraceHandler` (`crime_retrace.o` 0xb80), read at 0xf6c | test once per matching slot per retrace | Inside a 32-slot loop (0xd64), for each queued swap whose drawable word (slot +44) matches the word at the handler's argument +4, whose byte +57 is zero and whose retry counter is below 2 ("the engine's current drawable" is inferred from the code's shape): bit 28 set goes on to process the swap (a GBE store at 0xe0c lies on that path); clear stores 1 in the slot's retry counter (0xfd0) and skips the slot. The branch was read in full; the rest of the handler is inferred | delays the swap by one retrace per busy retrace; hangs a swap forever only if the engine never idles |
| `crimePreblankHandler` (`crime_retrace.o` 0x10d4), read at 0x14dc | test once per preblank | Same test (`bit 28 == 0` skips the slot, 0x14e8..0x14ec), applied only when the swapping drawable is the engine's current one (0x14d0) | delays the swap |
| `kernel.o` `mte_fifo_wait` (0x9e80), reads at 0x9e84 and 0x9ec0 | poll, unbounded | Level only: waits until `64 - level >= n`, `us_delay(1)` between polls, no count and no sleep. Callers: `early_mte_zero` (0x99c4, n = 5), `mte_copy` (0x9b0c, 6), `mte_zero` (0x9c40), `mte_set_tlb` (0x9dd4) | delays; hangs if the level never falls (no timeout) |
| `kernel.o` `mte_spin` (0x9d1c), reads at 0x9d20 and 0x9d4c | would poll bit 25 | The test is a constant (the compare result shifted left by 38 bits is never negative, and the loop condition ANDs bit 25 with a 0/1 value), so it returns at once. Only caller `early_mte_zero` (0x99f0) | nothing: it never waits |
| `kernel.o` `mte_delay` (0x9cc8), read at 0x9cf0 | estimate, unreachable | `crimeLockOut` (`crime.o` 0x36c8) always returns 1, so the routine returns 0xffffff before the read. No relocation to `mte_delay` exists in any IP32boot object | nothing |
| libGLcore `__glCrmFlushAndConfirm` o32 0xd943124 (read 0xd943138), N32 0xd944d80 (reads 0xd944d94, 0xd944da4) | poll, unbounded | Stores 0 to `+0x21f8` (0xd943134, 0xd944d90), then reads status in a tight loop with no delay and no count until bit 28 is set. Level is not read | delays; hangs forever if bit 28 never sets |
| libGLcore pick routine (`__glCrmPickAllProcs` area) o32 0xd951fd8, N32 0xd952d68 and 0xd952d78 | poll, unbounded, inline | Before changing the shadow word at record offset 0x1f0 so that its bit 0 would go from set to clear, spins on bit 28 the same way. Reading: that bit marks pipeline state a context switch must save after idle (inferred, from `crimePcxSwap` below testing the same slot) | delays; hangs forever if bit 28 never sets |
| `crime.o` `crmFindPP` and the ring reads | none | Reads ring RAM only. No status read | nothing |

No status read exists in `crm.so`, `glx.so`, `libGL.so`, `Xsgi`, `gfx.o`, `rrm.o`, `mace.o`, `mvp.o` or `a3_dd.o` (established as absences over the whole object by the load scan above).

### Callers of the bounded waits, timeouts and what happens at expiry

`crmIdleWait` timeouts are microsecond rounds; each round adds a `us_delay(1)` (a calibrated delay loop, `kernel.o` 0x13a68 calling `delayloop`, so a round costs guest CPU time, not wall time; the loop body was not read, inferred).

| Caller (address of the call) | Wait | At expiry |
|---|---|---|
| `crimePcxSwap` (`crime.o` 0x2e54): outgoing client's saved flag bit 0, call 0x2fc0; incoming client, call 0x2ea4 | idle, 1,000,000 | `crimeError` (0x2fd4, 0x2eb8): messages, engine reset, return 0 |
| `crimePixelDma` (`crime_dma.o` 0x3f8..0x6b4), call 0x604 | idle, 500,000, after the last chunk | `crimeError` (0x66c); then still unpins and returns |
| `crime_load_linear_tlb` (`crime_dma.o` 0x7bc), call 0xafc, only when request flag bit 6 is set; the PixPipeNull commit store sits in the delay slot (0xb00) | idle, 500,000 | result unused; warning only |
| `crime_clear_buffer` (`crime_dma.o`), call 0xec8, after MTE flush store `+0x3078` | idle, 500,000 | warning only |
| `crmSwapBufd` (`crime_retrace.o`), call 0x1e1c, after the copy of the swap boxes and the MTE flush (0x1e18) | idle, 999,999 | warning only (result unused) |
| `crimeInitHW` (`crime_init.o`), idle call 0xd3c; `crmFifoWait` calls 0xc94, 0xd80, 0xd98 | idle 4096; fifo 4096 | result unused |
| `crmInitTp` (`crime_init.o`), call 0x10f4 | idle, 100,000 | the result becomes `crmInitTp`'s return value (1 on timeout); its caller was not read |
| kernel text port: `crime_sboxfi` 0x1cc, `crime_pnt2i` 0x298, `crime_drawbitmap` 0x4a4, `crime_clearfb` 0xa50, `crime_tpinit` 0xba8 (`crime_tp.o`) | idle, 703,710 (0xabcde); a PixPipeFlush store comes first in the first three | warning only |
| `crmSavePP` (`crime.o` call 0x3048); `crmFreeTiles` (`crime_tiles.o` 0x5d0, only when the freeing thread is the engine's current owner) | fifo drained to 0, 1,000,000 | `crmSavePP`: `crimeError`; `crmFreeTiles`: returns, then frees the tiles regardless |
| `crm_copy_swap_boxes` (`crime_retrace.o`), calls 0x1b84, 0x1c04, 0x1c54, n = 4 | fifo room | abandons the copy (branch at 0x1b8c, 0x1c0c, 0x1c5c) |
| `crime_pnt2i` 0x228 (n = 6), `crime_drawbitmap` 0x348, 0x410, 0x580, 0x6cc, 0x790, 0x918 (n = 16 where seen), `crime_sboxfi` 0x110 | fifo room, 703,710 | warning; the caller carries on or returns an error (not decoded per site) |

`crimeError` (`crime.o` 0x57d4): prints `crimeError: resetting graphics from %s.`, stores 0 to `+0x408` (in the delay slot of the call that waits 10 microseconds), rewrites the control word at `+0x400` from the four threshold words, `flushbus`. It does not clear the translation tables or the saved state, so queued work is lost. **Established.**

### Flush, null and fence commands

| Site | Command | What the author assumes after it |
|---|---|---|
| libGLcore `__glCrmFlushAndConfirm` (above) and its callers: o32 call-target loads at 0xd94317c (`Finish`), 0xd9432d4 (`LoseCurrent`), 0xd943cb4 (`AssociateDMPbuffer`), 0xd952500 (`reallocScratch`), 0xd95689c (`crmDrawPixelsXfer`), 0xd957d64 (`crmDrawPixelsXfer2`), 0xd958a58 (`crmReadPixelsXfer`), 0xd973b80 (`crmCreateLevel`), 0xd9779e0 (`crmTexSubImageCopyDMPbuffer`), 0xd97992c, 0xd979b40 (`TexSubImage1D` variants), 0xd979da4, 0xd97a004 (`TexSubImage2D` variants), 0xda3cd24, 0xda3d410, 0xda3deac (`viceDrawPixels`, `viceReadPixels`). N32 sites: 0xd944de0, 0xd944f0c/14, 0xd9458c0, 0xd9533b4, 0xd957668, 0xd958740, 0xd9592b4, 0xd971720, 0xd976774, 0xd978638, 0xd97881c, 0xd978a28, 0xd978c48, 0xda3c5a8, 0xda3cd68, 0xda3d87c | `+0x21f8` ← 0, then idle | Every engine-written buffer is complete and idle when it returns. `crmReadPixelsXfer` calls it once, after its last chunk (o32 0xd958a58), then releases the pinned scratch (inferred). Texture sub-image updates call it before the CPU rewrites texels, only when the texture is the one last bound (compare against gc+0x6e30 at 0xd979ff4 and 0xd97a004) |
| `crm.so`: 46 stores of 0 at offset 0x21f8 from a base register (first at 0x428744) and 30 at offset 0x3078 (first at 0x42f5f4), counted by pattern | PixPipeFlush, MTE flush | Never followed by a status read in the module. The module relies on engine ordering and on the kernel's idle waits at context switch and in pixel DMA |
| `crime_tp.o` 0x1d0, 0x29c, 0x4a0 | `+0x21f8` ← 0 before an idle wait | engine finished before the wait ends |
| `crime_dma.o` `crime_clear_buffer` ahead of 0xec8; `crime_retrace.o` `crmSwapBufd` 0x1e18 (delay slot of the idle call); `crm_copy_swap_boxes` 0x1c78 | MTE flush `+0x3078` ← 0 | the first two are followed at once by an idle wait; the box-copy flush by the next box or the caller's wait |
| `crime_load_linear_tlb` 0xb00, libGLcore o32 0xd957ca0 | null commit `+0x21f0 | 0x800` | state-free commit after a table load; in the kernel only with request bit 6, followed by an idle wait |
| `+0x4008` ← 0, 18 kernel sites ([interface-buffer.md](../devices/re/interface-buffer.md)) | start-pointer store | not a fence for results; the status read sites above never rely on it |

### Interrupt use

- Vectors installed at `crime_init` (`crime.o` 0x5364): CRIME inputs 16 (`crimeRetraceHandler`, 0x55dc), 17 (`crimePreblankHandler`, 0x5604), 18 and 19 (a generic handler, 0x5588), 26 (`crimeFifoFullHandler`, 0x5624) and 25 (`crimeFifoEmptyHandler`, 0x5644). **Established.** No vector for the renderer idle edge or level (inputs 22 to 24, 27) and none for the transfer engine. Input 25 is enabled only inside `crmFifoWait` (0x2d30) and `crimeFifoFullHandler` (0x324) and disabled again by `crimeEmptyWaitTimeout` (0x120) and `crimeFifoWaitTimeout` (0x2b34).
- `crimeFifoEmptyHandler` (0x0) has two cases keyed on a state word: 1 (the full-handler sleep ended) restores the full threshold and runs `force_resched`; 2 (a `crmFifoWait` sleep) signals the waiter. Any other value prints `Unexpected empty interrupt with code %d` (0x110). A wake-up that arrives with no waiter is therefore a message, not a crash.
- No code treats an interrupt as the end of a render. The only interrupt waits are about buffer level. The PIO-read flush the CRIME page describes exists as `flushbus` (`kernel.o` 0x11ccc: a 64-bit read of CRIME `0xb4000008`), called after every control-word write and before the retrace handlers' GBE writes. **Established.**

### Colour-map FIFO (GBE, not the renderer)

The X module waits for room in the GBE colour-map FIFO before batches of colour-map writes: it reads GBE `+0x58000`, masks 0x3f and spins with no delay and no count. On a GBE revision byte of 2 or more (screen record +0xd94, tested `sltiu 2`) it loops until the field is 48 or more; below revision 2 it loops until the field is 0 or 48 or more. **Established**, ten read instructions per routine: `crmInstallPseudoColorMap` 0x473a4c..0x473bd8, `crmStorePseudoColors` 0x479558..0x4796e8, `crmStoreDirectColors` 0x514ad8..0x514c68, `crmInstallDirectColorMap` 0x514e1c..0x514f98, `crmBlackCmap` 0x562cb0..0x562e58. A display model whose FIFO never drains hangs the X server there. No kernel object polls this register (none matched the pattern).

### Delays and timeouts that stand in for completion

- `crimeInitHW` waits 10 microseconds after `+0x408` ← 0 and `crimeError` does the same; neither waits for anything the renderer reports.
- The retrace handlers use no delay; they retry on the next interrupt.
- Memory-transfer completion has no wait: `mte_spin` never waits, `mte_delay` is unreachable, and `early_mte_zero` waits only for 5 free ring slots before each 128 KiB chunk. **Established.**

### Cache handling around memory the engine writes

- Kernel pixel DMA and linear table loads pin user pages with `fast_userdma` (`probe.o` 0xe5c) and release them with `fast_undma` (0xf8c; `undma`, 0xf70, is a wrapper of it). `fast_userdma` runs a cache operation on the range before the transfer (flag word 0x21002; for an implementation byte below 0x23 (R10000 family and R4x00) and the device-writes direction it calls `invalidate_range_references` with 0x61001 instead). `fast_undma` runs one after (0x21000) when the request direction bit is set. **Established** as calls; what each flag word does to the caches is not decoded. `crimePixelDma` order: `fast_userdma` (0x520), register programming, idle wait (0x604, 500,000), `fast_undma` (0x64c, 0x684 or 0x6a4). So the invalidate follows the idle wait. `crime_load_linear_tlb` unpins the previous buffer with `undma` at the start of the next load (0x824, 0x870) without waiting for idle.
- libGLcore's ReadPixels and span reads give the engine a scratch buffer pinned through ioctl `0x5605` (o32 wrapper 0xd952010, flags masked with 0x6c; ReadPixels masks the flags with `~0x60`, 0xd958ae8), call `__glCrmFlushAndConfirm`, then read the scratch with ordinary cached loads. No `cacheflush` call or cache instruction touches it in user space. **Inferred** for the span-read routines (`__glCrmSpanReadColor` 0xd965f40 reads its scratch after an indirect call through gc+30840).
- `cacheflush` (BCACHE) is called only on VICE descriptor memory: o32 0xd9384bc, 0xd938810, 0xd938c70, 0xd9393cc, 0xda3d1a0, 0xda3dcb0; N32 0xd9399f4, 0xd939cd8, 0xd93a79c, 0xda3c944, 0xda3d4e4. Not renderer output.
- `crime_init.o` calls `dki_dcache_wb` once, on GBE tile lists the CPU wrote. The kernel has 208 `cache` instructions in `kernel.o`, none in any `crime.a` member.
- `kernel.o` boot memory: `ecc_meminit` (0x90dc), called from `mlsetup` (`os.a(startup.o)` call at 0xa4) with the pages above the kernel image, zeroes RAM through `early_mte_zero` (call at 0x9190) when `ecc_use_mte` (initially 1, `.sdata+0x50`) is set and the CRIME revision is not 0. The pages are then used by the CPU (the next calls zero and wire the per-CPU area from them) with no wait on the transfer. **Established** as a path; the range and the PROM's own ECC initialisation (`prom_does_eccinit` with a non-zero CRIME revision caps the end page at 0x4000, 64 MiB, at 0x911c..0x913c) decide whether it runs on a given machine.

## Answers to the two follow-up questions

### (a) Render output read from RAM without a prior register read

Every CPU read of engine-written memory found sits after a status read, with one exception, listed last.

| Path | CPU read of | Register read before it |
|---|---|---|
| OpenGL ReadPixels (`crmReadPixelsXfer`), the span read routines, `glCopyPixels` read-modify-write (`crmCopyPixelsXferRW`) | the scratch buffer | `__glCrmFlushAndConfirm` (o32 0xd958a58, N32 0xd9592b4), established for ReadPixels, inferred for the others |
| X server GetImage (`crmReadImage8` 0x45216c, `crmReadImage24` 0x44f7a4, `crmReadImage16`, `crmReadImage16on16`, `crmReadImage16on32`, `crmDrawImage` 0x445164, 18 senders of ioctl `0x55f2`) | the user buffer after the ioctl returns | `crmIdleWait` inside `crimePixelDma` (0x604) |
| Texture sub-image update | writes, not reads, texel memory | flush before the write, only when the texture is current |
| Kernel text port | none (draws only) | idle waits (table above) |
| Early boot ECC zeroing (`kernel.o` 0x90dc) | RAM the transfer engine zeroed | none after the last chunk; `mte_fifo_wait` ahead of each chunk reads level only |

- Established absence: no spin on a RAM word waiting for rendering to finish in the kernel graphics objects, both libGLcore builds, `crm.so`, `glx.so` or `libGL.so` under the scan described above. The waits are status register reads, GBE FIFO reads, semaphores (`crmswapsema` in `crime_retrace.o`, `psema`/`sv_wait`) and `us_delay`.
- GBE scan-out of a buffer just rendered: three paths. (1) A swap through the resource manager (`RRM_SwapBuf`, ioctl route) is flipped in the retrace or preblank handler only after the idle test, when the swapped drawable is the engine's current one; for any other drawable the flip is not gated. (2) The decoupled swap (`SwapBuffers` in libGLcore, ioctl `0x55f4` at o32 0xd9430b0) flips the window-ID entry with no idle test and no flush. (3) Rendering into a displayed (single-buffered) window has no synchronisation by design. Effect of late completion: (2) and (3) show a partially rendered frame, nothing else.
- Other DMA: MACE (disk, network, audio) has no graphics-path reader of rendered pixels; the only video consumer found is the VICE pixel path of libGLcore (`viceDrawPixels`, `viceReadPixels`), which flushes the engine and `cacheflush`es VICE descriptor memory. VICE's own use of the pixels was not traced.
- X server window-to-pixmap and pixmap-to-window copies that stay in host memory: whether any CPU loop reads tile memory directly was not found (`cfb32` routines exist in `crm.so`, for host pixmaps) and the four 64 KiB chunks that ioctl `0x55fc` maps into a client are not tied to a reader. **Unknown.**

### (b) Register writes between a render command and the read of its result

Orders below are program order; every engine register store lands in the interface buffer, in order, and global registers such as the translation tables are applied only after earlier work has left the pipeline ([spec] PDF 164-165, repeated in [reset.md](kernel/reset.md)).

1. **OpenGL ReadPixels** (o32 `crmReadPixelsXfer` 0xd957f68; the register order checked at 0xd958870..0xd958948): per chunk, linear TLB B load by the kernel (ioctl `0x5605`: TLB doublewords at `+0x1780`, then `+0x4008` ← 0), then BufMode, DrawMode `+0x2018`, Primitive `+0x2060`, Vertex `+0x2080`..`+0x208c`, steps `+0x20a8`, `+0x20ac`, `+0x20b4`, source `+0x20a0` and the destination address through the start alias (commit; order of these last two per [pixel-transfer.md](opengl/pixel-transfer.md), not re-read here). Each store goes to the engine and to the client's shadow record. After the last chunk: `+0x21f8` ← 0, status poll, then a call of the ioctl `0x5605` wrapper with length 0 (0xd958acc..0xd958af0), which by the kernel's zero-length branch releases the pinned scratch (inferred).
2. **X GetImage** (`crimePixelDma`, `crmpixdma`): `fast_userdma` cache step, `RRM_CheckValidFault` (may start a context swap with its own `crimePcxSwap` writes and idle waits), `crmpixdma`: step register `+0x20ac`, per chunk `loadLinearTlb` (TLB doublewords), vertices `+0x2080`/`+0x2088` or `+0x2070`, source `+0x20a0` (or destination `+0x20b0`) through the alias to commit; then `crmIdleWait`; then ClipMode `+0x2010` and `+0x4008` ← 0 restored; then `fast_undma`.
3. **Context switch between clients** (`crimePcxSwap`): `crmSavePP` (drain, copy ring, `+0x4008` ← 0), idle wait, read of `+0x20c4` into the saved record (`crime.o` 0x2fe4; the only register read-back of rendered state found), then the incoming client's drawable validation (frame-buffer and clip-ID table writes, `+0x1000`, `+0x1200`, `+0x1400`, `+0x16e0` as the drawable's incarnation requires), global and non-global register loads from the shadow record, `crmRestorePP`.
4. **Texture use**: texture TLB `+0x1600` rewritten (28 doublewords) on every bind through ioctl `0x5650`; `__glcrm*_TexSubImage*` flush first when the texture is current.
5. **Swap**: `crmSwapBufd`: BufMode, Primitive `+0x2060`, MTE parameters `+0x3000`.., box copies, MTE flush `+0x3078`, idle wait; then GBE window-ID write.
6. Memory-bank and MMU registers (CRIME `0xb4000000` base): no write between render and read in the paths above. The kernel's graphics objects touch the CRIME base only in `crime_init`, `crimeFifoFullHandler`, `crimeProbe`, `crimeInitInfo`, `gbeStartVideoTiming` and the retrace handlers (interrupt mask and status), by the `lui 0xb400` search over `crime.a`. **Established** for those objects, **inferred** for callees in `kernel.o`.

## Verdict

Does the shipped software tolerate busy status and late completion? Yes for everything that polls the status word, with these conditions. No for four things, named below.

What a model must present for the software to behave as on hardware (software expectation, with the rating of each requirement):

1. **Idle bit and level track accepted stores immediately.** Bit 28 must read 0 and the level field non-zero as soon as the CPU store that queued work has been accepted, before the next load. `__glCrmFlushAndConfirm` reads status straight after its flush store, and `crmIdleWait` reads before its first delay. A stale idle bit lets ReadPixels, GetImage and every texture update read or overwrite memory the engine has not finished: **corrupts**. Established for the access pattern.
2. **Idle arrives in bounded guest time.** The kernel gives up after 4,096 microseconds (initialisation), 0.1 s (text port set-up), 0.5 s (pixel DMA, linear table commit, buffer clear), 0.7 s (text port drawing) or 1 s (context switch, swap copy, queue drain) of `us_delay` rounds. Expiry prints a warning and, in `crimePcxSwap`, `crimePixelDma` and `crmSavePP`, resets the engine through `crimeError` and loses queued work: **corrupts**, not a hang or panic. libGLcore and the X module have no timeout: **hangs** forever if idle never comes. Established.
3. **Level at or below 64, zero when idle.** `crmFifoWait` and `mte_fifo_wait` treat the level as free-slot arithmetic. A level above 64 prints `Cfifo Overflow`. `mte_fifo_wait` has no timeout (**hangs** if the level never falls). Established.
4. **Input 25 when a drain takes longer than about 100 microseconds.** `crmFifoWait` programs the empty threshold into the control word's bits 20:14, enables input 25 and sleeps; the model must raise input 25 when the level reaches the threshold (whether the compare is below or at-or-below is unknown) or the thread sleeps to the kernel timeout (1 s plus the timeout in whole seconds at a 100 Hz clock, not checked) and the caller takes its error path (`crmSavePP`: engine reset). Input 26 is needed only if the level reaches the full threshold (20, or 48 on R5000); a model that never lets the level get there never needs it, and a spurious wake is a printed message (inputs 25 and 26). Established for the handlers; the hardware's exact compare unknown.
5. **Pointers consistent with ring RAM when the level is non-zero.** `crmSavePP` copies the ring entries between start and write pointer at every context switch and the kernel replays them later; a nonzero span over zeroed entries replays garbage register writes: **corrupts**. A model that keeps start equal to the write pointer is safe. Established.
6. **Swap gating.** Retrace and preblank handlers defer a swap for one interrupt per busy test, only for the engine's current drawable: **delays**; a permanently busy engine blocks `RRM_SwapBuf` waiters (**hangs** the swapping client). Established for the retrace handler's branch, inferred for the preblank handler.
7. **Memory-transfer writes in order with later CPU accesses.** The one path with no completion wait is boot-time `ecc_meminit` through `early_mte_zero` (nothing waits after the final chunk, `mte_spin` is inert): a transfer finishing after the CPU has begun using those pages **corrupts** kernel memory at boot, unless the model finishes each transfer before the CPU's next access to RAM. Established as a path; whether it runs on a given machine depends on the CRIME revision, `ecc_use_mte` and the PROM's own ECC initialisation.
8. **Colour-map FIFO free count of 48 or more** (GBE revision 2 and above), or 0 or 48 or more below revision 2, whenever the X module batches colour writes. A FIFO that never drains **hangs** the X server (no bound, no delay). Established.
9. **No cache modelling needed beyond RAM.** The software does its cache maintenance on pin and unpin, not on completion; the model must put engine results in guest RAM, not in a separate view. A late write into a page the CPU has since cached is the hazard of item 7 only. Inferred.

Nothing was found that **panics**: no path reaches `panic` on a status value, only `cmn_err` warnings and `crimeError`. A hardware-style delay of 10 to 100 microseconds per command is invisible to every bounded wait above; the delays that matter to software are those of whole operations, from a few microseconds (a rectangle) to the 1 s context-switch bound.

Not covered by any site: how long the engine takes for real work. No shipped software depends on the figure beyond the bounds above (unknown: no shipped software depends on it, routes: the sites in this page).

## Direct answers: is strict completion required, and what does a drained register read do

- **Must the engine finish work as it is queued? No (software expectation).** Completion may be asynchronous, provided
  the status word's idle bit and level field track the stores the engine has already accepted (verdict items 1 to 3),
  idle arrives within the bounded waits (item 2) and input 25 fires when the drain is slow (item 4). The code that
  would notice a violation is `__glCrmFlushAndConfirm` and `crmIdleWait`, which read status straight after a store, and
  the pixel-DMA, swap and context-switch waits, which give up after their bounds and reset the engine. Whether the
  silicon itself needs strict completion for correctness is unknown: no shipped software or published source
  depends on it, and the CRIME hardware description would settle it.
- **Draining queued engine work on any CRIME register read (software expectation: harmless except in one path).**
  Every shipped wait reads the status word, so a drain on that read is consistent with all of them. A drain on every
  other register read would still not break the interrupt path or the DMA paths that wait on the status word. The one
  exception is the boot-time memory zeroing through the transfer engine, which waits on nothing after its last chunk
  (verdict item 7): the model must finish that transfer before the CPU's next access to RAM, with or without a drain.
  A PIO read flushing pending memory writes does not by itself imply that the engine queue drains; the specification
  does not say.
- **Unified-memory interaction (software expectation for both processors).** Engine, scan-out and VICE reach RAM
  through the memory controller, not the processor bus. IRIX maps ordinary pages cached and non-coherent on R5000 and
  R10000 alike and does explicit write-back, invalidate and write-buffer flush around I/O, never relying on an
  uncached alias agreeing with a cached view
  ([memory.md](../devices/re/memory.md#who-keeps-the-cpu-caches-coherent-with-rendering-and-display-writes)). What the
  R5000 itself does with a cached and an uncached view of one line is unknown, since the specification covers the
  R10000 family only; the CRIME 1.1 specification would settle it.

## Still unknown, and what would settle it

- Whether the empty interrupt (input 25) asserts below or at the programmed threshold. That it is level-triggered is established by the CRIME specification's interrupt table (pp. 106-112: renderer causes 22-24 edge, 25-27 level, all on IP2), as recorded in the QEMU CRIME manual page. No shipped code depends on the threshold detail beyond the sleep in `crmFifoWait`.
- Whether `+0x20c4`, saved after idle in `crimePcxSwap` (0x2fe4), is rendering-modified state (a line-stipple position) and not only a stored pattern. Settle by tracing the OpenGL line-stipple set-up that writes the shadow slot at offset 0x1f0, bit 0 (the `__glCrmPickAllProcs` spin guards it).
- The caller-by-caller handling of `crmFifoWait` and `crmIdleWait` failure in `crime_tp.o` (six `crmFifoWait` sites, five idle sites) and the two libGLcore `0x5605` callers that may pass flag bit 6: read each call's result branch.
- Whether any CPU loop reads tile memory in the X module (the `cfb32` routines in `crm.so` and the four chunks of ioctl `0x55fc`): read the callers of `ddv_mappfns`-mapped chunks' consumers in `crm.so` (`crmMapGbe`, `getFBConsumption` are named senders).
- What the cache-operation flag words of `fast_userdma` (0x21002, 0x61001) and `fast_undma` (0x21000) do on the R5000 and the R10000 path: read `cache_operation` and `invalidate_range_references` in `kernel.o`.
- The VICE pixel paths (`viceDrawPixels`, `viceReadPixels`, `vice_etc_dramp`): the engine reads the pixels after a flush and a `cacheflush`; what it needs from the renderer is not read. Settle by the VICE crate's descriptor tables ([devices/vice](../devices/vice/vice.md)).
- Which of the 46 `+0x21f8` and 30 `+0x3078` stores in `crm.so` reach the engine page (the pattern count includes any structure field at those offsets).
- `mte_copy` and `mte_zero` have no caller in the IP32boot objects scanned; whether another kernel object or a function pointer reaches them is unknown (routes: relocation search of every `IP32boot` object and `os.a` member).
- The hardware's timing of any of this. The bounded waits fix only what the shipped software tolerates.
