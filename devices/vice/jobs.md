# VICE converter jobs: parameter blocks, buffers and results

What the IRIX media converters (the dmedia `dmIC` plug-ins `vicejpeg`, `vicempeg`, `vicedv` and `vicers`) hand VICE for
each job: the job's parameter block, input and output buffers and result words, for JPEG, MPEG, DV and resize. The JPEG
part is complete enough for a model to run one real decode and one real encode. It completes [boot.md](boot.md), which covers how the driver loads and starts a job.

Sources, all from the product `dmedia_eoe.sw.base` on the IRIX 6.5 base foundation disc 1:

- the converter `usr/lib32/dmedia/imageconverters/vicejpeg.so` (N32, SHA-256
  `2f4b399b5009ad3080eba1de8d276f406f8d20149b8cf7b91a0141840f05bcea`), "converter" below;
- `usr/lib32/internal/libvice.so` (SHA-256 `1c3dfb40d25bf66b85aeb767db77bf81652d6ad011d6e87547df6be8cca6a953`);
- the driver `vice.o` of [boot.md](boot.md) (SHA-256 `9233b1b5217a67f41f5654e18345c013ea990a5f5f21fe4ff2b1d468a0e6aa50`);
- the programs and tables in `var/arch/vicetre/`, hashed in [microcode.md](microcode.md#program-files).

Facts are established from those files unless a line says otherwise.

## How a buffer becomes a job

The converter fills an 18-word job (program, flags, parameter destination and size) and registers it once with
`vice_event_start` (libvice `0x0d2227a0`). The job's flag word says what to load (established, IRIX source, the VICE
driver's interface header): 1 signal processor, 2 bitstream processor, 4 bitstream tables, 8 per-buffer parameter words,
`0x10` reload not needed, `0x20` copy the parameter area from the job's own buffer, `0x40` time stamp, `0x1000` leave DMA
running. The job's code and parameter area sit in one buffer mapped at entry 127: signal processor program at offset 0,
parameter area at `0xb000`, bitstream program at `0xd000`, bitstream table at `0xe000`. Each image is then one `vice_dmbuf_send` (libvice `0x0d2237f0`), which
attaches up to 16 parameter words to the input buffer. The driver's queue callback (`vice.o` `0xd78`) then:

1. takes an output buffer from the registered pool and maps it at translation entries 64 upward;
2. maps the input buffer at entry 0 upward;
3. copies the process's entries 126 and 127 (set by `vice_settlb`) into the job's translation table;
4. overwrites parameter words 0, 1 and 2 with `0x00800000` (input), `0x00c00000` plus the job's header length (output)
   and `0x00fe0000` (entry 126).

At job start it writes the translation table, one entry per 64 KB page, up to 128 entries (`vice_updatetlb`, `0x2660`),
and copies the parameter words to data RAM `0x8000`.

### The translation buffer has 128 entries in IRIX's use

The driver writes slots `+0xf000` to `+0xf3f8` (`vice_updatetlb`), accepts entry numbers 0 to 127 in `vice_settlb`
(`0x1e68`) and clears 128 slots when it stops the chip. The specification describes 64 entries
([vice.md](vice.md#address-map-and-translation)). The addresses above only work with 128: with 64 entries indexed by
address bits 21:16, the input at `0x800000` and the output at `0xc00000` would both select entry 0. Inferred: the index
is address bits 22:16, giving entries 0, 64 and 126 for the three addresses. The converter's limit on an output buffer,
`0x3e0000` bytes (62 pages, converter `0x6a327a0`), is exactly entries 64 to 125.

### The addresses in the entries are processor physical addresses

Established (driver object `vice.o`, `vice_updatetlb` `0x2660`-`0x26d0`): each entry comes from a 32-bit number *v* in
the job's table. Zero writes a zero entry. Otherwise the driver clears bit 19 (`0x80000`) of *v* if set and writes
`(v << 12) | 3` to the low word of the slot. So *v* is a 4 KB page frame number; this routine does not mask it. For a
process buffer `vice_put_vaddr` stores one number per 4 KB page with its low four bits cleared, so each entry names a
64 KB aligned block, and keeps those four bits, the page's position in the block, as a byte per page
(`0x39a0`-`0x39dc`). The driver adds no base and uses no K0 address. `0x04c00003` is
page frame `0x4c00`, physical `0x04c00000`. The numbers come from the frame numbers of tile-pool pages
(`vice_tile_pfn` `0x3f64`, and `dms_block_get_tile_list` in `dms.a`), from the `vice_settlb` ioctl (`0x1e68`), and from
`vice_put_vaddr` (`0x3730`), which translates a process address and masks off the low four bits of the frame number.

- Established (IRIX source): IP32 IRIX numbers the first 256 MB of memory from physical 0 and memory above it from
  `0x50000000`. Clearing frame bit 19 is its `pfn_to_eccpfn`, which drops the `0x80000000` no-ECC alias.
- Established (IRIX source, a kernel copy routine that is not in the shipped 6.5.30 kernel): VICE descriptors are also
  given plain `kvtophys` addresses with translation bypassed.
- Conflict: the CRIME 1.5 specification's VICE DMA map (PDF p. 49, table 3-2) reserves `0x00000000`-`0x3fffffff` and
  puts memory at `0x40000000`, its no-ECC alias at `0x80000000`. The shipped driver uses low addresses. Linux adds the
  `0x40000000` base for other non-PCI bus masters (`arch/mips/sgi-ip32/ip32-dma.c`, commit `c339f4010`).
- Inferred: VICE reaches the first 256 MB at address 0, as the processor does. A model should map
  `0x00000000`-`0x0fffffff` to that memory, and keep the specification's windows as well.
- Established ([vice] PDF 38, [address map](vice.md#address-map-and-translation)): bit 0 marks the entry valid and
  bit 1 permits DMA writes to the page. The driver sets both in every non-empty entry, input and output alike.

## JPEG decode

### Programs

The converter picks by output packing (`0x6a3448c`):

| Output packing | MSP and BSP programs | Packing code | Bytes per pixel |
|---|---|---|---|
| `CbYCrY` 4:2:2 (1008) | `dfjpeg.mex`, `dfjpeg.bex` | 1 | 2 |
| luminance (1005) | `djpeg.mex`, `djpeg.bex` | 0 | 1 |
| `XBGR`, `ABGR` (1001, 1002) | `djpeg.mex`, `djpeg.bex` | 4 | 4 |

All use the table `djpeg.btbl`. So an ordinary 4:2:2 decode runs `dfjpeg`, not `djpeg`.

### Parameter block

13 words (`0x34` bytes) at data RAM `0x8000`. The value column is a 640 by 480 `CbYCrY` decode.

| Word | Offset | Meaning | Value |
|---|---|---|---|
| 0 | `0x00` | VICE address of the compressed data | `0x00800000` |
| 1 | `0x04` | VICE address of the image | `0x00c00000` |
| 2 | `0x08` | page set up by `vice_settlb`; the decoder sets none | `0x00fe0000` |
| 3 | `0x0c` | not set | 0 |
| 4 | `0x10` | width / 16, rounded down | 40 |
| 5 | `0x14` | height / 8, rounded up | 60 |
| 6 | `0x18` | [quantisation tables](#parameter-word-6) to transpose; `dfjpeg` does not read it | 2 |
| 7 | `0x1c` | packing code | 1 |
| 8 | `0x20` | bytes per output row (width times bytes per pixel) | 1280 |
| 9 | `0x24` | compressed bytes to feed: buffer size plus 4 | size + 4 |
| 10 | `0x28` | not set | 0 |
| 11 | `0x2c` | height | 480 |
| 12 | `0x30` | 1 if the height is 243, 2 if 486, else 0 | 0 |

`dfjpeg.mex` rounds word 9 up to 16 and has channel 2 copy that many bytes into the bitstream processor's input buffer
at `+0x7800`, in 64 KB lines plus a remainder.

### Parameter word 6

Established: `djpeg.mex` (`0x2044`, `0x220c`-`0x22a8`), `djfif.mex`, `cjpeg.mex` (`0x207c`, `0x2260`-`0x22dc`),
`cjpeg_luma.mex` and `cjfif.mex` use word 6 as a loop count over consecutive 128-byte quantisation tables, transposing
each into the column order the coefficient blocks use. The converter passes 2, luma then chroma. `dfjpeg.mex` never
loads it.

### What the input must look like

The converter refuses a buffer whose last byte other than `0xff`, within the final 16, is not `0xd9` (`0x6a3480c`). The
whole file goes to the chip, headers included. What the bitstream programs do with it (`djpeg.bex` and `dfjpeg.bex`,
addresses from the latter):

- Established: they search for a `DQT` marker (`0x005e`), read 64 table bytes, then peek at the next byte (`0x0184`).
  If it is `0xff` they search for a second `DQT`, otherwise the second table follows in the same segment. Either layout
  works. The table identifiers are read and dropped, so the first table is luma and the second chroma.
- Established: they then search for `SOS` (`0x02b6`), skip its header and decode macroblocks in the order Y, Y, Cb, Cr,
  then search for `FF D9` (`0x048e`). They search for no other marker.
- Inferred: they never look for `DHT` or `SOF`, so the Huffman tables are the standard ones in `djpeg.btbl`, the size
  comes from the parameter block, and the sampling is always 4:2:2. A 4:2:0 or 4:4:4 file decodes wrongly.
- Inferred: restart markers are not supported. The programs never search for `DRI` or a restart marker or reset the DC
  predictors, and the bit unit's byte swallowing removes only a `00` that follows an `FF` ([vice] PDF 182-183), so
  `FF D0` to `FF D7` reach the Huffman decoder. A marker falls where a luma DC code is expected, and the standard luma
  DC table has no code starting with ten ones, so the first one ends the job at the [bitstream error entry](microcode.md#bitstream-processor-instruction-fields), a
  `BREAK`, with a partial image. No run has tested it.

A test file should therefore be baseline 4:2:2 (luma sampled twice horizontally), standard Huffman tables, two
quantisation tables and no restart markers.

### Why `dmICSend` says `bad length/data`

The converter raises it itself, on the host, from the input buffer alone; no job has been sent for that buffer and no
chip register has been read. Established, from the 6.5.30 build of the converter (N32, SHA-256
`91e702312cd7beff4537d697686b5a872eb94e634b498a288ee36a9fdd0c04d3`); the foundation build above does the same, with
the message set at `0x6a34ac4`:

1. It takes the length from `dmBufferGetSize` and the address from `dmBufferMapData` (`0x4046ec`-`0x40470c`).
2. It reads backwards from the last byte, `data[size - 1]`, over bytes equal to `0xff`, at most 16 bytes in all
   (`0x404710`-`0x404748`).
3. If the first other byte is `0xd9`, it calls `vice_dmbuf_send` (`0x4047e8`-`0x404808`).
4. Otherwise, or if all 16 are `0xff` or the buffer is empty, it sets error 6002, `bad length/data`, and returns -1
   (`0x40474c`-`0x4047a0`).

Only the last `0xff 0xd9` position matters; the converter does not look for the `0xff` before the `0xd9`. With the
environment variable `VICENOISE` set when the decoder is opened (`0x403d4c`), it first prints
`vicejpeg d_send bad length (%d) or data (0x%x)` with the size and the last byte (`0x40474c`-`0x40477c`). The string
`bad length` is not in `libdmedia.so`.

Inferred: a buffer the encoder produced passes this check on the machine, so its size ends at the end marker, or in
`0xff` fill after it. A model that returns a size which also counts the four zero halfwords the encoder's bitstream
program packs after the marker ([padding](microcode.md#padding-before-the-end-marker)) has a last byte of `0x00`, and
its own output is refused here. Looking at the last 16 bytes of the refused buffer would settle whether that is the case.

### What the converter reads back after a decode

Established (6.5.30 converter, receive routine `0x40499c`): one thing, the status word at `+40` of the record
`vice_dmbuf_recv` returns. The value `0xe000` gives `hw timeout`, error 6008 (`0x404a2c`, `0x404b4c`). The output
buffer's size is set to a number the converter worked out from the image format (its state `+164`, `0x404a3c`). It
reads no length, line count or end-of-image flag from the chip. The driver writes `0xe000` from its timeout handler
(`vice.o` `0x24e4`; [boot.md](boot.md)) and on a path in its interrupt handler (`0x2bc8`; inferred: a chip fault).

The encode receive routine (`0x403910`) makes the same status test (`0x403964`), and unlike decode it also checks what
the chip returned: a quantisation level of 0 to 29, a length of 0 to `0x3e0000` (`0x403974`-`0x403998`), and a
header of the expected size, which the converter itself builds. It does not look at the end of the data.

### Buffers and result

The input buffer is mapped read at entry 0 and the output at entry 64. The image is word 8 bytes per row; the converter
labels it top to bottom. The signal processor executes `BREAK` when it is done. Just before, `dfjpeg.mex` stores the elapsed `MSP_COUNT`
at data RAM `0x8000`.

## JPEG encode

### Programs and table

`cjpeg.mex`, `cjpeg.bex` and `cjpeg.btbl`; luminance input uses `cjpeg_luma.mex` and `cjpeg_luma.bex` (converter
`0x6a32d90`). The converter also reads the 7680 bytes of `cjpeg-mcoef.bin` (SHA-256
`d079490a487eb5a79c24613d7181221a5578537ca81f6f91c6c3adefd32ceece`) into a 64 KB page and maps it at entry 126
(converter `0x6a322d8`).

The file is 30 quantisation levels of 256 bytes: 64 signed 16-bit luma values then 64 chroma, each `0x4000 / q` in
natural (row by row) order. Level 16 is exactly the JPEG standard's example tables scaled the usual way to quality 75,
and level 26 is the unscaled tables (quality 50). The converter maps a requested quality of 0 to 1 onto a level with a
101-byte table; its default, 0.75, gives level 16.

### Parameter block

12 words (`0x30` bytes). The value column is 640 by 480 `CbYCrY` at the default quality.

| Word | Offset | Meaning | Value |
|---|---|---|---|
| 0 | `0x00` | VICE address of the image | `0x00800000` |
| 1 | `0x04` | VICE address for the compressed data, past the space left for headers | `0x00c002c0` |
| 2 | `0x08` | VICE address of the quantisation levels | `0x00fe0000` |
| 3 | `0x0c` | bytes per quantisation level | 256 |
| 4 | `0x10` | width / 16, rounded down | 40 |
| 5 | `0x14` | height / 8, rounded up | 60 |
| 6 | `0x18` | [quantisation tables](#parameter-word-6) to transpose | 2 |
| 7 | `0x1c` | packing code: 0 luminance, 1 `CbYCrY`, 4 `XBGR`/`ABGR`, 5 `RGBA`/`RGBX` | 1 |
| 8 | `0x20` | bytes per input row | 1280 |
| 9 | `0x24` | output buffer size in bytes | the pool's buffer size |
| 10 | `0x28` | quantisation level, 0 to 29 (0 to 26 under bit-rate control) | 16 |
| 11 | `0x2c` | 1 if the height is 243, 2 if 486, else 0 | 0 |

`cjpeg.mex` loads 256 bytes from word 2 plus word 10 times 256 into data RAM, and has channel 2 drain the bitstream
output buffer at `+0x7000` to word 1, for word 9 rounded up to 64 KB lines.

The header length in word 1 is `0x2c0` for colour, `0x198` for luminance and 0 when the application sets
`DM_JPEG_NOHEADERS`. The chip writes only what follows it. The bitstream program ends the data with `FF D9` itself,
followed by zero halfwords (inferred from `cjpeg.bex` `0xce` to `0xdc`).

### Result

The signal processor writes three words before `BREAK`, and the driver returns the 16 bytes at data RAM `0x8000` with
the buffer (`vice.o` `0x2864`):

| Data RAM | Meaning |
|---|---|
| `0x8000` | compressed bytes: twice `BSP_OUT_COUNT` as the signal processor reads it; inferred to stop at the end marker ([why](#why-dmicsend-says-bad-lengthdata)) |
| `0x8004` | quantisation level used (parameter word 10) |
| `0x8008` | packing code (parameter word 7) |

The converter then writes the JPEG headers into the space before the data (`0x6a33abc`; luminance headers when the
third word is 0) and sets the buffer's size to the first word plus the header length. It rejects a level outside 0 to 29
or a length above `0x3e0000`.

## A minimal acceptance test

A model that loads the programs as [boot.md](boot.md#starting-a-job) describes needs only the translation entries, the
parameter block and the two buffers:

- Decode: entry 0 upward holds a JPEG file as above, entry 64 upward receives 614400 bytes of `CbYCrY`.
- Encode: entry 0 upward holds 614400 bytes of `CbYCrY`, entry 64 upward receives the data at offset `0x2c0`, entry 126
  holds `cjpeg-mcoef.bin`. The bytes from `0x2c0`, with headers built from level 16, form a JPEG file that any decoder
  should accept.

Neither has been run on hardware; the values come from the converter's code.

## The other converters

Sources, from the same product and directory as the JPEG converter:

| Converter | SHA-256 |
|---|---|
| `vicers.so` | `36079c45795c24529fcd286bb71651b84c35b9f8692fa1fe28b2ec0a79ba3dac` |
| `vicempeg.so` | `85f1da704566f584c9570518efc0fb6f082485093bcba7c68f77d334ba3e59b2` |
| `vicedv.so` | `3d67eba7bbd57f0ce5e760908c612774397f1996b4da824c9622d047734ebbc8` |

### Field copy (`rs.mex`)

The converter calls itself a resizer (`vicers.so` `0x69e1740` loads the program, `0x69e1d6c` fills the sizes,
`0x69e1e58` sends each buffer). It is a vertical filter and decimator for 640-pixel `CbYCrY` pictures, 1280 bytes a
line. The job uses the signal processor only and 7 words (`0x1c` bytes) at data RAM `0x8000`:

| Word | Meaning |
|---|---|
| 0 | VICE address of the input, `0x00800000` |
| 1 | VICE address of the output, `0x00c00000` |
| 2 | `0x00fe0000`, unused |
| 3, 4 | input width and height |
| 5 | output width |
| 6 | output height; for interlaced output bit 0 alternates 0 and 1 from one buffer to the next, starting at the field order |

The program reads only words 0, 1 and 6. Bit 0 of word 6 starts the source one line (`0x500` bytes) down. It works down
the picture in vertical strips, filtering each column of bytes on its own, so nothing is filtered horizontally.
Established, from `rs.mex` (SHA-256 begins `0f80da508033746e`):

- Height 240 (`0x2038`-`0x23f8`): 480 lines to 240. Output line *k* is (`L[2k]` + 2 `L[2k+1]` + `L[2k+2]` + 2) >> 2.
  It works in 80 strips of 16 bytes.
- Height 288 (`0x23fc`-`0x2b88`): 480 lines to 288, a ratio of 5:3, in 20 strips of 64 bytes, luma and chroma split by
  the DMA and filtered alike. Taps are bytes summing to 256 and the result is shifted right 8. Three routines take
  turns, each making 16 output lines from a block of 28 source lines; blocks start 27, 27 and 26 lines after the one
  before, 80 lines for 48 output lines. Within a block output *k* uses three consecutive lines from a fixed start:

  | Routine | Taps and first line for outputs 0, 1, 2; the pattern repeats every 3 outputs, 5 lines on |
  |---|---|
  | `0x2710` | 32 128 96 from 0; 57 142 57 from 2; 96 128 32 from 4 |
  | `0x2890` | 57 142 57 from 0; 96 128 32 from 2; 32 128 96 from 3 |
  | `0x2a10` | 96 128 32 from 0; 32 128 96 from 1; 57 142 57 from 3 |

The last block reads one line or so past the input (inferred from the block arithmetic). The program ends by storing the
output byte count at data RAM `0x8000`: `0x4b000` (640 by 240) or `0x5a000` (640 by 288), which the converter sets as
the buffer size. `VMULB`'s truncation is inferred, as [microcode.md](microcode.md#multiply-forms-as-the-programs-use-them)
says.

### MPEG-1 and MPEG-2 decode

`vicempeg.so` `0x6a116b0` loads `mpeg1dec` with `m1tabs.btbl`, or `mpeg2dec` or `mpeg2dec_fld` with `m2tabs.btbl`, for
both processors. The second MPEG-2 pair is chosen when record word 11 is not 3, the code for a frame picture. The job has
`0x90` parameter bytes at data RAM `0x8000`. The application parses the headers and passes an 18-word picture record with
each buffer; one send (`vice_dmbuf_msend`) carries six buffers.

#### Buffers

The driver maps the buffers one after another from translation entry 0 and writes their VICE addresses, each
`0x00800000` plus the entries before it times `0x10000` plus the buffer's offset in its first page, into parameter words
0 to 5 (`vice.o` `0x129c`-`0x1630`). From the programs' DMA descriptors (`mpeg2dec.mex` `0x2000`-`0x209c`,
`mpeg2dec.bex` `0x012c`-`0x0208`, `0x0474`-`0x04fc`):

| Word | Buffer | Rating |
|---|---|---|
| 0 | compressed data | established |
| 1 | the decoded picture as `CbYCrY`, written with a 4:2:0 merge, 32 bytes a macroblock | established |
| 2 | the two 64-entry quantiser matrices, read to data RAM `0x8500` | established |
| 3 | forward reference picture | inferred |
| 4 | backward reference picture | inferred |
| 5 | the decoded picture as a reference: 16-byte luma lines, then interleaved chroma at width times height; not written for B pictures | established |

The program adds word 5 to word 7 (width times height) in place to get the chroma address.

#### Parameter block

Established (the converter's arithmetic, block offsets). *wN* is record word N and *f* a motion vector `f_code`:

| Offset | Size | Value |
|---|---|---|
| `0x00` to `0x17` | words | buffer addresses, written by the driver (`0x18` is not set) |
| `0x1c` | 32 | width times height |
| `0x28` | 32 | bitstream bytes |
| `0x2c`, `0x2e`, `0x30`, `0x32` | 16 | width / 16, width, twice the width, 30 times the width plus 32 |
| `0x34` | 16 | height |
| `0x36`, `0x38`, `0x3a` | 16 | w2 (picture coding type, 3 for B), w3, w6 |
| `0x3c`, `0x42` | 16 | 2^(f-1), *f* = w4 (forward horizontal) |
| `0x3e`, `0x44` | 16 | w4 - 2, w5 - 2 (forward horizontal and vertical) |
| `0x40`, `0x46` | 16 | 32 times 2^(w4-1), minus 1 |
| `0x48`, `0x4e` | 16 | 2^(w7-1) (backward horizontal) |
| `0x4a`, `0x50` | 16 | w7 - 2, w8 - 2 |
| `0x4c`, `0x52` | 16 | 32 times 2^(w7-1), minus 1 |
| `0x54`, `0x56` | 16 | macroblocks in the picture plus 2, and minus 1 |
| `0x58` | 16 | w9: not 0 if the macroblocks carry `dct_type` |
| `0x5a` | 16 | 11 - w10: intra DC shift, w10 the DC precision in bits |
| `0x5c` | 16 | w11: picture structure |
| `0x5e`, `0x60`, `0x62`, `0x64` | 16 | w12 to w15: top field first, frame prediction and frame DCT, concealment vectors, quantiser scale type |
| `0x66` | 16 | intra AC table root: `0x42` if w16 is not 0, else `0x2a` ([tables](microcode.md#decode-tables)) |
| `0x68` | 16 | w17: alternate scan |
| `0x6a` | 16 | 7 times the width plus 16 |
| `0x70` to `0x8f` | bytes | the MPEG-2 non-linear quantiser scale table, 0 to 112 |

The field names beyond width, height, picture type, the `f_code`s, picture structure, the table root and alternate
scan are inferred from the MPEG headers and the MPEG-1 values below.

Established: when the halfword at `0x58` is not 0 and a macroblock is intra or has a coded pattern, both bitstream
programs read one bit before the quantiser scale and put it in bit 5 of the macroblock's flags (`mpeg2dec.bex`
`0x031e`-`0x033a`, `mpeg1dec.bex` from `0x0334`). That is where `dct_type` sits in the MPEG-2 syntax, hence the name.
Inferred: w3 and w6 are `full_pel_forward_vector` and `full_pel_backward_vector`, from their places among the
`f_code`s. Neither program loads `0x38` or `0x3a` by a fixed address. Unknown: whether a full-pel MPEG-1 stream decodes
correctly; running one in the model would settle it.

For MPEG-1 the converter takes w0 to w6 only (`0x6a11dd0`): w4 serves both forward directions, w6 both backward,
w5 goes to `0x3a`, and the block gets 0 at `0x58`, 3 at `0x5a` and `0x5c`, 1 at `0x60`, `0x2a` at `0x66` and 0 at
`0x5e`, `0x62`, `0x64` and `0x68`.

Before sending, the converter zeroes the bitstream from the `01` of every start code `00 00 01 B0` to `FF` (sequence,
group, extension and user data) up to the next picture or slice start code (`0x6a11ab8`-`0x6a11c10`), so the chip sees
only picture and slice data.

### DV

`vicedv.so` does part of the work on the host: before a decode it parses the frame with its own code into an
intermediate buffer, and that buffer, not the DV stream, goes to the chip. The decode job loads `dvcntsc`, `dvcpal411`
or `dvcpal420` with `dvcVLC.bin` (`0x6934efc`-`0x6935100`), has job flags `0x77` (`0x6934f90`) and a `0x1800`-byte
parameter area at data RAM `0x8000` (`0x6934fac`-`0x6934fb4`). The encode job (`0x69356f0`) loads `dvencodentsc.mex`
for 480 lines, else `dvencodepal420.mex` or `dvencodepal411.mex`, with job flags `0x71` and a parameter area of the
same size (`0x69358a0`-`0x69358d0`). Each frame is one `vice_dmbuf_send` (`0x69359cc`).

Both flag words have bit 5 (`0x20`) set and bit 3 clear. The driver then copies the parameter area from the library's
job buffer and stores the first two address words, input `0x00800000` and output `0x00c00000` plus the header length,
at `0x8000` (`vice.o` `0x1000`-`0x1024`, `0x25d8`-`0x263c`; [boot.md](boot.md#starting-a-job)). The DV decoders
[clear the input word before they read it](microcode.md#the-dv-decoders-read-their-input-address-after-clearing-it).
The programs take the input address from parameter word 0 and the output address from word 1. The decoders fetch `0x1e3c0` bytes (NTSC) or
`0x24000` (PAL) as bitstream. The converter's `loadMSPDecode` fills the rest of the area with constant tables and, at
`0x6d0` and `0x6d4`, the data RAM bank addresses `0x8800` and `0x9000` (`vicedv.so` `0x69371d8`-`0x69371f4`), so a model
passes the area through. Unknown: the meaning of each table and the layout of the intermediate buffer; reading
`loadMSPDecode` and the converter's frame parser would settle them.

## Who uses VICE

Established, from a search of the IRIX 6.5 Foundation and 6.5.30 application and overlay CDs for files that name
`libvice.so`, `/dev/vice`, `/var/arch/vice` or a `vice` converter. Patches were not searched, and a program that builds
the name at run time would be missed.

| User | SHA-256 | Signal-processor programs | What they need |
|---|---|---|---|
| JPEG converter `vicejpeg.so`, through `libvice.so` | see [programs](#programs) | `cjpeg*`, `djpeg`, `dfjpeg`, `cjfif`, `djfif` (inferred for the last two) | both processors, tables; DMA to and from the bitstream buffers, luma only, 4:2:2 merge; vector multiply, add, clip |
| MPEG converter `vicempeg.so` | [above](#the-other-converters) | `mpeg1dec`, `mpeg2dec`, `mpeg2dec_fld` | both processors; byte average, `VMULQ`, `VSAW`, `VSUM` |
| DV converter `vicedv.so` | [above](#the-other-converters) | `dvc*`, `dvencode*` | `dvc*` both processors, `dvencode*` MSP only; 4:2:2 split and merge, `VSAD`, `VSAC` |
| resize converter `vicers.so` | [above](#the-other-converters) | `rs` | MSP only; 4:2:2 split and merge, byte multiply and add |
| OpenGL: `libGL.so` and the CRM `libGLcore.so` | `libGLcore.so` N32 `b33ef449a0ffa93afd9242bc331eeb81111e22e81e3d8b7f1b6045c666cc9492` | 121 files in [`/usr/gfx/ucode/CRM/`](microcode.md#opengls-signal-processor-programs) | MSP only; plain block DMA; vector arithmetic including `VADDC`, `VLT`, the `VCC` select, `VSAW`, `VMUDN` and type 15 stores |
| `/usr/sbin/ArrayView` | `7b3a4fd8da2be4ea5cce746e4b449abb913176540108a44cf78e4281641b3571` | none found: it names `libvice.so` and no `vice_` function | unknown; reading its imports and `dlsym` calls would settle it |

Established (from its symbols): the CRM `libGLcore.so` calls into `libvice.so` to draw, read and copy pixels and images,
and to apply the colour matrix, colour table, convolution and histogram. Both `libGL.so` and `libGLcore.so`
link against `libvice.so`. So once the inventory reports the chip, ordinary OpenGL pixel operations can reach it, not only media
programs. Which calls and state choose the chip over the CPU is in
[vice-paths.md](../../software/opengl/vice-paths.md).

The converters are plug-ins in `usr/lib32/dmedia/imageconverters/` that export `dmICInitDso`. Established:
`libdmedia.so` registers 26 built-in converters, then scans that directory and loads what it finds, calling `scandir`
with no comparison function (`0x0d38dd10`, `0x0d38dd90`-`0x0d38dde8`). Inferred: `dmICChooseConverter` (`0x0d38e144`)
does not rank candidates; it returns the first by converter index that passes its filters and accepts the source and
destination parameters. So a VICE converter is chosen only where no built-in one passes, and an application that wants
it asks by identifier or index.

No shipped OpenGL program has a bitstream half.

## Cold read

Last read at 44f398b5d003 on 2026-12-28, this page against the QEMU model (`sgi-vice`, `sgi-origami` at b9ee65669ee1): no gap
left that keeps a model from running these jobs, since the model executes the shipped programs and needs only the
translation entries, DMA and parameter words described here and in [boot.md](boot.md).

Software questions still open, none needed by a model: the DV constant tables and intermediate buffer, what ArrayView
does with `libvice.so`, and whether full-pel MPEG-1 decodes. Hardware-only: whether VICE reaches the first 256 MB of
memory at address 0, and that no JPEG job described here, or a restart marker, has been run on a machine.
