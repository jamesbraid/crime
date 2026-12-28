# mte

CRIME memory transfer engine registers, address word and tile geometry.

Also called: MTE, the CRIME memory transfer engine, the "MTE" of the CRIME specification, the DMA clear/copy engine, `mte_zero` and `mte_copy` in the IRIX kernel. It is one of the four units of CRIME's rendering engine ([spec] PDF 160), with its registers at `+0x3000`; there is no separate chip or board.

Source: published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [MTE: copies, fills and the address word](mte.md)
- [MTE.h, the annotated header](MTE.h)

## Used by

- [Context save and restore (IRIX 6.5.30, O2)](../../software/kernel/context.md)
- [Functions by role](../../software/kernel/functions.md)
- [Rendering engine initialisation and error recovery, and the kernel's use of the memory transfer engine](../../software/kernel/reset.md)
- [libGLcore to CRIME command stream](../../software/opengl/opengl.md)
- [Pixel transfer: DrawPixels, ReadPixels and the kernel pixel DMA](../../software/opengl/pixel-transfer.md)
- [X module functions by role](../../software/xsgi/xmodule.md)

## Byte order, errors and workarounds

**Byte order.** The MTE moves bytes: each address word is a byte column and a row, whatever the pixel size, and the depth field only changes how a clear value or stipple is expanded ([address word](mte.md#address-word)). Host-memory transfers use the linear tables with plain physical addresses and no reordering ([kernel use](../../software/kernel/reset.md#kernel-bulk-zero-and-copy-through-the-mte)). Byte order within a tile for a linear source and a tiled destination: unknown, no shipped software issues such a copy ([unknown list](mte.md#unknown)); would be settled by the specification text on that combination or a hardware test.

**Error behaviour.** The kernel recovers from an engine that stops draining by writing zero to `+0x408` (from the rendering register base, physical `0x15000000`, so `0x15000408`; [interface buffer](../re/interface-buffer.md#the-reset-at-0x408)), waiting, and rebuilding the interface-buffer control word ([error recovery](../../software/kernel/reset.md#error-recovery-kcrimecrimeerror)). The specification gives no MTE-specific error capture or interrupt, and what the engine does for a copy with source and destination columns that differ inside a 32-byte word, or for overlapping linear copies, is unknown, and no shipped software issues either ([unknown list](mte.md#unknown)). The specification text for them, or a test on any model or description of the engine, would settle each: copy a byte ramp with the source at column 0 and the destination at column 8 of a 32-byte word and compare the result with the ramp; copy 64 bytes to a destination 16 bytes above the source and see whether the overlap reads the original bytes (a copy in ascending order would repeat the first 16). ECC enable bits in the mode word apply to the source and destination of a linear transfer ([kernel use](../../software/kernel/reset.md#kernel-bulk-zero-and-copy-through-the-mte)); ECC error reporting is in [the memory page](../re/memory.md).

**Revision differences.** Established ([spec] PDF 157): the specification anticipates no rendering-engine change from CRIME 1.1 to 1.5. Established (IRIX 6.5.7 kernel and stand-alone library source): the first revision, Petty CRIME, whose ID revision field and upper word are both 0, is treated as having no transfer engine; the kernel skips its early memory clear and the library's zero routine returns at once. No shipped software changes how it drives the engine between 1.1, 1.3 and 1.4 ([revision code](../re/memory.md#control-watchdog-time-ecc-enable-and-revision-code)). Unknown: whether parts differ in behaviour no software depends on; would be settled by the CRIME 1.1 specification, which is not held.

**Errata and workarounds.** None documented for the engine. Software works around cache coherence by writing the source back and invalidating the destination around each kernel call ([coherence](../re/memory.md#who-keeps-the-cpu-caches-coherent-with-rendering-and-display-writes)), and the kernel's completion spin on the MTE idle bit is built so that it never waits ([kernel use](../../software/kernel/reset.md#kernel-bulk-zero-and-copy-through-the-mte)). Whether the engine has a silicon erratum is unknown; would be settled by SGI's CRIME revision notes, none held.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [the address word](mte.md#address-word) |
| reset values | Unknown: the CRIME 1.5 specification's MTE register table (Table 7-15, printed pages 7-27 and 7-28) has no reset column, and no shipped software or published source depends on a reset value, since every writer loads what it uses; would be settled by reading each register after a power-on reset on hardware, routes tried are in [the kernel reset page](../../software/kernel/reset.md#settled) |
| bring-up sequence | Established (IRIX kernel code and the X server's use, not a hardware source): [Initialisation](../../software/kernel/reset.md#initialisation-kcrime_initcrimeinithw) and [copy sequence in the X server](mte.md#copy-sequence-in-the-x-server) |
| interrupts | [Answers for the MTE rows](../../software/kernel/reset.md#answers-for-the-mte-rows): no MTE-specific interrupt is used; the idle and FIFO inputs are in [the CRIME page](../crime/README.md#where-to-find) |
| DMA and descriptor formats | [Address word](mte.md#address-word) and [kernel bulk zero and copy](../../software/kernel/reset.md#kernel-bulk-zero-and-copy-through-the-mte); the specification's register table lists only register writes (no descriptor chain), and the kernel's `mte_engine` descriptor is a software structure described on that page |
| byte order | [Byte order, errors and workarounds](#byte-order-errors-and-workarounds) |
| error behaviour | [Byte order, errors and workarounds](#byte-order-errors-and-workarounds) |
| timing and ordering | Ordering: [Engine rules from the specification](mte.md#engine-rules-from-the-specification) and [ordering](../../software/kernel/reset.md#settled). Unknown: how long a command takes; would be settled by hardware timing only, which no held source replaces, so the model completes commands at once ([timing](mte.md#unknown)) |
| revision differences | [Byte order, errors and workarounds](#byte-order-errors-and-workarounds) |
| software expectations | [Copy sequence in the X server](mte.md#copy-sequence-in-the-x-server), [fills](mte.md#fills) and [kernel clear](mte.md#kernel-clear-for-comparison) |
| pixel formats and arithmetic | [Address word](mte.md#address-word) and [tile geometry](registers.md#registers) |
| algorithms | [Stipple and byte-mask words](mte.md#stipple-and-byte-mask-words-as-the-x-server-computes-them) |
| errata and driver workarounds | [Byte order, errors and workarounds](#byte-order-errors-and-workarounds) |
| board wiring | Not applicable: the engine is inside CRIME and has no pins of its own |

Checklist: complete

## Cold read

Last read at c166b5ca6437 on 2026-12-28, the generated [registers.md](registers.md) included: that page now gives the base address and start alias, the linear form of the address registers, that src1 holds the end of the source, and an unknown with what would settle it for reset values, the null and flush registers, the Y steps and reads of write-only registers. What remains needs hardware or a description of the engine that is not held. Each is a choice the QEMU model makes:

- Commands complete inside their commit write and the status word reads idle. Unknown: how long a command takes.
- Linear clear writes fill byte `X & 3` at byte column X, as a tiled clear does. Unknown: which fill byte a linear clear stores; every shipped caller clears with 0.
- Linear commands accept only a full byte mask. Unknown: what a partial mask does to a linear command.
- The byte-mask phase counts from the byte column mod 32, which on tiled buffers matches the physical address. Unknown: the wiring at 32-bit depth on the part.
- A 16-bit fill, or any stippled fill, with an endpoint inside a pixel is refused. Unknown: what the engine does with one.
- Linear copies that share RAM are refused, and an overlapping tiled copy runs only within one bank at equal columns, the one case NetBSD issues. Unknown: the order for other overlaps, and whether a copy whose columns differ inside 32 bytes works.
- Linear commands refuse the depth and stipple bits. Unknown: whether depth changes a linear clear.
- Linear-to-tiled and tiled-to-linear copies are refused. Unknown: byte order inside a tile for a linear source.
- A Y step other than 1 or -1, or unequal steps in a tiled copy, is refused. Unknown: what the engine does with them.
- Engine reset zeroes every MTE parameter. Unknown: reset values.
- A write to the null start alias (`+0x3870`) commits the pending command without changing a parameter. Unknown: whether that alias does anything.
- A read of DST0, DST1 or the stipple mask returns 0 and is logged. Unknown: what a write-only register reads as.
- A stipple-mask write through its start alias starts only a tiled clear; in any other mode the word is stored and the command skipped. Unknown: what the engine does with one.
