# CRIME error registers, ECC, watchdog and refresh: what shipped O2 software does

What the IRIX 6.5.30 IP32 kernel, the PROM and the standalone diagnostics write to, read from and expect of CRIME's error registers, ECC, watchdog and refresh counter. Register layouts are in [registers.toml](registers.toml); the MACE PCI half of the error path is in the chips repository, `devices/mace_pci/kernel-errors.md`.

Also called: CRIME error handling; the CPU error address, status and enable registers; the memory error status and address registers; the ECC syndrome, check-bit and replacement registers; `CRMERR` (interrupt 20) and `MEMERR` (interrupt 21); bus error, ECC or parity memory error, watchdog ("dog"), refresh counter.

## Sources

Binaries, sha256: `kernel.o` `ebf09eeae80f3726d7b324e2d829983adee15f79af215d256b6d33ed24cef3b6`; `pcimh.o` `c092a7a45a20151f82e90c524d77fac698efd1d93483fcd0ef04164544cb0cb0`; `os.a` (members `trap.o`, `startup.o`) `9bd72a24c18d8ebc219a37594db140eb1cf7952a1cae9d79745b9db8ed3649f4`; `ide.IP32` `9c2ded7e65b68405131606bc34389872c89307c8089fe2f7df5b01454aafea13`; `symmon.IP32` `12d8ecedae658546c92999b23e3a6526e166d7af8d14ff8cc91fc1a67a69d2d7`; PROM 4.18 `ip32prom.image` `11230c353cb14fcc50ede286df228e169e32fc9e5a2206276ae29c259fafb23c`. Addresses are section offsets for objects, virtual addresses for `ide.IP32` and `symmon.IP32`, image offsets for the PROM. Everything below is established (read from those addresses) unless marked otherwise. These are software expectations, not measurements of a part.

The IRIX 6.5.7 source tree adds two things the shipped binaries lack: the IP32 kernel's error handler with its debug-build ECC injector, and the memory diagnostics for the IP32 PROM debug card, which began as the first CRIME's design verification tests. The debug card is not a shipped product, so what those tests expect is what SGI expected of the CRIME of that time. "The debug-card tests" below means these.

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

## Which processor access sets which error

- Memory space that matches no bank register is a memory address error, not a CPU error. The request sets memory error status (an invalid-address bit 25 to 27 and the CPU bit 18) and the memory error address, raises interrupt bit 21 if enabled, and reaches no memory. Established ([spec] PDF 137 and 145 to 146, Table 6-16); IRIX decodes exactly this combination as a processor bus error.
- Inferred: CPU error status bit 2 and interrupt bit 20 are for an address no chip claims (the reserved ranges of [spec] Table 3-1, PDF 48) or a block read outside memory space ([spec] PDF 227). The specification records the CPU error address on an "invalid address" (Table 5-16, PDF 120) and never defines the term, so the exact set is unknown, including unlisted offsets inside the CRIME window.
- An R10000 waits for no response to a write, so a refused write can only show as the interrupt and the status; a refused read also takes a bus error (established for the processor, [cpu-interface.md](cpu-interface.md#processor-requests-and-completion)).

## Memory sizing raises no error

PROM 4.18, first-stage segment, routine at image offset 0x5bd4:

- It clears bit 0 of CONTROL (0x5c2c to 0x5c44), then maps each of eight 128 MiB windows from physical `0x40000000` uncached through the TLB.
- For window `n` it points bank controls `n` to 7 at that window, so every probe address matches a bank. It stores four doublewords at `+0`, `+32 MiB - 8`, `+32 MiB` and `+128 MiB - 8` of the window and loads them back.
- Its last pass copies bank 0's control into every empty bank (0x6110 to 0x6120).

So no probe is ever an invalid address: an absent bank returns whatever is left on the memory bus, silently (as the IRIX PROM authors note; see [memory-banks.md](../../software/kernel/memory-banks.md#how-the-prom-programs-the-banks)). The scan of the image finds no read or write of `+0x40`, `+0x48`, `+0x250` or `+0x258`. IRIX does not probe: `szmem` (`kernel.o` 0x8e18) only loads the eight bank controls as doublewords and skips those equal to bank 0.

A model must therefore flag nothing for any access that matches a bank register, empty or aliased banks included. Shipped software also expects no error from: 32-bit loads of the ID and bank controls; the PROM's store of 0 to `+0x50` (image 0x83bc) and its store to `+0x270` (0x208); `mlreset`'s store to the read-only `+0x10` (`kernel.o` 0x87bc); accesses to the status at `+0x48`; reads of `+0x58`, which every IRIX bus-error path makes.

## MACE source ID

Bits 6:0 of the memory error status name the MACE block that made the request ([spec] PDF 125 to 126 and 148). The MACE specification says each message between the two chips carries a 6-bit code naming the block (Table 88, PDF 173). The CRIME specification's link chapter agrees: the packets between the two chips carry a 6-bit source tag in bits 37:32, and the read reply goes back to it (established, [spec] PDF 70 to 75). Inferred: CRIME saves that tag in bits 5:0. The memory controller's message is 7 bits ([spec] PDF 125 to 126), no document joins the two fields, bit 6 is unexplained (read 0 by this table), and no shipped software decodes the ID (IRIX prints only that MACE made the access).

| ID | Block |
|---|---|
| 0x00, 0x01 | video input 1: register access, memory read |
| 0x02, 0x03 | video input 2: register access, memory read |
| 0x04, 0x05, 0x06 | video output: register access, memory read, memory write |
| 0x08, 0x0b, 0x0c | Ethernet: register access from CRIME, register read reply, interrupt update |
| 0x09, 0x0a, 0x0d | Ethernet: transmit concatenation buffer, status vector writes, receive data |
| 0x0e, 0x0f | Ethernet: transmit ring, even and odd |
| 0x10, 0x11 | ISA register access: devices, flash ROM |
| 0x12, 0x13 | audio output DMA 1 and 2 |
| 0x14, 0x15 | serial output DMA 1 and 2 |
| 0x16 | parallel port DMA |
| 0x17 | audio input DMA |
| 0x18, 0x19 | serial input DMA 1 and 2 |
| 0x1c, 0x1d, 0x1e | PCI register access: configuration and low windows, I/O, memory |
| 0x20 to 0x2f | PCI prefetch buffers 0 to 15 |
| others | unused or reserved |

The table names the video input codes "memory read" although video input writes memory; which code each block's write requests carry is not stated beyond those listed.

## Soft reset store

PROM 4.18's reset dispatcher (image 0x6a4 to 0x6ec) sends code 1 to a loop that stores `0x400` to CONTROL (0x838 to 0x84c) until the machine resets; a firmware-segment routine does the same (0xe134), and so does `ide.IP32` (0xa00e47a8). The debug card's register header calls `0x400` the R5000's warm reset and `0x800` the soft reset, where the kernel's names are soft and hard reset (established, IRIX source). What `0x400` does on a shipped part is unknown ([register](registers.md#register-control)); the CRIME 1.1 specification's reset chapter would settle it.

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
- The seven-bit MACE source ID (bits 6:0, [values](#mace-source-id)) is never extracted. The memory error code in `kernel.o`, `dobuserr` at 0x102b0 and the decoder at 0x105c4 onward, has no seven-bit mask and reads only the requester bits, 7 and 15 to 18 (established from software).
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

The IRIX source gives the same table and names it the R4000's, which is where the CRIME specification sends the reader ([spec] PDF 146).

- Established (IRIX source, debug-card tests): the check byte of a doubleword is the XOR of the table entries of its set data bits, with no inversion and no constant, so zero data has a zero check byte. All 408 pairs of data and check byte in the tests' tables and notes agree.
- Established (debug-card tests): the check-bit register holds the four check bytes of the last 32-byte line read, the doubleword at offset 0 in bits 31:24 and the one at offset 24 in bits 7:0. The syndrome register uses the same byte order (the field names in [registers.toml](registers.toml)).
- Inferred: each syndrome byte is the stored check byte XOR the check byte of the data read. One wrong data bit then gives its table entry and one wrong check bit gives a single set bit, which is how the kernel decodes it.

## ECC behaviour software expects

All established as software expectations from the debug-card tests unless marked; the status values are for a processor access.

- Memory control bit 1 puts the replacement byte in place of the generated check bits on writes, also while bit 0 (checking) is clear. The tests write bad lines that way and then set bit 0. The kernel's debug-build injector sets bit 1 with checking left on.
- The low byte of the replacement register goes to all four doublewords of the line, as the specification says (PDF 145 and 155): two tests that expect a single wrong check bit only get one on that reading. Some tests write 32-bit values, and the IRIX and Linux headers give a 32-bit mask, but no result depends on bits 31:8. The register test reads back bits 7:0.
- Checking off: reads return the data as stored and narrow writes complete, and neither raises an error.
- Checking on, one wrong bit: doubleword, word, halfword and byte reads return corrected data. A read sets status `0x00940000` (processor, soft, read). A narrower-than-64-bit write sets `0x01140000` (processor, soft, read-modify-write; bit 23 clear). Both raise interrupt 21.
- Checking on, two wrong bits: a read sets `0x00a40000` and a narrow write `0x01240000`. A second hard error before the status is cleared adds bit 22 and leaves the address at the first one.
- The error address is the physical address of the doubleword. Accesses at offsets 4, 6 and 7 of the bad doubleword report offset 0.
- A zero write to the status clears it: the next error reports only its own bits.
- An uncorrectable read also raises an exception on the processor: the handlers step over the faulting load, and the tests' history calls it a Cache Error on the R5000 (Triton) model. Inferred for the R10000 and R12000: a bus error, since their manual raises one for read data flagged uncorrectable ([cpu-interface.md](cpu-interface.md#processor-requests-and-completion)).

## What the diagnostics and PROM add

- `ide.IP32` has no CRIME error-register, ECC, watchdog or refresh test. It reads the bank controls, the ID low word, interrupt status and the timer.
- `ide.IP32`'s rendering TLB test writes each of the 64 single-bit values to the first doubleword of the TLB at physical `0x15001000` and requires the same value back (0xa00c7bf0 to 0xa00c7cd0).
- PROM 4.18 stores 0 to `+0x200`, `+0x18`, `+0x20`, `+0x28` and `+0x50` (image 0x8390 to 0x83bc) and decodes no CRIME error register; no read of `+0x40`, `+0x48` or `+0x250` was found.

## Unknown

- Whether the MACE source ID really is the MACE message code, and what bit 6 is. A CRIME document of its MACE port would settle it.
- Which accesses set CPU error status bit 2. A CRIME chapter defining "invalid address" would settle it.
- Whether a zero write to a status also clears its address register. The specification makes the address registers read-only and describes only new errors writing them, and no software reads an address after clearing the status, so a model may keep it (inferred). A CRIME document would settle it.
- What a soft error latches after an uncleared hard error ([memory.md](../re/memory.md#ecc-coding-read-suppression-and-error-latching)). A specification revision would settle it; no software mixes the two.
- Whether bits 31:8 of the replacement register are stored on a shipped part. A CRIME 1.1 register table would settle it.

## Cold read

Last read at 1c02f2d624f9 on 2026-12-28, this page against the QEMU model: 0 non-hardware gaps left.

An implementer starts from this page, [registers.toml](registers.toml) and, for watchdog and refresh reset values, [the unit page](README.md#reset-errors-timing-and-wiring). Where the QEMU model (`sgi-crime`, `sgi-origami` at b9ee65669ee1) differs from what is here:

- No ECC: check and syndrome registers read 0, the replacement byte is stored but never applied, and no soft, hard or multiple error is raised. The check-bit code and the behaviour above are enough to add it.
- A memory address error records the byte address; the debug-card tests show the doubleword address for ECC errors, and the same is inferred for address errors.
- CPU error status bit 2 is set only for addresses no chip claims (inferred set).

Hardware-only gaps are the five under Unknown, plus the effect of the `0x400` reset bit and which exception an R10000 or R12000 takes on an uncorrectable read.
