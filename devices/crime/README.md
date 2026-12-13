# crime

CRIME memory controller and CPU-interface registers, and the interrupt input bit positions.

Source: published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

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
