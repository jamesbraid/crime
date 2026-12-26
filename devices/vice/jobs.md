# VICE converter jobs: parameter blocks, buffers and results

This page says what the IRIX media converters hand the chip for each job; the JPEG part is complete enough for a model to run
one real decode and one real encode. It completes [boot.md](boot.md), which covers how the driver loads and starts a job.

Sources, all from the product `dmedia_eoe.sw.base` on the IRIX 6.5 base foundation disc 1:

- the converter `usr/lib32/dmedia/imageconverters/vicejpeg.so` (N32, SHA-256
  `2f4b399b5009ad3080eba1de8d276f406f8d20149b8cf7b91a0141840f05bcea`), "converter" below;
- `usr/lib32/internal/libvice.so` (SHA-256 `1c3dfb40d25bf66b85aeb767db77bf81652d6ad011d6e87547df6be8cca6a953`);
- the driver `vice.o` of [boot.md](boot.md) (SHA-256 `9233b1b5217a67f41f5654e18345c013ea990a5f5f21fe4ff2b1d468a0e6aa50`);
- the programs and tables in `var/arch/vicetre/`, hashed in [microcode.md](microcode.md#program-files).

Facts are established from those files unless a line says otherwise.

## How a buffer becomes a job

The converter fills an 18-word job (program, flags, parameter destination and size) and registers it once with
`vice_event_start` (libvice `0x0d2227a0`). Each image is then one `vice_dmbuf_send` (libvice `0x0d2237f0`), which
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
- Unknown: what the two low bits mean individually. The driver sets both in every non-empty entry, for input and output
  alike, and writes no other value.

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
| 6 | `0x18` | constant; use unknown | 2 |
| 7 | `0x1c` | packing code | 1 |
| 8 | `0x20` | bytes per output row (width times bytes per pixel) | 1280 |
| 9 | `0x24` | compressed bytes to feed: buffer size plus 4 | size + 4 |
| 10 | `0x28` | not set | 0 |
| 11 | `0x2c` | height | 480 |
| 12 | `0x30` | 1 if the height is 243, 2 if 486, else 0 | 0 |

`dfjpeg.mex` rounds word 9 up to 16 and has channel 2 copy that many bytes into the bitstream processor's input buffer
at `+0x7800`, in 64 KB lines plus a remainder.

### What the input must look like

The converter refuses a buffer whose last byte other than `0xff`, within the final 16, is not `0xd9` (`0x6a3480c`). The
whole file goes to the chip, headers included. From the marker values the bitstream programs search for:

- the program looks for a `DQT` marker twice, then for `SOS`, so the file needs two separate quantisation table
  segments;
- inferred: it never looks for `DHT` or `SOF`, so the Huffman tables are the standard ones built into `djpeg.btbl`, and
  size and sampling come from the parameter block.

A test file should therefore be baseline 4:2:2 (luma sampled twice horizontally), standard Huffman tables, two `DQT`
segments and no restart markers. What the programs do with anything else is unknown; running them would settle it.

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
| 6 | `0x18` | constant; use unknown | 2 |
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

Neither test has been run; the values come from the converter's code.

## The other converters

Sources, from the same product and directory as the JPEG converter:

| Converter | SHA-256 |
|---|---|
| `vicers.so` | `36079c45795c24529fcd286bb71651b84c35b9f8692fa1fe28b2ec0a79ba3dac` |
| `vicempeg.so` | `85f1da704566f584c9570518efc0fb6f082485093bcba7c68f77d334ba3e59b2` |
| `vicedv.so` | `3d67eba7bbd57f0ce5e760908c612774397f1996b4da824c9622d047734ebbc8` |

### Field copy (`rs.mex`)

The converter calls itself a resizer (`vicers.so` `0x69e1740` loads the program, `0x69e1d6c` fills the sizes,
`0x69e1e58` sends each buffer). The job uses the signal processor only and 7 words (`0x1c` bytes) at data RAM `0x8000`:

| Word | Meaning |
|---|---|
| 0 | VICE address of the input, `0x00800000` |
| 1 | VICE address of the output, `0x00c00000` |
| 2 | `0x00fe0000`, unused |
| 3, 4 | input width and height |
| 5 | output width |
| 6 | output height; for interlaced output bit 0 alternates 0 and 1 from one buffer to the next, starting at the field order |

The program reads only words 0, 1 and 6. Bit 0 of word 6 moves the source address on by `0x500` bytes, one 640-pixel
4:2:2 line. With the other bits equal to 288 it takes a second path. It ends by storing the output byte count at data
RAM `0x8000`: `0x4b000` (640 by 240) or `0x5a000` (640 by 288), which the converter sets as the buffer size. Unknown:
the filter it applies; disassembling the two paths would settle it.

### MPEG-1 and MPEG-2 decode

`vicempeg.so` `0x6a116b0` loads `mpeg1dec` with `m1tabs.btbl`, or `mpeg2dec` or `mpeg2dec_fld` with `m2tabs.btbl` (the
second when the picture description does not say 3, which by MPEG-2's picture structure code means a
field picture (inferred)), for both processors. The job has `0x90` parameter bytes at data RAM `0x8000`. The
application parses the headers and passes a picture description with each buffer; one send carries the bitstream and
five more buffers (`vice_dmbuf_msend`). The converter also writes into the bitstream before sending it.

| Offset | Size | Meaning |
|---|---|---|
| `0x00` to `0x1b` | words | not written by the converter |
| `0x1c` | 32 | width times height |
| `0x28` | 32 | bitstream bytes |
| `0x2c` | 16 | width / 16 |
| `0x2e` | 16 | width |
| `0x30` | 16 | twice the width |
| `0x32` | 16 | 30 times the width, plus 32 |
| `0x34` | 16 | height |
| `0x54` | 16 | macroblocks in the picture, plus 2 |
| `0x56` | 16 | macroblocks in the picture, minus 1 |
| `0x6a` | 16 | 7 times the width, plus 16 |
| `0x70` to `0x8f` | bytes | a constant table |

Unknown: the remaining halfwords, which come from the picture description, and which addresses the driver puts in the
first words for a five-buffer send. Tracing the driver's multi-buffer path and the application's description would
settle them.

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
Unknown: the layout of the rest of the parameter area and of the intermediate buffer; the converter's table builders
would settle them.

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
| `/usr/sbin/ArrayView` | `7b3a4fd8da2be4ea5cce746e4b449abb913176540108a44cf78e4281641b3571` | none found: it names `libvice.so` and no `vice_` function | unknown |

Established (from its symbols): the CRM `libGLcore.so` calls into `libvice.so` to draw, read and copy pixels and images,
and to apply the colour matrix, colour table, convolution and histogram. Both `libGL.so` and `libGLcore.so`
link against `libvice.so`. So once the inventory reports the chip, ordinary OpenGL pixel operations can reach it, not only media
programs. Which calls and state choose the chip over the CPU is in
[vice-paths.md](../../software/opengl/vice-paths.md).

Unknown: which commands select the `vice` converters through the digital media libraries. Reading the converter
selection in `libdmedia.so` would settle it.

No shipped OpenGL program has a bitstream half.

## Not covered

JPEG parameter word 6. Whether the decode programs honour restart markers
or other samplings.
