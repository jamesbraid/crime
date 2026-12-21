# gbe

GBE display back end register words, tables and offsets.

Also called: the O2 display chip, "Graphics Back End", `crm` and CRM in the IRIX kernel and X module (`crm.so`), `gbefb` (Linux) and `crmfb` (NetBSD); the second revision is named Arsenic in IRIX source. Board: IP32 (O2) at physical `0x16000000` (established for the base: the GBE specification, page 34, gives `0x16000000` to `0x17000000`, and the Linux and NetBSD drivers map the same address; see [the OpenBSD cross-check](gbe.md#what-openbsd-programs-against-the-entries-above)).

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
| What the two stop routines write back (mode change against shutdown) | [The two stop routines compared](gbe.md#the-two-stop-routines-compared) |
| Dot-clock PLL, run bit 20, out-of-range and out-of-lock status | [Clock status](gbe.md#clock-status), [Dot clock bit 20](gbe.md#dot-clock-bit-20), [Dot-clock coefficients](gbe.md#dot-clock-coefficients-of-the-shipped-formats) |
| Sync polarity, invert and forced-low bits, composite sync, `CTRLSTAT` bit 27 | [Sync output polarity](gbe.md#sync-output-polarity-vt_flags-and-ctrlstat-bit-27) |
| Timing register values and start-up order | [Register values](gbe.md#register-values) |
| Which pixel of a memory word is leftmost; tile and pixel layout by depth | [Tile and pixel layout by depth](gbe.md#tile-and-pixel-layout-by-depth-and-what-a-little-endian-processor-stores) |
| Tile list contents and how the display engine fetches it | [Tile lists and DMA](gbe.md#tile-lists-and-dma-gbe-spec-pp-4-7-14-17), [Tile lists in IRIX](gbe.md#tile-lists-crminitgbedata-crmloadgbelists) |
| When the shadow registers are copied to the live ones | [Shadow-register copy edge](gbe.md#shadow-register-copy-edge-rev-11-irix-6530-crime_retraceo-and-crime_inito) |
| Line-compare interrupts: which lines software arms and when | [Line-compare interrupts](gbe.md#line-compare-interrupts-what-software-arms-and-when), [Interrupts](gbe.md#interrupts-gbe-spec-pp-20-7) |
| Video capture registers `VC_0` to `VC_8` | [Video capture block](gbe.md#video-capture-block) |
| Cursor RAM format and compositing priority | [Cursor glyph and crosshair](gbe.md#cursor-glyph-and-crosshair), [Overlay, cursor and display-mode compositing](gbe.md#overlay-cursor-and-display-mode-compositing), [Kernel textport cursor set-up](gbe.md#kernel-textport-cursor-set-up) |
| Monitor DDC and the I2C bit-banging | [I2C and pin pairs](gbe.md#i2c-and-pin-pairs), [the panel bus and its EDID read](flat-panel-1600sw.md#edid-on-the-panel-bus-separate-optional) |
| Window-ID and display-ID tables | [Window ID table](gbe.md#window-id-table-0x48000), [Display-ID table construction](gbe.md#display-id-table-construction) |
| Every register by how IRIX uses it, with offsets | [Specification registers by IRIX use](gbe.md#specification-registers-by-irix-use), [registers.md](registers.md) |

## Used by

- [Context save and restore (IRIX 6.5.30, O2)](../../software/kernel/context.md)
- [Functions by role](../../software/kernel/functions.md)
- [Graphics ioctl interface (IRIX 6.5.30, O2)](../../software/kernel/ioctls.md)
- [X module functions by role](../../software/xsgi/xmodule.md)

## Board strap and errors

**Board wiring (strap pins).** The kernel and the diagnostics read `CTRLSTAT` bits 12, 14, 16 and 18, the data bits of auxiliary pins `IO_3` to `IO_6`, as a 4-bit board number (bit 12 as bit 0), after making those pins inputs; `gfxinfo` prints it as the board revision. Established: 56 of 56 `gfxinfo` captures from real O2s, across R5000, R10000 and R12000 and many IRIX releases, show board number 2 and GBE revision B, so `IO_4` reads 1 and `IO_3`, `IO_5` and `IO_6` read 0 (published `gfxinfo` output from newsgroup and mailing-list posts, counted in [the `gfxinfo` entry of the binaries notes](../../references/binaries.md); that the pins are fixed board wiring is inferred from the absence of any exception). What `IO_0` to `IO_2` and `IO_7` to `IO_9` are wired to, and whether the O2+ module differs, are unknown (routes in [the strap section](gbe.md#board-strap-and-the-dual-channel-option)). The kernel's only use of the number is the gamma-table workaround, which loads an alternate table when the number is 0 ([gamma section](gbe.md#what-the-kernel-loads-into-the-gamma-map-and-the-x-servers-default-gamma)). The flat-panel and dual-channel option wiring is in [flat-panel-1600sw.md](flat-panel-1600sw.md#the-bus-i2cfp-gbe-offset-0x10).

**Error behaviour.** The registers define no error or underrun status for display DMA; the only status bits are the dot-clock out-of-range and out-of-lock bits (reset contents unspecified, no IRIX code tests them, [clock status](gbe.md#clock-status)), the colour-map FIFO count ([chip revision](gbe.md#chip-revision-and-the-colour-map-fifo)) and, on revision 2, the self-test status (`bist`, whose layout is unknown). The bus response for a display DMA fetch outside the populated window is unknown ([tile lists and DMA](gbe.md#tile-lists-and-dma-gbe-spec-pp-4-7-14-17)); would be settled by a revision 1.1 specification page on read errors or a hardware test. The dual-channel option probe reads the port with no answer as zero, which means the option is absent ([board strap section](gbe.md#board-strap-and-the-dual-channel-option)); the panel probe is in [flat-panel-1600sw.md](flat-panel-1600sw.md#the-probe-crime_i2cfpprobe). Writing the display FIFO reset bits (`FRM_0` bit 15, `OVR_0` bit 13) while DMA is active has an unknown effect; Linux and NetBSD stop DMA and the clock first, then pulse the frame bit high and low, and continue after a timeout ([FIFO reset bits](gbe.md#frame-and-overlay-fifo-reset-bits-frm_0-15-ovr_0-13)). Source for the driver sequence: Linux `gbefb.c` and NetBSD `crmfb.c` (established).

**Errata and workarounds.** The only known workaround is the gamma one: IRIX loads a bit-reversed gamma table and reverses every channel byte when its `gbe_gammawar` flag is set, which starts set and clears when a board strap bit is set; the reading that the gamma RAM's data bits reach the DAC reversed on the configuration needing it is inferred ([gamma section](gbe.md#what-the-kernel-loads-into-the-gamma-map-and-the-x-servers-default-gamma)). No erratum sheet for the part is held; whether other drivers work around a silicon bug is unknown, would be settled by SGI's GBE revision notes, none held. Linux's separate 20 MHz reference below revision 2 and 27 MHz from it is a revision difference, not an erratum ([revision differences](gbe.md#revision-2-additions-and-differences)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and [specification registers by IRIX use](gbe.md#specification-registers-by-irix-use) |
| reset values | [Reset state (revision 1.1)](gbe.md#reset-state-rev-11-gbe-spec-pp-36-47); revision 2 is [unknown](gbe.md#reset-values-on-revision-2) |
| bring-up sequence | Established (the order and values IRIX 6.5.30's kernel writes, read from its disassembly, not a hardware source): [Register values and start-up order](gbe.md#register-values) |
| interrupts | [Interrupts](gbe.md#interrupts-gbe-spec-pp-20-7) and [line-compare interrupts](gbe.md#line-compare-interrupts-what-software-arms-and-when) |
| DMA and descriptor formats | [Tile lists and DMA](gbe.md#tile-lists-and-dma-gbe-spec-pp-4-7-14-17) |
| byte order | [Tile and pixel layout by depth, and what a little-endian processor stores](gbe.md#tile-and-pixel-layout-by-depth-and-what-a-little-endian-processor-stores) |
| error behaviour | [Board strap and errors](#board-strap-and-errors) |
| timing and ordering | Specification timing in the video timing period below; the retrace-edge ordering is established read from IRIX kernel code: [Shadow-register copy edge](gbe.md#shadow-register-copy-edge-rev-11-irix-6530-crime_retraceo-and-crime_inito) and [video timing period](gbe.md#video-timing-period) |
| revision differences | [Revision 2 additions and differences](gbe.md#revision-2-additions-and-differences) |
| software expectations | [What OpenBSD programs](gbe.md#what-openbsd-programs-against-the-entries-above), [IRIX use](gbe.md#specification-registers-by-irix-use) and [kernel globals](gbe.md#kernel-globals-behind-the-timing-code-crime_inito-symbols-and-relocations) |
| pixel formats and arithmetic | [Tile and pixel layout](gbe.md#tile-and-pixel-layout-by-depth-and-what-a-little-endian-processor-stores) and [window ID type and colour-map codes](gbe.md#window-id-type-and-colour-map-codes) |
| algorithms | [Dot-clock coefficients](gbe.md#dot-clock-coefficients-of-the-shipped-formats) and [window-ID matching key](gbe.md#the-window-id-matching-key) |
| errata and driver workarounds | [Board strap and errors](#board-strap-and-errors) |
| board wiring | [Board strap and errors](#board-strap-and-errors) and [the flat-panel adapter](flat-panel-1600sw.md) |

Checklist: complete

## Cold read

Last read at 49451812c26b on 2026-12-21: 9 gaps fixed, 20 hardware-only, 11 model approximations listed below.

- Pixel enable: the model ANDs the horizontal and vertical windows; the specification text says OR and the silicon rule is unknown.
- `VT_6` forced-low bits: the model drives the sync line low whatever the invert bit says; the specification gives the invert level.
- Composite sync: the model uses the exclusive OR of the two syncs and ignores `CTRLSTAT` bit 27; the combining rule and the bit's polarity are unknown.
- `DOTCLK` status: the model resets bits 22 and 23 both set, reads both set as out of range, and locks only inside Linux's 80 to 220 MHz window with no lock delay; the polarity, reset contents and limits are unknown, and the specification's table reads the other way.
- `CTRLSTAT` bit 4 (monitor sense) reads 1; the page records it as unknown.
- Board strap: the auxiliary pins are unwired, so the strap reads 0 and IRIX takes its gamma workaround, where 56 of 56 captured boards read 2.
- Cursor: the model drops the (31, 31) offset the specification states and reads the position as signed 16-bit; the width and sign are unknown.
- Tile lists: the model reads up to 4096 entries a plane against list RAMs of 128 (normal) and 32 (overlay), and a zero entry in the normal list fetches nothing, which the page records as unknown.
- Display-ID table: the model reads only the entries it consumes, and uses one fixed start phase (20 dots, one line) where NetBSD's differs by two lines.
- Colour map: the model has 4608 entries and no write FIFO (`CMFIFO` reads 0 on revision 1, 63 on revision 2); the revision 2 map size, `config`, `bist`, the 10-bit gamma map and the linear bit are not modelled.
- 1600SW port: the model latches all of bits 4:0, resets the port to 0 and answers the backlight chip with 0xff; only bit 2 is established.
