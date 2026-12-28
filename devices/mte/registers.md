<!-- generated from devices/mte/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 acfe5d65af9dfe26916b6fbfe41d47c27e07b4154918ad2935c65125bfcb0e46 -->

# O2 CRIME memory transfer engine registers and tile layout

CRIME memory transfer engine registers, address word and tile geometry. Also called: MTE, the DMA clear/copy engine, `mte_zero` and `mte_copy` in the IRIX kernel. How the engine behaves, the behaviour checklist and the cold read are in README.md and mte.md beside this page.

Offsets are from the rendering engine base, physical 0x15000000. Software stores 32 bits and starts an operation by making its last parameter store at the register's offset plus 0x800, the start alias (established, [spec] PDF 186 names the offset START_OFFSET; the X server and NetBSD give 0x800). The engine's idle bits are in the rendering engine status register, unit `re`.

Reset values are unknown for every register: Table 7-15 has no reset column and no shipped software or published source depends on one. A hardware description or a read after power-on would settle it.

Unit `mte`, macro prefix `MTE`.
Default source: published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| re | byte | Byte offsets from the rendering engine base, physical 0x15000000. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `mode` | 0x3000 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `bytemask` | 0x3008 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `stipplemask` | 0x3010 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `fg` | 0x3018 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `src0` | 0x3020 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `src1` | 0x3028 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `dst0` | 0x3030 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `dst1` | 0x3038 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `src_ystep` | 0x3040 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `dst_ystep` | 0x3048 | rw | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `null` | 0x3070 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |
| `flush` | 0x3078 | w | 32 |  | re | unknown | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |

### Register `mode`

Table 7-15 gives the register as 32 bits, readable and writable (established, [spec] PDF 183). Bits 31:12 are reserved (established, [spec] PDF 184). Bit 11 selects clear (0) or copy (1) (established, [spec] PDF 184). Bit 10 is described as enabling stipple application during clear operations; the table prints its values as 0 and 1 with enable and disable in that order. The X server sets bit 10 for its stippled fill (established, devices/mte/mte.md), so 1 means enabled (inferred). Pixel depth value 3 is reserved (established, [spec] PDF 184). Buffer selector value 7 is reserved in both the source and destination fields (established, [spec] PDF 184 and 185). Bits 1 and 0 ask for ECC when reading the source and when writing the destination (established, [spec] PDF 185).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `copy` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 10 | `stipple` | inferred |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | Enables stipple application during clears. The specification lists the two values without saying which is which; 1 = enabled is inferred from the X server, which sets the bit for its stippled fills. |
| 9:8 | `depth` | established | bits8=0, bits16=1, bits32=2 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 7:5 | `src_buf` | established | fb_a=0, fb_b=1, fb_c=2, tex=3, lin_a=4, lin_b=5, cid=6 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 4:2 | `dst_buf` | established | fb_a=0, fb_b=1, fb_c=2, tex=3, lin_a=4, lin_b=5, cid=6 | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 1 | `src_ecc` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 0 | `dst_ecc` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

### Register `bytemask`

Table 7-15 gives the byte mask as 32 bits, readable and writable (established, [spec] PDF 183). Its bit polarity and bit-to-byte order are not stated in the specification. The X server builds it from the plane mask as (b0 & 0x11) | (b1 & 0x22) | (b2 & 0x44) | (b3 & 0x88) over the plane mask's bytes b0 (low) to b3 (high), repeated into all eight nibbles, and the kernel writes 0xffffffff for a full-width write: a set bit enables the write (established as what software writes: the X server and the kernel). Inferred for the engine: bit 31 gates byte 0 of the 32-byte block holding the row's first byte, so a 32-bit pixel's low byte (plane mask 0x000000ff, word 0x11111111) is the byte at offset 3 (devices/mte/mte.md).

### Register `stipplemask`

Write-only, and marked non-global in Table 7-15 (established, [spec] PDF 183). Reads are not defined. The X server writes it once per destination row of a stippled fill (mode bit 10 set) with a 32-bit word whose pixel 0 is bit 31, rotated right by the start pixel column masked with 31, 15 or 7 for 8, 16 and 32-bit pixels (established as what software writes: the X server). Inferred: the engine numbers the bits from the 32-byte block holding the row's first byte, most significant first, wrapping after 32 pixels, and a set bit draws (devices/mte/mte.md).

### Register `fg`

The clear value, 32 bits, readable and writable (established, [spec] PDF 183). On a tiled destination at 8 bits the byte at byte column X is byte X & 3 of this word, most significant first (inferred, devices/mte/mte.md). For a linear destination it is unknown, and every shipped caller clears with 0; a hardware description of the clear path would settle it.

### Register `src0`

Source start address, framebuffer or linear, 32 bits, readable and writable (established, [spec] PDF 183). Holds an ADDR word on a tiled buffer and a linear address on a linear one.

### Register `src1`

Source end address, inclusive, framebuffer or linear, 32 bits, readable and writable. Table 7-15 calls it a start address, the same text as src0 (established, [spec] PDF 183); the X server and the kernel write it with the last byte of the source range (established as what software writes, devices/mte/mte.md).

### Register `dst0`

Destination start address, framebuffer or linear, 32 bits, write-only and marked non-global (established, [spec] PDF 183). What a read returns is unknown; no shipped software reads it, and a hardware description would settle it.

### Register `dst1`

Destination end address, framebuffer or linear, 32 bits, write-only and marked non-global (established, [spec] PDF 183). The end is inclusive, and the X server and NetBSD start the operation through this register's start alias (established as what software writes).

What a read returns is unknown; no shipped software reads it, and a hardware description would settle it.

### Register `src_ystep`

Source row step, 32 bits, readable and writable (established, [spec] PDF 184). Shipped software writes 1, and NetBSD writes -1 to copy overlapping rows from the bottom up; linear operations write no step (established as what software writes). The effect of any other value, or of steps that differ between source and destination, is unknown; a hardware description would settle it.

### Register `dst_ystep`

Destination row step, 32 bits, readable and writable (established, [spec] PDF 184). Takes the same values as src_ystep.

### Register `null`

Null register, write-only and marked non-global (established, [spec] PDF 184). Its effect is unknown and no shipped software writes it (devices/mte/mte.md). By its name and its pixel pipeline counterpart, a write through the start alias probably starts the pending operation without changing a parameter (inferred). A hardware description would settle it.

### Register `flush`

Flush command, 32 bits, write-only (established, [spec] PDF 184). The X server and the kernel write 0 after the last operation of a batch and then wait for idle (established as what software writes). The effect of a nonzero value is unknown; a specification revision that defines the command would settle it.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `ADDR` | 32 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |

### Word `ADDR`

What src0, src1, dst0 and dst1 hold for a tiled buffer: a byte column, whatever the pixel size, and a row. An end word names the last byte of the last pixel (established, X server and NetBSD). For a linear buffer the four registers instead hold a 32-bit byte address translated by the linear table the mode selects, end inclusive (established, IRIX kernel and PROM code, devices/mte/mte.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `byte_col` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| 15:0 | `row` | established |  | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `HOST_CHUNK_BYTES` | 0x20000 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Largest chunk of a kernel host-memory clear or copy. |
| `MODE_HOST_CLEAR` | 0x11 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Mode word of the shipped IRIX kernel's host-memory clear: clear, linear A, destination ECC. |
| `MODE_HOST_COPY` | 0x897 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Mode word of the shipped IRIX kernel's host-memory copy: copy, linear A to linear B, both ECC bits. |
| `MODE_X_COPY` | 0x820 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Mode word the shipped IRIX X server uses for a copy: copy, source TLB B, destination TLB A, 8-bit. |
| `SUBTILE_BLOCK_BYTES` | 0x20 | inferred | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | 8 bytes by 4 rows |
| `SUBTILE_BYTES` | 0x2000 | inferred | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings | 128 bytes by 64 rows |
| `TILE_BYTES` | 0x10000 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| `TILE_ROWS` | 0x80 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| `TILE_ROW_BYTES` | 0x200 | established | published CRIME 1.5 draft specification, public NetBSD O2 framebuffer driver, and shipped IRIX software readings |  |
| `X_BLOCK_BYTES` | 0x100 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Width in bytes of the whole-row blocks the X server sends to the engine. |
| `X_ROWS_16` | 0x10 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Rows in a block at 16 bits per pixel. |
| `X_ROWS_32` | 0x8 | established | shipped IRIX O2 graphics objects, per kudzu docs/crime.md | Rows in a block at 32 bits per pixel. |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `mode` | 0x10b | vector | copy=0, depth=1, dst_buf=2, src_ecc=1, dst_ecc=1 |
| `mode` | 0x820 | vector | copy=1, stipple=0, depth=0, src_buf=1, dst_buf=0 |
| `ADDR` | 0x400020 | vector | byte_col=64, row=32 |
