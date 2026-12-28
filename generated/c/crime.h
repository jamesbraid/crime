/* generated from devices/crime/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 53d1de48a94c6e94cf03ba0432a9a5c9cc0fc604284ed76ba8c138505776f9e4 */
/* O2 CRIME memory controller and CPU interface registers */
#ifndef CRIME_GEN_H
#define CRIME_GEN_H

#include <stdint.h>


/*
 * The CPU interface registers, 0x14000000 to 0x14004048, take double-word
 * accesses only (established, [spec] PDF 113). The same page asks, with a
 * question mark, whether the memory control and rendering addresses follow that
 * rule too. PDF 149 settles the memory-control block (see mem_bank_control);
 * rendering-engine access widths are documented with the re unit. The PROM
 * reads this register's low word with a 32-bit load at +4 (established as a
 * software expectation). Table 5-8 gives the 1.5 reset value as 0xb1, and its
 * note gives the CRIME 1.1 ID as 0xa1 (established, [spec] PDF 114). The
 * graphics probe in the shipped IRIX kernel reads the low byte and accepts the
 * part only when bits 7:4 are the family 0xa and the byte is not 0xa0. The
 * reset column below is 0xa1, the byte shipped parts read (established: public
 * OpenBSD and NetBSD dmesg captures and the gfxinfo captures); the 1.5 draft's
 * own table reset is 0xb1 (established, [spec] Table 5-8, PDF 114), a value no
 * shipped part has been seen to read. Unknown: whether any fitted part reads
 * 0xb1; would be settled by an ID read from an O2 whose graphics probe is
 * refused.
 */
/* id: r64, reset 0xa1; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_ID_OFFSET                              0x0u /* established */
#define CRIME_ID_FAMILY_SHIFT                        4 /* established */
#define CRIME_ID_FAMILY_MASK                         0xfull
#define CRIME_ID_FAMILY_INPLACE (CRIME_ID_FAMILY_MASK << CRIME_ID_FAMILY_SHIFT)
#define CRIME_ID_REV_SHIFT                           0 /* established */
#define CRIME_ID_REV_MASK                            0xfull
#define CRIME_ID_REV_INPLACE (CRIME_ID_REV_MASK << CRIME_ID_REV_SHIFT)

/*
 * The shipped IRIX early-reset code writes bits 13:12 and 9 of it. The reset
 * 0x20 is the specification's juice_mode reset alone; the endian strap in bit 8
 * is not part of it. Inferred for shipped parts: the specification describes
 * revision 1.5, the shipped IRIX kernel header names bits 7:0 as queue
 * high-water marks instead (bits 7:4 write buffer, bits 3:0 command queue, in
 * NetBSD and Linux too), with no stated compare or reset value, and no shipped
 * software depends on the reset state of bits 7:0 (the kernel's early reset
 * code reads the register and writes it back with only bits 13:12 and 9
 * changed). Software expects bits 13:12 clear after a reset: a reset-dump
 * build's non-maskable-interrupt path restarts the PROM when both are clear
 * (established).
 */
/* control: rw64, reset 0x20; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_CONTROL_OFFSET                         0x8u /* established */
#define CRIME_CONTROL_SYSADC_GEN_ENABLE_SHIFT        13 /* established */
#define CRIME_CONTROL_SYSADC_GEN_ENABLE_MASK         0x1ull
#define CRIME_CONTROL_SYSADC_GEN_ENABLE_INPLACE (CRIME_CONTROL_SYSADC_GEN_ENABLE_MASK << CRIME_CONTROL_SYSADC_GEN_ENABLE_SHIFT)
#define CRIME_CONTROL_SYSADC_CHECK_ENABLE_SHIFT      12 /* established */
#define CRIME_CONTROL_SYSADC_CHECK_ENABLE_MASK       0x1ull
#define CRIME_CONTROL_SYSADC_CHECK_ENABLE_INPLACE (CRIME_CONTROL_SYSADC_CHECK_ENABLE_MASK << CRIME_CONTROL_SYSADC_CHECK_ENABLE_SHIFT)
#define CRIME_CONTROL_COLD_RESET_SHIFT               11 /* established */
#define CRIME_CONTROL_COLD_RESET_MASK                0x1ull
#define CRIME_CONTROL_COLD_RESET_INPLACE (CRIME_CONTROL_COLD_RESET_MASK << CRIME_CONTROL_COLD_RESET_SHIFT)
#define CRIME_CONTROL_SOFT_RESET_SHIFT               10 /* unknown */
#define CRIME_CONTROL_SOFT_RESET_MASK                0x1ull
#define CRIME_CONTROL_SOFT_RESET_INPLACE (CRIME_CONTROL_SOFT_RESET_MASK << CRIME_CONTROL_SOFT_RESET_SHIFT)
#define CRIME_CONTROL_WATCHDOG_ENABLE_SHIFT          9 /* established */
#define CRIME_CONTROL_WATCHDOG_ENABLE_MASK           0x1ull
#define CRIME_CONTROL_WATCHDOG_ENABLE_INPLACE (CRIME_CONTROL_WATCHDOG_ENABLE_MASK << CRIME_CONTROL_WATCHDOG_ENABLE_SHIFT)
#define CRIME_CONTROL_ENDIAN_SHIFT                   8 /* established */
#define CRIME_CONTROL_ENDIAN_MASK                    0x1ull
#define CRIME_CONTROL_ENDIAN_INPLACE (CRIME_CONTROL_ENDIAN_MASK << CRIME_CONTROL_ENDIAN_SHIFT)
#define CRIME_CONTROL_JUICE_MODE_SHIFT               5 /* established */
#define CRIME_CONTROL_JUICE_MODE_MASK                0x7ull
#define CRIME_CONTROL_JUICE_MODE_INPLACE (CRIME_CONTROL_JUICE_MODE_MASK << CRIME_CONTROL_JUICE_MODE_SHIFT)

/*
 * Read-only (established, [spec] Table 5-10, PDF 116). Each bit is the OR of
 * the matching bit of the hardware interrupt register and of the software
 * interrupt register (established, [spec] PDF 106). The shipped IRIX dispatcher
 * reads its low 32 bits ANDed with the saved mask.
 */
/* intstat: r64, reset 0x0; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_INTSTAT_OFFSET                         0x10u /* established */

/*
 * A status bit reaches the processor only when the same bit here is set. The
 * status register is ANDed with this one, bit for bit, to make the interrupts
 * (established, [spec] PDF 106 and PDF 233). Table 5-11 (PDF 117) gives bits
 * 31:0 as read/write, 1 enabling, reset zero. It has no row for bits 63:32, so
 * their effect on the hardware is unknown; a write and read-back of the upper
 * word on a fitted part would settle whether they are stored. The shipped IRIX
 * entry path saves it and installs a per-priority mask.
 */
/* intmask: rw64, reset 0x0; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_INTMASK_OFFSET                         0x18u /* established */
#define CRIME_INTMASK_ENABLE_SHIFT                   0 /* established */
#define CRIME_INTMASK_ENABLE_MASK                    0xffffffffull
#define CRIME_INTMASK_ENABLE_INPLACE (CRIME_INTMASK_ENABLE_MASK << CRIME_INTMASK_ENABLE_SHIFT)

/*
 * The shipped IRIX kernel's two software interrupts are inputs 28 and 29; that
 * this word raises them is inferred from the kernel's software-interrupt use
 * and the public NetBSD names. Table 5-12 (PDF 117) gives bits 31:28 as
 * read/write. Linux treats 28 to 30 as software causes, so a write of bit 30
 * raising its input is inferred. What bit 31, the VICE position, does is
 * unknown; a write and an interrupt status read on a fitted part would settle
 * it.
 */
/* softint: rw64, reset 0x0; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_SOFTINT_OFFSET                         0x20u /* established */

/*
 * Table 5-13 (PDF 117 to 118) marks these bits edge-sensitive: 30 (CPU
 * SysCorErr), 24 to 22 (rendering idle, full and empty) and 19 to 16 (GBE). It
 * marks 27 to 25 (rendering idle, full and empty levels) level-sensitive. The
 * table leaves the other status bits unlabelled (established). An edge cause
 * stays set after its source goes away until software clears it here, and
 * latches again at once if the source is still asserted; a level cause follows
 * its source (established, [spec] section 5.7.6, PDF 111). The shipped IRIX
 * retrace and pre-blank handlers acknowledge by clearing bit 16 or 17 of this
 * word with a read-modify-write.
 */
/* hardint: rw64, reset 0x0; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_HARDINT_OFFSET                         0x28u /* established */

/*
 * The shipped IRIX kernel writes zero at start-up and never arms it. No shipped
 * software reads this register: a constant-address scan of the shipped PROM,
 * kernel and standalone programs finds only that store. The flag bits public
 * software names differ: the IRIX header and Linux use bits 16 and 19, NetBSD's
 * comment uses bits 32 and 31. In the specification's layout the count advances
 * once per 64 timer ticks and reaching bit 19 (0.5 s) is the timeout: revision
 * 1.1 soft-resets then and hard-resets after a second timeout, revision 1.5
 * only sets bit 20 and cold-resets at 1.0 s (established for the
 * specification).
 */
/* watchdog: rw64, reset 0x0; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_WATCHDOG_OFFSET                        0x30u /* established */
#define CRIME_WATCHDOG_WARM_RESET_TIMEOUT_SHIFT      20 /* established */
#define CRIME_WATCHDOG_WARM_RESET_TIMEOUT_MASK       0x1ull
#define CRIME_WATCHDOG_WARM_RESET_TIMEOUT_INPLACE (CRIME_WATCHDOG_WARM_RESET_TIMEOUT_MASK << CRIME_WATCHDOG_WARM_RESET_TIMEOUT_SHIFT)
#define CRIME_WATCHDOG_COUNT_SHIFT                   0 /* established */
#define CRIME_WATCHDOG_COUNT_MASK                    0xfffffull
#define CRIME_WATCHDOG_COUNT_INPLACE (CRIME_WATCHDOG_COUNT_MASK << CRIME_WATCHDOG_COUNT_SHIFT)

/*
 * Free-running counter. The specification defines bits 31:0 as read/write with
 * reset zero and gives no field above bit 31 (established, [spec] PDF 113
 * places it at offset 0x38 and Table 5-15 on PDF 119 defines the low 32 bits).
 * The same page gives a nominal rate of about 66.7 MHz (established as spec
 * prose; not an oscillator measurement). NetBSD's crime header masks 48 bits,
 * so the width above bit 31 is open (see questions/README.md). The low word
 * would sit at offset 0x3c under big-endian addressing, and IRIX's
 * query_cyclecntr returns 0xb400003c as the address of the counter's low word
 * (the value is established as IRIX output, software/kernel/functions.md; that
 * it is the low word is inferred). Whether a four-byte read there returns the
 * same count is unknown. The CPU-interface rule allows doubleword accesses only
 * (established, [spec] PDF 113), and Table 5-1 (printed page 5-5, PDF 93) lists
 * single and partial-word processor requests without saying whether they reach
 * these registers (see questions/README.md). The shipped IRIX kernel reads its
 * low word. It states the resolution as 15000, whose unit is inferred to be
 * picoseconds (a 66.67 MHz tick); see TIME_RESOLUTION.
 */
/* timer: rw64, reset 0x0; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_TIMER_OFFSET                           0x38u /* established */
#define CRIME_TIMER_COUNT_SHIFT                      0 /* established */
#define CRIME_TIMER_COUNT_MASK                       0xffffffffull
#define CRIME_TIMER_COUNT_INPLACE (CRIME_TIMER_COUNT_MASK << CRIME_TIMER_COUNT_SHIFT)

/*
 * Records address bits 33:2 of a failed CPU programmed-I/O access, in the low
 * 32 bits (established, [spec] Table 5-16, PDF 120). IRIX instead reads it as
 * the unshifted address (the header gives shift 0, and the R5000 cache error
 * handler uses it as a physical address), while Linux shifts it left by 2.
 * Which a CRIME 1.1 holds is unknown; a load from an unclaimed address followed
 * by a read of this register would settle it. A 1.5 model follows the
 * specification. The spec records it for a SysAD parity error or an invalid
 * address. The register is read-only, and whether a zero write to the status
 * also clears it is unknown; shipped software reads it only before or together
 * with that write, so a model may keep the address until the next error
 * (inferred). Whether clearing the status clears the interrupt cause is
 * inferred yes, from the probe routines that zero the status and then test the
 * cause. The spec says software would like bits 39:34 captured as well
 * (established, [spec] PDF 233); see the status register.
 */
/* cpu_error_addr: r64, reset 0x0; published CRIME 1.5 draft specification (rev
 * 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings
 */
#define CRIME_CPU_ERROR_ADDR_OFFSET                  0x40u /* established */
#define CRIME_CPU_ERROR_ADDR_ADDR_33_2_SHIFT         0 /* established */
#define CRIME_CPU_ERROR_ADDR_ADDR_33_2_MASK          0xffffffffull
#define CRIME_CPU_ERROR_ADDR_ADDR_33_2_INPLACE (CRIME_CPU_ERROR_ADDR_ADDR_33_2_MASK << CRIME_CPU_ERROR_ADDR_ADDR_33_2_SHIFT)

/*
 * Set by hardware, cleared by software (established, [spec] Table 5-17, PDF
 * 120). This is the CRIME 1.1 offset; the 1.5 specification gives the
 * register's address as 0x14004048 (see cpu_error_stat_15). Bits 1 and 0 are no
 * longer supported on 1.5 because SysADC is not used (established, PDF 120).
 * Bits 8:3 hold address bits 39:34 on 1.5 "if it can be implemented"; whether
 * fitted parts do is unknown. A processor access to memory space that matches
 * no bank register is a memory error, not this one (see mem_error_stat).
 * Inferred: bit 2 is for an address no chip claims, or a block read outside
 * memory space; the exact set of addresses is unknown (errors.md). The shipped
 * IRIX capture routine clears it by writing zero. Zeroing this register and the
 * memory error status must also drop interrupts 20 and 21, because IRIX's
 * address probes clear both and then test them (inferred). The fields are the
 * layout of later parts; the revision-0 bit meanings are in errors.md.
 */
/* cpu_error_stat: rw64, reset 0x0; published CRIME 1.5 draft specification (rev
 * 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings
 */
#define CRIME_CPU_ERROR_STAT_OFFSET                  0x48u /* established */
#define CRIME_CPU_ERROR_STAT_ADDR_39_34_SHIFT        3 /* unknown */
#define CRIME_CPU_ERROR_STAT_ADDR_39_34_MASK         0x3full
#define CRIME_CPU_ERROR_STAT_ADDR_39_34_INPLACE (CRIME_CPU_ERROR_STAT_ADDR_39_34_MASK << CRIME_CPU_ERROR_STAT_ADDR_39_34_SHIFT)
#define CRIME_CPU_ERROR_STAT_ILLEGAL_ADDR_SHIFT      2 /* established */
#define CRIME_CPU_ERROR_STAT_ILLEGAL_ADDR_MASK       0x1ull
#define CRIME_CPU_ERROR_STAT_ILLEGAL_ADDR_INPLACE (CRIME_CPU_ERROR_STAT_ILLEGAL_ADDR_MASK << CRIME_CPU_ERROR_STAT_ILLEGAL_ADDR_SHIFT)
#define CRIME_CPU_ERROR_STAT_VICE_WRITE_PARITY_SHIFT 1 /* established */
#define CRIME_CPU_ERROR_STAT_VICE_WRITE_PARITY_MASK  0x1ull
#define CRIME_CPU_ERROR_STAT_VICE_WRITE_PARITY_INPLACE (CRIME_CPU_ERROR_STAT_VICE_WRITE_PARITY_MASK << CRIME_CPU_ERROR_STAT_VICE_WRITE_PARITY_SHIFT)
#define CRIME_CPU_ERROR_STAT_CPU_WRITE_PARITY_SHIFT  0 /* established */
#define CRIME_CPU_ERROR_STAT_CPU_WRITE_PARITY_MASK   0x1ull
#define CRIME_CPU_ERROR_STAT_CPU_WRITE_PARITY_INPLACE (CRIME_CPU_ERROR_STAT_CPU_WRITE_PARITY_MASK << CRIME_CPU_ERROR_STAT_CPU_WRITE_PARITY_SHIFT)

/*
 * The error enable of the first CRIME revision (Petty CRIME). The public IRIX
 * header says revision 1 and later have no enable register, and gives the
 * enable and the revision 0 status word one set of ten bits, 9:0, listed in
 * errors.md (established, IRIX source). The shipped IRIX kernel writes all ten
 * bits only when the revision code is 0, and the PROM writes zero on any part
 * (sites in errors.md), so on a later part a zero write must complete and
 * change nothing. That bit n of the enable gates bit n of the status is
 * inferred. The CRIME 1.5 register map has no row here (established, [spec]
 * Table 5-7, PDF 113); NetBSD's public crime header gives the name and Linux's
 * leaves the slot as padding. Reset value and readback, on any part, are
 * unknown: no shipped software reads the register, and a CRIME 1.1 register
 * table or a read on a fitted part would settle them.
 */
/* cpu_error_ena: rw64, reset unknown; published CRIME 1.5 draft specification
 * (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software
 * readings */
#define CRIME_CPU_ERROR_ENA_OFFSET                   0x50u /* inferred */

/*
 * The CRIME 1.5 CPU interface register map has no row for this offset
 * (established, [spec] Table 5-7, PDF 113). The public IRIX source tree's CRIME
 * register header defines the offset, names it the VICE error address and gives
 * it a 30-bit address mask (bits 29:0), so the offset, name and width of the
 * address are established. The shipped kernel's error capture routine reads it
 * with the other error registers and passes it to the VICE error reporter,
 * which in this build returns 0 at once, so no software expects a particular
 * value. Reset value, whether bits 63:30 read zero and exactly which failed
 * access latches are unknown from any published source; a read of the register
 * on a fitted part after a VICE-originated error would settle it.
 */
/* vice_error_addr: r64, reset unknown; published CRIME 1.5 draft specification
 * (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software
 * readings */
#define CRIME_VICE_ERROR_ADDR_OFFSET                 0x58u /* established */
#define CRIME_VICE_ERROR_ADDR_ADDRESS_SHIFT          0 /* established */
#define CRIME_VICE_ERROR_ADDR_ADDRESS_MASK           0x3fffffffull
#define CRIME_VICE_ERROR_ADDR_ADDRESS_INPLACE (CRIME_VICE_ERROR_ADDR_ADDRESS_MASK << CRIME_VICE_ERROR_ADDR_ADDRESS_SHIFT)

/*
 * Memory control. Both defined bits reset clear (established, [spec] PDF 150).
 * The specification pages examined do not define the read value or write effect
 * of bits above bit 1 (unknown, [spec] PDF 149 to 150). The shipped IRIX kernel
 * writes 1 to enable and 0 to disable, and never writes the bank or refresh
 * registers.
 */
/* mem_control: rw64, reset 0x0; published CRIME 1.5 draft specification (rev
 * 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings
 */
#define CRIME_MEM_CONTROL_OFFSET                     0x200u /* established */
#define CRIME_MEM_CONTROL_USE_REPL_CHECK_SHIFT       1 /* established */
#define CRIME_MEM_CONTROL_USE_REPL_CHECK_MASK        0x1ull
#define CRIME_MEM_CONTROL_USE_REPL_CHECK_INPLACE (CRIME_MEM_CONTROL_USE_REPL_CHECK_MASK << CRIME_MEM_CONTROL_USE_REPL_CHECK_SHIFT)
#define CRIME_MEM_CONTROL_ECC_ENABLE_SHIFT           0 /* established */
#define CRIME_MEM_CONTROL_ECC_ENABLE_MASK            0x1ull
#define CRIME_MEM_CONTROL_ECC_ENABLE_INPLACE (CRIME_MEM_CONTROL_ECC_ENABLE_MASK << CRIME_MEM_CONTROL_ECC_ENABLE_SHIFT)

/*
 * Reset values differ per bank: bank n resets to n for n = 0 to 7 and bit 8
 * (the SDRAM size) resets clear, so in the 16 Mbit geometry bank n matches a 32
 * MiB window at n * 32 MiB, bits 4:0 being compared with address bits 29:25
 * (established for the specification revision, [spec] PDF 152, table 6-14; no
 * shipped software writes banks 2 to 7). Bits 7:5 are reserved and read as zero
 * (established, [spec] PDF 152, table 6-14, CRIME 1.5 specification rev 0.3).
 * The memory-controller registers, from 0x14000200 up, take double-word
 * operations only (established, [spec] PDF 149, section 6.2.7).
 */
/* mem_bank_control: rw64, reset unknown; published CRIME 1.5 draft
 * specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX
 * software readings */
#define CRIME_MEM_BANK_CONTROL_OFFSET                0x208u /* established */
#define CRIME_MEM_BANK_CONTROL_COUNT                 8
#define CRIME_MEM_BANK_CONTROL_STRIDE                8
#define CRIME_MEM_BANK_CONTROL_SDRAM_GEOMETRY_SHIFT  8 /* established */
#define CRIME_MEM_BANK_CONTROL_SDRAM_GEOMETRY_MASK   0x1ull
#define CRIME_MEM_BANK_CONTROL_SDRAM_GEOMETRY_INPLACE (CRIME_MEM_BANK_CONTROL_SDRAM_GEOMETRY_MASK << CRIME_MEM_BANK_CONTROL_SDRAM_GEOMETRY_SHIFT)
#define CRIME_MEM_BANK_CONTROL_BASE_MATCH_SHIFT      0 /* established */
#define CRIME_MEM_BANK_CONTROL_BASE_MATCH_MASK       0x1full
#define CRIME_MEM_BANK_CONTROL_BASE_MATCH_INPLACE (CRIME_MEM_BANK_CONTROL_BASE_MATCH_MASK << CRIME_MEM_BANK_CONTROL_BASE_MATCH_SHIFT)

/*
 * Refresh counter. Table 6-15 gives the reset as "count value", not a number,
 * so the reset is unknown (established, [spec] PDF 152). Inferred: the unit is
 * memory clocks of 66.7 MHz, since the refresh timer asks every 27 us ([spec]
 * PDF 142), about 1800 clocks, and the field holds at most 2047 (about 30.7
 * us). Whether a read returns the programmed interval or a running count is
 * unknown. No shipped software touches the register, so only a read on a fitted
 * part or a fuller specification would settle either; Linux's mask is 10 bits,
 * which disagrees with the 11 of the table.
 */
/* mem_refresh: rw64, reset unknown; published CRIME 1.5 draft specification
 * (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software
 * readings */
#define CRIME_MEM_REFRESH_OFFSET                     0x248u /* established */
#define CRIME_MEM_REFRESH_REFRESH_COUNT_SHIFT        0 /* established */
#define CRIME_MEM_REFRESH_REFRESH_COUNT_MASK         0x7ffull
#define CRIME_MEM_REFRESH_REFRESH_COUNT_INPLACE (CRIME_MEM_REFRESH_REFRESH_COUNT_MASK << CRIME_MEM_REFRESH_REFRESH_COUNT_SHIFT)

/*
 * The shipped IRIX kernel's `badaddr` stores zero here before a probe and
 * afterwards tests hardware interrupt status bits 21 and 20 (mask 0x300080,
 * with MACE line 7) for an error (established, inferred; see
 * devices/re/memory.md). Whether a zero write clears the latch on the part is
 * unknown: the specification says only that the bits are set by hardware,
 * cleared by software and read/write ([spec] PDF 152 to 153, table 6-16),
 * without a clear polarity. The shipped IRIX capture routine clears it by
 * writing zero. Which bits its handlers require is in errors.md. The PROM debug
 * card's ECC tests expect a zero write to clear it, so that the next error
 * reports only its own bits (established as a software expectation). A
 * processor access to memory space that matches no bank register sets this
 * register (invalid-address and cpu_access bits) and interrupt bit 21
 * (established, [spec] PDF 137 and 145 to 146); the IRIX PROM authors state
 * that an access to a matched bank with nothing fitted sets nothing.
 */
/* mem_error_stat: rw64, reset 0x0; published CRIME 1.5 draft specification (rev
 * 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings
 */
#define CRIME_MEM_ERROR_STAT_OFFSET                  0x250u /* established */
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_RMW_SHIFT  27 /* established */
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_RMW_MASK   0x1ull
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_RMW_INPLACE (CRIME_MEM_ERROR_STAT_INVALID_ADDR_RMW_MASK << CRIME_MEM_ERROR_STAT_INVALID_ADDR_RMW_SHIFT)
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_WRITE_SHIFT 26 /* established */
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_WRITE_MASK 0x1ull
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_WRITE_INPLACE (CRIME_MEM_ERROR_STAT_INVALID_ADDR_WRITE_MASK << CRIME_MEM_ERROR_STAT_INVALID_ADDR_WRITE_SHIFT)
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_READ_SHIFT 25 /* established */
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_READ_MASK  0x1ull
#define CRIME_MEM_ERROR_STAT_INVALID_ADDR_READ_INPLACE (CRIME_MEM_ERROR_STAT_INVALID_ADDR_READ_MASK << CRIME_MEM_ERROR_STAT_INVALID_ADDR_READ_SHIFT)
#define CRIME_MEM_ERROR_STAT_ECC_ERROR_RMW_SHIFT     24 /* established */
#define CRIME_MEM_ERROR_STAT_ECC_ERROR_RMW_MASK      0x1ull
#define CRIME_MEM_ERROR_STAT_ECC_ERROR_RMW_INPLACE (CRIME_MEM_ERROR_STAT_ECC_ERROR_RMW_MASK << CRIME_MEM_ERROR_STAT_ECC_ERROR_RMW_SHIFT)
#define CRIME_MEM_ERROR_STAT_ECC_ERROR_READ_SHIFT    23 /* established */
#define CRIME_MEM_ERROR_STAT_ECC_ERROR_READ_MASK     0x1ull
#define CRIME_MEM_ERROR_STAT_ECC_ERROR_READ_INPLACE (CRIME_MEM_ERROR_STAT_ECC_ERROR_READ_MASK << CRIME_MEM_ERROR_STAT_ECC_ERROR_READ_SHIFT)
#define CRIME_MEM_ERROR_STAT_MULTIPLE_ERRORS_SHIFT   22 /* established */
#define CRIME_MEM_ERROR_STAT_MULTIPLE_ERRORS_MASK    0x1ull
#define CRIME_MEM_ERROR_STAT_MULTIPLE_ERRORS_INPLACE (CRIME_MEM_ERROR_STAT_MULTIPLE_ERRORS_MASK << CRIME_MEM_ERROR_STAT_MULTIPLE_ERRORS_SHIFT)
#define CRIME_MEM_ERROR_STAT_HARD_ERROR_SHIFT        21 /* established */
#define CRIME_MEM_ERROR_STAT_HARD_ERROR_MASK         0x1ull
#define CRIME_MEM_ERROR_STAT_HARD_ERROR_INPLACE (CRIME_MEM_ERROR_STAT_HARD_ERROR_MASK << CRIME_MEM_ERROR_STAT_HARD_ERROR_SHIFT)
#define CRIME_MEM_ERROR_STAT_SOFT_ERROR_SHIFT        20 /* established */
#define CRIME_MEM_ERROR_STAT_SOFT_ERROR_MASK         0x1ull
#define CRIME_MEM_ERROR_STAT_SOFT_ERROR_INPLACE (CRIME_MEM_ERROR_STAT_SOFT_ERROR_MASK << CRIME_MEM_ERROR_STAT_SOFT_ERROR_SHIFT)
#define CRIME_MEM_ERROR_STAT_CPU_ACCESS_SHIFT        18 /* established */
#define CRIME_MEM_ERROR_STAT_CPU_ACCESS_MASK         0x1ull
#define CRIME_MEM_ERROR_STAT_CPU_ACCESS_INPLACE (CRIME_MEM_ERROR_STAT_CPU_ACCESS_MASK << CRIME_MEM_ERROR_STAT_CPU_ACCESS_SHIFT)
#define CRIME_MEM_ERROR_STAT_VICE_ACCESS_SHIFT       17 /* established */
#define CRIME_MEM_ERROR_STAT_VICE_ACCESS_MASK        0x1ull
#define CRIME_MEM_ERROR_STAT_VICE_ACCESS_INPLACE (CRIME_MEM_ERROR_STAT_VICE_ACCESS_MASK << CRIME_MEM_ERROR_STAT_VICE_ACCESS_SHIFT)
#define CRIME_MEM_ERROR_STAT_GBE_ACCESS_SHIFT        16 /* established */
#define CRIME_MEM_ERROR_STAT_GBE_ACCESS_MASK         0x1ull
#define CRIME_MEM_ERROR_STAT_GBE_ACCESS_INPLACE (CRIME_MEM_ERROR_STAT_GBE_ACCESS_MASK << CRIME_MEM_ERROR_STAT_GBE_ACCESS_SHIFT)
#define CRIME_MEM_ERROR_STAT_RE_ACCESS_SHIFT         15 /* established */
#define CRIME_MEM_ERROR_STAT_RE_ACCESS_MASK          0x1ull
#define CRIME_MEM_ERROR_STAT_RE_ACCESS_INPLACE (CRIME_MEM_ERROR_STAT_RE_ACCESS_MASK << CRIME_MEM_ERROR_STAT_RE_ACCESS_SHIFT)
#define CRIME_MEM_ERROR_STAT_RE_ID_SHIFT             8 /* established */
#define CRIME_MEM_ERROR_STAT_RE_ID_MASK              0x7full
#define CRIME_MEM_ERROR_STAT_RE_ID_INPLACE (CRIME_MEM_ERROR_STAT_RE_ID_MASK << CRIME_MEM_ERROR_STAT_RE_ID_SHIFT)
#define CRIME_MEM_ERROR_STAT_MACE_ACCESS_SHIFT       7 /* established */
#define CRIME_MEM_ERROR_STAT_MACE_ACCESS_MASK        0x1ull
#define CRIME_MEM_ERROR_STAT_MACE_ACCESS_INPLACE (CRIME_MEM_ERROR_STAT_MACE_ACCESS_MASK << CRIME_MEM_ERROR_STAT_MACE_ACCESS_SHIFT)
#define CRIME_MEM_ERROR_STAT_MACE_ID_SHIFT           0 /* established */
#define CRIME_MEM_ERROR_STAT_MACE_ID_MASK            0x7full
#define CRIME_MEM_ERROR_STAT_MACE_ID_INPLACE (CRIME_MEM_ERROR_STAT_MACE_ID_MASK << CRIME_MEM_ERROR_STAT_MACE_ID_SHIFT)

/*
 * Read-only; the memory address of the first recorded error. For ECC errors the
 * debug card's tests expect the address of the doubleword, so byte offsets
 * within it read as 0 (established as a software expectation; the same for
 * invalid-address errors is inferred). Whether clearing the status also clears
 * it is unknown; no shipped software reads it after clearing, and a read on a
 * fitted part would settle it.
 */
/* mem_error_addr: r64, reset 0x0; published CRIME 1.5 draft specification (rev
 * 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software readings
 */
#define CRIME_MEM_ERROR_ADDR_OFFSET                  0x258u /* established */
#define CRIME_MEM_ERROR_ADDR_ADDRESS_SHIFT           0 /* established */
#define CRIME_MEM_ERROR_ADDR_ADDRESS_MASK            0x3fffffffull
#define CRIME_MEM_ERROR_ADDR_ADDRESS_INPLACE (CRIME_MEM_ERROR_ADDR_ADDRESS_MASK << CRIME_MEM_ERROR_ADDR_ADDRESS_SHIFT)

/*
 * ECC syndrome bits for the 256-bit memory word, one byte per 64-bit slice.
 * Resets to 0 (established, [spec] Table 6-18, PDF 154). The syndrome for each
 * data bit, as the shipped kernel decodes it, is in errors.md.
 */
/* mem_error_ecc_syn: r64, reset 0x0; published CRIME 1.5 draft specification
 * (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software
 * readings */
#define CRIME_MEM_ERROR_ECC_SYN_OFFSET               0x260u /* established */
#define CRIME_MEM_ERROR_ECC_SYN_SYN_255_192_SHIFT    24 /* established */
#define CRIME_MEM_ERROR_ECC_SYN_SYN_255_192_MASK     0xffull
#define CRIME_MEM_ERROR_ECC_SYN_SYN_255_192_INPLACE (CRIME_MEM_ERROR_ECC_SYN_SYN_255_192_MASK << CRIME_MEM_ERROR_ECC_SYN_SYN_255_192_SHIFT)
#define CRIME_MEM_ERROR_ECC_SYN_SYN_191_128_SHIFT    16 /* established */
#define CRIME_MEM_ERROR_ECC_SYN_SYN_191_128_MASK     0xffull
#define CRIME_MEM_ERROR_ECC_SYN_SYN_191_128_INPLACE (CRIME_MEM_ERROR_ECC_SYN_SYN_191_128_MASK << CRIME_MEM_ERROR_ECC_SYN_SYN_191_128_SHIFT)
#define CRIME_MEM_ERROR_ECC_SYN_SYN_127_64_SHIFT     8 /* established */
#define CRIME_MEM_ERROR_ECC_SYN_SYN_127_64_MASK      0xffull
#define CRIME_MEM_ERROR_ECC_SYN_SYN_127_64_INPLACE (CRIME_MEM_ERROR_ECC_SYN_SYN_127_64_MASK << CRIME_MEM_ERROR_ECC_SYN_SYN_127_64_SHIFT)
#define CRIME_MEM_ERROR_ECC_SYN_SYN_63_0_SHIFT       0 /* established */
#define CRIME_MEM_ERROR_ECC_SYN_SYN_63_0_MASK        0xffull
#define CRIME_MEM_ERROR_ECC_SYN_SYN_63_0_INPLACE (CRIME_MEM_ERROR_ECC_SYN_SYN_63_0_MASK << CRIME_MEM_ERROR_ECC_SYN_SYN_63_0_SHIFT)

/*
 * ECC check bits generated by the hardware for the 256-bit memory word, one
 * byte per 64-bit slice. The debug card's tests expect the bytes of the last
 * 32-byte line read, the doubleword at offset 0 in bits 31:24; the check code
 * is in errors.md. Resets to 0 (established, [spec] Table 6-19, PDF 154).
 */
/* mem_error_ecc_chk: r64, reset 0x0; published CRIME 1.5 draft specification
 * (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software
 * readings */
#define CRIME_MEM_ERROR_ECC_CHK_OFFSET               0x268u /* established */
#define CRIME_MEM_ERROR_ECC_CHK_CHK_255_192_SHIFT    24 /* established */
#define CRIME_MEM_ERROR_ECC_CHK_CHK_255_192_MASK     0xffull
#define CRIME_MEM_ERROR_ECC_CHK_CHK_255_192_INPLACE (CRIME_MEM_ERROR_ECC_CHK_CHK_255_192_MASK << CRIME_MEM_ERROR_ECC_CHK_CHK_255_192_SHIFT)
#define CRIME_MEM_ERROR_ECC_CHK_CHK_191_128_SHIFT    16 /* established */
#define CRIME_MEM_ERROR_ECC_CHK_CHK_191_128_MASK     0xffull
#define CRIME_MEM_ERROR_ECC_CHK_CHK_191_128_INPLACE (CRIME_MEM_ERROR_ECC_CHK_CHK_191_128_MASK << CRIME_MEM_ERROR_ECC_CHK_CHK_191_128_SHIFT)
#define CRIME_MEM_ERROR_ECC_CHK_CHK_127_64_SHIFT     8 /* established */
#define CRIME_MEM_ERROR_ECC_CHK_CHK_127_64_MASK      0xffull
#define CRIME_MEM_ERROR_ECC_CHK_CHK_127_64_INPLACE (CRIME_MEM_ERROR_ECC_CHK_CHK_127_64_MASK << CRIME_MEM_ERROR_ECC_CHK_CHK_127_64_SHIFT)
#define CRIME_MEM_ERROR_ECC_CHK_CHK_63_0_SHIFT       0 /* established */
#define CRIME_MEM_ERROR_ECC_CHK_CHK_63_0_MASK        0xffull
#define CRIME_MEM_ERROR_ECC_CHK_CHK_63_0_INPLACE (CRIME_MEM_ERROR_ECC_CHK_CHK_63_0_MASK << CRIME_MEM_ERROR_ECC_CHK_CHK_63_0_SHIFT)

/*
 * The published table defines only bits 7:0 and gives reset zero (established,
 * [spec] Table 6-20, PDF 155). When bit 1 of mem_control is set, the controller
 * writes this low byte repeated across the four check bytes of a 256-bit memory
 * word (established, [spec] PDF 155). The debug card's tests expect the
 * substitution on writes even while ECC checking (bit 0) is off. The full-width
 * mask 0xffffffff in Linux's public crime header does not establish 32
 * independent replacement bits; it conflicts with that table (established,
 * inferred). Readback of bits 63:8, the effect of writing them and the response
 * to a PIO size other than a doubleword are unspecified by the published table
 * (unknown; would be settled by a read and write test on a fitted part).
 */
/* mem_error_ecc_repl: rw64, reset 0x0; published CRIME 1.5 draft specification
 * (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX software
 * readings */
#define CRIME_MEM_ERROR_ECC_REPL_OFFSET              0x270u /* established */
#define CRIME_MEM_ERROR_ECC_REPL_CHECK_SHIFT         0 /* established */
#define CRIME_MEM_ERROR_ECC_REPL_CHECK_MASK          0xffull
#define CRIME_MEM_ERROR_ECC_REPL_CHECK_INPLACE (CRIME_MEM_ERROR_ECC_REPL_CHECK_MASK << CRIME_MEM_ERROR_ECC_REPL_CHECK_SHIFT)

/*
 * The CRIME 1.5 specification places the CPU error status register here, on its
 * own 16 KiB page so that it can be mapped to user programs (established,
 * [spec] Table 5-7 and its note, PDF 113). Bit layout as in Table 5-17 (PDF
 * 120). Reset: bits 2:0 zero and bits 8:3 undefined in the 1.5 draft ([spec]
 * Table 5-17, PDF 120), so there is no single reset value. The grade stays
 * inferred: whether a fitted part implements this offset is not established.
 */
/* cpu_error_stat_15: rw64, reset unknown; published CRIME 1.5 draft
 * specification (rev 0.3), public Linux and NetBSD O2 drivers, and shipped IRIX
 * software readings */
#define CRIME_CPU_ERROR_STAT_15_OFFSET               0x4048u /* inferred */
#define CRIME_CPU_ERROR_STAT_15_ADDR_39_34_SHIFT     3 /* established */
#define CRIME_CPU_ERROR_STAT_15_ADDR_39_34_MASK      0x3full
#define CRIME_CPU_ERROR_STAT_15_ADDR_39_34_INPLACE (CRIME_CPU_ERROR_STAT_15_ADDR_39_34_MASK << CRIME_CPU_ERROR_STAT_15_ADDR_39_34_SHIFT)
#define CRIME_CPU_ERROR_STAT_15_ILLEGAL_ADDR_SHIFT   2 /* established */
#define CRIME_CPU_ERROR_STAT_15_ILLEGAL_ADDR_MASK    0x1ull
#define CRIME_CPU_ERROR_STAT_15_ILLEGAL_ADDR_INPLACE (CRIME_CPU_ERROR_STAT_15_ILLEGAL_ADDR_MASK << CRIME_CPU_ERROR_STAT_15_ILLEGAL_ADDR_SHIFT)
#define CRIME_CPU_ERROR_STAT_15_VICE_WRITE_PARITY_SHIFT 1 /* established */
#define CRIME_CPU_ERROR_STAT_15_VICE_WRITE_PARITY_MASK 0x1ull
#define CRIME_CPU_ERROR_STAT_15_VICE_WRITE_PARITY_INPLACE (CRIME_CPU_ERROR_STAT_15_VICE_WRITE_PARITY_MASK << CRIME_CPU_ERROR_STAT_15_VICE_WRITE_PARITY_SHIFT)
#define CRIME_CPU_ERROR_STAT_15_CPU_WRITE_PARITY_SHIFT 0 /* established */
#define CRIME_CPU_ERROR_STAT_15_CPU_WRITE_PARITY_MASK 0x1ull
#define CRIME_CPU_ERROR_STAT_15_CPU_WRITE_PARITY_INPLACE (CRIME_CPU_ERROR_STAT_15_CPU_WRITE_PARITY_MASK << CRIME_CPU_ERROR_STAT_15_CPU_WRITE_PARITY_SHIFT)

/*
 * Interrupt status bit positions, from the CRIME 1.5 specification's Table 5-5
 * (PDF 106 to 108; established). Each bit is ORed with others onto one R10000
 * interrupt line, IP2 to IP6, given by the CRIME_IP*_CAUSES constants. CRIME
 * signals the processor when a bit in a group asserts or de-asserts
 * (established, PDF 106). Table 5-6 (PDF 109) pairs IP2 to IP6 with cause
 * register bits 10 to 14 and SysAD bits 0 to 4. The prose on PDF 109 and PDF
 * 110 swaps bits 20 and 21. Table 5-5, Table 5-10 (PDF 116) and the revision
 * note on PDF 233 do not, so bit 20 is the CPU interface error and bit 21 the
 * memory error (established). The line assignment is the 1.5 design: shipped
 * IRIX and Linux take every input, the error group included, on IP2 only
 * (established for the software), so a model that boots them raises IP2 for all
 * of them.
 */
/* word INTBIT: 32 bits; published CRIME 1.5 draft specification (rev 0.3),
 * public Linux and NetBSD O2 drivers, and shipped IRIX software readings */
#define CRIME_INTBIT_WIDTH                           32 /* established */
#define CRIME_INTBIT_VICE_SHIFT                      31 /* established */
#define CRIME_INTBIT_VICE_MASK                       0x1u
#define CRIME_INTBIT_VICE_INPLACE (CRIME_INTBIT_VICE_MASK << CRIME_INTBIT_VICE_SHIFT)
#define CRIME_INTBIT_SYSCORERR_SHIFT                 30 /* established */
#define CRIME_INTBIT_SYSCORERR_MASK                  0x1u
#define CRIME_INTBIT_SYSCORERR_INPLACE (CRIME_INTBIT_SYSCORERR_MASK << CRIME_INTBIT_SYSCORERR_SHIFT)
#define CRIME_INTBIT_SOFT1_SHIFT                     29 /* established */
#define CRIME_INTBIT_SOFT1_MASK                      0x1u
#define CRIME_INTBIT_SOFT1_INPLACE (CRIME_INTBIT_SOFT1_MASK << CRIME_INTBIT_SOFT1_SHIFT)
#define CRIME_INTBIT_SOFT0_SHIFT                     28 /* established */
#define CRIME_INTBIT_SOFT0_MASK                      0x1u
#define CRIME_INTBIT_SOFT0_INPLACE (CRIME_INTBIT_SOFT0_MASK << CRIME_INTBIT_SOFT0_SHIFT)
#define CRIME_INTBIT_RE_IDLE_SHIFT                   27 /* established */
#define CRIME_INTBIT_RE_IDLE_MASK                    0x1u
#define CRIME_INTBIT_RE_IDLE_INPLACE (CRIME_INTBIT_RE_IDLE_MASK << CRIME_INTBIT_RE_IDLE_SHIFT)
#define CRIME_INTBIT_RE_FULL_SHIFT                   26 /* established */
#define CRIME_INTBIT_RE_FULL_MASK                    0x1u
#define CRIME_INTBIT_RE_FULL_INPLACE (CRIME_INTBIT_RE_FULL_MASK << CRIME_INTBIT_RE_FULL_SHIFT)
#define CRIME_INTBIT_RE_EMPTY_SHIFT                  25 /* established */
#define CRIME_INTBIT_RE_EMPTY_MASK                   0x1u
#define CRIME_INTBIT_RE_EMPTY_INPLACE (CRIME_INTBIT_RE_EMPTY_MASK << CRIME_INTBIT_RE_EMPTY_SHIFT)
#define CRIME_INTBIT_RE_IDLE_EDGE_SHIFT              24 /* established */
#define CRIME_INTBIT_RE_IDLE_EDGE_MASK               0x1u
#define CRIME_INTBIT_RE_IDLE_EDGE_INPLACE (CRIME_INTBIT_RE_IDLE_EDGE_MASK << CRIME_INTBIT_RE_IDLE_EDGE_SHIFT)
#define CRIME_INTBIT_RE_FULL_EDGE_SHIFT              23 /* established */
#define CRIME_INTBIT_RE_FULL_EDGE_MASK               0x1u
#define CRIME_INTBIT_RE_FULL_EDGE_INPLACE (CRIME_INTBIT_RE_FULL_EDGE_MASK << CRIME_INTBIT_RE_FULL_EDGE_SHIFT)
#define CRIME_INTBIT_RE_EMPTY_EDGE_SHIFT             22 /* established */
#define CRIME_INTBIT_RE_EMPTY_EDGE_MASK              0x1u
#define CRIME_INTBIT_RE_EMPTY_EDGE_INPLACE (CRIME_INTBIT_RE_EMPTY_EDGE_MASK << CRIME_INTBIT_RE_EMPTY_EDGE_SHIFT)
#define CRIME_INTBIT_MEM_ERROR_SHIFT                 21 /* established */
#define CRIME_INTBIT_MEM_ERROR_MASK                  0x1u
#define CRIME_INTBIT_MEM_ERROR_INPLACE (CRIME_INTBIT_MEM_ERROR_MASK << CRIME_INTBIT_MEM_ERROR_SHIFT)
#define CRIME_INTBIT_CPU_ERROR_SHIFT                 20 /* established */
#define CRIME_INTBIT_CPU_ERROR_MASK                  0x1u
#define CRIME_INTBIT_CPU_ERROR_INPLACE (CRIME_INTBIT_CPU_ERROR_MASK << CRIME_INTBIT_CPU_ERROR_SHIFT)
#define CRIME_INTBIT_GBE3_SHIFT                      19 /* established */
#define CRIME_INTBIT_GBE3_MASK                       0x1u
#define CRIME_INTBIT_GBE3_INPLACE (CRIME_INTBIT_GBE3_MASK << CRIME_INTBIT_GBE3_SHIFT)
#define CRIME_INTBIT_GBE2_SHIFT                      18 /* established */
#define CRIME_INTBIT_GBE2_MASK                       0x1u
#define CRIME_INTBIT_GBE2_INPLACE (CRIME_INTBIT_GBE2_MASK << CRIME_INTBIT_GBE2_SHIFT)
#define CRIME_INTBIT_GBE1_SHIFT                      17 /* established */
#define CRIME_INTBIT_GBE1_MASK                       0x1u
#define CRIME_INTBIT_GBE1_INPLACE (CRIME_INTBIT_GBE1_MASK << CRIME_INTBIT_GBE1_SHIFT)
#define CRIME_INTBIT_GBE0_SHIFT                      16 /* established */
#define CRIME_INTBIT_GBE0_MASK                       0x1u
#define CRIME_INTBIT_GBE0_INPLACE (CRIME_INTBIT_GBE0_MASK << CRIME_INTBIT_GBE0_SHIFT)
#define CRIME_INTBIT_MACE_SHIFT                      0 /* established */
#define CRIME_INTBIT_MACE_MASK                       0xffffu
#define CRIME_INTBIT_MACE_INPLACE (CRIME_INTBIT_MACE_MASK << CRIME_INTBIT_MACE_SHIFT)

/* established */
#define CRIME_BLOCK_ADDR                             0x14000000u
#define CRIME_DEPTH_APERTURE_ADDR                    0x12000000u /* inferred */
#define CRIME_FRAME_APERTURE_ADDR                    0x10000000u /* inferred */
/* established */
#define CRIME_GBE_WINDOW_ADDR                        0x16000000u
#define CRIME_ID_FAMILY_ACCEPTED                     0xau /* established */
#define CRIME_ID_FAMILY_SHIPPED                      0xa0u /* established */
#define CRIME_ID_LOW_BYTE_DRAFT                      0xb1u /* established */
#define CRIME_ID_LOW_BYTE_SHIPPED                    0xa1u /* established */
#define CRIME_ID_REFUSED_BYTE                        0xa0u /* established */
/* established */
#define CRIME_IP2_CAUSES                             0x8fc00038u
#define CRIME_IP3_CAUSES                             0xfff07u /* established */
/* established */
#define CRIME_IP4_CAUSES                             0x10000000u
/* established */
#define CRIME_IP5_CAUSES                             0x20000040u
/* established */
#define CRIME_IP6_CAUSES                             0x40300080u
#define CRIME_IRQ_MACE_ISA_A                         0x4u /* established */
#define CRIME_IRQ_MACE_ISA_B                         0x5u /* established */
#define CRIME_LINE_MATCH_LATCHES                     0x4u /* inferred */
#define CRIME_MACE_WINDOW_ADDR                       0x18000000u /* inferred */
#define CRIME_MEM_BANKS                              0x8u /* established */
#define CRIME_MEM_BANK_CONTROL_RESET_BASE            0x0u /* established */
#define CRIME_MEM_BANK_CONTROL_RESET_STEP            0x1u /* established */
/* established */
#define CRIME_PHYS_FULL_MEM_BASE                     0x40000000u
/* established */
#define CRIME_PHYS_FULL_MEM_BYTES                    0x40000000u
/* established */
#define CRIME_PHYS_HIGH_ALIAS_BASE                   0x20000000u
/* established */
#define CRIME_PHYS_HIGH_ALIAS_BYTES                  0x20000000u
#define CRIME_PHYS_LOW_ALIAS_BASE                    0x0u /* established */
/* established */
#define CRIME_PHYS_LOW_ALIAS_BYTES                   0x10000000u
/* established */
#define CRIME_PHYS_NOECC_MEM_BASE                    0x80000000u
/* established */
#define CRIME_PHYS_NOECC_MEM_BYTES                   0x40000000u
#define CRIME_TIME_RESOLUTION                        0x3a98u /* established */
#define CRIME_WATCHDOG_COUNT_BITS                    0x14u /* established */

#endif /* CRIME_GEN_H */
