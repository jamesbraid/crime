# gbe

GBE display back end register words, tables and offsets.

Source: published GBE 1.1 specification, public Linux and NetBSD O2 framebuffer drivers, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [GBE display timing](gbe.md)
- [SGI 1600SW flat panel adapter (O2)](flat-panel-1600sw.md)
- [GBE.h, the annotated header](GBE.h)

## Where to find

[gbe.md](gbe.md) is organised by the order the questions were worked, so the topic is not always where its title suggests. Start here.

| Question | Section |
|---|---|
| What each register holds after reset (revision 1.1) | [Reset state](gbe.md#reset-state-rev-11-gbe-spec-pp-36-47); revision 2 reset values are [unknown](gbe.md#reset-values-on-revision-2) |
| What differs on revision 2 (colour-map FIFO encoding, 6144-entry map, config and self-test registers, 10-bit gamma map, linear bit) | [Revision 2 additions and differences](gbe.md#revision-2-additions-and-differences) |
| Colour-map FIFO: free entries, empty and full values per revision, what to wait for | [Chip revision and the colour-map FIFO](gbe.md#chip-revision-and-the-colour-map-fifo), [Colour-map FIFO](gbe.md#colour-map-fifo-settles-the-conflict-in-devicesgbegbeh) |
| Dot-clock PLL, run bit 20, out-of-range and out-of-lock status | [Clock status](gbe.md#clock-status), [Dot clock bit 20](gbe.md#dot-clock-bit-20), [Dot-clock coefficients](gbe.md#dot-clock-coefficients-of-the-shipped-formats) |
| Sync polarity, invert and forced-low bits, composite sync, `CTRLSTAT` bit 27 | [Sync output polarity](gbe.md#sync-output-polarity-vt_flags-and-ctrlstat-bit-27) |
| Timing register values and start-up order | [Register values](gbe.md#register-values) |
| Which pixel of a memory word is leftmost; tile and pixel layout by depth | [Tile and pixel layout by depth](gbe.md#tile-and-pixel-layout-by-depth-and-what-a-little-endian-processor-stores-2026-11-27) |
| Tile list contents and how the display engine fetches it | [Tile lists and DMA](gbe.md#tile-lists-and-dma-gbe-spec-pp-4-7-14-17), [Tile lists in IRIX](gbe.md#tile-lists-crminitgbedata-crmloadgbelists) |
| When the shadow registers are copied to the live ones | [Shadow-register copy edge](gbe.md#shadow-register-copy-edge-rev-11-irix-6530-crime_retraceo-and-crime_inito) |
| Line-compare interrupts: which lines software arms and when | [Line-compare interrupts](gbe.md#line-compare-interrupts-what-software-arms-and-when), [Interrupts](gbe.md#interrupts-gbe-spec-pp-20-7) |
| Video capture registers `VC_0` to `VC_8` | [Video capture block](gbe.md#video-capture-block) |
| Cursor RAM format and compositing priority | [Cursor glyph and crosshair](gbe.md#cursor-glyph-and-crosshair), [Overlay, cursor and display-mode compositing](gbe.md#overlay-cursor-and-display-mode-compositing-settles-earlier-unknowns), [Kernel textport cursor set-up](gbe.md#kernel-textport-cursor-set-up) |
| Monitor DDC and the I2C bit-banging | [I2C and pin pairs](gbe.md#i2c-and-pin-pairs), [the panel bus and its EDID read](flat-panel-1600sw.md#edid-on-the-panel-bus-separate-optional) |
| Window-ID and display-ID tables | [Window ID table](gbe.md#window-id-table-0x48000), [Display-ID table construction](gbe.md#display-id-table-construction) |
| Every register by how IRIX uses it, with offsets | [Specification registers by IRIX use](gbe.md#specification-registers-by-irix-use), [registers.md](registers.md) |

## Used by

- [Context save and restore (IRIX 6.5.30, O2)](../../software/kernel/context.md)
- [Functions by role](../../software/kernel/functions.md)
- [Graphics ioctl interface (IRIX 6.5.30, O2)](../../software/kernel/ioctls.md)
- [X module functions by role](../../software/xsgi/xmodule.md)
