# crime

CRIME memory controller and CPU-interface registers, and the interrupt input bit positions.

Also called: CRIME (the O2's "CPU, rendering, interconnect and memory engine" ASIC, board IP32), CRIME 1.1 and CRIME 1.5, Petty Crime (the first revision), the O2 memory controller, `crime.o` in IRIX. Its rendering engine and memory transfer engine are separate units here: [re](../re/README.md) and [mte](../mte/README.md).

Source: published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [CPU interface and memory controller: specification text and public-driver use](cpu-interface.md)
- [CRIME.h, the annotated header](CRIME.h)

## Where to find

The rendering engine and the memory controller are documented in [../re/](../re/README.md); the answers to the questions below are there, not on this page.

| Question | Section |
|---|---|
| Which register write commits a primitive (the START offset) | [Commit model](../re/interface-buffer.md#commit-model-one-register-write-starts-a-command-no-ram-command-list): any pixel-pipeline or transfer register offset plus `0x800`; [command sequences](../re/de-2d-drawing.md#rules-that-apply-to-every-sequence); the alias in [CRIME_RE.h](../re/CRIME_RE.h) |
| What interrupt input 26 (interface buffer full) does and when it asserts | [What a CPU sees when the buffer fills](../re/interface-buffer.md#what-a-cpu-sees-when-the-buffer-fills); the kernel handlers in [Inputs IRIX registers](../re/memory.md#inputs-irix-registers) |
| What an invalid or missing TLB entry does, and what a model must raise | [Validity and misses](../re/memory.md#validity-and-misses-pass-7) (the access does not happen; the specification gives no error capture or interrupt for it) |
| The interface buffer's levels, status word and reset | [Interface buffer](../re/interface-buffer.md) |
| How CRIME 1.1 and 1.5 differ and how software tells | The `id` register and `get_crimerev` in [Control, watchdog, time, ECC enable and revision code](../re/memory.md#control-watchdog-time-ecc-enable-and-revision-code-pass-4); the byte-order and mode-stream differences in [the section below](#where-the-cpu-modules-mode-bits-and-byte-order-come-from) |
| Interrupt inputs and the dispatcher | [Interrupt controller as IRIX drives it](../re/memory.md#interrupt-controller-as-irix-6530-drives-it), the interrupt names in [CRIME.h](CRIME.h) |

## Used by

- [Context save and restore (IRIX 6.5.30, O2)](../../software/kernel/context.md)
- [Functions by role](../../software/kernel/functions.md)
- [Graphics ioctl interface (IRIX 6.5.30, O2)](../../software/kernel/ioctls.md)
- [libGLcore: the OpenGL entry points](../../software/opengl/gl-entry-points.md)
- [libGLcore internal routines by unit](../../software/opengl/libglcore.md)
- [libGLcore to CRIME command stream](../../software/opengl/opengl.md)
- [SGI frame-buffer layer in the X module (`nfb`)](../../software/xsgi/nfb-layer.md)

## Where the CPU module's mode bits and byte order come from

Question: on the O2 where do the R5000, RM52xx, RM7000 and R10000/R12000 get their mode bits (ModeIn stream, EndBit, MemEnd) at reset, and can firmware change byte order for the next reset? The long form, with every source, is [reset-byte-order.md](https://github.com/jamesbraid/chips/blob/main/platforms/ip32/reset-byte-order.md) and [cpu-module-connector.md](https://github.com/jamesbraid/chips/blob/main/platforms/ip32/cpu-module-connector.md) in the chips repository. Labels as in [AGENTS.md](../../AGENTS.md).

- **R10000 and R12000 (established for the R10000, CRIME 1.5 specification chapter 8 and the R10000 manual; the specification only anticipates that the R12000 sequence is the same).** The mode word is a 64-bit word in a serial ROM on the CPU module. CRIME clocks it out (`MODE_CLK` out, `MODE_DIN` in) at power-on and at every cold reset and hands it to the processor over SysAD; CRIME has no pin that writes the ROM. The word is stored bit-reversed, so ROM bit 0 is SysAD bit 63. Byte order is mode bit 15 (`MemEnd`, 1 = big-endian), which the processor copies to Config bit 15; the specification recommends 1, with `Kseg0CA` 3 and a 1 MiB secondary cache. CRIME learns the byte order from the same stream, and its CPU Interface Control bit 8 ("Endianness", 1 = big) is read-only with no reset value.
- **R5000, RM52xx and RM7000 (established for the processor, inferred for the O2 module wiring).** The processor reads its own 256-bit boot-mode stream on its `ModeIn` pin after `VccOk`, clocked by `ModeClock`. CRIME 1.1 has no mode-stream pin, so CRIME does not carry the stream (the 1.5 specification's list of pins removed because only the R5000 family used them has no mode-stream pin, and `MODE_CLK` and `MODE_DIN` are among the 17 pins added in 1.5). Mode bit 8 (`EndBit`) gives the byte order and is ORed with the processor's `BigEndian` input pin: to let the pin decide, the stream bit is programmed 0; to let the stream decide, the pin is grounded. A warm reset does not re-read the stream; only a cold reset (`VccOk` low for 64 clocks and `ColdReset*` low for 64K clocks) does. A third-party replacement-PROM project shows an 8-pin serial PROM footprint on these modules, but that is a hint and not evidence; where the module wires `BigEndian` is in no held document (unknown).
- **Can firmware pick little-endian for the next reset? No path is known (established that no held source, PROM, kernel or public driver does it).** The CRIME header's endianness bit (control bit 8) is defined in the IRIX source and in both public drivers and is never tested by any of them; the Linux port supports big-endian only. The PROM (4.8 and 4.18) writes no byte-order control and reads no Config bit 15. The only software-reachable reset is CRIME control bit 11 (hard reset, the same bit PROM and kernel use; the IRIX header names it hard reset and bit 10 soft reset), which on an R10000 re-runs the mode-word load but with the same ROM contents. For the R5000 family whether bit 11 even pulses `VccOk` is unknown. Software cannot alter the ROM. The processor manuals say software cannot change the system-interface endianness; the manuals' reverse-endian bit changes only the processor's internal reinterpretation.
- **CRIME 1.1 `Big_Endian` and warm reset.** CRIME 1.1 supported a warm reset for the R5000 that 1.5 dropped (specification chapter 8, revision notes), so control bit 10, "not used in CRIME 1.5", was probably it (inferred). Neither the `Big_Endian` pin nor a warm reset gives firmware any say in the byte order: no held source shows software reaching the pin or the stream. Whether CRIME 1.1's `Big_Endian` setting compensates the data lanes for a little-endian processor is unknown (see the little-endian section of [../re/memory.md](../re/memory.md#cpu-access-widths-and-a-little-endian-processor-2026-11-27)).
- **Kernel side.** For an implementation byte of `0x23` or more the kernel's early reset code writes control bits 13:12 both to 1 and bit 9 to 0 (the IRIX header names bit 13 `TRITON_SYSADC` and bit 12 `CRIME_SYSADC`, the SysAD check controls); for lower values it clears bits 13:12 and bit 9. See [../../software/kernel/r5000.md](../../software/kernel/r5000.md).
- **Unknown, and what would settle it.** (1) The R5000 and RM7000 module's `ModeIn` and `BigEndian` wiring and the serial ROM part fitted: the CPU module schematic or a decoded photograph of the module. (2) What EC and EP the stock modules' streams carry: no shipped software reads them, so only the stream contents would show it. (3) Whether CRIME 1.1's control bit 11 restarts `VccOk`: the CRIME 1.1 specification, which is not held. No shipped software or published source depends on any of the three.

## Reset, errors, timing and wiring

Source for this section: the CRIME 1.5 specification, revision 0.3 of 2 June 1997 (the draft this repository calls the specification). Every value here is **established for the revision it describes**; no shipped part has been read, and the shipped IRIX kernel names some fields differently (see [registers.md](registers.md#register-control)), so shipped parts may differ. Page numbers are the PDF pages cited in [registers.toml](registers.toml).

**Reset values.** All interrupt registers (status, enable, software, hardware), the watchdog, the timer, the CPU error address and the memory error status, address, syndrome and check registers reset to 0. Memory control resets to 0 (ECC off, replacement off). Control resets to `0x20`: the load-ignore ("JUICE") threshold field is `001` and the watchdog is off; bit 8 is the endianness strap and has no reset value. Bank control register n resets to n with the SDRAM size bit clear (16 Mbit parts). The ID register's reset is B1 in the 1.5 table, with the note that CRIME 1.1 reads A1 and the first revision (Petty Crime) A0; the shipped graphics probe accepts only the A family ([registers.md](registers.md#register-id)). The refresh counter resets to a "count value" the specification does not give, and the CPU error status bits 8:3 reset to undefined. The specification has no row for the CPU error enable and VICE error address offsets: unknown, no shipped software or published source depends on them; would be settled by the CRIME 1.1 or a later 1.5 specification revision, or a register read on hardware.

**Error behaviour.** A CPU programmed-I/O error (illegal address; SysAD parity errors are no longer supported in 1.5) records address bits 33:2 in the CPU error address register and sets bit 2 of the error status, which is cleared by software, and raises the CPU interface error interrupt. A memory error records its source (CPU, VICE, GBE, rendering engine or MACE, with the client's source id), kind (soft, hard, multiple hard, ECC read in a read-modify-write, or an invalid address on a read, write or read-modify-write) and the 30-bit address in the memory error registers, clears by software, and raises the memory error interrupt. ECC uses single-error-correcting, double-error-detecting codes, 8 check bits per 64 data bits, on the 256-bit memory word; a single-bit error is corrected on the way out, an uncorrectable one is flagged to the client with the bad data; ECC is always generated on writes and a client may switch checking off per read, which forces the syndrome to zero. The check-bit and replacement registers exist to test the ECC logic, and a 1 GB no-ECC alias of memory lets the CPU read raw contents during ECC fix-up ([address map](../re/memory.md#the-map-established-spec-pdf-47-48-table-3-1)). CRIME does not check or generate the processor's SysAD check bits for the R10000 or R12000 or for VICE. Note a conflict inside the specification: the prose of section 5.7.2.3 calls bit 20 of the interrupt status the memory error, while Table 5-10 and the IRIX header put the CPU interface error at bit 20 and the memory error at bit 21; the table and the header agree and are used here. What a missing or invalid translation raises on the rendering side is in [re/memory.md](../re/memory.md#validity-and-misses-pass-7).

**Timing and arithmetic.** The CRIME timer runs at about 66.7 MHz and the watchdog counter advances once per 64 timer cycles, so bit 19 sets after 2^19 x 64 / 66.7 MHz = 0.5 s. CRIME 1.1 then did a soft reset and, if software had still not cleared it, a hard reset 0.5 s later; CRIME 1.5 has no warm reset, so a cold reset follows at 1.0 s with only an internal flag set at 0.5 s. Power-on reset needs more than 1 ms for the supplies to settle; cold reset assumes stable power and clocks. The software cold reset is bit 11 of control; soft reset (bit 10) is not supported. SDRAM timing assumptions are in [memory.md](../re/memory.md#sdram-timing-assumptions-in-the-specification). The exact ECC check-bit matrix is not in the specification: unknown, would be settled by the CRIME design files or by a hardware read of the check-bit register after writes of known data; the bank-decode arithmetic is in [memory.md](../re/memory.md#where-memory-sits-established-spec-pdf-135-153-linux-ip32-memoryc).

**Board wiring.** CRIME connects to the R10000 or R12000 over SysAD with the SysAD check pins pulled up; it drives the processor's SysReset* and reads the mode ROM that sets the processor's boot modes ([below](#where-the-cpu-modules-mode-bits-and-byte-order-come-from)). MACE is on a 32-bit multiplexed bus with token-in, token-out and two write-acknowledge lines, and delivers 16 interrupt bits as data and mask over that bus (status bits 15:0). The GBE is on a 64-bit multiplexed bus with token lines (4 interrupt-set signals become status bits 19:16, edge sensitive); VICE has a dedicated interrupt input (bit 31). Memory is 256 bits wide behind 8 banks. The spec's pin reset state table (Table 8-2) is marked as needing update, so reset pin states are not relied on here; board-level strap pins and their routing on the O2 motherboard are not in the specification: unknown, would be settled by the O2 motherboard schematic, not held.

**Errata and workarounds.** The only documented one is the speculative-load ("JUICE") workaround: control bits 7:5 choose a physical address limit (8 MB by default) above which coherent loads are ignored, because the R10000 can speculatively issue them ([memory.md](../re/memory.md#speculative-load-workaround-the-juice-limit)). IRIX also writes the SysAD check controls in control bits 13:12 for implementations of `0x23` or more ([above](#where-the-cpu-modules-mode-bits-and-byte-order-come-from)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers), [the annotated header](CRIME.h) and, for what the specification leaves open about access widths and the error, ID and timer registers, [CPU interface notes](cpu-interface.md) |
| reset values | [Reset, errors, timing and wiring](#reset-errors-timing-and-wiring) |
| bring-up sequence | Software expectation (IRIX kernel code, not a hardware source): [Initialisation as IRIX writes it](../../software/kernel/reset.md#initialisation-kcrime_initcrimeinithw) and [what IRIX does](../re/memory.md#what-irix-does-software-expectation-kernel-listings) |
| interrupts | Software expectation for which inputs IRIX uses, [Interrupt controller as IRIX drives it](../re/memory.md#interrupt-controller-as-irix-6530-drives-it) |
| DMA and descriptor formats | [Rendering TLB formats](../re/memory.md#details) (the tile and linear translation entries that name memory for the rendering engine), [CPU address windows and aliases](../re/memory.md#cpu-address-windows-and-aliases-pass-6), the [memory transfer engine](../mte/mte.md) and, for the MACE and VICE masters, [PCI on the O2](../mace/README.md#pci-on-the-o2-answers-to-the-questions-that-land-here) and [VICE address translation](../vice/vice.md#address-map-and-translation) |
| byte order | [Where the CPU module's mode bits and byte order come from](#where-the-cpu-modules-mode-bits-and-byte-order-come-from) and [CPU access widths and a little-endian processor](../re/memory.md#cpu-access-widths-and-a-little-endian-processor-2026-11-27) |
| error behaviour | [Reset, errors, timing and wiring](#reset-errors-timing-and-wiring) and [CPU error registers and the error interrupt group](cpu-interface.md#cpu-error-registers) |
| timing and ordering | [Reset, errors, timing and wiring](#reset-errors-timing-and-wiring) and [SDRAM timing](../re/memory.md#sdram-timing-assumptions-in-the-specification) |
| revision differences | [Where to find](#where-to-find) (CRIME 1.1 against 1.5) |
| software expectations | [Inputs IRIX registers](../re/memory.md#inputs-irix-registers) and [Registers by access site](../re/memory.md#crime-registers-by-access-site-6530) |
| pixel formats and arithmetic | CRIME 1.5 chapter 7 is the rendering engine, so the pixel pipeline is part of this chip: [Pixel arithmetic](../re/pixel-arithmetic.md#depth), [16-bit texel types](../re/memory.md#16-bit-texel-types-4-to-8), [Rendering TLB formats](../re/memory.md#details) and the tile layouts in [mte](../mte/mte.md) |
| algorithms | [Reset, errors, timing and wiring](#reset-errors-timing-and-wiring) (watchdog arithmetic, ECC, bank decode) |
| errata and driver workarounds | [Reset, errors, timing and wiring](#reset-errors-timing-and-wiring) |
| board wiring | [Reset, errors, timing and wiring](#reset-errors-timing-and-wiring) |

Checklist: complete
