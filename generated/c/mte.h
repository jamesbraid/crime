/* generated from devices/mte/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 acfe5d65af9dfe26916b6fbfe41d47c27e07b4154918ad2935c65125bfcb0e46 */
/* O2 CRIME memory transfer engine registers and tile layout */
#ifndef MTE_GEN_H
#define MTE_GEN_H

#include <stdint.h>


/*
 * Table 7-15 gives the register as 32 bits, readable and writable (established,
 * [spec] PDF 183). Bits 31:12 are reserved (established, [spec] PDF 184). Bit
 * 11 selects clear (0) or copy (1) (established, [spec] PDF 184). Bit 10 is
 * described as enabling stipple application during clear operations; the table
 * prints its values as 0 and 1 with enable and disable in that order. The X
 * server sets bit 10 for its stippled fill (established, devices/mte/mte.md),
 * so 1 means enabled (inferred). Pixel depth value 3 is reserved (established,
 * [spec] PDF 184). Buffer selector value 7 is reserved in both the source and
 * destination fields (established, [spec] PDF 184 and 185). Bits 1 and 0 ask
 * for ECC when reading the source and when writing the destination
 * (established, [spec] PDF 185).
 */
/* mode: rw32, space re, reset unknown; published CRIME 1.5 draft specification,
 * public NetBSD O2 framebuffer driver, and shipped IRIX software readings */
#define MTE_MODE_OFFSET                              0x3000u /* established */
#define MTE_MODE_COPY_SHIFT                          11 /* established */
#define MTE_MODE_COPY_MASK                           0x1u
#define MTE_MODE_COPY_INPLACE (MTE_MODE_COPY_MASK << MTE_MODE_COPY_SHIFT)
#define MTE_MODE_STIPPLE_SHIFT                       10 /* inferred */
#define MTE_MODE_STIPPLE_MASK                        0x1u
#define MTE_MODE_STIPPLE_INPLACE (MTE_MODE_STIPPLE_MASK << MTE_MODE_STIPPLE_SHIFT)
#define MTE_MODE_DEPTH_SHIFT                         8 /* established */
#define MTE_MODE_DEPTH_MASK                          0x3u
#define MTE_MODE_DEPTH_INPLACE (MTE_MODE_DEPTH_MASK << MTE_MODE_DEPTH_SHIFT)
#define MTE_MODE_DEPTH_BITS8                         0 /* established */
#define MTE_MODE_DEPTH_BITS16                        1 /* established */
#define MTE_MODE_DEPTH_BITS32                        2 /* established */
#define MTE_MODE_SRC_BUF_SHIFT                       5 /* established */
#define MTE_MODE_SRC_BUF_MASK                        0x7u
#define MTE_MODE_SRC_BUF_INPLACE (MTE_MODE_SRC_BUF_MASK << MTE_MODE_SRC_BUF_SHIFT)
#define MTE_MODE_SRC_BUF_FB_A                        0 /* established */
#define MTE_MODE_SRC_BUF_FB_B                        1 /* established */
#define MTE_MODE_SRC_BUF_FB_C                        2 /* established */
#define MTE_MODE_SRC_BUF_TEX                         3 /* established */
#define MTE_MODE_SRC_BUF_LIN_A                       4 /* established */
#define MTE_MODE_SRC_BUF_LIN_B                       5 /* established */
#define MTE_MODE_SRC_BUF_CID                         6 /* established */
#define MTE_MODE_DST_BUF_SHIFT                       2 /* established */
#define MTE_MODE_DST_BUF_MASK                        0x7u
#define MTE_MODE_DST_BUF_INPLACE (MTE_MODE_DST_BUF_MASK << MTE_MODE_DST_BUF_SHIFT)
#define MTE_MODE_DST_BUF_FB_A                        0 /* established */
#define MTE_MODE_DST_BUF_FB_B                        1 /* established */
#define MTE_MODE_DST_BUF_FB_C                        2 /* established */
#define MTE_MODE_DST_BUF_TEX                         3 /* established */
#define MTE_MODE_DST_BUF_LIN_A                       4 /* established */
#define MTE_MODE_DST_BUF_LIN_B                       5 /* established */
#define MTE_MODE_DST_BUF_CID                         6 /* established */
#define MTE_MODE_SRC_ECC_SHIFT                       1 /* established */
#define MTE_MODE_SRC_ECC_MASK                        0x1u
#define MTE_MODE_SRC_ECC_INPLACE (MTE_MODE_SRC_ECC_MASK << MTE_MODE_SRC_ECC_SHIFT)
#define MTE_MODE_DST_ECC_SHIFT                       0 /* established */
#define MTE_MODE_DST_ECC_MASK                        0x1u
#define MTE_MODE_DST_ECC_INPLACE (MTE_MODE_DST_ECC_MASK << MTE_MODE_DST_ECC_SHIFT)

/*
 * Table 7-15 gives the byte mask as 32 bits, readable and writable
 * (established, [spec] PDF 183). Its bit polarity and bit-to-byte order are not
 * stated in the specification. The X server builds it from the plane mask as
 * (b0 & 0x11) | (b1 & 0x22) | (b2 & 0x44) | (b3 & 0x88) over the plane mask's
 * bytes b0 (low) to b3 (high), repeated into all eight nibbles, and the kernel
 * writes 0xffffffff for a full-width write: a set bit enables the write
 * (established as what software writes: the X server and the kernel). Inferred
 * for the engine: bit 31 gates byte 0 of the 32-byte block holding the row's
 * first byte, so a 32-bit pixel's low byte (plane mask 0x000000ff, word
 * 0x11111111) is the byte at offset 3 (devices/mte/mte.md).
 */
/* bytemask: rw32, space re, reset unknown; published CRIME 1.5 draft
 * specification, public NetBSD O2 framebuffer driver, and shipped IRIX software
 * readings */
#define MTE_BYTEMASK_OFFSET                          0x3008u /* established */

/*
 * Write-only, and marked non-global in Table 7-15 (established, [spec] PDF
 * 183). Reads are not defined. The X server writes it once per destination row
 * of a stippled fill (mode bit 10 set) with a 32-bit word whose pixel 0 is bit
 * 31, rotated right by the start pixel column masked with 31, 15 or 7 for 8, 16
 * and 32-bit pixels (established as what software writes: the X server).
 * Inferred: the engine numbers the bits from the 32-byte block holding the
 * row's first byte, most significant first, wrapping after 32 pixels, and a set
 * bit draws (devices/mte/mte.md).
 */
/* stipplemask: w32, space re, reset unknown; published CRIME 1.5 draft
 * specification, public NetBSD O2 framebuffer driver, and shipped IRIX software
 * readings */
#define MTE_STIPPLEMASK_OFFSET                       0x3010u /* established */

/*
 * The clear value, 32 bits, readable and writable (established, [spec] PDF
 * 183). On a tiled destination at 8 bits the byte at byte column X is byte X &
 * 3 of this word, most significant first (inferred, devices/mte/mte.md). For a
 * linear destination it is unknown, and every shipped caller clears with 0; a
 * hardware description of the clear path would settle it.
 */
/* fg: rw32, space re, reset unknown; published CRIME 1.5 draft specification,
 * public NetBSD O2 framebuffer driver, and shipped IRIX software readings */
#define MTE_FG_OFFSET                                0x3018u /* established */

/*
 * Source start address, framebuffer or linear, 32 bits, readable and writable
 * (established, [spec] PDF 183). Holds an ADDR word on a tiled buffer and a
 * linear address on a linear one.
 */
/* src0: rw32, space re, reset unknown; published CRIME 1.5 draft specification,
 * public NetBSD O2 framebuffer driver, and shipped IRIX software readings */
#define MTE_SRC0_OFFSET                              0x3020u /* established */

/*
 * Source end address, inclusive, framebuffer or linear, 32 bits, readable and
 * writable. Table 7-15 calls it a start address, the same text as src0
 * (established, [spec] PDF 183); the X server and the kernel write it with the
 * last byte of the source range (established as what software writes,
 * devices/mte/mte.md).
 */
/* src1: rw32, space re, reset unknown; published CRIME 1.5 draft specification,
 * public NetBSD O2 framebuffer driver, and shipped IRIX software readings */
#define MTE_SRC1_OFFSET                              0x3028u /* established */

/*
 * Destination start address, framebuffer or linear, 32 bits, write-only and
 * marked non-global (established, [spec] PDF 183). What a read returns is
 * unknown; no shipped software reads it, and a hardware description would
 * settle it.
 */
/* dst0: w32, space re, reset unknown; published CRIME 1.5 draft specification,
 * public NetBSD O2 framebuffer driver, and shipped IRIX software readings */
#define MTE_DST0_OFFSET                              0x3030u /* established */

/*
 * Destination end address, framebuffer or linear, 32 bits, write-only and
 * marked non-global (established, [spec] PDF 183). The end is inclusive, and
 * the X server and NetBSD start the operation through this register's start
 * alias (established as what software writes).
 *
 * What a read returns is unknown; no shipped software reads it, and a hardware
 * description would settle it.
 */
/* dst1: w32, space re, reset unknown; published CRIME 1.5 draft specification,
 * public NetBSD O2 framebuffer driver, and shipped IRIX software readings */
#define MTE_DST1_OFFSET                              0x3038u /* established */

/*
 * Source row step, 32 bits, readable and writable (established, [spec] PDF
 * 184). Shipped software writes 1, and NetBSD writes -1 to copy overlapping
 * rows from the bottom up; linear operations write no step (established as what
 * software writes). The effect of any other value, or of steps that differ
 * between source and destination, is unknown; a hardware description would
 * settle it.
 */
/* src_ystep: rw32, space re, reset unknown; published CRIME 1.5 draft
 * specification, public NetBSD O2 framebuffer driver, and shipped IRIX software
 * readings */
#define MTE_SRC_YSTEP_OFFSET                         0x3040u /* established */

/*
 * Destination row step, 32 bits, readable and writable (established, [spec] PDF
 * 184). Takes the same values as src_ystep.
 */
/* dst_ystep: rw32, space re, reset unknown; published CRIME 1.5 draft
 * specification, public NetBSD O2 framebuffer driver, and shipped IRIX software
 * readings */
#define MTE_DST_YSTEP_OFFSET                         0x3048u /* established */

/*
 * Null register, write-only and marked non-global (established, [spec] PDF
 * 184). Its effect is unknown and no shipped software writes it
 * (devices/mte/mte.md). By its name and its pixel pipeline counterpart, a write
 * through the start alias probably starts the pending operation without
 * changing a parameter (inferred). A hardware description would settle it.
 */
/* null: w32, space re, reset unknown; published CRIME 1.5 draft specification,
 * public NetBSD O2 framebuffer driver, and shipped IRIX software readings */
#define MTE_NULL_OFFSET                              0x3070u /* established */

/*
 * Flush command, 32 bits, write-only (established, [spec] PDF 184). The X
 * server and the kernel write 0 after the last operation of a batch and then
 * wait for idle (established as what software writes). The effect of a nonzero
 * value is unknown; a specification revision that defines the command would
 * settle it.
 */
/* flush: w32, space re, reset unknown; published CRIME 1.5 draft specification,
 * public NetBSD O2 framebuffer driver, and shipped IRIX software readings */
#define MTE_FLUSH_OFFSET                             0x3078u /* established */

/*
 * What src0, src1, dst0 and dst1 hold for a tiled buffer: a byte column,
 * whatever the pixel size, and a row. An end word names the last byte of the
 * last pixel (established, X server and NetBSD). For a linear buffer the four
 * registers instead hold a 32-bit byte address translated by the linear table
 * the mode selects, end inclusive (established, IRIX kernel and PROM code,
 * devices/mte/mte.md).
 */
/* word ADDR: 32 bits; published CRIME 1.5 draft specification, public NetBSD O2
 * framebuffer driver, and shipped IRIX software readings */
#define MTE_ADDR_WIDTH                               32 /* established */
#define MTE_ADDR_BYTE_COL_SHIFT                      16 /* established */
#define MTE_ADDR_BYTE_COL_MASK                       0xffffu
#define MTE_ADDR_BYTE_COL_INPLACE (MTE_ADDR_BYTE_COL_MASK << MTE_ADDR_BYTE_COL_SHIFT)
#define MTE_ADDR_ROW_SHIFT                           0 /* established */
#define MTE_ADDR_ROW_MASK                            0xffffu
#define MTE_ADDR_ROW_INPLACE (MTE_ADDR_ROW_MASK << MTE_ADDR_ROW_SHIFT)

#define MTE_HOST_CHUNK_BYTES                         0x20000u /* established */
#define MTE_MODE_HOST_CLEAR                          0x11u /* established */
#define MTE_MODE_HOST_COPY                           0x897u /* established */
#define MTE_MODE_X_COPY                              0x820u /* established */
#define MTE_SUBTILE_BLOCK_BYTES                      0x20u /* inferred */
#define MTE_SUBTILE_BYTES                            0x2000u /* inferred */
#define MTE_TILE_BYTES                               0x10000u /* established */
#define MTE_TILE_ROWS                                0x80u /* established */
#define MTE_TILE_ROW_BYTES                           0x200u /* established */
#define MTE_X_BLOCK_BYTES                            0x100u /* established */
#define MTE_X_ROWS_16                                0x10u /* established */
#define MTE_X_ROWS_32                                0x8u /* established */

#endif /* MTE_GEN_H */
