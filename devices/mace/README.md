# mace

The MACE I/O ASIC register maps are in the chips repository, one unit per block under `devices/mace_*` there
(`mace_pci`, `mace_video_in`, `mace_video_out`, `mace_ethernet`, `mace_audio`, `mace_isa`, `mace_serial_dma`,
`mace_ps2`, `mace_i2c`, `mace_timer`, `mace_uart` and `mace_isa_ext`), and so is the AD1843 codec unit
(`devices/ad1843`). This repository no longer holds MACE or AD1843 registers.

Also called: MACE, the multimedia, audio and communications engine, the O2 I/O ASIC, and the O2's PCI bridge and ISA bridge chip.

The notes that went with the units (audio, Ethernet, PS/2, serial DMA, video and the board-level MACE base page) moved
with them. CRIME, MTE, RE, GBE and VICE stay here; VICE is under [devices/vice](../vice/README.md).

## PCI on the O2: answers to the questions that land here

Detail and ratings are in the chips repository's
[MACE base page](https://github.com/jamesbraid/chips/blob/main/platforms/ip32/mace-base.md) and
[mace_pci unit](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md). This is the short form for
a reader who starts at the CRIME side. "MACE 2.0 specification" below means the *MACE I/O ASIC Specification*, chip
revision 2.0, 16 July 1996 (`sgi-mace-2.0-spec` in the Library); its PDF page numbers equal the printed ones.

- **PCI reset.** None of the six MACE PCI registers drives the bus reset. The chip has a `PCIRst_N` output pin and no
  register or bit that asserts it on demand, and the IRIX PCI host provider's reset entry for this chip returns -1
  without touching the bus (**established**: the IRIX 6.5.30 IP32 object `pcimh.o`, entry `pcimh_reset` at
  `0x1d9c`, 8 bytes, a return with -1 in the delay slot, read in full). The only reset path is the machine's cold reset,
  which is the **inferred** way RST# is asserted. What a PCI reset clears inside the bridge (error latches, read buffers, configuration state) is **unknown**, and so are the
  `PCIRst_N` timing and whether the pin follows the chip's `SysReset` input; no shipped software or published source depends on them. The pin tables (MACE 2.0 specification, printed pages 188 and 194) list `PCIRst_N` as an output and `SysReset` as an input, with no timing or connection given. CRIME's cold-reset request (processor interface control bit 11) is a plausible software route to `PCIRst_N`, but the specification does not connect the two (**inferred** from pin names only; [chips platform page](https://github.com/jamesbraid/chips/blob/main/platforms/ip32/mace-base.md#pci-reset)). The connection and timing need an O2 board schematic or a later MACE errata; the cleared state is not in the specification.
- **Device numbers and interrupts.** The bridge has five device positions, numbered 1 to 5. Their INTA lines reach CRIME
  interrupt-status bits 8 to 12 in that order; the IRIX kernel's table agrees. Devices 3, 4 and 5 also route INTB
  to INTD onto bits 13 to 15 in a rotated order (device 3: INTB 13, INTC 14, INTD 15; device 4: INTB 15, INTC 13,
  INTD 14; device 5: INTB 14, INTC 15, INTD 13). Linux and NetBSD give devices 4 and 5 the other rotation. The order here is that of the chip table, the IRIX table and OpenBSD; the disagreement is unresolved ([chips platform page](https://github.com/jamesbraid/chips/blob/main/platforms/ip32/mace-base.md#interrupt-routing)). Devices 1 and 2 (the two SCSI controllers) use INTA only (**inferred**: the IRIX table gives them no INTB to INTD route, but Linux sends all four pins to the SCSI interrupt). A PCI error
  condition reaches CRIME bit 7. Chip wiring is **established** (MACE 2.0 specification, printed pages 166 and 179); the
  device numbering is **established** (the IRIX table plus the public Linux and OpenBSD drivers). Whether the
  option-board connector (device 3) carries INTB to INTD to the chip's inputs 5 to 7 is **inferred**: the chip and both
  software tables route them, but no held document shows the connector pins. An O2 motherboard schematic would settle
  it.
- **Slots.** The stock O2 board has one expansion slot, device 3, the option-board connector. Devices 4 and 5 are the
  chip's other two slot positions; no slot is fitted there (**inferred** from the guides and driver comments). The IRIX
  table carries entries for devices 4 and 5 with a comment limiting them to a different machine, so it gives no sign of
  a fitted O2 slot.
- **PCI address bit 30.** A PCI address below `0x40000000` is byte-swapped on its way to memory (the "swap" view);
  `0x40000000` to `0x7fffffff` is the native view; `0x80000000` and up is PCI-to-PCI (**established**, MACE 2.0
  specification pp. 157 and 159). The IRIX driver chooses between
  the views by setting or clearing bit 30 of the bus address, with a native-view flag that leaves it set (**established**: IRIX 6.5.30 IP32 `pcimh.o`, the routine at `0x18c4`). A 64-bit
  write of `0x0807060504030201` through the swap view reaches memory as `0x0102030405060708` (**established**, the O2
  driver guide). The per-byte rule for the native view is **inferred** from the O2 driver guide's two transfer modes: a byte at offset `p` sits at `p ^ 3`, a halfword at `p ^ 2`, and the two halves of a 64-bit value arrive swapped ([chips platform page](https://github.com/jamesbraid/chips/blob/main/platforms/ip32/mace-base.md#bus-master-memory-windows)). The placement of partial and disabled byte enables is **unknown**; no shipped software or published source depends on
  it. The MACE specification's byte-lane table for the swap and native views, if a later revision has one, would
  settle it.

- **CPU windows onto PCI memory.** The drawn aperture maps CPU `0x280000000` to `0x2ffffffff` onto PCI `0x80000000` to `0xffffffff` (CPU = PCI + `0x200000000`), and CPU `0x1a000000` to `0x1bffffff` onto PCI `0x80000000` to `0x81ffffff` (**established** as drawn, MACE 2.0 specification pp. 159 and 160). Which low span works depends on the CRIME revision, which is **unknown** for the fitted O2; one CRIME variant hangs on part of it (**established**, printed page 167). ([chips platform page](https://github.com/jamesbraid/chips/blob/main/platforms/ip32/mace-base.md#cpu-apertures-onto-pci-memory))

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) gives the role of the six MACE PCI registers; every block's register map is on the chips repository's `mace_*` unit pages, the PCI bridge's at [mace_pci](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#behaviour-checklist) |
| reset values | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (PCI reset: no register drives it; other resets unknown); the per-register values are in the [mace_pci reset values](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#reset-values) |
| bring-up sequence | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (device numbers and the single slot); the bridge's sequence is in the [mace_pci bring-up](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#bring-up-sequence), the other blocks' on their own `mace_*` pages |
| interrupts | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (INTA to INTD routing onto CRIME bits 8 to 15, errors on bit 7); full bridge detail in [mace_pci interrupts](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#interrupts) |
| DMA and descriptor formats | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (the byte-swap bit 30 views); bus-master windows in [mace_pci](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#dma-and-bus-master-windows); the audio, Ethernet, serial and video blocks' descriptors are on their own `mace_*` pages ([the block list on this page](#mace)) |
| byte order | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (PCI address bit 30 swap and native views) and [mace_pci byte order](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#byte-order) |
| error behaviour | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (a PCI error reaches CRIME bit 7) and [mace_pci error behaviour](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#error-behaviour) |
| timing and ordering | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (PCIRst_N timing is unknown there) and [mace_pci timing and ordering](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#timing-and-ordering) |
| revision differences | [mace_pci revision differences](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#revision-differences) (MACE 1.0 and 2.0, bridge revisions 0 and 1); the CRIME-side wiring answers on this page are [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) |
| software expectations | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (the IRIX table and public driver numbering) and [mace_pci software expectations](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#software-expectations) |
| pixel formats and arithmetic | The MACE video in and out blocks carry pixel data; their formats are on the chips repository's `mace_video_in` and `mace_video_out` pages, not here ([the block list on this page](#mace)) |
| algorithms | The MACE blocks' algorithms (Ethernet and serial DMA, audio rate and video capture) are on their own `mace_*` pages in the chips repository; the PCI bridge has none ([the block list on this page](#mace)) |
| errata and driver workarounds | [mace_pci errata and driver workarounds](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#errata-and-driver-workarounds); the page-side PCI notes are in [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) |
| board wiring | [PCI on the O2](#pci-on-the-o2-answers-to-the-questions-that-land-here) (slots, device numbers, interrupt wiring) and [mace_pci board wiring](https://github.com/jamesbraid/chips/blob/main/devices/mace_pci/README.md#board-wiring) |

Checklist: complete

## Cold read

Last read at 4fe25d86435e on 2026-12-24: 5 gaps fixed, 5 hardware-only, 5 model approximations listed below.

- Bus-master views: the model makes `0x40000000` the swapped view and the low 1 GiB an unswapped alias, the reverse of this page's reading.
- A 64-bit access to the `0x40000000` view splits into two word accesses and the halves are not exchanged; the chips reading has them arrive swapped (inferred).
- Bridge inputs 3 to 7 (CRIME bits 11 to 15) are absent, so device 3's INTB to INTD routes and devices 4 and 5 have no model.
- Only master abort reaches CRIME bit 7; the other PCI error interrupts are absent, where this page says a PCI error condition reaches bit 7.
- The CPU low memory window is 16 MiB, where the drawn span is 32 MiB.
