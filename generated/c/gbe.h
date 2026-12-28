/* generated from devices/gbe/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 cdc399df98b3c1cc5e707a0860c6979edcb9471b1a2cf17e12f7a9a88591a25f */
/* O2 GBE display back end register words */
#ifndef GBE_GEN_H
#define GBE_GEN_H

#include <stdint.h>


/*
 * Pin pair n is data at bit 6+2n and an active-low output enable at bit 7+2n,
 * for
 * n = 0 to 9. Reset is 11 for every pair (data high, output disabled), so every
 * pin
 * is an input. Bit 4 is the monitor sense input from the DAC, read-only, so
 * software
 * can tell whether a monitor is plugged in (gbe-spec p. 11); its polarity is
 * unknown (the DAC data sheet or an O2 schematic would settle it). A data bit
 * whose output is disabled reads the pin. Bits 26 (half-phase) and 27
 * (composite
 * sync polarity, "1 makes csync active low") reset to zero. No IRIX source
 * write sets
 * bit 27; the diagnostics set bit 26 for the 1600SW panel. Bits 3:0 are the
 * chip
 * revision, read-only: 1 is the original part and 2 its successor (IRIX
 * source).
 */
/* ctrlstat: rw32, reset 0x3ffffc1; published GBE 1.1 specification, public
 * Linux and NetBSD O2 framebuffer drivers, and shipped IRIX software readings
 */
#define GBE_CTRLSTAT_OFFSET                          0x0u /* established */
#define GBE_CTRLSTAT_PCLK_SELECT_SHIFT               28 /* established */
#define GBE_CTRLSTAT_PCLK_SELECT_MASK                0x3u
#define GBE_CTRLSTAT_PCLK_SELECT_INPLACE (GBE_CTRLSTAT_PCLK_SELECT_MASK << GBE_CTRLSTAT_PCLK_SELECT_SHIFT)
#define GBE_CTRLSTAT_PCLK_SELECT_EXTERNAL            0 /* established */
#define GBE_CTRLSTAT_PCLK_SELECT_DIFFERENTIAL        1 /* established */
#define GBE_CTRLSTAT_PCLK_SELECT_INTERNAL            3 /* established */
#define GBE_CTRLSTAT_CSYNC_POLARITY_SHIFT            27 /* established */
#define GBE_CTRLSTAT_CSYNC_POLARITY_MASK             0x1u
#define GBE_CTRLSTAT_CSYNC_POLARITY_INPLACE (GBE_CTRLSTAT_CSYNC_POLARITY_MASK << GBE_CTRLSTAT_CSYNC_POLARITY_SHIFT)
#define GBE_CTRLSTAT_HALF_PHASE_SHIFT                26 /* established */
#define GBE_CTRLSTAT_HALF_PHASE_MASK                 0x1u
#define GBE_CTRLSTAT_HALF_PHASE_INPLACE (GBE_CTRLSTAT_HALF_PHASE_MASK << GBE_CTRLSTAT_HALF_PHASE_SHIFT)
#define GBE_CTRLSTAT_IO9_OE_N_SHIFT                  25 /* established */
#define GBE_CTRLSTAT_IO9_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO9_OE_N_INPLACE (GBE_CTRLSTAT_IO9_OE_N_MASK << GBE_CTRLSTAT_IO9_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO9_DATA_SHIFT                  24 /* established */
#define GBE_CTRLSTAT_IO9_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO9_DATA_INPLACE (GBE_CTRLSTAT_IO9_DATA_MASK << GBE_CTRLSTAT_IO9_DATA_SHIFT)
#define GBE_CTRLSTAT_IO8_OE_N_SHIFT                  23 /* established */
#define GBE_CTRLSTAT_IO8_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO8_OE_N_INPLACE (GBE_CTRLSTAT_IO8_OE_N_MASK << GBE_CTRLSTAT_IO8_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO8_DATA_SHIFT                  22 /* established */
#define GBE_CTRLSTAT_IO8_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO8_DATA_INPLACE (GBE_CTRLSTAT_IO8_DATA_MASK << GBE_CTRLSTAT_IO8_DATA_SHIFT)
#define GBE_CTRLSTAT_IO7_OE_N_SHIFT                  21 /* established */
#define GBE_CTRLSTAT_IO7_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO7_OE_N_INPLACE (GBE_CTRLSTAT_IO7_OE_N_MASK << GBE_CTRLSTAT_IO7_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO7_DATA_SHIFT                  20 /* established */
#define GBE_CTRLSTAT_IO7_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO7_DATA_INPLACE (GBE_CTRLSTAT_IO7_DATA_MASK << GBE_CTRLSTAT_IO7_DATA_SHIFT)
#define GBE_CTRLSTAT_IO6_OE_N_SHIFT                  19 /* established */
#define GBE_CTRLSTAT_IO6_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO6_OE_N_INPLACE (GBE_CTRLSTAT_IO6_OE_N_MASK << GBE_CTRLSTAT_IO6_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO6_DATA_SHIFT                  18 /* established */
#define GBE_CTRLSTAT_IO6_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO6_DATA_INPLACE (GBE_CTRLSTAT_IO6_DATA_MASK << GBE_CTRLSTAT_IO6_DATA_SHIFT)
#define GBE_CTRLSTAT_IO5_OE_N_SHIFT                  17 /* established */
#define GBE_CTRLSTAT_IO5_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO5_OE_N_INPLACE (GBE_CTRLSTAT_IO5_OE_N_MASK << GBE_CTRLSTAT_IO5_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO5_DATA_SHIFT                  16 /* established */
#define GBE_CTRLSTAT_IO5_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO5_DATA_INPLACE (GBE_CTRLSTAT_IO5_DATA_MASK << GBE_CTRLSTAT_IO5_DATA_SHIFT)
#define GBE_CTRLSTAT_IO4_OE_N_SHIFT                  15 /* established */
#define GBE_CTRLSTAT_IO4_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO4_OE_N_INPLACE (GBE_CTRLSTAT_IO4_OE_N_MASK << GBE_CTRLSTAT_IO4_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO4_DATA_SHIFT                  14 /* established */
#define GBE_CTRLSTAT_IO4_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO4_DATA_INPLACE (GBE_CTRLSTAT_IO4_DATA_MASK << GBE_CTRLSTAT_IO4_DATA_SHIFT)
#define GBE_CTRLSTAT_IO3_OE_N_SHIFT                  13 /* established */
#define GBE_CTRLSTAT_IO3_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO3_OE_N_INPLACE (GBE_CTRLSTAT_IO3_OE_N_MASK << GBE_CTRLSTAT_IO3_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO3_DATA_SHIFT                  12 /* established */
#define GBE_CTRLSTAT_IO3_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO3_DATA_INPLACE (GBE_CTRLSTAT_IO3_DATA_MASK << GBE_CTRLSTAT_IO3_DATA_SHIFT)
#define GBE_CTRLSTAT_IO2_OE_N_SHIFT                  11 /* established */
#define GBE_CTRLSTAT_IO2_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO2_OE_N_INPLACE (GBE_CTRLSTAT_IO2_OE_N_MASK << GBE_CTRLSTAT_IO2_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO2_DATA_SHIFT                  10 /* established */
#define GBE_CTRLSTAT_IO2_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO2_DATA_INPLACE (GBE_CTRLSTAT_IO2_DATA_MASK << GBE_CTRLSTAT_IO2_DATA_SHIFT)
#define GBE_CTRLSTAT_IO1_OE_N_SHIFT                  9 /* established */
#define GBE_CTRLSTAT_IO1_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO1_OE_N_INPLACE (GBE_CTRLSTAT_IO1_OE_N_MASK << GBE_CTRLSTAT_IO1_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO1_DATA_SHIFT                  8 /* established */
#define GBE_CTRLSTAT_IO1_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO1_DATA_INPLACE (GBE_CTRLSTAT_IO1_DATA_MASK << GBE_CTRLSTAT_IO1_DATA_SHIFT)
#define GBE_CTRLSTAT_IO0_OE_N_SHIFT                  7 /* established */
#define GBE_CTRLSTAT_IO0_OE_N_MASK                   0x1u
#define GBE_CTRLSTAT_IO0_OE_N_INPLACE (GBE_CTRLSTAT_IO0_OE_N_MASK << GBE_CTRLSTAT_IO0_OE_N_SHIFT)
#define GBE_CTRLSTAT_IO0_DATA_SHIFT                  6 /* established */
#define GBE_CTRLSTAT_IO0_DATA_MASK                   0x1u
#define GBE_CTRLSTAT_IO0_DATA_INPLACE (GBE_CTRLSTAT_IO0_DATA_MASK << GBE_CTRLSTAT_IO0_DATA_SHIFT)
#define GBE_CTRLSTAT_MONITOR_SENSE_SHIFT             4 /* established */
#define GBE_CTRLSTAT_MONITOR_SENSE_MASK              0x1u
#define GBE_CTRLSTAT_MONITOR_SENSE_INPLACE (GBE_CTRLSTAT_MONITOR_SENSE_MASK << GBE_CTRLSTAT_MONITOR_SENSE_SHIFT)
#define GBE_CTRLSTAT_CHIP_REV_SHIFT                  0 /* established */
#define GBE_CTRLSTAT_CHIP_REV_MASK                   0xfu
#define GBE_CTRLSTAT_CHIP_REV_INPLACE (GBE_CTRLSTAT_CHIP_REV_MASK << GBE_CTRLSTAT_CHIP_REV_SHIFT)

/*
 * Bits 22 (out of range) and 23 (out of lock) are PLL status bits. The table
 * leaves their
 * reset contents and polarity unspecified, and the PLL text (pp. 30-32) leaves
 * the cycle
 * count and phase-error limit that set them as "TBD", so no lock time is
 * published. No
 * IRIX code tests either bit; the only wait is a fixed 11 milliseconds
 * (DOTCLK_SETTLE_MS)
 * after the write that sets bit 20. Bits 25:24 are the PLL test inputs tdwni
 * and tupi,
 * described only as their normal operation state, with reset zero ([gbe-spec]
 * p. 36).
 * The shipped IRIX kernel clears bit 20, writes the timing words, then writes
 * this word
 * with bit 20 set. It stores M minus one, N minus one and P unchanged. The
 * specification's
 * diagram (p. 32) labels bit 20 BYP (bypass and power down) while the register
 * table leaves
 * it blank; software sets it to run, so the label's polarity is unresolved (the
 * run reading
 * is inferred). See devices/gbe/gbe.md, "Clock status".
 */
/* dotclock: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_DOTCLOCK_OFFSET                          0x4u /* established */
#define GBE_DOTCLOCK_TEST_SHIFT                      24 /* established */
#define GBE_DOTCLOCK_TEST_MASK                       0x3u
#define GBE_DOTCLOCK_TEST_INPLACE (GBE_DOTCLOCK_TEST_MASK << GBE_DOTCLOCK_TEST_SHIFT)
#define GBE_DOTCLOCK_OUT_OF_LOCK_SHIFT               23 /* established */
#define GBE_DOTCLOCK_OUT_OF_LOCK_MASK                0x1u
#define GBE_DOTCLOCK_OUT_OF_LOCK_INPLACE (GBE_DOTCLOCK_OUT_OF_LOCK_MASK << GBE_DOTCLOCK_OUT_OF_LOCK_SHIFT)
#define GBE_DOTCLOCK_OUT_OF_RANGE_SHIFT              22 /* established */
#define GBE_DOTCLOCK_OUT_OF_RANGE_MASK               0x1u
#define GBE_DOTCLOCK_OUT_OF_RANGE_INPLACE (GBE_DOTCLOCK_OUT_OF_RANGE_MASK << GBE_DOTCLOCK_OUT_OF_RANGE_SHIFT)
#define GBE_DOTCLOCK_RUN_SHIFT                       20 /* established */
#define GBE_DOTCLOCK_RUN_MASK                        0x1u
#define GBE_DOTCLOCK_RUN_INPLACE (GBE_DOTCLOCK_RUN_MASK << GBE_DOTCLOCK_RUN_SHIFT)
#define GBE_DOTCLOCK_P_SHIFT                         14 /* established */
#define GBE_DOTCLOCK_P_MASK                          0x3u
#define GBE_DOTCLOCK_P_INPLACE (GBE_DOTCLOCK_P_MASK << GBE_DOTCLOCK_P_SHIFT)
#define GBE_DOTCLOCK_N_MINUS_1_SHIFT                 8 /* established */
#define GBE_DOTCLOCK_N_MINUS_1_MASK                  0x3fu
#define GBE_DOTCLOCK_N_MINUS_1_INPLACE (GBE_DOTCLOCK_N_MINUS_1_MASK << GBE_DOTCLOCK_N_MINUS_1_SHIFT)
#define GBE_DOTCLOCK_M_MINUS_1_SHIFT                 0 /* established */
#define GBE_DOTCLOCK_M_MINUS_1_MASK                  0xffu
#define GBE_DOTCLOCK_M_MINUS_1_INPLACE (GBE_DOTCLOCK_M_MINUS_1_MASK << GBE_DOTCLOCK_M_MINUS_1_SHIFT)

/*
 * Monitor DDC bus. Bit 0 is the data line and bit 1 the clock line; both reset
 * to 1.
 * The spec gives separate output and synchronized input pins (page 22): a write
 * sets
 * the outputs, and a read returns the bus state, which can differ from the
 * output
 * latch. IRIX treats both bits as active low: it writes 1 to pull a line low
 * and reads
 * 1 for a low line (established from its bus routines as IRIX behaviour; for
 * the
 * hardware this is established). An inverting open-collector driver would
 * explain it, and the reset value 1 would then hold both lines low until the
 * first
 * write of 0 (inferred, not observed). The public NetBSD framebuffer driver
 * agrees
 * and is explicit about it (established, NetBSD sys/arch/sgimips/dev crmfb.c,
 * routines crmfb_i2cbb_set_bits and crmfb_i2cbb_read, crmfbreg.h 1.16): it
 * XORs the bits it writes to this register with 3 and the bits it reads back
 * with 3,
 * and the header calls both bits low active. The same convention covers I2CFP.
 * The
 * register table alone does not say that writing 1 releases a line.
 */
/* i2c: rw32, reset 0x3; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_I2C_OFFSET                               0x8u /* established */
#define GBE_I2C_SDC_SHIFT                            1 /* established */
#define GBE_I2C_SDC_MASK                             0x1u
#define GBE_I2C_SDC_INPLACE (GBE_I2C_SDC_MASK << GBE_I2C_SDC_SHIFT)
#define GBE_I2C_SDA_SHIFT                            0 /* established */
#define GBE_I2C_SDA_MASK                             0x1u
#define GBE_I2C_SDA_INPLACE (GBE_I2C_SDA_MASK << GBE_I2C_SDA_SHIFT)

/*
 * System PLL test controls, gains and divider ([gbe-spec] p. 37). Bits 1:0 are
 * tdwni and
 * tupi and bits 3:2 tm(1) (bit 2) and tm(0) (bit 3), described as normal
 * operation states;
 * the field below spans all four. Reset has bit 3 (tm(0)) set and every other
 * defined
 * bit zero, so the reset value is 0x8.
 */
/* sysclk: rw32, reset 0x8; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_SYSCLK_OFFSET                            0xcu /* established */
#define GBE_SYSCLK_DIVIDER_SHIFT                     12 /* established */
#define GBE_SYSCLK_DIVIDER_MASK                      0x7u
#define GBE_SYSCLK_DIVIDER_INPLACE (GBE_SYSCLK_DIVIDER_MASK << GBE_SYSCLK_DIVIDER_SHIFT)
#define GBE_SYSCLK_CURRENT_GAIN_SHIFT                10 /* established */
#define GBE_SYSCLK_CURRENT_GAIN_MASK                 0x3u
#define GBE_SYSCLK_CURRENT_GAIN_INPLACE (GBE_SYSCLK_CURRENT_GAIN_MASK << GBE_SYSCLK_CURRENT_GAIN_SHIFT)
#define GBE_SYSCLK_VOLTAGE_GAIN_SHIFT                8 /* established */
#define GBE_SYSCLK_VOLTAGE_GAIN_MASK                 0x3u
#define GBE_SYSCLK_VOLTAGE_GAIN_INPLACE (GBE_SYSCLK_VOLTAGE_GAIN_MASK << GBE_SYSCLK_VOLTAGE_GAIN_SHIFT)
#define GBE_SYSCLK_TM_SHIFT                          0 /* established */
#define GBE_SYSCLK_TM_MASK                           0xfu
#define GBE_SYSCLK_TM_INPLACE (GBE_SYSCLK_TM_MASK << GBE_SYSCLK_TM_SHIFT)

/*
 * Flat-panel I2C bus, same layout and active-low polarity as I2C: data at bit 0
 * and
 * clock at bit 1, both reset to 1. The spec places external pullups on the
 * flat-panel
 * clock and data outputs (page 4). The 1600SW adapter and the dual-channel
 * option are
 * detected through it (devices/gbe/flat-panel-1600sw.md).
 */
/* i2cfp: rw32, reset 0x3; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_I2CFP_OFFSET                             0x10u /* established */
#define GBE_I2CFP_SDC_SHIFT                          1 /* established */
#define GBE_I2CFP_SDC_MASK                           0x1u
#define GBE_I2CFP_SDC_INPLACE (GBE_I2CFP_SDC_MASK << GBE_I2CFP_SDC_SHIFT)
#define GBE_I2CFP_SDA_SHIFT                          0 /* established */
#define GBE_I2CFP_SDA_MASK                           0x1u
#define GBE_I2CFP_SDA_INPLACE (GBE_I2CFP_SDA_MASK << GBE_I2CFP_SDA_SHIFT)

/*
 * Device identity and chip revision (gbe-spec register table, page 34). The
 * shipped IRIX kernel reads this word first and leaves the block untouched
 * unless it reads DEVICE_ID_VALUE; the specification gives all 32 bits as one
 * identity, the same one JTAG reads (p. 37).
 */
/* device_id: rw32, reset 0x666; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_DEVICE_ID_OFFSET                         0x14u /* established */

/*
 * VT_0 holds a 12-bit X counter (bits 11:0) and a 12-bit Y counter (bits
 * 23:12), both reset zero, and a freeze bit that resets set: vt_x increments
 * only while vt_freeze is 0 (established, [gbe-spec] p. 38). The shipped IRIX
 * start-up sequence compares its whole unmasked value with the vertical blank
 * start line; the stop sequence reads bit 31 as the freeze state and freezes
 * the word by writing VT_XY_FREEZE. The kernel reading derived this offset from
 * the numbering of the other timing words and graded it inferred; the
 * specification's table gives it.
 */
/* vt_xy: rw32, reset 0x80000000; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_XY_OFFSET                             0x10000u /* established */
#define GBE_VT_XY_FREEZE_SHIFT                       31 /* established */
#define GBE_VT_XY_FREEZE_MASK                        0x1u
#define GBE_VT_XY_FREEZE_INPLACE (GBE_VT_XY_FREEZE_MASK << GBE_VT_XY_FREEZE_SHIFT)
#define GBE_VT_XY_Y_SHIFT                            12 /* established */
#define GBE_VT_XY_Y_MASK                             0xfffu
#define GBE_VT_XY_Y_INPLACE (GBE_VT_XY_Y_MASK << GBE_VT_XY_Y_SHIFT)
#define GBE_VT_XY_X_SHIFT                            0 /* established */
#define GBE_VT_XY_X_MASK                             0xfffu
#define GBE_VT_XY_X_INPLACE (GBE_VT_XY_X_MASK << GBE_VT_XY_X_SHIFT)

/*
 * The shipped IRIX timing routine writes 0 here, and the start-up sequence
 * writes the totals once the frame buffer is set up. The kernel stores the
 * record's total pixels and total lines, not one less than them; the
 * specification resets each counter when it equals the value (p. 38), which
 * would make a period one longer. Which the silicon does is unknown; a measured
 * frame rate against the programmed words would settle it.
 */
/* vt_xymax: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_XYMAX_OFFSET                          0x10004u /* established */
#define GBE_VT_XYMAX_VTOTAL_SHIFT                    12 /* established */
#define GBE_VT_XYMAX_VTOTAL_MASK                     0xfffu
#define GBE_VT_XYMAX_VTOTAL_INPLACE (GBE_VT_XYMAX_VTOTAL_MASK << GBE_VT_XYMAX_VTOTAL_SHIFT)
#define GBE_VT_XYMAX_HTOTAL_SHIFT                    0 /* established */
#define GBE_VT_XYMAX_HTOTAL_MASK                     0xfffu
#define GBE_VT_XYMAX_HTOTAL_INPLACE (GBE_VT_XYMAX_HTOTAL_MASK << GBE_VT_XYMAX_HTOTAL_SHIFT)

/*
 * Vertical sync turns off and on at these lines (VT_2). The page 38 text for
 * the on
 * row repeats the off comparator, so the positions are established but that
 * description
 * is not.
 */
/* vt_vsync: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_VSYNC_OFFSET                          0x10008u /* established */
#define GBE_VT_VSYNC_ON_SHIFT                        12 /* established */
#define GBE_VT_VSYNC_ON_MASK                         0xfffu
#define GBE_VT_VSYNC_ON_INPLACE (GBE_VT_VSYNC_ON_MASK << GBE_VT_VSYNC_ON_SHIFT)
#define GBE_VT_VSYNC_OFF_SHIFT                       0 /* established */
#define GBE_VT_VSYNC_OFF_MASK                        0xfffu
#define GBE_VT_VSYNC_OFF_INPLACE (GBE_VT_VSYNC_OFF_MASK << GBE_VT_VSYNC_OFF_SHIFT)

/*
 * Horizontal sync turns off and on at these pixel counts (VT_3).
 */
/* vt_hsync: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_HSYNC_OFFSET                          0x1000cu /* established */
#define GBE_VT_HSYNC_ON_SHIFT                        12 /* established */
#define GBE_VT_HSYNC_ON_MASK                         0xfffu
#define GBE_VT_HSYNC_ON_INPLACE (GBE_VT_HSYNC_ON_MASK << GBE_VT_HSYNC_ON_SHIFT)
#define GBE_VT_HSYNC_OFF_SHIFT                       0 /* established */
#define GBE_VT_HSYNC_OFF_MASK                        0xfffu
#define GBE_VT_HSYNC_OFF_INPLACE (GBE_VT_HSYNC_OFF_MASK << GBE_VT_HSYNC_OFF_SHIFT)

/*
 * Vertical blanking turns off and on at these lines (VT_4). The shipped IRIX
 * timing routine stores it, packing the active height in the high field and
 * 0xfff in the low field, when a board-description byte (read as an interlace
 * flag, inferred; see gbe.md) is non-zero and the dual-channel option is absent
 * or has a board id below 8 (the routine tests the installed value, id plus
 * one, below 9).
 */
/* vt_vblank: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_VBLANK_OFFSET                         0x10010u /* established */
#define GBE_VT_VBLANK_ON_SHIFT                       12 /* established */
#define GBE_VT_VBLANK_ON_MASK                        0xfffu
#define GBE_VT_VBLANK_ON_INPLACE (GBE_VT_VBLANK_ON_MASK << GBE_VT_VBLANK_ON_SHIFT)
#define GBE_VT_VBLANK_OFF_SHIFT                      0 /* established */
#define GBE_VT_VBLANK_OFF_MASK                       0xfffu
#define GBE_VT_VBLANK_OFF_INPLACE (GBE_VT_VBLANK_OFF_MASK << GBE_VT_VBLANK_OFF_SHIFT)

/*
 * Horizontal blanking turns off and on at these pixel counts (VT_5). The
 * shipped IRIX timing routine stores it, packing the active width in the high
 * field and 0xfff in the low field, when a board-description byte (read as an
 * interlace flag, inferred; see gbe.md) is non-zero and the dual-channel option
 * is absent or has a board id below 8 (the routine tests the installed value,
 * id plus one, below 9).
 */
/* vt_hblank: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_HBLANK_OFFSET                         0x10014u /* established */
#define GBE_VT_HBLANK_ON_SHIFT                       12 /* established */
#define GBE_VT_HBLANK_ON_MASK                        0xfffu
#define GBE_VT_HBLANK_ON_INPLACE (GBE_VT_HBLANK_ON_MASK << GBE_VT_HBLANK_ON_SHIFT)
#define GBE_VT_HBLANK_OFF_SHIFT                      0 /* established */
#define GBE_VT_HBLANK_OFF_MASK                       0xfffu
#define GBE_VT_HBLANK_OFF_INPLACE (GBE_VT_HBLANK_OFF_MASK << GBE_VT_HBLANK_OFF_SHIFT)

/*
 * Output polarity and control bits 6:0 (VT_6). The register table ([gbe-spec]
 * p. 39) names
 * every bit and gives all of them a reset of zero: vsync invert, vsync forced
 * low, hsync
 * invert, hsync forced low, composite sync forced high (4) or low (5), and
 * left/right
 * signal forced high (6). An output sits at its invert level when idle and when
 * forced low,
 * and at the opposite level during the sync pulse (p. 19 listing, written for
 * vsync). The
 * shipped IRIX timing routine reads it, clears bits 1 and 7, and ORs in 0 or 2
 * for the
 * board's panel set-up byte 132. The IRIX stand-alone graphics library source
 * defines the value 2 as "power save on" but
 * never uses that constant (its only caller writes the off value 0), whereas
 * the shipped kernel
 * does write 2 for panel byte 132 unless crt_option starts with 1. That bit 1
 * is used for DPMS
 * power saving is inferred from the constant's name; the bit's own meaning,
 * vsync forced low, is the specification's (established). The shipped kernel's
 * option table always returns a string for that lookup, so the value is 0 or 2
 * (see flat-panel-1600sw.md). See devices/gbe/gbe.md, "Sync output polarity".
 */
/* vt_flags: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_FLAGS_OFFSET                          0x10018u /* established */
#define GBE_VT_FLAGS_STEREO_FORCED_HIGH_SHIFT        6 /* established */
#define GBE_VT_FLAGS_STEREO_FORCED_HIGH_MASK         0x1u
#define GBE_VT_FLAGS_STEREO_FORCED_HIGH_INPLACE (GBE_VT_FLAGS_STEREO_FORCED_HIGH_MASK << GBE_VT_FLAGS_STEREO_FORCED_HIGH_SHIFT)
#define GBE_VT_FLAGS_SYNC_LOW_SHIFT                  5 /* established */
#define GBE_VT_FLAGS_SYNC_LOW_MASK                   0x1u
#define GBE_VT_FLAGS_SYNC_LOW_INPLACE (GBE_VT_FLAGS_SYNC_LOW_MASK << GBE_VT_FLAGS_SYNC_LOW_SHIFT)
#define GBE_VT_FLAGS_COMPOSITE_SYNC_HIGH_SHIFT       4 /* established */
#define GBE_VT_FLAGS_COMPOSITE_SYNC_HIGH_MASK        0x1u
#define GBE_VT_FLAGS_COMPOSITE_SYNC_HIGH_INPLACE (GBE_VT_FLAGS_COMPOSITE_SYNC_HIGH_MASK << GBE_VT_FLAGS_COMPOSITE_SYNC_HIGH_SHIFT)
#define GBE_VT_FLAGS_HORIZONTAL_FORCED_LOW_SHIFT     3 /* established */
#define GBE_VT_FLAGS_HORIZONTAL_FORCED_LOW_MASK      0x1u
#define GBE_VT_FLAGS_HORIZONTAL_FORCED_LOW_INPLACE (GBE_VT_FLAGS_HORIZONTAL_FORCED_LOW_MASK << GBE_VT_FLAGS_HORIZONTAL_FORCED_LOW_SHIFT)
#define GBE_VT_FLAGS_HORIZONTAL_INVERT_SHIFT         2 /* established */
#define GBE_VT_FLAGS_HORIZONTAL_INVERT_MASK          0x1u
#define GBE_VT_FLAGS_HORIZONTAL_INVERT_INPLACE (GBE_VT_FLAGS_HORIZONTAL_INVERT_MASK << GBE_VT_FLAGS_HORIZONTAL_INVERT_SHIFT)
#define GBE_VT_FLAGS_VERTICAL_FORCED_LOW_SHIFT       1 /* established */
#define GBE_VT_FLAGS_VERTICAL_FORCED_LOW_MASK        0x1u
#define GBE_VT_FLAGS_VERTICAL_FORCED_LOW_INPLACE (GBE_VT_FLAGS_VERTICAL_FORCED_LOW_MASK << GBE_VT_FLAGS_VERTICAL_FORCED_LOW_SHIFT)
#define GBE_VT_FLAGS_VERTICAL_INVERT_SHIFT           0 /* established */
#define GBE_VT_FLAGS_VERTICAL_INVERT_MASK            0x1u
#define GBE_VT_FLAGS_VERTICAL_INVERT_INPLACE (GBE_VT_FLAGS_VERTICAL_INVERT_MASK << GBE_VT_FLAGS_VERTICAL_INVERT_SHIFT)

/*
 * Field-to-frame lock line, VT_7. The register table ([gbe-spec] p. 39) puts
 * vt_f2rf, the
 * line where the left/right synchronisation signal toggles, in bits 11:0 and
 * vt_frmlock, the
 * line vt_y is preset to on a frame-lock edge, in bits 23:12, and gives both a
 * reset of zero. The shipped IRIX timing routine stores the vertical blank
 * start line in the high field, and repeats it in the low field when the
 * frame-lock flag bits (mask 0x12) of its timing record are set, else 0xfff.
 */
/* vt_f2rf_lock: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_F2RF_LOCK_OFFSET                      0x1001cu /* established */
#define GBE_VT_F2RF_LOCK_FRAME_LOCK_Y_SHIFT          12 /* established */
#define GBE_VT_F2RF_LOCK_FRAME_LOCK_Y_MASK           0xfffu
#define GBE_VT_F2RF_LOCK_FRAME_LOCK_Y_INPLACE (GBE_VT_F2RF_LOCK_FRAME_LOCK_Y_MASK << GBE_VT_F2RF_LOCK_FRAME_LOCK_Y_SHIFT)
#define GBE_VT_F2RF_LOCK_STEREO_TOGGLE_Y_SHIFT       0 /* established */
#define GBE_VT_F2RF_LOCK_STEREO_TOGGLE_Y_MASK        0xfffu
#define GBE_VT_F2RF_LOCK_STEREO_TOGGLE_Y_INPLACE (GBE_VT_F2RF_LOCK_STEREO_TOGGLE_Y_MASK << GBE_VT_F2RF_LOCK_STEREO_TOGGLE_Y_SHIFT)

/*
 * Linux gbefb sets this register to 0xffffffff when it sets up a mode, which
 * leaves both match lines above any visible line (established, Linux
 * db2ddb87143519e20a95aa36c60b36107b736a58
 * drivers/video/fbdev/gbefb.c:685-686). GBE raises line n's interrupt when vt_y
 * equals its field (p. 39); line n is CRIME interrupt 16 + n.
 */
/* vt_intr01: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_INTR01_OFFSET                         0x10020u /* established */
#define GBE_VT_INTR01_LINE0_SHIFT                    12 /* established */
#define GBE_VT_INTR01_LINE0_MASK                     0xfffu
#define GBE_VT_INTR01_LINE0_INPLACE (GBE_VT_INTR01_LINE0_MASK << GBE_VT_INTR01_LINE0_SHIFT)
#define GBE_VT_INTR01_LINE1_SHIFT                    0 /* established */
#define GBE_VT_INTR01_LINE1_MASK                     0xfffu
#define GBE_VT_INTR01_LINE1_INPLACE (GBE_VT_INTR01_LINE1_MASK << GBE_VT_INTR01_LINE1_SHIFT)

/*
 * Linux gbefb sets this register to 0xffffffff when it sets up a mode, which
 * leaves both match lines above any visible line (established, Linux
 * db2ddb87143519e20a95aa36c60b36107b736a58
 * drivers/video/fbdev/gbefb.c:685-686). GBE raises line n's interrupt when vt_y
 * equals its field (p. 39); line n is CRIME interrupt 16 + n.
 */
/* vt_intr23: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_INTR23_OFFSET                         0x10024u /* established */
#define GBE_VT_INTR23_LINE2_SHIFT                    12 /* established */
#define GBE_VT_INTR23_LINE2_MASK                     0xfffu
#define GBE_VT_INTR23_LINE2_INPLACE (GBE_VT_INTR23_LINE2_MASK << GBE_VT_INTR23_LINE2_SHIFT)
#define GBE_VT_INTR23_LINE3_SHIFT                    0 /* established */
#define GBE_VT_INTR23_LINE3_MASK                     0xfffu
#define GBE_VT_INTR23_LINE3_INPLACE (GBE_VT_INTR23_LINE3_MASK << GBE_VT_INTR23_LINE3_SHIFT)

/*
 * The three flat-panel drive registers and the three start-preset registers
 * share one layout: two 12-bit counts, "off" or "x" in the low half. The
 * specification names them VT_10 to VT_12 and VT_17 to VT_19 (pages 39 and
 * 40). It compares FP_HDRV, FP_DE and the "x" halves with the horizontal
 * counter and FP_VDRV and the "y" halves with the vertical counter, but it
 * compares both halves of FP_DE with the horizontal counter. The totals
 * shipped software writes for two fixed panels (806 and 771, 1065 and 1024)
 * look like line counts, not pixel counts (inferred from magnitude); which
 * counter FP_DE really uses is unknown (a scope on the panel signals would
 * settle it). The value the shipped IRIX timing routine writes depends on the
 * board's panel set-up byte and on whether a dual-channel option is fitted.
 */
/* fp_hdrv: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_FP_HDRV_OFFSET                           0x10028u /* established */
#define GBE_FP_HDRV_ON_SHIFT                         12 /* established */
#define GBE_FP_HDRV_ON_MASK                          0xfffu
#define GBE_FP_HDRV_ON_INPLACE (GBE_FP_HDRV_ON_MASK << GBE_FP_HDRV_ON_SHIFT)
#define GBE_FP_HDRV_OFF_SHIFT                        0 /* established */
#define GBE_FP_HDRV_OFF_MASK                         0xfffu
#define GBE_FP_HDRV_OFF_INPLACE (GBE_FP_HDRV_OFF_MASK << GBE_FP_HDRV_OFF_SHIFT)

/*
 * The value the shipped IRIX timing routine writes depends on the board's panel
 * set-up byte and on whether a dual-channel option is fitted.
 */
/* fp_vdrv: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_FP_VDRV_OFFSET                           0x1002cu /* established */
#define GBE_FP_VDRV_ON_SHIFT                         12 /* established */
#define GBE_FP_VDRV_ON_MASK                          0xfffu
#define GBE_FP_VDRV_ON_INPLACE (GBE_FP_VDRV_ON_MASK << GBE_FP_VDRV_ON_SHIFT)
#define GBE_FP_VDRV_OFF_SHIFT                        0 /* established */
#define GBE_FP_VDRV_OFF_MASK                         0xfffu
#define GBE_FP_VDRV_OFF_INPLACE (GBE_FP_VDRV_OFF_MASK << GBE_FP_VDRV_OFF_SHIFT)

/*
 * The shipped IRIX timing routine writes it only for the default set-up and
 * panel set-ups 130 and 131, and only when no dual-channel option is fitted.
 */
/* fp_de: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_FP_DE_OFFSET                             0x10030u /* established */
#define GBE_FP_DE_ON_SHIFT                           12 /* established */
#define GBE_FP_DE_ON_MASK                            0xfffu
#define GBE_FP_DE_ON_INPLACE (GBE_FP_DE_ON_MASK << GBE_FP_DE_ON_SHIFT)
#define GBE_FP_DE_OFF_SHIFT                          0 /* established */
#define GBE_FP_DE_OFF_MASK                           0xfffu
#define GBE_FP_DE_OFF_INPLACE (GBE_FP_DE_OFF_MASK << GBE_FP_DE_OFF_SHIFT)

/*
 * Horizontal pixel-enable window, VT_13. The spec prose says the horizontal and
 * vertical
 * enables combine with OR (p. 20), but a dot taking a pixel only when both are
 * set is inferred from the window and frame-buffer sizes IRIX programs (gbe.md,
 * "Pixel enable and DMA aliases"). The shipped IRIX kernel parks 0xffffff here
 * before the frame buffer is set up and writes it last in the start-up
 * sequence: the high field is the horizontal blank end minus 0x13 (total pixels
 * added first when that is negative), the low field is (active width + that
 * value - 2) modulo total pixels.
 */
/* vt_hpixen: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_HPIXEN_OFFSET                         0x10034u /* established */
#define GBE_VT_HPIXEN_ON_SHIFT                       12 /* established */
#define GBE_VT_HPIXEN_ON_MASK                        0xfffu
#define GBE_VT_HPIXEN_ON_INPLACE (GBE_VT_HPIXEN_ON_MASK << GBE_VT_HPIXEN_ON_SHIFT)
#define GBE_VT_HPIXEN_OFF_SHIFT                      0 /* established */
#define GBE_VT_HPIXEN_OFF_MASK                       0xfffu
#define GBE_VT_HPIXEN_OFF_INPLACE (GBE_VT_HPIXEN_OFF_MASK << GBE_VT_HPIXEN_OFF_SHIFT)

/*
 * Vertical pixel-enable window, VT_14. The shipped IRIX kernel parks 0xffffff
 * here and writes it last in the start-up sequence with the vertical blank end
 * in the high field and the vertical blank start in the low field.
 */
/* vt_vpixen: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_VPIXEN_OFFSET                         0x10038u /* established */
#define GBE_VT_VPIXEN_ON_SHIFT                       12 /* established */
#define GBE_VT_VPIXEN_ON_MASK                        0xfffu
#define GBE_VT_VPIXEN_ON_INPLACE (GBE_VT_VPIXEN_ON_MASK << GBE_VT_VPIXEN_ON_SHIFT)
#define GBE_VT_VPIXEN_OFF_SHIFT                      0 /* established */
#define GBE_VT_VPIXEN_OFF_MASK                       0xfffu
#define GBE_VT_VPIXEN_OFF_INPLACE (GBE_VT_VPIXEN_OFF_MASK << GBE_VT_VPIXEN_OFF_SHIFT)

/*
 * The shipped IRIX kernel writes the horizontal blank window: start in the high
 * field, end in the low field, in pixels.
 */
/* vt_hcmap: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_HCMAP_OFFSET                          0x1003cu /* established */
#define GBE_VT_HCMAP_ON_SHIFT                        12 /* established */
#define GBE_VT_HCMAP_ON_MASK                         0xfffu
#define GBE_VT_HCMAP_ON_INPLACE (GBE_VT_HCMAP_ON_MASK << GBE_VT_HCMAP_ON_SHIFT)
#define GBE_VT_HCMAP_OFF_SHIFT                       0 /* established */
#define GBE_VT_HCMAP_OFF_MASK                        0xfffu
#define GBE_VT_HCMAP_OFF_INPLACE (GBE_VT_HCMAP_OFF_MASK << GBE_VT_HCMAP_OFF_SHIFT)

/*
 * The shipped IRIX kernel writes the vertical blank window: start in the high
 * field, end in the low field, in lines.
 */
/* vt_vcmap: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VT_VCMAP_OFFSET                          0x10040u /* established */
#define GBE_VT_VCMAP_ON_SHIFT                        12 /* established */
#define GBE_VT_VCMAP_ON_MASK                         0xfffu
#define GBE_VT_VCMAP_ON_INPLACE (GBE_VT_VCMAP_ON_MASK << GBE_VT_VCMAP_ON_SHIFT)
#define GBE_VT_VCMAP_OFF_SHIFT                       0 /* established */
#define GBE_VT_VCMAP_OFF_MASK                        0xfffu
#define GBE_VT_VCMAP_OFF_INPLACE (GBE_VT_VCMAP_OFF_MASK << GBE_VT_VCMAP_OFF_SHIFT)

/*
 * The shipped IRIX kernel writes a vertical part of minus (vertical blank start
 * minus vertical blank end minus 1) when that difference is positive, else the
 * difference, masked to 12 bits, and a horizontal part of the horizontal blank
 * end minus 20 (total pixels added when the blank end is below 20). The bit
 * placement of the two parts is not stated by the kernel and follows the fields
 * here.
 */
/* did_start_xy: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_DID_START_XY_OFFSET                      0x10044u /* established */
#define GBE_DID_START_XY_STARTY_SHIFT                12 /* established */
#define GBE_DID_START_XY_STARTY_MASK                 0xfffu
#define GBE_DID_START_XY_STARTY_INPLACE (GBE_DID_START_XY_STARTY_MASK << GBE_DID_START_XY_STARTY_SHIFT)
#define GBE_DID_START_XY_STARTX_SHIFT                0 /* established */
#define GBE_DID_START_XY_STARTX_MASK                 0xfffu
#define GBE_DID_START_XY_STARTX_INPLACE (GBE_DID_START_XY_STARTX_MASK << GBE_DID_START_XY_STARTX_SHIFT)

/*
 * The shipped IRIX kernel writes the same vertical part as DID_START_XY, with
 * one line added (0x1000), and the horizontal blank end minus 54 with total
 * pixels added when that is negative; the 54 is a kernel constant. The
 * placement of the parts follows the fields here (inferred).
 */
/* crs_start_xy: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_CRS_START_XY_OFFSET                      0x10048u /* established */
#define GBE_CRS_START_XY_STARTY_SHIFT                12 /* established */
#define GBE_CRS_START_XY_STARTY_MASK                 0xfffu
#define GBE_CRS_START_XY_STARTY_INPLACE (GBE_CRS_START_XY_STARTY_MASK << GBE_CRS_START_XY_STARTY_SHIFT)
#define GBE_CRS_START_XY_STARTX_SHIFT                0 /* established */
#define GBE_CRS_START_XY_STARTX_MASK                 0xfffu
#define GBE_CRS_START_XY_STARTX_INPLACE (GBE_CRS_START_XY_STARTX_MASK << GBE_CRS_START_XY_STARTX_SHIFT)

/*
 * The shipped IRIX kernel writes the same vertical part as DID_START_XY without
 * the extra line, and the horizontal blank end minus 4. The placement of the
 * parts follows the fields here (inferred).
 */
/* vc_start_xy: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VC_START_XY_OFFSET                       0x1004cu /* established */
#define GBE_VC_START_XY_STARTY_SHIFT                 12 /* established */
#define GBE_VC_START_XY_STARTY_MASK                  0xfffu
#define GBE_VC_START_XY_STARTY_INPLACE (GBE_VC_START_XY_STARTY_MASK << GBE_VC_START_XY_STARTY_SHIFT)
#define GBE_VC_START_XY_STARTX_SHIFT                 0 /* established */
#define GBE_VC_START_XY_STARTX_MASK                  0xfffu
#define GBE_VC_START_XY_STARTX_INPLACE (GBE_VC_START_XY_STARTX_MASK << GBE_VC_START_XY_STARTX_SHIFT)

/*
 * Overlay width must be a multiple of 32 pixels, so the 32-byte remainder is
 * whole pixels at 8 bits (GBE 1.1 pp. 13-14).
 */
/* ovr_width_tile: rw32, reset 0x0; published GBE 1.1 specification, public
 * Linux and NetBSD O2 framebuffer drivers, and shipped IRIX software readings
 */
#define GBE_OVR_WIDTH_TILE_OFFSET                    0x20000u /* established */
#define GBE_OVR_WIDTH_TILE_FIFO_RESET_SHIFT          13 /* established */
#define GBE_OVR_WIDTH_TILE_FIFO_RESET_MASK           0x1u
#define GBE_OVR_WIDTH_TILE_FIFO_RESET_INPLACE (GBE_OVR_WIDTH_TILE_FIFO_RESET_MASK << GBE_OVR_WIDTH_TILE_FIFO_RESET_SHIFT)
#define GBE_OVR_WIDTH_TILE_WIDTH_TILES_SHIFT         5 /* established */
#define GBE_OVR_WIDTH_TILE_WIDTH_TILES_MASK          0xffu
#define GBE_OVR_WIDTH_TILE_WIDTH_TILES_INPLACE (GBE_OVR_WIDTH_TILE_WIDTH_TILES_MASK << GBE_OVR_WIDTH_TILE_WIDTH_TILES_SHIFT)
#define GBE_OVR_WIDTH_TILE_REMAINDER_SHIFT           0 /* established */
#define GBE_OVR_WIDTH_TILE_REMAINDER_MASK            0x1fu
#define GBE_OVR_WIDTH_TILE_REMAINDER_INPLACE (GBE_OVR_WIDTH_TILE_REMAINDER_MASK << GBE_OVR_WIDTH_TILE_REMAINDER_SHIFT)

/*
 * The shipped IRIX start-up sequence polls bit 0 until it equals bit 0 of the
 * value it has just written to the overlay control word. This is the word in
 * use: hardware copies OVR_CONTROL into it at the beginning of blanking (p.
 * 42).
 */
/* ovr_inhwctrl: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_OVR_INHWCTRL_OFFSET                      0x20004u /* established */
#define GBE_OVR_INHWCTRL_DMA_ENABLE_SHIFT            0 /* established */
#define GBE_OVR_INHWCTRL_DMA_ENABLE_MASK             0x1u
#define GBE_OVR_INHWCTRL_DMA_ENABLE_INPLACE (GBE_OVR_INHWCTRL_DMA_ENABLE_MASK << GBE_OVR_INHWCTRL_DMA_ENABLE_SHIFT)

/*
 * The mode-change stop routine clears its enable bit and leaves the word
 * otherwise unwritten; the shutdown routine also adds one pointer unit (0x20)
 * after the wait. Reading the enable as a DMA enable is inferred.
 */
/* ovr_control: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_OVR_CONTROL_OFFSET                       0x20008u /* established */
#define GBE_OVR_CONTROL_TILE_LIST_PTR_SHIFT          5 /* established */
#define GBE_OVR_CONTROL_TILE_LIST_PTR_MASK           0x7ffffffu
#define GBE_OVR_CONTROL_TILE_LIST_PTR_INPLACE (GBE_OVR_CONTROL_TILE_LIST_PTR_MASK << GBE_OVR_CONTROL_TILE_LIST_PTR_SHIFT)
#define GBE_OVR_CONTROL_DMA_ENABLE_SHIFT             0 /* established */
#define GBE_OVR_CONTROL_DMA_ENABLE_MASK              0x1u
#define GBE_OVR_CONTROL_DMA_ENABLE_INPLACE (GBE_OVR_CONTROL_DMA_ENABLE_MASK << GBE_OVR_CONTROL_DMA_ENABLE_SHIFT)

/* frm_size_tile: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_FRM_SIZE_TILE_OFFSET                     0x30000u /* established */
#define GBE_FRM_SIZE_TILE_FIFO_RESET_SHIFT           15 /* established */
#define GBE_FRM_SIZE_TILE_FIFO_RESET_MASK            0x1u
#define GBE_FRM_SIZE_TILE_FIFO_RESET_INPLACE (GBE_FRM_SIZE_TILE_FIFO_RESET_MASK << GBE_FRM_SIZE_TILE_FIFO_RESET_SHIFT)
#define GBE_FRM_SIZE_TILE_DEPTH_SHIFT                13 /* established */
#define GBE_FRM_SIZE_TILE_DEPTH_MASK                 0x3u
#define GBE_FRM_SIZE_TILE_DEPTH_INPLACE (GBE_FRM_SIZE_TILE_DEPTH_MASK << GBE_FRM_SIZE_TILE_DEPTH_SHIFT)
#define GBE_FRM_SIZE_TILE_DEPTH_BITS8                0 /* established */
#define GBE_FRM_SIZE_TILE_DEPTH_BITS16               1 /* established */
#define GBE_FRM_SIZE_TILE_DEPTH_BITS32               2 /* established */
#define GBE_FRM_SIZE_TILE_WIDTH_TILES_SHIFT          5 /* established */
#define GBE_FRM_SIZE_TILE_WIDTH_TILES_MASK           0xffu
#define GBE_FRM_SIZE_TILE_WIDTH_TILES_INPLACE (GBE_FRM_SIZE_TILE_WIDTH_TILES_MASK << GBE_FRM_SIZE_TILE_WIDTH_TILES_SHIFT)
#define GBE_FRM_SIZE_TILE_REMAINDER_SHIFT            0 /* established */
#define GBE_FRM_SIZE_TILE_REMAINDER_MASK             0x1fu
#define GBE_FRM_SIZE_TILE_REMAINDER_INPLACE (GBE_FRM_SIZE_TILE_REMAINDER_MASK << GBE_FRM_SIZE_TILE_REMAINDER_SHIFT)

/*
 * Frame height in pixels, shared by the normal and overlay planes. Reset zero.
 */
/* frm_size_pixel: rw32, reset 0x0; published GBE 1.1 specification, public
 * Linux and NetBSD O2 framebuffer drivers, and shipped IRIX software readings
 */
#define GBE_FRM_SIZE_PIXEL_OFFSET                    0x30004u /* established */
#define GBE_FRM_SIZE_PIXEL_HEIGHT_SHIFT              16 /* established */
#define GBE_FRM_SIZE_PIXEL_HEIGHT_MASK               0xffffu
#define GBE_FRM_SIZE_PIXEL_HEIGHT_INPLACE (GBE_FRM_SIZE_PIXEL_HEIGHT_MASK << GBE_FRM_SIZE_PIXEL_HEIGHT_SHIFT)

/*
 * The shipped IRIX start-up sequence polls bit 0 until it equals bit 0 of the
 * value it has just written to the frame control word. This is the word in use:
 * hardware copies FRM_CONTROL into it at the beginning of blanking (p. 43).
 */
/* frm_inhwctrl: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_FRM_INHWCTRL_OFFSET                      0x30008u /* established */
#define GBE_FRM_INHWCTRL_DMA_ENABLE_SHIFT            0 /* established */
#define GBE_FRM_INHWCTRL_DMA_ENABLE_MASK             0x1u
#define GBE_FRM_INHWCTRL_DMA_ENABLE_INPLACE (GBE_FRM_INHWCTRL_DMA_ENABLE_MASK << GBE_FRM_INHWCTRL_DMA_ENABLE_SHIFT)

/*
 * Both IRIX stop routines (the mode-change one and the shutdown one) save it,
 * clear its enable bit, and later write it back with its pointer field bumped
 * by one unit (0x20).
 */
/* frm_control: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_FRM_CONTROL_OFFSET                       0x3000cu /* established */
#define GBE_FRM_CONTROL_TILE_LIST_PTR_SHIFT          5 /* established */
#define GBE_FRM_CONTROL_TILE_LIST_PTR_MASK           0x7ffffffu
#define GBE_FRM_CONTROL_TILE_LIST_PTR_INPLACE (GBE_FRM_CONTROL_TILE_LIST_PTR_MASK << GBE_FRM_CONTROL_TILE_LIST_PTR_SHIFT)
#define GBE_FRM_CONTROL_DMA_ENABLE_SHIFT             0 /* established */
#define GBE_FRM_CONTROL_DMA_ENABLE_MASK              0x1u
#define GBE_FRM_CONTROL_DMA_ENABLE_INPLACE (GBE_FRM_CONTROL_DMA_ENABLE_MASK << GBE_FRM_CONTROL_DMA_ENABLE_SHIFT)

/*
 * This is the word in use: hardware copies DID_CONTROL into it at the beginning
 * of blanking (p. 44).
 */
/* did_inhwctrl: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_DID_INHWCTRL_OFFSET                      0x40000u /* established */
#define GBE_DID_INHWCTRL_DMA_ENABLE_SHIFT            16 /* established */
#define GBE_DID_INHWCTRL_DMA_ENABLE_MASK             0x1u
#define GBE_DID_INHWCTRL_DMA_ENABLE_INPLACE (GBE_DID_INHWCTRL_DMA_ENABLE_MASK << GBE_DID_INHWCTRL_DMA_ENABLE_SHIFT)
#define GBE_DID_INHWCTRL_DID_BASE_SHIFT              0 /* established */
#define GBE_DID_INHWCTRL_DID_BASE_MASK               0xffffu
#define GBE_DID_INHWCTRL_DID_BASE_INPLACE (GBE_DID_INHWCTRL_DID_BASE_MASK << GBE_DID_INHWCTRL_DID_BASE_SHIFT)

/*
 * The mode-change stop routine clears the enable bit and leaves the word
 * otherwise unwritten; the shutdown routine also adds one pointer unit (0x20)
 * after the wait. The kernel never writes the table address field except
 * through that bump.
 */
/* did_control: rw32, reset 0x0; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_DID_CONTROL_OFFSET                       0x40004u /* established */
#define GBE_DID_CONTROL_DMA_ENABLE_SHIFT             16 /* established */
#define GBE_DID_CONTROL_DMA_ENABLE_MASK              0x1u
#define GBE_DID_CONTROL_DMA_ENABLE_INPLACE (GBE_DID_CONTROL_DMA_ENABLE_MASK << GBE_DID_CONTROL_DMA_ENABLE_SHIFT)
#define GBE_DID_CONTROL_DID_BASE_SHIFT               0 /* established */
#define GBE_DID_CONTROL_DID_BASE_MASK                0xffffu
#define GBE_DID_CONTROL_DID_BASE_INPLACE (GBE_DID_CONTROL_DID_BASE_MASK << GBE_DID_CONTROL_DID_BASE_SHIFT)

/*
 * The shipped IRIX kernel rejects window indices of 32 or more and writes entry
 * 0 with 3 at text-port set-up. Its compare mask (0x7fc) leaves the auxiliary
 * field out, and it clears the gamma disable bit before a write when the
 * alternative gamma table is in use. Buffer code: 3 buffers both, 1 and 2
 * exchange on a swap (specification); 0 is not defined by the specification,
 * and the kernel notes such a window so the flip skips it (inferred from IRIX
 * use). Pixel type: 0 indexed 8-bit, 1 indexed 12-bit, 2 RG3B2, 3 RGB4, 4 RGB5
 * (IRIX and the drivers call it ARGB5: bit 15 is unused or alpha), 5 RGB8; 6
 * and 7 are driver-named only. The colour-map group's first entry is the group
 * value times 256.
 */
/* wid: rw32, reset unknown; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_WID_OFFSET                               0x48000u /* established */
#define GBE_WID_COUNT                                32
#define GBE_WID_STRIDE                               4
#define GBE_WID_AUX_SHIFT                            11 /* established */
#define GBE_WID_AUX_MASK                             0x3u
#define GBE_WID_AUX_INPLACE (GBE_WID_AUX_MASK << GBE_WID_AUX_SHIFT)
#define GBE_WID_GM_SHIFT                             10 /* established */
#define GBE_WID_GM_MASK                              0x1u
#define GBE_WID_GM_INPLACE (GBE_WID_GM_MASK << GBE_WID_GM_SHIFT)
#define GBE_WID_CM_SHIFT                             5 /* established */
#define GBE_WID_CM_MASK                              0x1fu
#define GBE_WID_CM_INPLACE (GBE_WID_CM_MASK << GBE_WID_CM_SHIFT)
#define GBE_WID_TYP_SHIFT                            2 /* established */
#define GBE_WID_TYP_MASK                             0x7u
#define GBE_WID_TYP_INPLACE (GBE_WID_TYP_MASK << GBE_WID_TYP_SHIFT)
#define GBE_WID_TYP_I8                               0 /* established */
#define GBE_WID_TYP_I12                              1 /* established */
#define GBE_WID_TYP_RG3B2                            2 /* established */
#define GBE_WID_TYP_RGB4                             3 /* established */
#define GBE_WID_TYP_RGB5                             4 /* established */
#define GBE_WID_TYP_RGB8                             5 /* established */
#define GBE_WID_TYP_RGBA5                            6 /* inferred */
#define GBE_WID_TYP_RGB10                            7 /* inferred */
#define GBE_WID_BUF_SHIFT                            0 /* established */
#define GBE_WID_BUF_MASK                             0x3u
#define GBE_WID_BUF_INPLACE (GBE_WID_BUF_MASK << GBE_WID_BUF_SHIFT)
#define GBE_WID_BUF_LOWER                            1 /* established */
#define GBE_WID_BUF_UPPER                            2 /* established */
#define GBE_WID_BUF_BOTH                             3 /* established */

/* cmap: rw32, reset unknown; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_CMAP_OFFSET                              0x50000u /* established */
#define GBE_CMAP_COUNT                               4608
#define GBE_CMAP_STRIDE                              4
#define GBE_CMAP_R_SHIFT                             24 /* established */
#define GBE_CMAP_R_MASK                              0xffu
#define GBE_CMAP_R_INPLACE (GBE_CMAP_R_MASK << GBE_CMAP_R_SHIFT)
#define GBE_CMAP_G_SHIFT                             16 /* established */
#define GBE_CMAP_G_MASK                              0xffu
#define GBE_CMAP_G_INPLACE (GBE_CMAP_G_MASK << GBE_CMAP_G_SHIFT)
#define GBE_CMAP_B_SHIFT                             8 /* established */
#define GBE_CMAP_B_MASK                              0xffu
#define GBE_CMAP_B_INPLACE (GBE_CMAP_B_MASK << GBE_CMAP_B_SHIFT)

/*
 * Bits 5:0 count the free entries of the 64-deep colour-map write FIFO, which
 * drains during blanking (p. 18). An empty FIFO reads 63 on revision 2 and 0 on
 * revision 1 (the six-bit wrap of 64 on revision 1 is inferred), so 0 on
 * revision 1 means empty or full.
 */
/* cmap_fifo: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_CMAP_FIFO_OFFSET                         0x58000u /* established */
#define GBE_CMAP_FIFO_FREE_SHIFT                     0 /* established */
#define GBE_CMAP_FIFO_FREE_MASK                      0x3fu
#define GBE_CMAP_FIFO_FREE_INPLACE (GBE_CMAP_FIFO_FREE_MASK << GBE_CMAP_FIFO_FREE_SHIFT)

/*
 * 256 gamma map entries (gbe-spec register table, page 34). Each entry is one
 * word with red in bits 31:24, green in 23:16 and blue in 15:8, and bits 7:0
 * unused; the specification gives no reset (established, [gbe-spec] page 45).
 * The shipped IRIX kernel stores the same order (see gbe.md).
 */
/* gmap: rw32, reset unknown; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_GMAP_OFFSET                              0x60000u /* established */
#define GBE_GMAP_COUNT                               256
#define GBE_GMAP_STRIDE                              4

/*
 * Cursor position, CRS_0. The table gives 16-bit X in bits 15:0 and Y in bits
 * 31:16,
 * reset zero (established, [gbe-spec] p. 46). The spec's functional text (pp.
 * 20-22) calls positions 12-bit, and NetBSD
 * treats the fields as signed. IRIX masks each coordinate to 12 bits before
 * writing it, so a
 * negative position goes out as 12-bit two's complement (inferred that the chip
 * reads it so).
 */
/* crs_pos: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_CRS_POS_OFFSET                           0x70000u /* established */
#define GBE_CRS_POS_Y_SHIFT                          16 /* established */
#define GBE_CRS_POS_Y_MASK                           0xffffu
#define GBE_CRS_POS_Y_INPLACE (GBE_CRS_POS_Y_MASK << GBE_CRS_POS_Y_SHIFT)
#define GBE_CRS_POS_X_SHIFT                          0 /* established */
#define GBE_CRS_POS_X_MASK                           0xffffu
#define GBE_CRS_POS_X_INPLACE (GBE_CRS_POS_X_MASK << GBE_CRS_POS_X_SHIFT)

/*
 * The specification names only bit 0 (enable) and bit 1 (crosshair) (p. 46).
 * The shipped IRIX text port writes 1 after the glyph and colours are loaded.
 */
/* crs_ctl: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_CRS_CTL_OFFSET                           0x70004u /* established */
#define GBE_CRS_CTL_CROSSHAIR_SHIFT                  1 /* established */
#define GBE_CRS_CTL_CROSSHAIR_MASK                   0x1u
#define GBE_CRS_CTL_CROSSHAIR_INPLACE (GBE_CRS_CTL_CROSSHAIR_MASK << GBE_CRS_CTL_CROSSHAIR_SHIFT)
#define GBE_CRS_CTL_ENABLE_SHIFT                     0 /* established */
#define GBE_CRS_CTL_ENABLE_MASK                      0x1u
#define GBE_CRS_CTL_ENABLE_INPLACE (GBE_CRS_CTL_ENABLE_MASK << GBE_CRS_CTL_ENABLE_SHIFT)

/*
 * Cursor colour map, three entries (gbe-spec register table, page 34). Each is
 * in the byte order red, green, blue, zero; the shipped IRIX text port writes
 * 0xffffff00 to the first and 0xff000000 to the second.
 */
/* crs_cm: rw32, reset unknown; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_CRS_CM_OFFSET                            0x70008u /* established */
#define GBE_CRS_CM_COUNT                             3
#define GBE_CRS_CM_STRIDE                            4

/*
 * Cursor glyph RAM, 64 words from the page 34 address table (0x078000 to
 * 0x0780FC). The page 46 register heading prints the start as 0x0780000, seven
 * digits, taken as a typo because it does not fit the 24-bit register space or
 * the 0x0780FC end. The shipped IRIX text port loads words 0 to 31 from a
 * 32-word table and writes 0 to words 32 to 63. The glyph is two words per
 * 32-pixel row, top to bottom, two bits per pixel with the leftmost in bits
 * 31:30, and index 0 is transparent (pp. 21-22 and 46), so the text port's 32
 * words fill the top 16 rows.
 */
/* crs_gly: rw32, reset unknown; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_CRS_GLY_OFFSET                           0x78000u /* established */
#define GBE_CRS_GLY_COUNT                            64
#define GBE_CRS_GLY_STRIDE                           4

/*
 * Both edges are inclusive. Reset state is zero for both fields, and bits 31:24
 * are unused (established, [gbe-spec] PDF 47).
 */
/* vc_0: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VC_0_OFFSET                              0x80000u /* established */
#define GBE_VC_0_RIGHT_SHIFT                         12 /* established */
#define GBE_VC_0_RIGHT_MASK                          0xfffu
#define GBE_VC_0_RIGHT_INPLACE (GBE_VC_0_RIGHT_MASK << GBE_VC_0_RIGHT_SHIFT)
#define GBE_VC_0_LEFT_SHIFT                          0 /* established */
#define GBE_VC_0_LEFT_MASK                           0xfffu
#define GBE_VC_0_LEFT_INPLACE (GBE_VC_0_LEFT_MASK << GBE_VC_0_LEFT_SHIFT)

/*
 * Both edges are inclusive. Reset state is zero for both fields, and bits 31:24
 * are unused (established, [gbe-spec] PDF 47).
 */
/* vc_1: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VC_1_OFFSET                              0x80004u /* established */
#define GBE_VC_1_BOTTOM_SHIFT                        12 /* established */
#define GBE_VC_1_BOTTOM_MASK                         0xfffu
#define GBE_VC_1_BOTTOM_INPLACE (GBE_VC_1_BOTTOM_MASK << GBE_VC_1_BOTTOM_SHIFT)
#define GBE_VC_1_TOP_SHIFT                           0 /* established */
#define GBE_VC_1_TOP_MASK                            0xfffu
#define GBE_VC_1_TOP_INPLACE (GBE_VC_1_TOP_MASK << GBE_VC_1_TOP_SHIFT)

/*
 * The shipped IRIX video driver clears VC_0 to VC_3 (written as zero when a
 * capture path stops). Bit 0 enables capture DMA (established by the
 * specification text; the start routine agrees). IRIX sets the bypass bit for
 * its RGB 5551 packing and never sets auto_field.
 */
/* vc_2: rw32, reset 0x6; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VC_2_OFFSET                              0x80008u /* established */
#define GBE_VC_2_CS_BYPASS_SHIFT                     4 /* established */
#define GBE_VC_2_CS_BYPASS_MASK                      0x1u
#define GBE_VC_2_CS_BYPASS_INPLACE (GBE_VC_2_CS_BYPASS_MASK << GBE_VC_2_CS_BYPASS_SHIFT)
#define GBE_VC_2_FULL_SCREEN_SHIFT                   3 /* established */
#define GBE_VC_2_FULL_SCREEN_MASK                    0x1u
#define GBE_VC_2_FULL_SCREEN_INPLACE (GBE_VC_2_FULL_SCREEN_MASK << GBE_VC_2_FULL_SCREEN_SHIFT)
#define GBE_VC_2_AUTO_FIELD_SHIFT                    2 /* established */
#define GBE_VC_2_AUTO_FIELD_MASK                     0x1u
#define GBE_VC_2_AUTO_FIELD_INPLACE (GBE_VC_2_AUTO_FIELD_MASK << GBE_VC_2_AUTO_FIELD_SHIFT)
#define GBE_VC_2_FLICKER_FILTER_SHIFT                1 /* established */
#define GBE_VC_2_FLICKER_FILTER_MASK                 0x1u
#define GBE_VC_2_FLICKER_FILTER_INPLACE (GBE_VC_2_FLICKER_FILTER_MASK << GBE_VC_2_FLICKER_FILTER_SHIFT)
#define GBE_VC_2_DMA_ENABLE_SHIFT                    0 /* established */
#define GBE_VC_2_DMA_ENABLE_MASK                     0x1u
#define GBE_VC_2_DMA_ENABLE_INPLACE (GBE_VC_2_DMA_ENABLE_MASK << GBE_VC_2_DMA_ENABLE_SHIFT)

/*
 * The shipped IRIX video driver clears it when a capture path stops and writes
 * the field select alone each field. It reads field_corrupt and end_of_field
 * and only writes 0 to them, so writing 0 clears them (inferred); they are not
 * write-1-to-clear. current_field is read-only, and the specification says
 * descriptor-list DMA does not work on revision 1.1 (p. 47).
 */
/* vc_3: rw32, reset 0x10; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VC_3_OFFSET                              0x8000cu /* established */
#define GBE_VC_3_DESCR_PTR_SHIFT                     5 /* established */
#define GBE_VC_3_DESCR_PTR_MASK                      0x7ffffffu
#define GBE_VC_3_DESCR_PTR_INPLACE (GBE_VC_3_DESCR_PTR_MASK << GBE_VC_3_DESCR_PTR_SHIFT)
#define GBE_VC_3_CURRENT_FIELD_SHIFT                 4 /* established */
#define GBE_VC_3_CURRENT_FIELD_MASK                  0x1u
#define GBE_VC_3_CURRENT_FIELD_INPLACE (GBE_VC_3_CURRENT_FIELD_MASK << GBE_VC_3_CURRENT_FIELD_SHIFT)
#define GBE_VC_3_END_OF_FIELD_SHIFT                  3 /* established */
#define GBE_VC_3_END_OF_FIELD_MASK                   0x1u
#define GBE_VC_3_END_OF_FIELD_INPLACE (GBE_VC_3_END_OF_FIELD_MASK << GBE_VC_3_END_OF_FIELD_SHIFT)
#define GBE_VC_3_FIELD_CORRUPT_SHIFT                 2 /* established */
#define GBE_VC_3_FIELD_CORRUPT_MASK                  0x1u
#define GBE_VC_3_FIELD_CORRUPT_INPLACE (GBE_VC_3_FIELD_CORRUPT_MASK << GBE_VC_3_FIELD_CORRUPT_SHIFT)
#define GBE_VC_3_DESCR_DMA_ENABLE_SHIFT              1 /* established */
#define GBE_VC_3_DESCR_DMA_ENABLE_MASK               0x1u
#define GBE_VC_3_DESCR_DMA_ENABLE_INPLACE (GBE_VC_3_DESCR_DMA_ENABLE_MASK << GBE_VC_3_DESCR_DMA_ENABLE_SHIFT)
#define GBE_VC_3_FIELD_SELECT_SHIFT                  0 /* established */
#define GBE_VC_3_FIELD_SELECT_MASK                   0x1u
#define GBE_VC_3_FIELD_SELECT_INPLACE (GBE_VC_3_FIELD_SELECT_MASK << GBE_VC_3_FIELD_SELECT_SHIFT)

/*
 * The last word, VC_8, is write-only (p. 48).
 */
/* vc_tiles: rw32, reset 0x0; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_VC_TILES_OFFSET                          0x80010u /* established */
#define GBE_VC_TILES_COUNT                           5
#define GBE_VC_TILES_STRIDE                          4
#define GBE_VC_TILES_TILE_FIRST_SHIFT                16 /* established */
#define GBE_VC_TILES_TILE_FIRST_MASK                 0xffffu
#define GBE_VC_TILES_TILE_FIRST_INPLACE (GBE_VC_TILES_TILE_FIRST_MASK << GBE_VC_TILES_TILE_FIRST_SHIFT)
#define GBE_VC_TILES_TILE_SECOND_SHIFT               0 /* established */
#define GBE_VC_TILES_TILE_SECOND_MASK                0xffffu
#define GBE_VC_TILES_TILE_SECOND_INPLACE (GBE_VC_TILES_TILE_SECOND_MASK << GBE_VC_TILES_TILE_SECOND_SHIFT)

/*
 * The shipped IRIX X module packs a frame entry as block << 19 | offset << 11 |
 * yend, one per horizontal band of lines.
 */
/* word DID_FRAME: 32 bits; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_DID_FRAME_WIDTH                          32 /* established */
#define GBE_DID_FRAME_BLOCK_SHIFT                    19 /* established */
#define GBE_DID_FRAME_BLOCK_MASK                     0x7fu
#define GBE_DID_FRAME_BLOCK_INPLACE (GBE_DID_FRAME_BLOCK_MASK << GBE_DID_FRAME_BLOCK_SHIFT)
#define GBE_DID_FRAME_OFFSET_SHIFT                   11 /* established */
#define GBE_DID_FRAME_OFFSET_MASK                    0xffu
#define GBE_DID_FRAME_OFFSET_INPLACE (GBE_DID_FRAME_OFFSET_MASK << GBE_DID_FRAME_OFFSET_SHIFT)
#define GBE_DID_FRAME_YEND_SHIFT                     0 /* established */
#define GBE_DID_FRAME_YEND_MASK                      0x7ffu
#define GBE_DID_FRAME_YEND_INPLACE (GBE_DID_FRAME_YEND_MASK << GBE_DID_FRAME_YEND_SHIFT)

/*
 * The shipped IRIX X module packs a line-table entry as index << 11 | xend, one
 * per rectangle in a band and sorted by its last column, in 16-bit units inside
 * a block.
 */
/* word DID_LINE: 32 bits; published GBE 1.1 specification, public Linux and
 * NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_DID_LINE_WIDTH                           32 /* established */
#define GBE_DID_LINE_DID_SHIFT                       11 /* established */
#define GBE_DID_LINE_DID_MASK                        0x1fu
#define GBE_DID_LINE_DID_INPLACE (GBE_DID_LINE_DID_MASK << GBE_DID_LINE_DID_SHIFT)
#define GBE_DID_LINE_XEND_SHIFT                      0 /* established */
#define GBE_DID_LINE_XEND_MASK                       0x7ffu
#define GBE_DID_LINE_XEND_INPLACE (GBE_DID_LINE_XEND_MASK << GBE_DID_LINE_XEND_SHIFT)

/* word TILE_LIST_ENTRY: 32 bits; published GBE 1.1 specification, public Linux
 * and NetBSD O2 framebuffer drivers, and shipped IRIX software readings */
#define GBE_TILE_LIST_ENTRY_WIDTH                    32 /* established */
#define GBE_TILE_LIST_ENTRY_TILE_SHIFT               0 /* established */
#define GBE_TILE_LIST_ENTRY_TILE_MASK                0x1fffu
#define GBE_TILE_LIST_ENTRY_TILE_INPLACE (GBE_TILE_LIST_ENTRY_TILE_MASK << GBE_TILE_LIST_ENTRY_TILE_SHIFT)

#define GBE_CMAP_ENTRIES_REV1                        0x1200u /* established */
#define GBE_CMAP_ENTRIES_REV2                        0x1800u /* inferred */
#define GBE_CMAP_FIFO_DEPTH_REV1                     0x40u /* established */
#define GBE_CMAP_FIFO_DEPTH_REV2                     0x3fu /* established */
#define GBE_CMAP_FIFO_EMPTY_REV2                     0x3fu /* established */
#define GBE_CMAP_FIFO_FULL_REV2                      0x0u /* established */
#define GBE_CMAP_FIFO_LOW_WATER                      0x30u /* established */
#define GBE_CMAP_FIFO_ROOM_ABOVE                     0x10u /* established */
#define GBE_CMFIFO_BATCH                             0x21u /* established */
#define GBE_DEVICE_ID_VALUE                          0x666u /* established */
#define GBE_DID_BLOCK_BYTES                          0x200u /* established */
#define GBE_DID_BLOCK_ENTRIES                        0x100u /* established */
#define GBE_DID_END_BLOCK                            0x80u /* established */
#define GBE_DID_LAST_XEND                            0x7ffu /* established */
#define GBE_DID_LINE_TABLE_OFFSET                    0x2000u /* established */
#define GBE_DID_TABLE_BYTES                          0x10000u /* established */
#define GBE_DOTCLK_SETTLE_MS                         0xbu /* established */
#define GBE_GBE_LINE_IRQ_BASE                        0x10u /* established */
#define GBE_GMAP_ENTRIES                             0x100u /* established */
#define GBE_MODE_ENTRIES                             0x20u /* established */
#define GBE_MODE_ENTRY_STRIDE                        0x4u /* established */
#define GBE_OPT_CMD_CLOCK_KHZ                        0x186a0u /* established */
#define GBE_OPT_CMD_ID_HIGH                          0xffu /* established */
#define GBE_OPT_CMD_ID_LOW                           0x7fu /* established */
#define GBE_OPT_DELAY_SMALL                          0x2u /* established */
#define GBE_OPT_ID_MASK                              0x60u /* established */
#define GBE_OPT_ID_RESTORE                           0x70u /* established */
#define GBE_OPT_INSTALLED_LIMIT                      0x9u /* established */
#define GBE_OPT_PORT_ADDR                            0x7eu /* established */
#define GBE_OVERLAY_TRANSPARENT_INDEX                0x0u /* inferred */
#define GBE_REF_CLOCK_KHZ                            0x4e20u /* inferred */
#define GBE_REV2_BIST_OFFSET                         0x1cu /* inferred */
#define GBE_REV2_CONFIG_OFFSET                       0x18u /* inferred */
#define GBE_REV2_FRM_LINEAR_BIT                      0x1u /* inferred */
#define GBE_REV2_GMAP10_ENTRIES                      0x400u /* inferred */
#define GBE_REV2_GMAP10_OFFSET                       0x68000u /* inferred */
#define GBE_TILE_LIST_ALIGN_BYTES                    0x20u /* established */
#define GBE_TILE_LIST_BYTES_UNIT                     0x20u /* established */
#define GBE_TILE_LIST_OUTSTANDING                    0x8u /* inferred */
#define GBE_TILE_LIST_PAGE_BYTES                     0x2000u /* inferred */
#define GBE_TILE_NUMBER_MASK                         0x1fffu /* established */
#define GBE_TWO_WIRE_WAIT_BIT                        0x1u /* established */
#define GBE_TWO_WIRE_WAIT_LIMIT                      0x3cu /* established */
#define GBE_VC_TILE_REGS                             0x5u /* established */
/* established */
#define GBE_VT_XY_FREEZE                             0x80000000u

#endif /* GBE_GEN_H */
