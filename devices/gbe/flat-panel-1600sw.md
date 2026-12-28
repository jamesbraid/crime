# SGI 1600SW flat panel adapter (O2)

Also called: the O2 flat-panel adapter or option, "O2/LVD FP ADAPTER" (board silkscreen), 1600SW, `7of9` (internal name), `DMI2` (the prefix of the kernel's and the settings program's routines for the panel), `Flatpanel_1600SW`, panel type `0x84`.

How IRIX 6.5.30 on an O2 decides that an SGI 1600SW flat panel is fitted, which timing it drives the panel with, and what else keys on that decision. The question this page answers: what a model must present on GBE's flat-panel I2C bus so that the kernel, the PROM and the X server treat a 1600SW as attached. Registers are in [GBE.h](GBE.h); the general timing path is in [gbe.md](gbe.md).

Grades: **established** (read in full from a shipped binary or the IRIX 6.5.7 source tree, cited by path or address), **inferred** (reasoned, with the reasoning) and **unknown** (with the evidence that would settle it). **Established** and **inferred** are as in [AGENTS.md](../../AGENTS.md). Binaries are the IRIX 6.5.30 O2 set (`crime.a`, `crm.so`, `ide.IP32`, `ip32prom.image`); addresses are file offsets in the object (`crime_i2c.o`, `crime_init.o`) or virtual addresses (`crm.so`, `ide.IP32`, `flatpanel`). `flatpanel` is `/usr/sbin/flatpanel` from the 6.5.30m `eoe.sw.gfx` subsystem (sha256 `d2a435c4e705...`).

## Names

The O2 option is a plug-in adapter card with one connector for the panel. IRIX calls it the "1600SW Flat Panel adapter board" (`hinv` text, kernel inventory types `INV_7of9_BOARD` 4 and `INV_7of9_PANEL` 5, both in the shipped `sys/invent.h`). Its internal board name is `7of9`, its panel type code in the kernel is `0x84` (132), and the video-format option name is `Flatpanel_1600SW`. Established: strings of `hinv`, `ide.IP32`, `crime.a`, `crm.so`; IRIX 6.5.7 source (the stand-alone O2 graphics header and the `hinv` command) agrees on the code and the text.

"Multilink" is not an IRIX name for this card. No shipped IRIX binary contains it. The Library holds a separate `Silicon Graphics MultiLink Owner's Guide` (007-4113-001) and Usenet posts describing the MultiLink adapter (MLA) as an external box that converts DVI or VGA to the 1600SW's OpenLDI input and sends the panel an EDID, which the O2 card does not do (inferred from those post titles and snippets; the manual text could not be extracted, `pdftotext` fails on the page). The O2 card is documented in `O2: Silicon Graphics 1600SW Flat Panel Monitor Adapter Installation Guide` (007-3921-001, scanned, not text-searchable). A photograph of the card in the Library (`o2_1600sw_fpa_front.jpg`) reads "O2/LVD FP ADAPTER", assembly 030-1170, 1998, with two National DS90C383A LVDS transmitters, two TI ALVCH162268 registers and a Motorola MC88915 clock driver (inferred reading of the photo; the I2C parts were not identified).

## How the guest detects it

The 1600SW is identified by a one-byte I2C read from an 8-bit port on the flat-panel bus. It is not an EDID match and not a monitor-ID pin.

### The bus (`I2CFP`, GBE offset `0x10`)

- Bit 0 is the data line (SDA), bit 1 the clock line (SCL). Both are active low in the register: a written 1 pulls the line low, a written 0 releases it, and a read returns the line state with 1 meaning low. Established from `i2_start`, `i2_stop`, `i2_sendbyte` and `i2_sync_clk` in `crime_i2c.o` (0x1aa4, 0x1c38, 0x1e50, 0x1da0) and from the same routines in the IRIX 6.5.7 stand-alone library (the stand-alone O2 graphics library's I2C code, which names the four line states).
- START is the write sequence 0, 1, 3. STOP is 2, 3, 1, 0. A data 1 bit is 2 then 0; a data 0 bit is 3 then 1. Data goes MSB first. The acknowledge is read after a 2 then 0 pair: SDA low (read bit 0 set) is ACK. After releasing SCL the software polls read bit 1 until it reads 0: 61 reads with a 1 microsecond wait between them (clock-stretch wait; `i2_sync_clk` fails after the 61st). START writes 0 and runs this wait before the 1 and the 3. Each data bit ends with a write that puts SCL low again (2 after a 1 bit, 3 after a 0 bit). After the ninth clock the acknowledge read is repeated up to 101 times, 1 microsecond apart, until read bit 0 is set. A received bit is the inverse of read bit 0 (read bit 0 clear is a 1), MSB first. Every write is followed by a read-back of the register whose value is discarded.
- Idle is a read of 0 in both low bits. This settles the software side of the polarity question left open in the `I2C and pin pairs` section of [gbe.md](gbe.md). The hardware side is inferred: an external inverting open-collector driver (the specification names an F06) would make a written 1 pull the line low, and the specification's reset value of 1 for both bits would then hold both lines low until the first write of 0. The reset behaviour itself is not observed. The same polarity applies to the monitor DDC register at `+0x08`, which `i2_start` addresses with the same sequence (selector 1 picks `+0x10`, any other value `+0x08`).

### The probe (`crime_i2cFpProbe`)

Established, `crime_i2c.o` 0x1490 to 0x1978; the PROM carries the same bus-idle check and id read at file offset 0x196d4 (virtual 0x810103d4) and `ide.IP32` at 0xa00ecb24, but those stand-alone copies have no dual-channel skip (step 1) and no inventory work (step 6); IRIX 6.5.7 source has the stand-alone version in its I2C code.

1. If the dual-channel display option was found (`crm_dc_board_installed` nonzero, see [gbe.md](gbe.md)), the probe records "no panel" (state 2) and returns 0 without touching the bus. A device answering at 8-bit address `0x7e` therefore hides the 1600SW.
2. It sends a STOP, then reads `I2CFP`. It repeats STOP and read up to 26 more times until both low bits read 0. If the bus never idles it records "no panel" and returns 0.
3. It reads one byte from the device at 8-bit address `0x70` (7-bit `0x38`): START, address byte `0x71`, one data byte with no ACK from the master, STOP. A missing ACK on the address returns 0.
4. It keeps bits 7:5 of that byte as the panel id (`byte >> 5 & 7`). Bits 4:0 are not looked at by the probe.
5. The id selects the result:

| Id (bits 7:5) | Byte | Panel type returned | Meaning (kernel and PROM strings) |
|---|---|---|---|
| 5 | `0xa0` to `0xbf` | `0x84` | 1600SW (`7of9`); `ide.IP32` and the PROM print "Flat panel found: Mitsubishi 7of9" only when their I2C debug variable is set |
| 4 | `0x80` to `0x9f` | `0x83` | Presenter 1280 adapter ("ichiban") |
| 2 or 3 | `0x40` to `0x7f` | `0x82` | Presenter 1024 adapter ("Corona") |
| 0, 1, 6, 7 | other | 0 | no panel; the PROM and `ide.IP32` print "Unknown panel id" when their I2C debug variable is set |

6. For a found panel the probe sets the probe-state variable `crmFpPrbState` to 3 and records an `INV_DISPLAY` inventory entry through `find_inventory`, `replace_in_inventory` and `add_to_inventory`: type 5 (`1600SW Flat Panel adapter board and display.` in `hinv`) for id 5, replacing a type 4 entry if one exists; type 1 for the two Presenter ids. For no panel it sets state 2.

Everything above is established as IRIX behaviour. That a real adapter returns exactly these id bits is established. The other two Mitsubishi names ("Corona", "ichiban") are the debug strings' names for the other two ids; the types 0x80 and 0x81 that `crm.so` also names ("Sharp Flatpanel", "NEC Flatpanel") are never returned by this probe (established by the probe's four return values).

### What happens to the result

- `crimeInitInfo` (`crime_init.o` 0xec, at 0x354) calls the probe when `crmFpPrbState` is 0 and stores the result in board-information byte `+0x2e`. `crime.o` calls it again from a re-probe path (0x4478 to 0x447c) and arms `crime_i2cFpHotProbe` on a 3000-tick timer (0xa04 to 0xa14) when `+0x2e` is not `0x84`, no dual-channel option is fitted and no timer is armed yet (0x894 to 0xa14). A board already at `0x84` is never re-probed (`crime_i2c.o` 0x1708 returns at once; the object carries the message "Hot Probe of 7of9/DCD not allowed"). The timer re-runs the probe every 3000 ticks while the byte is not `0x84` and stores the result, so a panel attached later is recorded in `+0x2e` (state 2 to 3). On a change from no panel to a panel, the routine then powers the panel only if the current timing record is 1280 by 1024 at no more than 60.5 Hz (1024 by 768 for a `0x82` adapter; `crime_i2c.o` `0x178c` to `0x17e8`). It does not load record 15 first. So a 1600SW plugged in after boot is recorded in `+0x2e`, and is switched on only when the CRT happens to run at 1280 by 1024, with those timings going to the panel; otherwise it stays off (established from the compares; not exercised, and what the panel shows with a CRT timing is unknown).
- With `+0x2e` = `0x84` and the current timing record not already marked as a 1600SW format (flags word `0x400`), `crimeInitInfo` selects built-in timing record 15 (see below). Types `0x82` and `0x83` select built-in records 4 and 9 (1024 by 768 at 60 Hz and 1280 by 1024 at 60 Hz). It then reads the panel's EDID through `i2cfp_DMI2_KernelEDID` when the channel's checksum-good halfword at `crimeBoards+0x32` is 0 (it is set only by a block whose bytes sum to 0, so an absent or bad EEPROM is read again on later calls; see the EDID section).
- `gbeBlankScreen`, `i2cfp_PanelOn` and `i2cfp_PanelOff` act on the panel for any nonzero `+0x2e`. For `0x84` the panel switch is a read-modify-write of bit 2 of the port at `0x70` (set to enable, clear to power-save), with the other bits written back as read (`crime_i2c.o` 0x31b0 and 0x34c0; the 6.5.7 stand-alone I2C source has the same two operations). `i2cfp_PanelOn` re-reads the port until bit 2 reads back as written, so the port must latch bit 2. The retrace handler runs the switch through `crime_FpSchedForRetrace` (request 2 on, 1 off); the on request also loads the plain gamma ramp, see "gamma" in [gbe.md](gbe.md).
- After bit 2 is set `i2cfp_PanelOn` writes the panel's backlight potentiometer chip over the same bus (`i2cfp_DMI2_BkltFuncs`: three transfers, each START, address byte `0x50`, one instruction byte, STOP, with instruction bytes `0x81` and `0x10`, then a 200 ms wait (`us_delay(200000)`, `crime_i2c.o` 0x3464), then `0x11`; no data bytes follow, and a failed transfer makes `i2cfp_PanelOn` return 0 without a message). The chip is an Xicor X9221 dual digital potentiometer at 8-bit address `0x50`: the 6.5.7 stand-alone graphics header names it and its instruction codes, and the kernel's address byte is `0x50` (`i2cfp_DMI2_BkltFuncs`, `0x2d10`). No photograph shows its marking. Separately, when `crime_earlyinit` (`crime.o` 0x5318 to 0x535c) sees `+0x2e` = `0x84` after `crimeInitInfo`, it sends the single instruction byte `0x10` the same way, and if the chip does not answer prints "Could not set 1600SW backlighting defaults" and carries on (string in `crime.o`). The X server never notices a failure: `crmSetBacklight` (`crm.so` `0x5987e0`) ignores what every ioctl `0x5213` call returns. Established.
- The kernel keeps its own "panel is on" flag: switching on a panel it has on, or off one it has off, succeeds without a transfer (`crime_i2c.o`, `i2cfp_PanelOn` and `i2cfp_PanelOff`). Established.
- The X server's screen saver calls `crmSetBacklight` for any panel type with bit 7 set, `0x84` included (`crmPowerSaver`, `crm.so` `0x565a00`). Its backlight step commands count steps only a `0x82` or `0x83` adapter's switch-on has raised, so on a 1600SW they write nothing, and the traffic is the power bit off (command 1) and the switch-on sequence above (command 0). Established (`i2cfp_BlUp` and `i2cfp_BlDown` return without a transfer for a count of 0).

### EDID on the panel bus (separate, optional)

`i2cfp_DMI2_KernelEDID` (`crime_i2c.o` 0x3810) reads 128 bytes from a standard DDC EEPROM on the same `I2CFP` bus: START, `0xa0`, word address `0x00`, repeated START, `0xa1`, 127 reads with ACK and a last read with NACK, STOP; up to three attempts. It stores the byte sum (a valid block sums to 0 modulo 256) at `crimeBoards+0x36+8*channel`, marks read-done (2) at `+0x30` and checksum-good (2) at `+0x32`, and copies the block to the board record at `+0x16c`. Nothing in the kernel interprets its content beyond that byte-sum check, which only decides whether a later call reads the block again. The block is only handed to user programs through the panel EDID ioctl. The name `gfxinfo` prints for the panel, "SGI Flat Panel 1600SW", comes from byte `+0x2e` in `crmQryMonitor`, not from the block; the manufacturer bytes `4c f8` or `4c e9` that `sgiEdid` tests belong to the CRT path on `I2C` (`+0x08`) and are not used here. Established. A model may leave the EEPROM absent and still boot: the kernel records a failed read and continues (inferred from the `i2cfp_DMI2_FailedEDID` path, which clears the status halfword; not exercised). The settings program needs it, see below.

### The port at `0x70`, bit by bit

The 6.5.7 stand-alone header calls this address the panel's master control unit register. For a `0x84` panel:

- Bits 7:5: the id, `101`.
- Bit 3: cleared and set by ioctl `0x5213` commands 20 and 21, which the kernel names `EnableSequel` and `DisableSequel` and `flatpanel` calls sensor locking. `flatpanel` clears it after reading the panel data at start-up, sets it when start-up finishes and on exit, and once a sensor write has failed three times sets and clears it around each further retry (`0x1000d2e8`, `0x1000d30c`). The traffic is established; what the bit switches is unknown, and an adapter or panel schematic would settle it.
- Bit 2: panel power, 1 on (established).
- Bit 0: the kernel clears it before writing the EEPROM and sets it afterwards (`i2cfp_DMI2_EDIDFuncs`), so it is a write protect (inferred). No shipped program asks for a write.
- Bits 4 and 1: no 1600SW path changes them on purpose. The switch-on, power and lock operations are read-modify-writes. The PROM's text-port unblank is not: it runs the `0x82` adapter's switch-on for any flat panel, writing `0xe7` here and then an audio-chip register at `0x82`, which a 1600SW does not answer, so the routine stops there (established: 6.5.7 `crm_tp.c` and `crm_i2c.c`; [the PROM's copy](https://github.com/jamesbraid/chips/blob/main/software/firmware/ip32/prom-firmware-video-i2c.md#panel-control-0x810110b8-to-0x81011898-not-run-when-no-panel-answers)).

A model latches bits 4:0 and reads them back; nothing shipped needs more.

### What `flatpanel` uses: ioctl `0x5213`

The argument is three words: a command, a pointer to its argument and a result (`crime_i2cfp_command`, jump table at `.rodata` `+0xa0` of `crime_i2c.o`, commands 0 to 21; any other returns `EINVAL`, and with no panel found the call returns 19 without touching the bus). Commands 0 and 1 switch the panel on and off, 2 to 16 are the `0x82` adapter's backlight, audio and pixel-width controls, and 17 to 21 are for this panel. Established.

- 17, potentiometers. The instruction byte is instruction, potentiometer select and register ORed together. Instructions up to `0x80` send no data byte; `0x90` and `0xb0` read one and the rest, `0xa0` and `0xc0` among them, write one. The kernel inverts it both ways (the value on the wire is 63 minus the program's). Select 4 is the cool tube and 0 the warm tube (6.5.7 header). `flatpanel` only writes: `0xa4` and `0xa0` set the two wipers, and calibration starts with `0x81` and ends with `0x11` to save and restore them. No shipped caller reads the chip.
- 18, light sensor at `0x30`, below.
- 19, EEPROM at `0xa0`: a nonzero flag reads 128 bytes from the given offset, zero writes 128 bytes in 4-byte pages with a 10 ms wait after each.
- 20 and 21, bit 3 of the port.

### Panel data in the EEPROM

`flatpanel` reads 128 bytes at offset 128 (`DMI2_ReadPanelChars`, `0x1000c830`), so the part holds at least 256 bytes. It tries up to five times for a block whose bytes sum to 0 modulo 256, then wants byte 124 equal to 1 or byte 125 equal to `0x23`, and complains when byte 126 is not `0x10`. Bytes 0 to 101 are 17 groups of three big-endian 16-bit words: a luminance divided by 100 and two chromaticity coordinates divided by 1000 (the word layout and divisors are established; that they are Y, x and y is inferred from the program's `Yxy2XYZ` routines). Which lamp setting and colour each group records is not decoded; reading `PI_GetLampInfo` and `BuildLut` in `flatpanel` would settle it. If the read fails, the program's start-up initialisation fails (`DMI2_CT_Initialize`, `0x1000d40c`).

### The light sensor

Calibration reads a sensor the user hangs over the screen (the program's messages and help book), through a device at 8-bit address `0x30`. The program writes the single byte `0x10`, waits, and reads four bytes from `0x31`, taken as a big-endian 32-bit reading, retrying the write and the read many times (`DMI2_SensorMeasurement`, `0x1000d200`; kernel `i2cfp_DMI2_SensorFuncs`). Calibration takes nine readings: three colour patches, each with both lamps at program value 0 and with one lamp or the other raised to 63. The kernel also has count-prefixed transfers at `0x32` and `0x33` that `flatpanel` never asks for. Established. The sensor's part and the unit of its reading are unknown; its teardown or datasheet would settle them, and no kernel code interprets the value.

### Minimal contract for a model

Established that the following is enough for the probe, kernel and X server to see a 1600SW (no EDID needed):

- `I2CFP` at GBE `+0x10` as an open-drain bit-banged bus with the polarity above and idle reading 0.
- No device acknowledging address `0x7e`.
- One device at 8-bit address `0x70` (7-bit `0x38`) that ACKs and returns a byte with bits 7:5 = `101`. A read always returns bits 7:5 as `101` whatever was written there. Software writes 1s there except in the power-switch read-modify-write, which writes back what it read. Bits 4:0 are control outputs: bit 2 latches and reads back as written (established; the others are listed [bit by bit](#the-port-at-0x70-bit-by-bit)).
- Optional: a device at 8-bit address `0x50` (X9221 potentiometer) so that `i2cfp_PanelOn` and the backlight request succeed.
- Optional, only for `/usr/sbin/flatpanel`: a 256-byte EEPROM at `0xa0` with the panel data block above (the kernel's own EDID read uses the first 128 bytes), and for calibration the sensor at `0x30`.
- No device at `0x82`.
- `crmFpPrbState` and the board byte are kernel state; the model does not provide them.

## Timing and register settings for the panel

### Formats

Three shipped format files carry `OptionHardware` = `Flatpanel_1600SW`: `1600x1024_48p`, `1600x1024_50p` and `1600x1024_60p` (`root/usr/gfx/ucode/CRM/vof/`, established). Their numbers are in [gbe.md](gbe.md) (video format files, dot-clock table) and repeated here for the panel.

| Format | Pixel clock | Horizontal back, sync, front, active | Vertical back, sync, front, active | Totals | PLL M, N, P (output at 20 MHz reference) |
|---|---|---|---|---|---|
| `1600x1024_48p` | 97,219,200 Hz | 170, 100, 30, 1600 | 36, 3, 3, 1024 | 1900 x 1066 | 34, 7, 0 (97.143 MHz) |
| `1600x1024_50p` | 101,270,000 Hz | 170, 100, 30, 1600 | 36, 3, 3, 1024 | 1900 x 1066 | 5, 1, 0 (100.000 MHz) |
| `1600x1024_60p` | 108,732,000 Hz | 45, 35, 20, 1600 | 36, 3, 3, 1024 | 1700 x 1066 | 38, 7, 0 (108.571 MHz) |

Established (file bytes and the conversion in `crmLoadTimingTable`). Kernel built-in record 15 is the 50 Hz format: rate 50.000 Hz, clock 101,270 kHz, totals 1900 by 1066, active 1600 by 1024, horizontal front 30 and sync 100, vertical front 3 and sync 3, PLL 5, 1, 0 (established, `crime_init.o` `.data` record at offset 0x2d0, and the same record in the PROM). The PROM drives a 1600SW at this one mode only. No sync polarity goes with it: the kernel record and the stand-alone table have none, and nothing on the O2 reads the `.vfo` state tables ([gbe.md](gbe.md#format-file-state-tables)).

Public confirmation of the 60 Hz timing, not a source for it: NetBSD `sys/dev/videomode/modelines` lists "1600x1024 @ 60Hz (SGI 1600SW)" as 106.910 MHz, 1600 1620 1640 1670 / 1024 1027 1030 1067, negative syncs, and Linux `gbefb.c` has a panel mode of 9353 ps (106.9 MHz) with margins 20, 30, 37, 3 and syncs 20, 3, while programming its PLL for 80 MHz (M=4, N=1, P=0). IRIX's own 60 Hz format (1700 by 1066 at 108.7 MHz) differs from both. Usenet posts by SGI staff (2000-12-06, comp.sys.sgi.graphics) call the 1600SW native sync polarity negative for both syncs and give a different modeline, 103.125 MHz with totals 1664 by 1030; these confirm only that the panel accepts a range of timings. What range is unknown (below).

Packed `VT_1` (`GBE+0x10004`) values for the two formats the guest programs, as a worked check of the table's totals: the 50 Hz format totals 1900 by 1066 and packs to 0x42a76c; the 60 Hz format totals 1700 by 1066 and packs to 0x42a6a4. With the 50 Hz record the drive registers read `FP_HDRV` 0x640 and `FP_VDRV` 0x1401, and `VT_6` bit 1 is clear. Layout: low 12 bits horizontal total (0x76c = 1900, 0x6a4 = 1700), next 12 bits vertical total (0x42a = 1066). Rating: established (values derived from the repository's timing records and the register layout; the arithmetic is on the repository's timing records and the register layout, and no hardware read confirms them).

### Registers written for a `0x84` panel

Established in `crime_init.o` `gbeSetTimingRegs` 0x8a0 to 0x96c (re-read) and in the PROM and `ide.IP32` copies; the 6.5.7 stand-alone source (the O2 graphics start-up code) agrees.

- `FP_HDRV` (`+0x10028`) = `0x640`: off at pixel 1600, on at 0.
- `FP_VDRV` (`+0x1002c`) = `0x1401`: off at line 1025, on at line 1.
- `FP_DE` (`+0x10030`) is not written for this panel by the kernel, the PROM or the stand-alone source (it stays at the parked `0xffffff`). Linux writes it off 1600, on 0. Inferred from the numbers 1600 and 1025: for this panel `FP_HDRV` and `FP_VDRV` are active-area windows, not sync pulses, so the panel runs in data-enable mode; the register layout is in [gbe.md](gbe.md).
- `VT_FLAGS` (`+0x10018`) is rewritten as `(old & 0x7d) | v`. In the 6.5.7 stand-alone source `0x7d` and `2` are the power-save mask and the power-save-on value for the CRT: bit 1 is the vertical drive forced low (`VDRV_LOW` in Linux), which the constant names as the CRT power-save bit; the source never uses the on value, so that role is inferred. The PROM image does the same read-modify-write with no value ORed in (`0x8100d70c` to `0x8100d71c`), so it leaves the bit clear and the CRT stays on beside the panel; the 6.5.7 stand-alone source says that is intended. The kernel sets it (v = 2) unless the kernel option `crt_option` is set and starts with `1` (v = 0). This answers the open question in [gbe.md](gbe.md) about bit 1 at the inferred level: the kernel's value 2 blanks the CRT output while the panel runs, and only the constant's name supports reading it as power save. `crt_option` is an IP32 kernel option read from a PROM environment variable (the 6.5.7 kernel's boot-option code, a 10-byte buffer; the name is in the PROM image string table at file offset 0x53b58). The kernel code reads the first character of the lookup result; if the lookup returned nothing it would take a stack word the routine never stores (`crime_init.o` 0x93c to 0x968), but the 6.5.30 IP32 `kopt.o` (`os.a`) holds a table entry for `crt_option` pointing at a 10-byte buffer, so the lookup always succeeds and an unset variable gives an empty string: v = 2, the CRT is power-saved (established from `kopt.o` relocations and the source; the stack word is not reached on this kernel). The PROM's default for it is `1` in 4.18 (the environment table entry at file offset `0x5e730`) and in 4.13 (the released image shipped with the 6.5.7 source tree, entry at file offset `0x5e0d0`), so a stock environment keeps the CRT alive beside the panel. PROM 4.8 (6.5 base media) has neither the variable nor the `7of9` probe message. An SGI engineer's 2001 comp.sys.sgi.hardware listing of an R5000 O2's factory environment also shows `crt_option=1` (Message-ID `<bzyvgortlk8.fsf@capelle.demeern.sgi.com>`). Established. Other revisions are not held, and another image would settle them; with the variable unset the kernel blanks the CRT.
- The diagnostic `ide.IP32` additionally sets the half-phase bit of `CTRLSTAT` for a `0x84` panel (writes `0x340aa000` instead of `0x300aa000`; message "Altered the half-phase bit for Flat Panel 1600SW."). In `ide.IP32` the choice is a compare of the board byte with `0x84` followed by one of two constant stores. No `lui` of `0x340a` exists in the PROM, in `crime_init.o`, `crime.o`, `crime_i2c.o`, `crime_retrace.o`, `crime_dma.o`, `crime_tp.o` or `crime_tiles.o`, and the kernel's `CTRLSTAT` stores (`crimeInitInfo` and `gbeBlankScreen`) use the `0x300aa000` family, so a normal boot does not set it (inferred from that search; a value built at run time would not show).

### Pixel format, depth, size

- No fixed pixel format or depth. `crimeInitInfo` takes the frame-buffer depth (16 or 32 bits) from `crm_fbdepth` and physical memory, independent of the panel byte. 1600 pixels at 32 bits are 12 whole 128-pixel tiles plus a 64-pixel remainder. Established for the kernel; the panel data path is 24-bit RGB (inferred from the two 24-bit LVDS transmitters in the photograph). The panel's uncorrected gamma is 1.8 (help text, `FlatPanel_Help`).
- `crmAttachXvc` (`crm.so` 0x48b87c to 0x48bf68) gives the screen a fixed physical size by panel type: `0x84` is 370 by 237 mm, `0x83` 260 by 206 mm, `0x82` and the unreachable `0x80` and `0x81` 246 by 184 mm; any other nonzero value prints "crmAttachXvc: Unrecognized flatpanel type '%d'". Established.

## What else depends on it

| Consumer | Behaviour | Grade |
|---|---|---|
| IP32 PROM (versions 4.13 and 4.18; 4.8 has no `7of9` message) | Same probe; for `0x84` selects built-in record 15 and switches the panel on; sets the CRT not to power-save; prints "Flat panel found: Mitsubishi 7of9" only with its I2C debug variable set. The Usenet advice from SGI requires PROM 4.10 or later for the 1600SW. | established; Usenet confirms |
| Kernel | Inventory entry, built-in record choice, panel power and backlight, gamma ramp on panel switch, hot-probe exclusion; no check of the format's option flags in `crime_setvideotiming` (no comparison against `+0x2e` in its body). | established |
| `hinv` | Prints "1600SW Flat Panel adapter board and display." for inventory type 5 and "1600SW Flat Panel adapter board." for type 4. Real O2 `hinv` posts on Usenet show the first line. | established; Usenet confirms |
| Xsgi (`crm.so`) | `crmReadVideoFormat` calls `crmCanLoadOptionHW` (0x594800) for each format and skips the format when it returns 0. With `+0x2e` = `0x84` only `Flatpanel_1600SW` formats pass; with `0x82` only `Presenter_1024`, `0x83` only `Presenter_1280`; with 0 only `None`, or `None` and `O2_DCD` when the dual-channel board id (`+0x2c`) is nonzero; any other byte prints "crmCanLoadOptionHW: unknown flat panel type ID = 0x%x" and fails. So without the panel byte, none of the three 1600-wide formats loads or lists. | established (control flow read in `crmReadVideoFormat` 0x594424 to 0x594438) |
| Xsgi startup | `crmDefaultTTExists` picks the format when `/var/X11/Xvc/Crm0_TimingTable` is absent: `0x82` gives `1024x768_60p.vfo`, `0x83` `1280x1024_60p.vfo`, `0x84` `1600x1024_50p.vfo` (strings at 0x5a35b0 and neighbours, the three branches at 0x48eeac, 0x48ef50, 0x48efd0). A startup format whose `OptionHardware` is not `Flatpanel_1600SW` on a `0x84` board prints "Format file '%s' can't drive Flatpanel 1600SW"; the server dies on it at startup and warns later (inferred from the two branches at 0x48ea34 to 0x48ea5c). | established for the defaults, inferred for the failure |
| `gfxinfo` | "Monitor Type:" shows "SGI Flat Panel 1600SW" from `+0x2e` (`crmQryMonitor` 0x48d900); the panel EDID is not used. | established |
| `setmon` | Contains no 1600SW string. For the O2 it changes the startup format through the X server (`crmSetPltParam`, which rewrites `Crm0_TimingTable`). Its `presenter` and `presenter1280` aliases belong to its generic multi-board table. | established (strings) |
| `fp_1600sw` Confidence test | Opens `/dev/opengl`, reads the board-information byte `+0x2e` and runs only when it is `0x84`; any other value ends the test silently. | established |
| `/usr/sbin/flatpanel` | Gamma, colour temperature and intensity control panel (help book `FlatPanel_Help`); refuses to run without a detected 1600SW; drives the lamps, EEPROM and sensor through ioctl `0x5213`, as above. | established |
| Config files | `/var/X11/Xvc/Crm0_TimingTable` (and `Crm1_TimingTable` for a second channel) name the startup format and depth on separate lines (see [xmodule.md](../../software/xsgi/xmodule.md)); `/var/X11/Xvc/moninfo` has no 1600SW entry. No `.vfc` or `.vfs` source for the CRM formats is shipped; the compiled `.vfo` files are in `/usr/gfx/ucode/CRM/vof/`. | established |
| `ircam` | No object named `ircam` exists in the 6.5.30 media set held here. Not applicable to the O2 as far as shipped files show. | established (file search) |

## What the panel itself requires

The panel is 1600 by 1024 active. The three timings IRIX drives it with are in the table above, and the PROM uses the 50 Hz one alone. The 60 Hz timing in public lists (1670 by 1067 total at 106.91 MHz, negative syncs, from NetBSD's mode list) differs from IRIX's own 60 Hz format (1700 by 1066 at 108.7 MHz), so the panel accepts a range (**inferred**). The pixel format on the link is 24-bit RGB (**inferred** from the two 24-bit LVDS transmitters on the adapter in the photograph). The accepted pixel-clock range and the sync polarity are **unknown** and no shipped software depends on them; the owner's guide and SGI's data sheets give neither ([the adapter page in chips](https://github.com/jamesbraid/chips/blob/main/devices/flat-panel-1600sw/README.md#pixel-formats-and-arithmetic)). The LCD module maker's datasheet or a scope on a real panel would settle them.

## Unknown

Each of these needs hardware or a document that is not held.

- What bit 3 of the port switches, and what bits 4 and 1 are wired to. A schematic of the adapter or panel would settle it.
- The part numbers of the port, sensor and EEPROM, and whether they sit on the adapter or in the panel. The stand-alone source speaks of the X9221 as inside `7of9` and the sensor messages speak of the panel, which points to the panel (inferred). A board photograph with legible markings or a schematic would settle it.
- The EEPROM's contents, both the EDID half and the panel data. A dump from an O2 with a panel would settle it. No shipped software compares the EDID.
- The sensor's reading for a given light. Its datasheet, or readings from a real sensor, would settle it.
- The adapter's sync polarity and the panel's pixel-clock range, as above.
- The port's value at power-on. A read before the first write on a real adapter would settle it; every shipped path reads the id bits or rewrites the low bits, so none depends on it (inferred).

One software question is open and no model needs it: which lamp state and colour each of the 17 groups of the panel data records.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [The bus](#the-bus-i2cfp-gbe-offset-0x10), [the port bit by bit](#the-port-at-0x70-bit-by-bit) and [panel registers](#registers-written-for-a-0x84-panel) |
| reset values | Unknown: the port's power-on value; settled by a read before the first write on a real adapter ([Unknown](#unknown)) |
| bring-up sequence | [The probe](#the-probe-crime_i2cfpprobe) and [what happens to the result](#what-happens-to-the-result) |
| interrupts | Not applicable: the bus is bit-banged and a late panel is found by a timer |
| DMA and descriptor formats | Not applicable: an I2C peripheral; pixels come from GBE |
| byte order | [The bus](#the-bus-i2cfp-gbe-offset-0x10) (most significant bit first), [panel data](#panel-data-in-the-eeprom) and [sensor](#the-light-sensor) (big-endian) |
| error behaviour | [The probe](#the-probe-crime_i2cfpprobe) and [what happens to the result](#what-happens-to-the-result) |
| timing and ordering | [The bus](#the-bus-i2cfp-gbe-offset-0x10) |
| revision differences | [What else depends on it](#what-else-depends-on-it) (PROM 4.8 against 4.13 and 4.18); unknown: adapter board revisions, settled by board photographs |
| software expectations | [What else depends on it](#what-else-depends-on-it) and [ioctl `0x5213`](#what-flatpanel-uses-ioctl-0x5213) |
| pixel formats and arithmetic | [Pixel format, depth, size](#pixel-format-depth-size) and [formats](#formats) |
| algorithms | [Panel data](#panel-data-in-the-eeprom) and [the light sensor](#the-light-sensor); the program's colour-temperature fit is not decoded and runs on the host |
| errata and driver workarounds | [The probe](#the-probe-crime_i2cfpprobe) (idle retries) and [what happens to the result](#what-happens-to-the-result) (power-bit read-back) |
| board wiring | [Names](#names) (board parts) and [the bus](#the-bus-i2cfp-gbe-offset-0x10); unknown: the connector pinout, settled by a schematic |

Checklist: complete

## Sources

IRIX 6.5.30 `crime.a` (`crime_i2c.o`, `crime_init.o`, `crime.o`, `crime_retrace.o`), `crm.so`, `ide.IP32`, `ip32prom.image`, `hinv`, `setmon`, `gfxinit`, `fp_1600sw`, `flatpanel`, the CRM `.vfo` files and `usr/include/sys/invent.h`; IRIX 6.5.7 source (the stand-alone O2 I2C code, graphics start-up and text-port code and graphics header, the PROM 4.13 image, the `hinv` command and the kernel's boot-option code); Linux `drivers/video/fbdev/gbefb.c` and `include/video/gbe.h`; NetBSD `sys/dev/videomode/modelines`; comp.sys.sgi.hardware and comp.sys.sgi.graphics posts (hinv output, PROM and patch requirements, MLA); the Library photograph `photos/bukosek-o2/o2_1600sw_fpa_front.jpg`.

## Cold read

Last read at 5ecfa107c532 on 2026-12-28: 8 gaps fixed, 6 hardware-only, 5 model approximations listed below. Read against the QEMU `sgi-origami` model `hw/display/sgi/1600sw-flat-panel-adapter.c` and its manual page. One software gap is left open, the meaning of the 17 panel-data groups ([Unknown](#unknown)).

Hardware-only: the port bits other than power and write protect, the parts and where they sit, the EEPROM's contents, the sensor's response, the panel's clock range and sync polarity, and the port's power-on value.

- The port latches bits 4:0 and resets them to 0.
- The model has no sensor at `0x30`, so calibration cannot run.
- It has no EEPROM; `flatpanel` needs a 256-byte one with the panel data block, so a 128-byte `at24c-eeprom` is not enough.
- The backlight stub keeps no wiper values and cannot answer a read; no shipped software reads it.
- A panel plugged in after boot is not modelled, including the switch-on under a 1280 by 1024 timing.
