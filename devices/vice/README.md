# vice

VICE imaging and compression engine chip, signal processor, bitstream processor, mailbox and DMA channel registers.

Source: published VICE design specification.

Also called: VICE, ICE (the product literature's name), the O2 imaging and compression engine, the MVP unit (`hinv` prints `Video: MVP unit`), and `Vice: DX` or `Vice: TRE` by revision.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [VICE: the imaging and compression engine](vice.md)

## Used by

- [Functions by role](../../software/kernel/functions.md)
- [libGLcore internal routines by unit](../../software/opengl/libglcore.md)

## Reset, errors, ordering and wiring

Source keys as in [VICE](vice.md): **[vice]** is the VICE design specification, **[spec]** the CRIME 1.5 specification.

- Reset values, established for what the register map prints ([vice] PDF 40-41, table 6, a design document for revision C): every register has a reset column. `VICE_ID` is `0xe1` there, the revision A value (PDF 44), although the document describes revision C. Shipped software names the parts `0xe1` (EN, revision A), `0xe2` (DX, B), `0xe3` (TRE, C) and `0xe4` (QT) ([VICE page](vice.md#irix-identity-probe)), so a model of a revision C part should read `0xe3` (established) and treat the table's `0xe1` as a design-document value (inferred: not updated for C). Table 6 gives `0x00` to the configuration, interrupt-cause, interrupt-enable and host mailbox-snoop registers, `MSP_CTL_STAT`, `MSP_ExcpFlag`, `MSP_WatchPoint`, `MSP_D_RAM`, `BSP_CTL_STAT`, `BSP_WatchPoint`, the BSP program counter, exception PC, halt/reset and cause registers, both valid-bit pointers, the two mailboxes and every DMA register except `DMA_CTL` and `DMA_STAT` of both channels (`0x10`: the one-hot descriptor pointer is 1); `BSP_FIFO_CTL_STAT` is `0x05`. It marks `0xXX`, undefined at reset, the MSP program counter, bad-address, exception PC and cause registers, `BSP_RPAGE`, the free-running counter, the two BSP bit counters and the two software-interrupt strobes. [registers.toml](registers.toml) carries the values where the table and the register's own format table agree. Five registers disagree between the two (`BSP_CTL_STAT`, `BSP_EPC`, `BSP_HALT_RESET`, `BSP_FIFO_CTL_STAT` and the counters; [conflicts](vice.md#conflicts-and-open-points)) and their reset is unknown until a register read after reset on a fitted part. The DMA descriptor registers (table 7, [vice] PDF 42-43) are marked `0xXX`, undefined at reset, so software must write every descriptor it uses.
- Reset sequence, established ([vice] sections 2.3.1 to 2.3.3): `ViceReset_n` is driven by CRIME, wired together with the processor reset. The PLL needs 100 ms to stabilise, then 16 clocks complete the reset. While it is asserted VICE tri-states its shared bus pins. The MSP, the DMA engine and the BSP each have a control bit that resets only that block after 16 clocks; the host interface can be reset only by the pin.
- Bring-up of the signal processor, established ([vice] chapter 2 overview says the driver will "most likely" work this way): the driver loads the instruction RAM, sets the program counter (it is undefined after reset and after an exception) and sets the go bit of `MSP_CTL_STAT`. The BSP restart order is in [vice] section 2.6.1: assert bit 0 of `BSP_HALT_RESET`, assert bit 2 of `BSP_FIFO_CTL_STAT`, load the program counter, negate the FIFO bit, negate bit 0, then negate bit 1 to run.
- Errors, established ([vice] PDF 27-30, 45): an MSP exception halts the MSP at once and posts an interrupt cause; exceptions are imprecise, the pipeline drains, and after one the program counter is undefined and must be set before the next go. Eight exception codes exist (0 load address error, 1 store address error, 2 breakpoint, 3 watchpoint, 4 scalar and 5 vector reserved instruction, 6 contention on a deselected data RAM bank, 7 instruction fetch address); the exception-flag register records every cause that occurred and the priority table picks the reported one. An address error leaves the bad address in `MSP_BadAddr`; an instruction-fetch error does not. A bus data error (the check bit set on a received data cycle, if enabled in `VICE_CFG`) sets bit 6 (`bad_data`) of the interrupt cause register `VICE_INT`; that bit is not an MSP exception code, and code 6 of the exception table is contention. A DMA error, a missing translation entry, a write to a read-only page or an address beyond 4 MB, halts the DMA engine and sets the channel's error cause. Conflicts and open points on the exception flags are listed in [the open points](vice.md#conflicts-and-open-points).
- Timing, established ([vice] PDF 19, 199, and above): one 66 MHz clock throughout, with a 60 MHz characterised maximum ([the open point](vice.md#conflicts-and-open-points)). Interrupt causes latch regardless of the chip-level enable mask, which gates only the pin; whether a DMA completion cause also needs the channel's own interrupt enable is unknown ([open points](vice.md#conflicts-and-open-points), item (d)). A reset of a block needs 16 clocks held.
- Revisions, established ([vice] PDF 44, 133, and the published `hinv` dumps in [reported behaviour](vice.md#reported-behaviour-from-software-users)): revision A (specification suffix 001), B "DX" (002) and C "TRE" (003). The specification describes C. The shipped microcode differs between DX and TRE for the JPEG, MPEG and resize programs and is the same for DV ([microcode](vice.md#microcode-shipped-with-the-irix-installation-media)). The DMA restriction on odd-line 4:2:0 splits was to be fixed in a later revision ([DMA restrictions](vice.md#dma-channels)); which revision fixed it is unknown, would be settled by the revision history of the specification (PDF 245), which the copy held does not cover for this item.
- Byte order, established ([vice] PDF 133): big-endian only; the specification discourages a little-endian mode, and the layout of `VICE_CFG` has no bit for one.
- Board wiring, established ([vice] PDF 22-25, [spec]): the chip sits on the CPU bus beside CRIME; CRIME decodes the window `0x17000000` and receives the interrupt on input 31; two address pins select one of four 1 MB blocks, and the O2's single window is the first block (inferred from the CRIME decode). `ViceInt_n` is an active-low pin into CRIME. The probe and its enable write are in the [identity probe](vice.md#irix-identity-probe).
- Errata and driver workarounds: no erratum sheet is held. The known differences are the revision notes above and the specification's own "not implemented" bits. No revision-specific workaround is found in the held software (inferred, a negative result): the IP32 kernel object holds only the inventory probe and the VICE error report, with no VICE driver module among the held IP32 objects, and `libvice.so` compares the ID word only to choose the microcode directory (`vice_chip_init`, [reading](readings/usr-lib32-internal-libvice.so.md)). Unknown: whether the kernel side that serves the library's ioctls, which is not among the held objects, works around a bug; would be settled by the VICE driver object from the installation media, read against revisions B and C.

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
| algorithms | [Bitstream processor instruction set](vice.md#bitstream-processor-instruction-set), [Scalar unit](vice.md#scalar-unit) and [Block summary](vice.md#block-summary); Unknown: the vector instruction set and the microcode's algorithms; the shipped programs are held and their container and opcode statistics are in [microcode](vice.md#microcode-shipped-with-the-irix-installation-media), but no vector function code is named; would be settled by Appendix A of the design specification (printed pages 250 to 391, absent from the copy held) or by matching a program's vector sequence to a known kernel (the JPEG inverse transform in `djpeg.mex`) |
| errata and driver workarounds | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |
| board wiring | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |

Checklist: complete
