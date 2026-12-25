# How the IRIX 6.5.30 IP32 kernel reads the CRIME memory bank registers

The kernel never programs the eight bank controls. The PROM does that before the kernel loads (see
`software/firmware/ip32/prom-memory.md` in the chips workspace). The kernel reads them to size memory and to say which bank a
physical address is in. This page records those readers and what they assume about the layout the PROM leaves.
Object: `usr/cpu/sysgen/IP32boot/kernel.o` of 6.5.30, `.text` offsets. The 6.5.22 and earlier kernels were not read.
No hardware, no guest run. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. The routine
descriptions are in [functions.md](functions.md) (`bank_size`, `szmem`, `last_phys_pfn`, `addr_to_ibank`).

## Register use

- The only three places that build the bank-control address (`0x14000208`, reached through the uncached window at
  `0xb4000208`) load from it: `szmem` (`0x8e18`), `last_phys_pfn` (`0x8f5c`) and the bank locator at `0x10f8c`.
  Nothing stores to the bank controls (established for these sites; a store built from another constant would not be
  found by this search, **inferred** from the register page's statement that no shipped software writes them).
- Accesses are 64-bit loads, matching the specification's doubleword rule for the memory-controller block.
- Size of a bank: 128 MiB if bit 8 is set, else 32 MiB (`bank_size`, `0x10f74`). Bits 7:5 and the selector are not
  used for the size. No bit means "valid".

## Sizing

`szmem` adds the size of bank 0, then for banks 1 to 7 adds a bank's size only if its whole 64-bit register differs
from bank 0's. This relies on the PROM writing every empty bank as a copy of bank 0 (the PROM's last pass). A
configuration where an empty bank holds any other value, for instance the reset values 1 to 7, is counted as
populated, with the size its bit 8 gives (established arithmetic). It then splits the total: pages up to 256 MiB, and
the part above 256 MiB as a second count, both clamped to a caller limit when that is nonzero.
`last_phys_pfn` sums the same way and adds `0x40000000` when the sum exceeds 256 MiB, so RAM above 256 MiB is
addressed through the CRIME full window at physical `0x40000000` plus its decode offset, and RAM below it through the
low alias (established arithmetic; the placement reading is **inferred** and agrees with the public Linux sizing
loop, which adds the same constant to any bank that ends above 256 MiB).

The kernel assumes the banks tile decode offset 0 upward with no gap. It never reads a selector to size, so a hole
between banks would be counted as RAM (inferred from the sum).

## Which bank holds an address

The locator (`0x10f8c`, behind `addr_to_bank` at `0x110e8` and `addr_to_ibank` at `0x11104`) walks banks 0 to 7,
skips any bank whose register equals bank 0's after bank 0 itself, and for each other bank compares the physical
address (top two bits stripped) with the base `selector << 25` after masking it to bits 29:25 (32 MiB part) or 29:27
(128 MiB part). It returns the bank number, or minus one when none matches.

The second result, used by the tile allocator to give each memory-bank boundary its own class, is `2 * bank` plus one
when address bit 26 (128 MiB part) or bit 24 (32 MiB part) is set, else `2 * bank`. That is an internal bank inside
the external bank, taken from an address bit, not from a register field (established arithmetic; reading it as the
SDRAM internal bank or the front/back side of a two-sided DIMM is **inferred**).

## Layout consequences for a model

- A 128 MiB bank with `0x100 | 4k` and a 32 MiB bank with `k` both work with these readers. A selector in a 128 MiB
  register whose low two bits are set would give an unaligned base here (the PROM never writes one).
- Because empty banks must read equal to bank 0's value, a model that resets banks 1 to 7 to their documented reset
  values and then runs the kernel without the PROM sees seven phantom banks.
- Bank registers written by the PROM in the order "128 MiB banks first, then 32 MiB banks" (see the chips page) put
  RAM contiguous from offset 0; the kernel's total and its 256 MiB split agree with that and with nothing else.

## Not read

The page-frame numbering that follows from the sizing results is in [frames above 256 MiB](../../devices/re/memory.md#frames-above-256-mib-the-alias-lands-at-0xc0000000-and-up);
the PROM's memory list stops at 256 MiB, so the kernel learns of the rest from the bank registers alone (established:
PROM 4.18 (`11230c35`) `0x81003e4c` caps its free range with `0x10000000` at `0x81003e6c`, and `szmem` reads the
banks). How `hinv` formats the main memory line was not read. `scrub_memory` is a doubleword load and store of the same location, called from the ECC error path
and from a range scrub; the kernel has no boot-time scrub of all RAM in the routines read here (**inferred**,
absence only in what was read).

## How the PROM programs the banks

Facts here come from the O2 system PROM as shipped (4.8 and 4.18), the PROM authors' own notes in the IRIX 6.5.7
sources, and the chips workspace page
[prom-memory.md](https://github.com/jamesbraid/chips/blob/main/software/firmware/ip32/prom-memory.md). Ratings: **established**
for what the PROM stores and compares; **established** for what the PROM assumes the hardware does.

**Bank control layout.** Bit 8 clear means a 16 Mbit part (32 MiB bank), set means a 64 Mbit part (128 MiB bank).
Bits 4:0 are the selector, compared with physical address bits 29:25 of the CPU-visible address. In 128 MiB mode the
low two selector bits are ignored, so the compare is on bits 29:27. Bits 7:5 are reserved; the IRIX header masks a
bank control with `0x11f`. There is no valid bit and no subbank field (established for the
hardware compare).

**Sizing sequence.**

1. Clear the CRIME memory-control bit that the PROM's headers call ECC enable. The store lands in the CRIME control
   register at bit 0, not in the memory-control register (established from the PROM's own notes).
2. For each bank number `i` from 0 to 7, write banks `i` to 7 with `0x100 | ((A >> 25) & 0x1f)`, where `A` is the
   candidate base address of bank `i`.
3. Store four doublewords: at `A`, at `A + 32 MiB - 8`, at `A + 32 MiB` and at `A + 128 MiB - 8`, then read them
   back. The pattern of matches classifies the bank as 128 MiB (all four hold), 32 MiB (only the first two hold) or
   absent.
4. Final passes: write every 128 MiB bank (selector from the running total), then every 32 MiB bank, then copy bank 0's
   value into every absent bank. The kernel's equal-to-bank-0 test above depends on this last copy.

**Bank 0 and size limits (q0215).** Bank 0 must hold a module, because the PROM's first stage, its stack and the
sizing loop all live in it. The PROM needs at least 20 MiB for its own work, so the smallest legal configuration is
one 32 MiB bank. The PROM reports the total and lists ARCS memory for the first 256 MiB only; nothing in it changes CPU
behaviour with RAM size. The owner's guide says sockets 1 and 2 are always populated and that modules go in pairs of
equal size.

**Mixed sizes (q0216).** Any mix of 32 MiB and 128 MiB banks in any socket order is accepted. The layout is by size
(128 MiB banks first) and then bank number, so the address of a socket's memory depends on what else is fitted. The
PROM prints no per-bank report, only the total.

**Absent bank behaviour (q0214).** The PROM never expects a bus error from the probe. For a bank with no module, the
probe stores must come back unequal to the stored patterns and must not alias bank 0; the final copy-from-bank-0 step
exists so that an address outside every bank fails the compare in the CRIME decoder and raises an error. The IRIX
PROM authors' notes say that a bank whose control matches the address but has no module raises no error and returns
stale memory-bus data (established, from that comment only). A bank shorter than expected is not told apart
from a missing one: only 32 MiB and 128 MiB are recognised.

**Which socket is which bank (q0217).** The PROM prints bank numbers only. The IRIX 6.5.7 kernel's memory-error
printer maps a bank to a socket: banks `2n` and `2n+1` belong to the socket pair numbered `2n+1` and `2n+2`, bank
`2n` being the front side and bank `2n+1` the back side of a double-sided module, and which of the two sockets in the
pair failed is taken from which half of the syndrome is nonzero (established from the kernel source; the owner's
guide numbers the sockets 1 to 8 in four pairs and agrees). Whether a physical single-sided module sits on the front or
the back side, and how a pair is wired to the CRIME data path, is **unknown**, no shipped software or published source depends on it. The
board's memory schematic or a maintenance guide's memory diagram would settle it.
