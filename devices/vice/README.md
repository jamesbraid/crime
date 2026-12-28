# vice

VICE imaging and compression engine chip, signal processor, bitstream processor, mailbox and DMA channel registers.

Source: published VICE design specification.

Also called: VICE, ICE (the product literature's name), the O2 imaging and compression engine, the MVP unit (`hinv` prints `Video: MVP unit`), and `Vice: DX` or `Vice: TRE` by revision. Its two processors are the media signal processor (MSP) and the bitstream processor (BSP).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [VICE: the imaging and compression engine](vice.md)
- [Bring-up, job start and completion under IRIX](boot.md)
- [Converter jobs: parameter blocks, buffers and results](jobs.md)
- [Microcode: program files, instruction encodings and table formats](microcode.md)
- [Bitstream processor behaviour](bsp.md)

## Used by

- [Functions by role](../../software/kernel/functions.md)
- [libGLcore internal routines by unit](../../software/opengl/libglcore.md)

## Reset, errors, ordering and wiring

Source keys as in [VICE](vice.md): **[vice]** is the VICE design specification, **[spec]** the CRIME 1.5 specification.

- Reset values, established for what the register map prints ([vice] PDF 40-41, table 6, a design document for revision C): every register has a reset column. `VICE_ID` is `0xe1` there, the revision A value (PDF 44), although the document describes revision C. Shipped software names the parts `0xe1` (EN, revision A), `0xe2` (DX, B), `0xe3` (TRE, C) and `0xe4` (QT) ([VICE page](vice.md#irix-identity-probe)), so a model of a revision C part should read `0xe3` (established) and treat the table's `0xe1` as a design-document value (inferred: not updated for C). Table 6 gives `0x00` to the configuration, interrupt-cause, interrupt-enable and host mailbox-snoop registers, `MSP_CTL_STAT`, `MSP_ExcpFlag`, `MSP_WatchPoint`, `MSP_D_RAM`, `BSP_CTL_STAT`, `BSP_WatchPoint`, the BSP program counter, exception PC, halt/reset and cause registers, both valid-bit pointers, the two mailboxes and every DMA register except `DMA_CTL` and `DMA_STAT` of both channels (`0x10`: the one-hot descriptor pointer is 1); `BSP_FIFO_CTL_STAT` is `0x05`. It marks `0xXX`, undefined at reset, the MSP program counter, bad-address, exception PC and cause registers, `BSP_RPAGE`, the free-running counter, the two BSP bit counters and the two software-interrupt strobes. [registers.toml](registers.toml) carries the values where the table and the register's own format table agree. Five registers disagree between the two (`BSP_CTL_STAT`, `BSP_EPC`, `BSP_HALT_RESET`, `BSP_FIFO_CTL_STAT` and the counters; [conflicts](vice.md#conflicts-and-open-points)) and their reset is unknown until a register read after reset on a fitted part. The DMA descriptor registers (table 7, [vice] PDF 42-43) are marked `0xXX`, undefined at reset, so software must write every descriptor it uses.
- Reset sequence, established ([vice] sections 2.3.1 to 2.3.3): `ViceReset_n` is driven by CRIME, wired together with the processor reset. The PLL needs 100 ms to stabilise, then 16 clocks complete the reset (printed as "16 clocks?" with a question mark, PDF 26, section 2.3.2; the next sentence there, a minimum 16-clock hold of `ViceReset_n`, and the register-initiated reset of section 2.3.3 are stated without it). While it is asserted VICE tri-states its shared bus pins. The MSP, the DMA engine and the BSP each have a control bit that resets only that block after 16 clocks; the host interface can be reset only by the pin.
- Bring-up of the signal processor, established ([vice] section 2.5.1, PDF 30, and PDF 50): the driver loads the instruction RAM, sets the program counter (unknown at reset, PDF 50, and indeterminate whenever the MSP is halted, PDF 31) and sets the go bit of `MSP_CTL_STAT`. The BSP restart order is in [vice] section 2.6.1: assert bit 0 of `BSP_HALT_RESET`, assert bit 2 of `BSP_FIFO_CTL_STAT`, load the program counter, negate the FIFO bit, negate bit 0, then negate bit 1 to run.
- Errors, established ([vice] PDF 27-30, 45): an MSP exception halts the MSP at once and posts an interrupt cause; exceptions are imprecise, the pipeline drains, and after one the program counter is undefined and must be set before the next go. Eight exception codes exist (0 load address error, 1 store address error, 2 breakpoint, 3 watchpoint, 4 scalar and 5 vector reserved instruction, 6 contention on a deselected data RAM bank, 7 instruction fetch address); the exception-flag register records every cause that occurred and the priority table picks the reported one. An address error leaves the bad address in `MSP_BadAddr`; an instruction-fetch error does not. A bus data error (the check bit set on a received data cycle, if enabled in `VICE_CFG`) sets bit 6 (`bad_data`) of the interrupt cause register `VICE_INT`; that bit is not an MSP exception code, and code 6 of the exception table is contention. A DMA error, a missing translation entry, a write to a read-only page or an address beyond 4 MB, halts the DMA engine and sets the channel's error cause. Conflicts and open points on the exception flags are listed in [the open points](vice.md#conflicts-and-open-points).
- Timing, established ([vice] PDF 19, 199, and above): one 66 MHz clock throughout, with a 60 MHz characterised maximum ([the open point](vice.md#conflicts-and-open-points)). Interrupt causes latch regardless of the chip-level enable mask, which gates only the pin; whether a DMA completion cause also needs the channel's own interrupt enable is unknown ([open points](vice.md#conflicts-and-open-points), item (d)). A reset of a block needs 16 clocks held.
- Revisions, established ([vice] PDF 44, 133, and the published `hinv` dumps in [reported behaviour](vice.md#reported-behaviour-from-software-users)): revision A (specification suffix 001), B "DX" (002) and C "TRE" (003). The specification describes C. The shipped microcode differs between DX and TRE for the JPEG, MPEG and resize programs and is the same for DV ([microcode](vice.md#microcode-shipped-with-the-irix-installation-media)). The DMA restriction on odd-line 4:2:0 splits was to be fixed in a later revision ([DMA restrictions](vice.md#dma-channels)); which revision fixed it is unknown, would be settled by the revision history of the specification (PDF 245), which the copy held does not cover for this item.
- Byte order, established ([vice] PDF 133, section 4.5.8.3): only big-endian is supported; the `VICE_CFG` section discourages adding a little-endian mode (PDF 44), and the register's layout has no bit for one.
- Board wiring, established ([vice] PDF 22-25, [spec]): the chip sits on the CPU bus beside CRIME; CRIME decodes the window `0x17000000` and receives the interrupt on input 31; two address pins select one of four 1 MB blocks, and the O2's single window is the first block (inferred from the CRIME decode). `ViceInt_n` is an active-low pin into CRIME: VICE tri-states it in reset and the CPU board must pull it up to 1 ([vice] PDF 26, section 2.3.1), and figure 2 prints it as `Vice_Int_n` (PDF 18). The probe and its enable write are in the [identity probe](vice.md#irix-identity-probe).
- Errata and driver workarounds: no erratum sheet is held. The known differences are the revision notes above and the specification's own "not implemented" bits. The shipped DX microcode repeats each vector load, which is inferred to be a workaround for a revision B fault ([microcode](microcode.md#revision-b-programs-load-every-vector-register-twice)). The VICE driver object is read for its boot, job and stop paths ([boot](boot.md)), and boot.md records no revision-specific step in them. `libvice.so` compares the ID word only to choose the microcode directory (`vice_chip_init`, [reading](readings/usr-lib32-internal-libvice.so.md)). Unknown: whether any other driver routine, not read, works around a bug.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](vice.md#registers) and [registers.md](registers.md#registers) |
| reset values | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |
| bring-up sequence | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) and [identity probe](vice.md#irix-identity-probe) |
| interrupts | [Registers: chip](vice.md#chip) and [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |
| DMA and descriptor formats | [Address map and translation](vice.md#address-map-and-translation) and [DMA channels](vice.md#dma-channels) |
| byte order | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |
| error behaviour | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |
| timing and ordering | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |
| revision differences | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) and [microcode](vice.md#microcode-shipped-with-the-irix-installation-media) |
| software expectations | [Reported behaviour](vice.md#reported-behaviour-from-software-users) and [identity probe](vice.md#irix-identity-probe) |
| pixel formats and arithmetic | [Block summary](vice.md#block-summary) and [DMA channels](vice.md#dma-channels); vector arithmetic: established ([vice] PDF 144 and 151 to 162), unsigned byte and signed, unsigned or fractional halfword operands, per-instruction rounding, and saturation clamping of results written to the vector registers; the held text names no dither or blend operation (text search) |
| algorithms | [Arithmetic of each operation](microcode.md#arithmetic-of-each-operation), [vector computation](microcode.md#vector-computation), [bitstream instruction set](vice.md#bitstream-processor-instruction-set), [lookups and parses](microcode.md#bitstream-processor-lookups-and-parses) and [table formats](microcode.md#bitstream-processor-table-formats); Unknown: vector function codes 46 to 49 and 54 to 63, and where `VSUMB`, `VSACB`, `VRND` and `VRNDB` sit; no shipped program uses them, so this would be settled by Appendix A of the specification (printed pages 250 to 391), absent from the copy held |
| errata and driver workarounds | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |
| board wiring | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |

Checklist: complete

## Cold read

Last read at 3cf24cda00cf on 2026-12-28, against the QEMU `sgi-origami` model at b9ee65669ee1. These need the chip, and no
shipped program or document held settles them:

- Registers and reset: the reset values the specification disputes or leaves undefined (the MSP program counter and
  exception registers, the BSP registers, the descriptors and translation entries); whether `VICEMSP_COUNT` is writable;
  what access to the unassigned offsets, the holes above the translation buffer and a read-only register does; whether
  the MSP instruction RAM takes a store narrower than 32 bits.
- DMA: a zero width or line count outside a FIFO transfer, field mode (bit 7), a rewrite of the descriptor set in
  use, what a control write during a transfer changes, whether STOP finishes the unit in flight and what a channel
  reset clears, the status code during a descriptor fetch, arbitration between the channels, which register permits DMA writes to the translation buffer, whether
  `VICE_CFG` bit 1 gates host-programmed bypass, and addresses from `0x00030000` to `0x007fffff` and above
  `0x00bfffff`.
- MSP: signed overflow, the second word of a fetch at `0x2ffc`, flags and EPC when exceptions coincide or fall in a delay
  slot, which instructions pair, the `VMACF` rounding term, `VSUM`'s other lanes, element selector 1, the clip flags,
  the accumulator contents no page states and the unused vector function codes.
- BSP: how `rT` enters `generic_lookup_pack`'s index, the order of `lt` and `ge` after a 16-bit `CMP`, whether `MULT`
  is signed, shifts past 8, what the input window holds after a reset, state after an invalid code, the entry points of
  the FIFO-empty and code-not-found interrupts, and `load_code_pack_H261`.
- Board and timing: the clock the board drives, the minimum reset hold, the time from a transfer
  to its interrupt, and where a reset cuts the pipeline.

One point the specification settles differs from the model: `VMUDN` and `VMADN` take `vt` as signed
([arithmetic](microcode.md#arithmetic-of-each-operation)), and the model reads it unsigned.
