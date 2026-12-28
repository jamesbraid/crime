<!-- generated from devices/crime/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 53d1de48a94c6e94cf03ba0432a9a5c9cc0fc604284ed76ba8c138505776f9e4 -->

# O2 CRIME memory controller and CPU interface registers

CRIME memory controller and CPU-interface registers, and the interrupt input bit positions. Also called the O2 memory controller, the CPU interface or the 0x14000000 block; the IRIX names start CRM_.

Unit `crime`, macro prefix `CRIME`.
Default source: published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `id` | 0x0 | r | 64 |  |  | 0xa1 (established; low byte: the only value the shipped graphics probe accepts (see ID_LOW_BYTE_SHIPPED), and the CRIME 1.5 specification note giving 0xa1 for CRIME 1.1; the kernel get_crimerev reads revision 1.1 as a nonzero low nibble with a zero upper word, and classes an upper word of 1 as 1.3 and any other nonzero upper word as 1.4, so 1.3 and 1.4 differ in the upper bits. Table 5-8 gives 0xb1 for revision 1.5, which the graphics probe refuses) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `control` | 0x8 | rw | 64 |  |  | 0x20 (inferred; CRIME 1.5 specification, Table 5-9 (PDF 114 to 115): bits 13:9 and 4:0 reset to 0 and bits 7:5 to 001; bit 8 is the endianness strap, reset not applicable) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `intstat` | 0x10 | r | 64 |  |  | 0x0 (CRIME 1.5 specification rev 0.3, Table 5-10 (PDF 116), every bit 0; established for the revision the draft describes, no shipped part has been read) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `intmask` | 0x18 | rw | 64 |  |  | 0x0 (CRIME 1.5 specification, Table 5-11) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `softint` | 0x20 | rw | 64 |  |  | 0x0 (CRIME 1.5 specification, Table 5-12) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `hardint` | 0x28 | rw | 64 |  |  | 0x0 (CRIME 1.5 specification rev 0.3, Table 5-13 (PDF 117 to 118), every bit 0; established for the revision the draft describes, no shipped part has been read) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `watchdog` | 0x30 | rw | 64 |  |  | 0x0 (CRIME 1.5 specification, Table 5-14) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `timer` | 0x38 | rw | 64 |  |  | 0x0 (CRIME 1.5 specification, Table 5-15) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `cpu_error_addr` | 0x40 | r | 64 |  |  | 0x0 (CRIME 1.5 specification rev 0.3, Table 5-16 (PDF 120), bits 31:0 0; established for the revision the draft describes, no shipped part has been read) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `cpu_error_stat` | 0x48 | rw | 64 |  |  | 0x0 (inferred) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `cpu_error_ena` | 0x50 | rw | 64 |  |  | unknown | inferred | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `vice_error_addr` | 0x58 | r | 64 |  |  | unknown | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `mem_control` | 0x200 | rw | 64 |  |  | 0x0 (CRIME 1.5 specification, Table 6-13) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `mem_bank_control` | 0x208 | rw | 64 | 8 |  | unknown | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `mem_refresh` | 0x248 | rw | 64 |  |  | unknown | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `mem_error_stat` | 0x250 | rw | 64 |  |  | 0x0 (CRIME 1.5 specification rev 0.3, Table 6-16 (PDF 153), every bit 0; established for the revision the draft describes, no shipped part has been read) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `mem_error_addr` | 0x258 | r | 64 |  |  | 0x0 (CRIME 1.5 specification rev 0.3, Table 6-17 (PDF 154), bits 29:0 0; established for the revision the draft describes, no shipped part has been read) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `mem_error_ecc_syn` | 0x260 | r | 64 |  |  | 0x0 (CRIME 1.5 specification rev 0.3, Table 6-18 (PDF 154), every bit 0; established for the revision the draft describes, no shipped part has been read) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `mem_error_ecc_chk` | 0x268 | r | 64 |  |  | 0x0 (CRIME 1.5 specification rev 0.3, Table 6-19 (PDF 154), every bit 0; established for the revision the draft describes, no shipped part has been read) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `mem_error_ecc_repl` | 0x270 | rw | 64 |  |  | 0x0 (CRIME 1.5 specification, Table 6-20) | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |
| `cpu_error_stat_15` | 0x4048 | rw | 64 |  |  | unknown | inferred | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |

### Register `id`

The CPU interface registers, 0x14000000 to 0x14004048, take double-word accesses only (established, [spec] PDF 113). The same page asks, with a question mark, whether the memory control and rendering addresses follow that rule too. PDF 149 settles the memory-control block (see mem_bank_control); rendering-engine access widths are documented with the re unit. The PROM reads this register's low word with a 32-bit load at +4 (established as a software expectation). Table 5-8 gives the 1.5 reset value as 0xb1, and its note gives the CRIME 1.1 ID as 0xa1 (established, [spec] PDF 114). The graphics probe in the shipped IRIX kernel reads the low byte and accepts the part only when bits 7:4 are the family 0xa and the byte is not 0xa0. The reset column below is 0xa1, the byte shipped parts read (established: public OpenBSD and NetBSD dmesg captures and the gfxinfo captures); the 1.5 draft's own table reset is 0xb1 (established, [spec] Table 5-8, PDF 114), a value no shipped part has been seen to read. Unknown: whether any fitted part reads 0xb1; would be settled by an ID read from an O2 whose graphics probe is refused.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `family` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 3:0 | `rev` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `control`

The shipped IRIX early-reset code writes bits 13:12 and 9 of it. The reset 0x20 is the specification's juice_mode reset alone; the endian strap in bit 8 is not part of it. Inferred for shipped parts: the specification describes revision 1.5, the shipped IRIX kernel header names bits 7:0 as queue high-water marks instead (bits 7:4 write buffer, bits 3:0 command queue, in NetBSD and Linux too), with no stated compare or reset value, and no shipped software depends on the reset state of bits 7:0 (the kernel's early reset code reads the register and writes it back with only bits 13:12 and 9 changed). Software expects bits 13:12 clear after a reset: a reset-dump build's non-maskable-interrupt path restarts the PROM when both are clear (established).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13 | `sysadc_gen_enable` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Table 5-9 (PDF 114) defines this bit as parity generation from CRIME to an R5000 and marks it not used in CRIME 1.5; no shipped part has been read. |
| 12 | `sysadc_check_enable` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Table 5-9 (PDF 114) defines this bit as CRIME's check of SysADC on data coming from an R5000 and marks it not used in CRIME 1.5; no shipped part has been read. |
| 11 | `cold_reset` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The 1.5 draft (Table 5-9, printed page 5-26) says a write of 1 resets the system with power-on reset. Whether the shipped O2 does that on this write is unknown; see questions/README.md. |
| 10 | `soft_reset` | unknown |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Table 5-9 (printed page 5-27) marks it not used in CRIME 1.5, and the open-issues list says it is not supported for R10000. PDF 215 to 216 says revision 1.1 has a warm reset in which only SysRst is asserted to the processor and no mode word is read, and that 1.5 does not. Inferred: where it works it resets the processor only and leaves CRIME registers and memory alone. The shipped PROM and diagnostics store this bit in a loop that only a reset ends (addresses in errors.md), so a model that accepts the write and does nothing leaves the guest looping. Whether shipped parts honour it is unknown. |
| 9 | `watchdog_enable` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 8 | `endian` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Read-only, reset not applicable: 0 little endian, 1 big endian, set by the processor mode word (established, [spec] Table 5-9, PDF 115). No shipped code or public driver tests it. |
| 7:5 | `juice_mode` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Load-ignore threshold for coherent loads, the R10000 speculative-load workaround: a coherent block read above the limit gets a bus error response instead of data. 001 is 8 MiB, 010 to 111 raise it in 4 MiB steps to 32 MiB and 000 refuses every coherent load; other reads are unaffected. Resets to 001 (established, [spec] PDF 114 to 115, Table 5-9). IRIX leaves the field alone. |

### Register `intstat`

Read-only (established, [spec] Table 5-10, PDF 116). Each bit is the OR of the matching bit of the hardware interrupt register and of the software interrupt register (established, [spec] PDF 106). The shipped IRIX dispatcher reads its low 32 bits ANDed with the saved mask.

### Register `intmask`

A status bit reaches the processor only when the same bit here is set. The status register is ANDed with this one, bit for bit, to make the interrupts (established, [spec] PDF 106 and PDF 233). Table 5-11 (PDF 117) gives bits 31:0 as read/write, 1 enabling, reset zero. It has no row for bits 63:32, so their effect on the hardware is unknown; a write and read-back of the upper word on a fitted part would settle whether they are stored. The shipped IRIX entry path saves it and installs a per-priority mask.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `enable` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `softint`

The shipped IRIX kernel's two software interrupts are inputs 28 and 29; that this word raises them is inferred from the kernel's software-interrupt use and the public NetBSD names. Table 5-12 (PDF 117) gives bits 31:28 as read/write. Linux treats 28 to 30 as software causes, so a write of bit 30 raising its input is inferred. What bit 31, the VICE position, does is unknown; a write and an interrupt status read on a fitted part would settle it.

### Register `hardint`

Table 5-13 (PDF 117 to 118) marks these bits edge-sensitive: 30 (CPU SysCorErr), 24 to 22 (rendering idle, full and empty) and 19 to 16 (GBE). It marks 27 to 25 (rendering idle, full and empty levels) level-sensitive. The table leaves the other status bits unlabelled (established). An edge cause stays set after its source goes away until software clears it here, and latches again at once if the source is still asserted; a level cause follows its source (established, [spec] section 5.7.6, PDF 111). The shipped IRIX retrace and pre-blank handlers acknowledge by clearing bit 16 or 17 of this word with a read-modify-write.

### Register `watchdog`

The shipped IRIX kernel writes zero at start-up and never arms it. No shipped software reads this register: a constant-address scan of the shipped PROM, kernel and standalone programs finds only that store. The flag bits public software names differ: the IRIX header and Linux use bits 16 and 19, NetBSD's comment uses bits 32 and 31. In the specification's layout the count advances once per 64 timer ticks and reaching bit 19 (0.5 s) is the timeout: revision 1.1 soft-resets then and hard-resets after a second timeout, revision 1.5 only sets bit 20 and cold-resets at 1.0 s (established for the specification).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20 | `warm_reset_timeout` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The specification's "Watchdog soft (warm reset) Time Out" flag, 1 once the watchdog has timed out (Table 5-14). CRIME 1.5 has no warm reset, so it only records the first timeout before a cold reset (established, [spec] Table 5-14). Inferred: it survives the warm reset of revision 1.1, whose second timeout depends on it. Whether it survives the cold reset is unknown (the reset column of Table 5-14 says 0). Writing 0 to the register clears it (the bit is read and write). Whether clearing CONTROL bit 9 alone clears it is unknown; IRIX clears the enable and separately writes 0. The public IRIX header places its watchdog flags at other bits; the specification's layout is used here. |
| 19:0 | `count` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `timer`

Free-running counter. The specification defines bits 31:0 as read/write with reset zero and gives no field above bit 31 (established, [spec] PDF 113 places it at offset 0x38 and Table 5-15 on PDF 119 defines the low 32 bits). The same page gives a nominal rate of about 66.7 MHz (established as spec prose; not an oscillator measurement). NetBSD's crime header masks 48 bits, so the width above bit 31 is open (see questions/README.md). The low word would sit at offset 0x3c under big-endian addressing, and IRIX's query_cyclecntr returns 0xb400003c as the address of the counter's low word (the value is established as IRIX output, software/kernel/functions.md; that it is the low word is inferred). Whether a four-byte read there returns the same count is unknown. The CPU-interface rule allows doubleword accesses only (established, [spec] PDF 113), and Table 5-1 (printed page 5-5, PDF 93) lists single and partial-word processor requests without saying whether they reach these registers (see questions/README.md). The shipped IRIX kernel reads its low word. It states the resolution as 15000, whose unit is inferred to be picoseconds (a 66.67 MHz tick); see TIME_RESOLUTION.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `cpu_error_addr`

Records address bits 33:2 of a failed CPU programmed-I/O access, in the low 32 bits (established, [spec] Table 5-16, PDF 120). IRIX instead reads it as the unshifted address (the header gives shift 0, and the R5000 cache error handler uses it as a physical address), while Linux shifts it left by 2. Which a CRIME 1.1 holds is unknown; a load from an unclaimed address followed by a read of this register would settle it. A 1.5 model follows the specification. The spec records it for a SysAD parity error or an invalid address. The register is read-only, and whether a zero write to the status also clears it is unknown; shipped software reads it only before or together with that write, so a model may keep the address until the next error (inferred). Whether clearing the status clears the interrupt cause is inferred yes, from the probe routines that zero the status and then test the cause. The spec says software would like bits 39:34 captured as well (established, [spec] PDF 233); see the status register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `addr_33_2` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `cpu_error_stat`

Set by hardware, cleared by software (established, [spec] Table 5-17, PDF 120). This is the CRIME 1.1 offset; the 1.5 specification gives the register's address as 0x14004048 (see cpu_error_stat_15). Bits 1 and 0 are no longer supported on 1.5 because SysADC is not used (established, PDF 120). Bits 8:3 hold address bits 39:34 on 1.5 "if it can be implemented"; whether fitted parts do is unknown. A processor access to memory space that matches no bank register is a memory error, not this one (see mem_error_stat). Inferred: bit 2 is for an address no chip claims, or a block read outside memory space; the exact set of addresses is unknown (errors.md). The shipped IRIX capture routine clears it by writing zero. Zeroing this register and the memory error status must also drop interrupts 20 and 21, because IRIX's address probes clear both and then test them (inferred). The fields are the layout of later parts; the revision-0 bit meanings are in errors.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:3 | `addr_39_34` | unknown |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Not tested by any shipped software on later parts. A status read after a failed access above 16 GiB on a fitted part would settle whether it is implemented. |
| 2 | `illegal_addr` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Table 5-17 (printed page 5-32) records an invalid CPU address without naming the access kind. Whether an unclaimed write sets this bit is unknown. |
| 1 | `vice_write_parity` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 0 | `cpu_write_parity` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `cpu_error_ena`

The error enable of the first CRIME revision (Petty CRIME). The public IRIX header says revision 1 and later have no enable register, and gives the enable and the revision 0 status word one set of ten bits, 9:0, listed in errors.md (established, IRIX source). The shipped IRIX kernel writes all ten bits only when the revision code is 0, and the PROM writes zero on any part (sites in errors.md), so on a later part a zero write must complete and change nothing. That bit n of the enable gates bit n of the status is inferred. The CRIME 1.5 register map has no row here (established, [spec] Table 5-7, PDF 113); NetBSD's public crime header gives the name and Linux's leaves the slot as padding. Reset value and readback, on any part, are unknown: no shipped software reads the register, and a CRIME 1.1 register table or a read on a fitted part would settle them.

### Register `vice_error_addr`

The CRIME 1.5 CPU interface register map has no row for this offset (established, [spec] Table 5-7, PDF 113). The public IRIX source tree's CRIME register header defines the offset, names it the VICE error address and gives it a 30-bit address mask (bits 29:0), so the offset, name and width of the address are established. The shipped kernel's error capture routine reads it with the other error registers and passes it to the VICE error reporter, which in this build returns 0 at once, so no software expects a particular value. Reset value, whether bits 63:30 read zero and exactly which failed access latches are unknown from any published source; a read of the register on a fitted part after a VICE-originated error would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:0 | `address` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `mem_control`

Memory control. Both defined bits reset clear (established, [spec] PDF 150). The specification pages examined do not define the read value or write effect of bits above bit 1 (unknown, [spec] PDF 149 to 150). The shipped IRIX kernel writes 1 to enable and 0 to disable, and never writes the bank or refresh registers.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `use_repl_check` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | 1 makes the controller write the replacement check byte in mem_error_ecc_repl as the check bits, instead of generated check bits. Resets to 0 (established, [spec] PDF 150). |
| 0 | `ecc_enable` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | 1 enables memory ECC. Resets to 0 (established, [spec] PDF 150). |

### Register `mem_bank_control`

Reset values differ per bank: bank n resets to n for n = 0 to 7 and bit 8 (the SDRAM size) resets clear, so in the 16 Mbit geometry bank n matches a 32 MiB window at n * 32 MiB, bits 4:0 being compared with address bits 29:25 (established for the specification revision, [spec] PDF 152, table 6-14; no shipped software writes banks 2 to 7). Bits 7:5 are reserved and read as zero (established, [spec] PDF 152, table 6-14, CRIME 1.5 specification rev 0.3). The memory-controller registers, from 0x14000200 up, take double-word operations only (established, [spec] PDF 149, section 6.2.7).

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `sdram_geometry` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 4:0 | `base_match` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `mem_refresh`

Refresh counter. Table 6-15 gives the reset as "count value", not a number, so the reset is unknown (established, [spec] PDF 152). Inferred: the unit is memory clocks of 66.7 MHz, since the refresh timer asks every 27 us ([spec] PDF 142), about 1800 clocks, and the field holds at most 2047 (about 30.7 us). Whether a read returns the programmed interval or a running count is unknown. No shipped software touches the register, so only a read on a fitted part or a fuller specification would settle either; Linux's mask is 10 bits, which disagrees with the 11 of the table.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `refresh_count` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `mem_error_stat`

The shipped IRIX kernel's `badaddr` stores zero here before a probe and afterwards tests hardware interrupt status bits 21 and 20 (mask 0x300080, with MACE line 7) for an error (established, inferred; see devices/re/memory.md). Whether a zero write clears the latch on the part is unknown: the specification says only that the bits are set by hardware, cleared by software and read/write ([spec] PDF 152 to 153, table 6-16), without a clear polarity. The shipped IRIX capture routine clears it by writing zero. Which bits its handlers require is in errors.md. The PROM debug card's ECC tests expect a zero write to clear it, so that the next error reports only its own bits (established as a software expectation). A processor access to memory space that matches no bank register sets this register (invalid-address and cpu_access bits) and interrupt bit 21 (established, [spec] PDF 137 and 145 to 146); the IRIX PROM authors state that an access to a matched bank with nothing fitted sets nothing.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `invalid_addr_rmw` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 26 | `invalid_addr_write` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 25 | `invalid_addr_read` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 24 | `ecc_error_rmw` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 23 | `ecc_error_read` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 22 | `multiple_errors` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 21 | `hard_error` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 20 | `soft_error` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 18 | `cpu_access` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 17 | `vice_access` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 16 | `gbe_access` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 15 | `re_access` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 14:8 | `re_id` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 7 | `mace_access` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 6:0 | `mace_id` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Which MACE block made the request. The values are inferred to be the MACE tag codes (errors.md). |

### Register `mem_error_addr`

Read-only; the memory address of the first recorded error. For ECC errors the debug card's tests expect the address of the doubleword, so byte offsets within it read as 0 (established as a software expectation; the same for invalid-address errors is inferred). Whether clearing the status also clears it is unknown; no shipped software reads it after clearing, and a read on a fitted part would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:0 | `address` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `mem_error_ecc_syn`

ECC syndrome bits for the 256-bit memory word, one byte per 64-bit slice. Resets to 0 (established, [spec] Table 6-18, PDF 154). The syndrome for each data bit, as the shipped kernel decodes it, is in errors.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `syn_255_192` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 23:16 | `syn_191_128` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 15:8 | `syn_127_64` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 7:0 | `syn_63_0` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `mem_error_ecc_chk`

ECC check bits generated by the hardware for the 256-bit memory word, one byte per 64-bit slice. The debug card's tests expect the bytes of the last 32-byte line read, the doubleword at offset 0 in bits 31:24; the check code is in errors.md. Resets to 0 (established, [spec] Table 6-19, PDF 154).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `chk_255_192` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 23:16 | `chk_191_128` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 15:8 | `chk_127_64` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 7:0 | `chk_63_0` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `mem_error_ecc_repl`

The published table defines only bits 7:0 and gives reset zero (established, [spec] Table 6-20, PDF 155). When bit 1 of mem_control is set, the controller writes this low byte repeated across the four check bytes of a 256-bit memory word (established, [spec] PDF 155). The debug card's tests expect the substitution on writes even while ECC checking (bit 0) is off. The full-width mask 0xffffffff in Linux's public crime header does not establish 32 independent replacement bits; it conflicts with that table (established, inferred). Readback of bits 63:8, the effect of writing them and the response to a PIO size other than a doubleword are unspecified by the published table (unknown; would be settled by a read and write test on a fitted part).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `check` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

### Register `cpu_error_stat_15`

The CRIME 1.5 specification places the CPU error status register here, on its own 16 KiB page so that it can be mapped to user programs (established, [spec] Table 5-7 and its note, PDF 113). Bit layout as in Table 5-17 (PDF 120). Reset: bits 2:0 zero and bits 8:3 undefined in the 1.5 draft ([spec] Table 5-17, PDF 120), so there is no single reset value. The grade stays inferred: whether a fitted part implements this offset is not established.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:3 | `addr_39_34` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Address bits 39:34 of a CPU PIO error. Table 5-17 marks it new in 1.5 "if it can be implemented", so whether a fitted part sets it is unknown. |
| 2 | `illegal_addr` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Table 5-17 (printed page 5-32) records an invalid CPU address without naming the access kind. Whether an unclaimed write sets this bit is unknown. |
| 1 | `vice_write_parity` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | No longer supported on 1.5, because SysADC is not used (Table 5-17, PDF 120). |
| 0 | `cpu_write_parity` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | No longer supported on 1.5, because SysADC is not used (Table 5-17, PDF 120). |

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `INTBIT` | 32 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |

### Word `INTBIT`

Interrupt status bit positions, from the CRIME 1.5 specification's Table 5-5 (PDF 106 to 108; established). Each bit is ORed with others onto one R10000 interrupt line, IP2 to IP6, given by the CRIME_IP*_CAUSES constants. CRIME signals the processor when a bit in a group asserts or de-asserts (established, PDF 106). Table 5-6 (PDF 109) pairs IP2 to IP6 with cause register bits 10 to 14 and SysAD bits 0 to 4. The prose on PDF 109 and PDF 110 swaps bits 20 and 21. Table 5-5, Table 5-10 (PDF 116) and the revision note on PDF 233 do not, so bit 20 is the CPU interface error and bit 21 the memory error (established). The line assignment is the 1.5 design: shipped IRIX and Linux take every input, the error group included, on IP2 only (established for the software), so a model that boots them raises IP2 for all of them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `vice` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Read by the IRIX VICE probe, which never writes this word to acknowledge it (established, the unnamed VICE probe routine (called from add_cpuboard)). The bit is a read-only, clocked copy of the VICE interrupt pin, not a latch: Table 5-13 gives it no edge label and the specification says to clear it at VICE (established, [spec] PDF 109 and 117). It drops when the VICE cause is cleared. |
| 30 | `syscorerr` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 29 | `soft1` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Registered by the shipped IRIX kernel as its priority 2 software interrupt; the role is inferred from the software interrupt word. |
| 28 | `soft0` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Registered by the shipped IRIX kernel as its priority 1 software interrupt; the role is inferred from the software interrupt word. |
| 27 | `re_idle` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 26 | `re_full` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The shipped IRIX kernel's reading: the renderer interface buffer is above its full level. |
| 25 | `re_empty` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The shipped IRIX kernel's reading: the renderer interface buffer is at or below its empty level. |
| 24 | `re_idle_edge` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 23 | `re_full_edge` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 22 | `re_empty_edge` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| 21 | `mem_error` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | One shipped IRIX kernel handler serves this input and the CPU error input as bus errors. |
| 20 | `cpu_error` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | Table 5-5 puts the CPU interface error here. One shipped IRIX kernel handler serves this input and the memory error input as bus errors; whether the shipped silicon raises this input for CPU errors is unknown. |
| 19 | `gbe3` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The shipped IRIX kernel does not use GBE line 3. |
| 18 | `gbe2` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The shipped IRIX kernel does not use GBE line 2. |
| 17 | `gbe1` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The shipped IRIX kernel takes this as pre-blank (GBE line 1). |
| 16 | `gbe0` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The shipped IRIX kernel takes this as vertical retrace (GBE line 0). |
| 15:0 | `mace` | established |  | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The shipped IRIX kernel registers the MACE ISA interrupt on input 4 or 5. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BLOCK_ADDR` | 0x14000000 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Physical address of the CRIME block, as the graphics probe reads it. |
| `DEPTH_APERTURE_ADDR` | 0x12000000 | inferred | published CRIME 1.5 draft specification (rev 0.3), PDF pages 47-52 | Depth-buffer aperture, 32 MiB. |
| `FRAME_APERTURE_ADDR` | 0x10000000 | inferred | published CRIME 1.5 draft specification (rev 0.3), PDF pages 47-52 | Frame-buffer aperture, 32 MiB. |
| `GBE_WINDOW_ADDR` | 0x16000000 | established | published GBE 1.1 specification page 34, and the Linux and NetBSD O2 framebuffer drivers; the CRIME 1.5 draft (rev 0.3), PDF pages 47-52, gives the same window | CPU window of the GBE block, 0x16000000 to 0x17000000. |
| `ID_FAMILY_ACCEPTED` | 0xa | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Value of bits 7:4 of the identity byte that the graphics probe accepts. |
| `ID_FAMILY_SHIPPED` | 0xa0 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | family nibble of every shipped part, revision nibble 1-15 |
| `ID_LOW_BYTE_DRAFT` | 0xb1 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | The CRIME 1.5 specification's reset value for the ID/revision register: ID 0xb, revision 1 (established, [spec] Table 5-8, PDF 114; the note beside it gives 0xa1 for CRIME 1.1). The shipped IRIX graphics probe refuses it and no shipped part has been seen to read it, so it describes the documented 1.5 interface and not the parts in the field. |
| `ID_LOW_BYTE_SHIPPED` | 0xa1 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | the only low byte accepted for graphics; the kernel probe itself tests family 0xa and refuses byte 0xa0, see ID_FAMILY_ACCEPTED and ID_REFUSED_BYTE |
| `ID_REFUSED_BYTE` | 0xa0 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Identity byte the graphics probe refuses even though its family is accepted. |
| `IP2_CAUSES` | 0x8fc00038 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | INTBIT bits on processor level IP2: VICE (31), rendering engine (27 to 22), MACE misc, serial and parallel, Ethernet (5, 4, 3); Table 5-5, PDF 106 to 108 |
| `IP3_CAUSES` | 0xfff07 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | INTBIT bits on IP3: GBE (19 to 16), MACE PCI inputs (15 to 8), MACE video (2 to 0) |
| `IP4_CAUSES` | 0x10000000 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | INTBIT bit on IP4: software interrupt 0 (28) |
| `IP5_CAUSES` | 0x20000040 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | INTBIT bits on IP5: software interrupt 1 (29), MACE audio (6) |
| `IP6_CAUSES` | 0x40300080 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | INTBIT bits on IP6: CPU SysCorErr (30), memory error (21), CPU interface error (20), MACE PCI error (7) |
| `IRQ_MACE_ISA_A` | 0x4 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | MACE ISA interrupt input; the shipped IRIX kernel registers 4 or 5. |
| `IRQ_MACE_ISA_B` | 0x5 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | MACE ISA interrupt input; the shipped IRIX kernel registers 4 or 5. |
| `LINE_MATCH_LATCHES` | 0x4 | inferred | published GBE 1.1 specification | Line-match interrupts that latch in CRIME; only software clears them there. |
| `MACE_WINDOW_ADDR` | 0x18000000 | inferred | published CRIME 1.5 draft specification (rev 0.3), PDF pages 47-52 | Start of the MACE window, which runs to 0x1fffffff. |
| `MEM_BANKS` | 0x8 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | memory bank control registers |
| `MEM_BANK_CONTROL_RESET_BASE` | 0x0 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | reset of bank 0 |
| `MEM_BANK_CONTROL_RESET_STEP` | 0x1 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | reset of bank n is BASE + n * STEP |
| `PHYS_FULL_MEM_BASE` | 0x40000000 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | all memory, up to 1 GiB; the only memory window GBE and (with the no-ECC alias) VICE see |
| `PHYS_FULL_MEM_BYTES` | 0x40000000 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| `PHYS_HIGH_ALIAS_BASE` | 0x20000000 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | as a window; its responder is open in the specification |
| `PHYS_HIGH_ALIAS_BYTES` | 0x20000000 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | 512 MiB; inferred to be the upper half of the full window |
| `PHYS_LOW_ALIAS_BASE` | 0x0 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | first 256 MiB, so KSEG0 needs no TLB entry |
| `PHYS_LOW_ALIAS_BYTES` | 0x10000000 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| `PHYS_NOECC_MEM_BASE` | 0x80000000 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings | skips ECC check and correction on reads and writes; ECC is still generated on writes |
| `PHYS_NOECC_MEM_BYTES` | 0x40000000 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |
| `TIME_RESOLUTION` | 0x3a98 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Resolution the shipped IRIX kernel states for the time counter. The unit is inferred to be picoseconds, a 66.67 MHz tick. |
| `WATCHDOG_COUNT_BITS` | 0x14 | established | published CRIME 1.5 draft specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings |  |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `id` | 0xa1 | vector | family=10, rev=1 |
| `control` | 0x2200 | vector | sysadc_gen_enable=1, sysadc_check_enable=0, watchdog_enable=1 |
| `cpu_error_stat` | 0x4 | vector | illegal_addr=1, cpu_write_parity=0 |
| `INTBIT` | 0x10000 | vector | gbe0=1, gbe1=0, mace=0 |
| `INTBIT` | 0x4000000 | vector | re_full=1, re_empty=0 |
