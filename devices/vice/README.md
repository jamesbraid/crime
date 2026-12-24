# vice

VICE imaging and compression engine chip, signal processor, bitstream processor, mailbox and DMA channel registers.

Source: published VICE design specification.

Also called: VICE, ICE (the product literature's name), the O2 imaging and compression engine, the MVP unit (`hinv` prints `Video: MVP unit`), and `Vice: DX` or `Vice: TRE` by revision.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [VICE: the imaging and compression engine](vice.md)
- [Bring-up, job start and completion under IRIX](boot.md)
- [Converter jobs: parameter blocks, buffers and results](jobs.md)
- [Microcode: program files, instruction encodings and table formats](microcode.md)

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
| algorithms | [Bitstream processor instruction set](vice.md#bitstream-processor-instruction-set), [Scalar unit](vice.md#scalar-unit) and [Block summary](vice.md#block-summary); Unknown: the vector codes no program uses and the programs' algorithms beyond the names the code fixes; the shipped programs are held, their container and opcode statistics are in [microcode](vice.md#microcode-shipped-with-the-irix-installation-media), and the vector function codes with their evidence are in [microcode](microcode.md#vector-computation); would be settled by Appendix A of the design specification (printed pages 250 to 391, absent from the copy held) or by matching a program's vector sequence to a known kernel (the JPEG inverse transform in `djpeg.mex`) |
| errata and driver workarounds | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |
| board wiring | [Reset, errors, ordering and wiring](#reset-errors-ordering-and-wiring) |

Checklist: complete

## Cold read

Last read at a6208660ec77 on 2026-12-24: 2 gaps fixed, 14 hardware-only, 28 model approximations listed below.

- VICE_ID reads `0xe1` for every part (the model requires `part-id` 225); a revision C part reads `0xe3` per the hinv evidence above.
- Registers the page calls undefined or unknown at reset read zero: MSP_PC, MSP_BadAddr, MSP_EPC, MSP_CAUSE, descriptor words and translation entries. Partial: the reset values of MSP_PC, MSP_BadAddr, MSP_EPC and MSP_CAUSE.
- The output pin is active high (the line is high while VICE_INT and VICE_INT_EN overlap); the page establishes an active-low pin.
- The chip's interrupt line is never connected to CRIME input 31, and the O2 machine does not create the chip.
- VICEMSP_COUNT refuses writes; the page's register table keeps it read/write. Partial: whether VICEMSP_COUNT is writable and its reset value.
- DMA_VICE_PT is 32 bits with the C half always zero. Partial: the width of DMA_VICE_PT (16 or 32 bits).
- MSP_D_RAM keeps bits above 2:0, which the page does not define.
- MSP_SW_INT is decoded as CFC1 selector 23. Partial: whether MSP_SW_INT is CFC1 23 or CTC1 31.
- Channel 2 descriptors follow Table 7 (CTC3/CFC3), not the overview's CTC1/CFC1. Partial: which of PDF 118 and Table 7 is authoritative.
- Table 7's repeated selector 11 is read as 10 for the first channel 2 label. Partial: whether that label is selector 10 or 11.
- The software-interrupt strobes need a write of at least 4 bytes. Partial: whether a narrower write latches BSP_SW_INT or MSP_SW_INT.
- VICE_CFG bit 0 is stored with no effect, and the bus data error cause (VICE_INT bit 6) is never set.
- The translation buffer entry stride is 8 bytes from `0xf000`. Partial: the entry stride of the translation buffer.
- DMA bypass is checked per request against VICE_CFG bit 1, and a descriptor whose local address falls in the translation buffer is refused. Partial: when the bypass permission is sampled, and which register holds the host permission for DMA writes into the buffer.
- A channel reset shows control `0x18` while in reset and keeps the descriptor words and fill value. Partial: what a channel reset clears beyond the state machine and FIFOs.
- STOP lets the staged unit finish, and a channel reset discards it. Partial: whether a unit in flight completes on STOP.
- The 16-bit fill pattern repeats high byte first. Partial: the byte order of the fill pattern (open item e).
- Descriptors are refused for zero width or line count, a width times lines product above 65535, a stride with bit 15 set and more than one line, skip with halt, and edits to the active set. Partial: whether zero means zero or 65536, whether the stride is signed, the skip-and-halt precedence, and what a read-modify of the active descriptor does (open items a, b, c and f).
- DMA_MEM_PT updates before the target check, so a refused request still updates it, and the write-direction update points of DMA_VICE_PT are the model's rule. Partial: the update points of DMA_VICE_PT for writes and for refused requests.
- DMA state codes 4 and 5 and the descriptor-fetch state are never reported. Partial: the descriptor-fetch state code.
- MSP instruction RAM is written in 4-byte units, BSP instruction RAM in 2-byte units, and data RAM byte-granular. Partial: the MSP instruction RAM access width (16 or 32 bits).
- Loads from a denied bank return zero, loads with address errors write zero, and faulted stores write nothing. Partial: the value a faulted load returns.
- After a halt MSP_PC reads the last decoded PC, and a fresh device reads zero. Partial: the MSP_PC value while halted and after reset.
- A halt by reset cuts the pipeline at once, EPC for a delay-slot fault is the delay-slot instruction, and BREAK ignores its code field. Partial: where the reset cut falls in the pipeline, the EPC of a delay-slot fault, and the meaning of the BREAK code.
- Signed overflow on ADD, ADDI and SUB, a halfword at offset 2, and a fetch pair straddling `0x2ffc` stop the model, as does any vector instruction. Partial: the overflow behaviour, the halfword alignment rule and the straddle fetch.
- A faulting jump-and-link still writes its link register. Partial: whether a faulting jump-and-link writes its link register.
- Reset is counted in device clocks, and stable-reference off keeps the chip in reset. The qtest fixture uses a 50 MHz device clock where the spec gives 66 MHz. Partial: the clock the shipped board drives (66 or 60 MHz).
- The BSP, its registers and its mailboxes are refused, so BSP reset values and bring-up have no model value. Partial: the BSP reset values and the BSP_HALT_RESET polarity.
