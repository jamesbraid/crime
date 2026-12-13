# mace

The MACE I/O ASIC register maps are in the chips repository, one unit per block under `devices/mace_*` there
(`mace_pci`, `mace_video_in`, `mace_video_out`, `mace_ethernet`, `mace_audio`, `mace_isa`, `mace_serial_dma`,
`mace_ps2`, `mace_i2c`, `mace_timer`, `mace_uart` and `mace_isa_ext`), and so is the AD1843 codec unit
(`devices/ad1843`). This repository no longer holds MACE or AD1843 registers.

The notes that went with the units (audio, Ethernet, PS/2, serial DMA, video and the board-level MACE base page) moved
with them. CRIME, MTE, RE, GBE and VICE stay here; VICE is under [devices/vice](../vice/README.md).

## PCI on the O2: answers to the questions that land here

Detail and ratings are in the chips repository's
[MACE base page](https://github.com/jamesbraid/chips/blob/main/platforms/ip32/mace-base.md) and
[mace_pci unit](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md). This is the short form for
a reader who starts at the CRIME side.

- **PCI reset.** None of the six MACE PCI registers drives the bus reset. The chip has a `PCIRst_N` output pin and no
  register or bit that asserts it on demand, and the IRIX 6.5.7 PCI driver's reset hook for this chip simply reports
  failure. The only reset path is the machine's cold reset, which is the **inferred** way RST# is asserted. What a PCI
  reset clears inside the bridge (error latches, read buffers, configuration state) is **unknown**, and so are the
  `PCIRst_N` timing and whether the pin follows the chip's `SysReset` input; no shipped software or published source depends on them. A
  MACE hardware description (its reset chapter or pin timing table) would settle them.
- **Device numbers and interrupts.** The bridge has five device positions, numbered 1 to 5. Their INTA lines reach CRIME
  interrupt-status bits 8 to 12 in that order; the IRIX 6.5.7 kernel's table agrees. Devices 3, 4 and 5 also route INTB
  to INTD onto bits 13 to 15 in a rotated order (device 3: INTB 13, INTC 14, INTD 15; device 4: INTB 15, INTC 13,
  INTD 14; device 5: INTB 14, INTC 15, INTD 13). Devices 1 and 2 (the two SCSI controllers) use INTA only. A PCI error
  condition reaches CRIME bit 7. Chip wiring is **established** ([mace spec] printed page 179); the device numbering is
  **software expectation** (the IRIX table plus the public Linux and OpenBSD drivers).
- **Slots.** The stock O2 board has one expansion slot, device 3, the option-board connector. Devices 4 and 5 are the
  chip's other two slot positions; no slot is fitted there (**inferred** from the guides and driver comments). The IRIX
  table carries entries for devices 4 and 5 with a comment limiting them to a different machine, so it gives no sign of
  a fitted O2 slot.
- **PCI address bit 30.** A PCI address below `0x40000000` is byte-swapped on its way to memory (the "swap" view);
  `0x40000000` to `0x7fffffff` is the native view; `0x80000000` and up is PCI-to-PCI. The IRIX driver chooses between
  the views by setting or clearing bit 30 of the bus address, with a native-view flag that leaves it set. A 64-bit
  write of `0x0807060504030201` through the swap view reaches memory as `0x0102030405060708` (**established**, the O2
  driver guide). The per-byte rule for the native view and for partial byte enables is **unknown**; no shipped software or published source depends on
  it. The MACE specification's byte-lane table for the swap and native views, if a later revision has one, would
  settle it.
