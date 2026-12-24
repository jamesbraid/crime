# CRIME error registers, ECC, watchdog and refresh: what shipped O2 software does

What the IRIX 6.5.30 IP32 kernel, the PROM and the standalone diagnostics write to, read from and expect of CRIME's error registers, ECC, watchdog and refresh counter. Register layouts are in [registers.toml](registers.toml); the MACE PCI half of the error path is in the chips repository, `devices/mace_pci/kernel-errors.md`.

## Sources

Binaries, sha256: `kernel.o` `ebf09eeae80f3726d7b324e2d829983adee15f79af215d256b6d33ed24cef3b6`; `pcimh.o` `c092a7a45a20151f82e90c524d77fac698efd1d93483fcd0ef04164544cb0cb0`; `os.a` (members `trap.o`, `startup.o`) `9bd72a24c18d8ebc219a37594db140eb1cf7952a1cae9d79745b9db8ed3649f4`; `ide.IP32` `9c2ded7e65b68405131606bc34389872c89307c8089fe2f7df5b01454aafea13`; `symmon.IP32` `12d8ecedae658546c92999b23e3a6526e166d7af8d14ff8cc91fc1a67a69d2d7`; PROM 4.18 `ip32prom.image` `11230c353cb14fcc50ede286df228e169e32fc9e5a2206276ae29c259fafb23c`. Addresses are section offsets for objects, virtual addresses for `ide.IP32` and `symmon.IP32`, image offsets for the PROM. Everything below is established (read from those addresses) unless marked otherwise. These are software expectations, not measurements of a part.

"No access found" below means a scan that follows `lui`/`ori`/`addiu` constants through `kernel.o`, every other IP32boot object and archive, `ide.IP32`, `symmon.IP32` and the PROM image. The same scan finds the neighbouring registers, but an address loaded from memory would escape it.

## Start-up and normal running

| Register | What is done | Where |
|---|---|---|
| CPU error status `+0x48`, memory error status `+0x250` | stored 0, before CONTROL is rewritten | `mlreset`, `kernel.o` 0x8760, 0x8768 |
| CPU error enable `+0x50` | stored 0x3ff, only when the revision code is 0 (ID low nibble and upper word both zero) | `kernel.o` 0x89a0; the PROM stores 0 at image 0x83bc |
| CONTROL `+0x08` | bit 9 (watchdog enable) cleared; bits 13:12 per CPU | `kernel.o` 0x87ac |
| watchdog `+0x30` | stored 0, once; no other access found | `kernel.o` 0x887c |
| memory control `+0x200` | 1 by `ecc_enable`, 0 by `ecc_disable` | `kernel.o` 0x9254, 0x9268 |
| refresh counter `+0x248` | no access found | scan above |

- ECC is on by default: the switch `ecc_checking_enabled` is 1 in `.sdata` and a boot argument can override it. `ecc_enable` stores 1 only after `ecc_meminit` has recorded that memory was written (`kernel.o` 0x920c to 0x925c; `startup.o` calls `ecc_meminit` at 0xa4 and `ecc_enable` at 0x1ec). `ecc_disable` also runs on the uncorrectable-error, dump and power-down paths.
- No software read polls the error registers or the watchdog periodically. The watchdog is never armed.

## Interrupt registration and handlers

- `mlreset` registers one handler, `buserror_intr` (`trap.o` 0x32dc), on CRIME inputs 21 and 20 at priority 3 (`kernel.o` 0x8830 to 0x885c). `pcimh.o` registers the MACE PCI error handler on input 7 (`pcimh_attach` 0x4c) and, from `pcimh_intr_connect` (0x1a0c), the PCI device inputs among 0 to 15.
- `crmerr_intr` (`kernel.o` 0x9f54, "CRIME/VICE error", a panic) and `pci_error_intr` (0x10b48) are referenced by no IP32boot object, so this kernel installs neither.
- `buserror_intr` calls `dobuserr`. A zero return sends SIGBUS to a user-mode process and panics (`k_trap`) in kernel mode. `dobuserr` returns zero for a CPU error and for an interrupt that finds no error bit at all. **A model must not raise input 20 or 21 with both status registers empty.**
- `dobuserr` first copies, in this order, `+0x48`, `+0x40`, `+0x250`, `+0x258`, `+0x58`, `+0x268`, `+0x260` into variables, then stores 0 to `+0x48` and `+0x250` (`kernel.o` 0xff08 to 0xff4c). It never writes the address, syndrome, check or VICE registers.
- The data and instruction bus-error vectors (`VEC_dbe` 0x1c2d4, `VEC_ibe` 0x20ddc) latch `+0x48`, `+0x40`, `+0x250`, `+0x258`, `+0x58`, store 0 to `+0x250` and `+0x48`, read both back, clear the MACE PCI flags, and use the same decoders (`dobuserre` 0x1026c reads `+0x268` and `+0x260`). So a refused processor read must leave CRIME's status and address registers set when the exception is taken.
- `symmon.IP32`'s exception handler also saves `+0x270` with the others (0xa00104c8 to 0xa0010538).

## Probing for absent hardware

`badaddr`, `badaddr_val`, `wbadaddr` and `wbadaddr_val` (`kernel.o` 0x14270 on) store 0 to `+0x48` and `+0x250`, read both back, clear the MACE flags, make the access, read CONTROL, then read HARDINT `+0x28` and test `0x300080` (bits 21, 20 and 7). Non-zero means the access failed. So a failed access, read or write, must show in HARDINT by the next read, and HARDINT bits 20 and 21 must drop when the status registers are zeroed (inferred from the clear-then-test order; an earlier error would otherwise fail every later probe).

## CPU error status bits, as IRIX prints them

Revision code 0 uses `print_buserr_rev0` (0x103fc), any other `print_buserr_rev1` (0x102ec). Each set bit is named in the message; only the named bits are tested.

| Bit | Revision 0 | Later revisions |
|---|---|---|
| 0 | invalid register address | CPU write parity error |
| 1 | invalid write address | VICE write parity error |
| 2 | SysCMD parity error | CPU invalid address |
| 3 | SysAD parity error | not tested |
| 4 | illegal instruction | not tested |
| 5 | VICE invalid address | not tested |
| 6 | VICE SysCMD parity error | not tested |
| 7 | VICE SysAD parity error | not tested |
| 8 | VICE illegal instruction | not tested |
| 9 | invalid read address | not tested |

On revision 0 the CPU message prints only when one of bits 0, 1, 2, 4 or 9 is set (mask `0x217`), so bit 3 alone prints nothing.

On later parts bits 0 and 2 are a CPU bus error and bit 1 goes to `vice_err`, which in this build returns 0 at once (0x1d554). The messages print the CPU error address unshifted, including on the VICE lines.

## Memory error status and ECC handling

`dobuserr` looks at memory status only when a requester bit is set (mask `0x78080`). The decoder at 0x105c4 wants exactly one of them: bit 7 MACE, 15 rendering engine, 16 GBE, 17 VICE, 18 CPU. It wants exactly one of the type bits (mask `0x0e700000`): 20 soft, 21 hard, 22 multiple, 25/26/27 invalid address on read, write, read-modify-write; anything else prints "unknown". Bit 24 turns a soft, hard or multiple "read" message into "read-modify-write".

- Invalid address (any of bits 25 to 27): a bus error, or the VICE path when bit 17 is set.
- Otherwise an ECC error. `ecc_error_correction` (0xff50) corrects only when bit 21 is clear and bits 24, 23, 20 are exactly `0,1,1` or `1,0,1`. It rewrites the doubleword at the error address (rounded down to 8, through the `0x40000000` memory window), stores 0 to `+0x250` and reports success.
- Anything else is uncorrectable: SIGBUS to a user process, or `ecc_disable` and "IRIX Killed due to Memory Error".
- The seven-bit MACE source ID (bits 6:0) is never extracted. The memory error code in `kernel.o`, `dobuserr` at 0x102b0 and the decoder at 0x105c4 onward, has no seven-bit mask and reads only the requester bits, 7 and 15 to 18 (established from software). Its value for the Ethernet client is unknown (see Unknown).
- The R5000-path cache error handler `ecc_handler` also reads these registers when bit 17 of the saved CP0 Config is set (inferred: no secondary cache). It takes the address from `+0x258` when memory status has bits 18 and 21 (`0x240000`), else from `+0x40` when CPU status has `0x201` or `0x5`, and stores 0 to the register it used (0xd9ec to 0xdcc4). The R10000 handler reads none of them.

## ECC syndrome encoding

`log_ecc_err` (`kernel.o` 0x100a0) takes the syndrome register as one byte per 64-bit quarter, picks the lowest non-zero byte, and names the bit in error. A byte with one bit set is a check-bit error (that bit). Otherwise it looks the byte up in a 64-entry table at `.rodata`+0x1898; the index is the data bit. The table, data bits 0 to 63 in order:

```
13 23 43 83 2f f1 0d 07  d0 70 4f f8 61 62 64 68
1c 2c 4c 8c 15 25 45 85  19 29 49 89 1a 2a 4a 8a
51 52 54 58 91 92 94 98  a1 a2 a4 a8 31 32 34 38
16 26 46 86 1f f2 0b 0e  b0 e0 8f f4 c1 c2 c4 c8
```

All 64 are distinct and of odd weight (56 of weight 3, 8 of weight 5), a single-error-correcting, double-error-detecting code, as the specification says (PDF 144). Two software quirks: the search stops at index 62, so data bit 63 (`c8`) is reported as -1; and when the low 16 bits are zero, bytes 2 and 3 are numbered as bytes 0 and 1, with the difference carried only in the DIMM name printed.

- Inferred: check bits are the XOR of the table entries of the set data bits.
- Unknown: whether the stored check byte is inverted or offset by a constant. No shipped software generates check bits or writes `+0x270` as data. A CRIME or R4000 document giving the generator would settle it.

## What the diagnostics and PROM add

- `ide.IP32` has no CRIME error-register, ECC, watchdog or refresh test. It reads the bank controls, the ID low word, interrupt status and the timer.
- `ide.IP32`'s rendering TLB test writes each of the 64 single-bit values to the first doubleword of the TLB at physical `0x15001000` and requires the same value back (0xa00c7bf0 to 0xa00c7cd0).
- PROM 4.18 stores 0 to `+0x200`, `+0x18`, `+0x20`, `+0x28` and `+0x50` (image 0x8390 to 0x83bc) and decodes no CRIME error register; no read of `+0x40`, `+0x48` or `+0x250` was found.

## Unknown

- The MACE source ID that the Ethernet client sets in bits 6:0 of the memory error status. The specification defines the field and gives no value per subsystem ([crime] PDF 153; the reading is in [memory.md](../re/memory.md#ecc-coding-read-suppression-and-error-latching)). Settled by a CRIME or MACE revision that tabulates the request message values.
- Whether a part clears the status latches on a zero write (all software assumes so) and whether that also clears the address registers. Settled by a CRIME document.
- What sets "multiple errors" and which bit a second error keeps: see [memory.md](../re/memory.md#ecc-coding-read-suppression-and-error-latching).
