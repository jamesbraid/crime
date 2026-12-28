# VICE bring-up, job start and completion under IRIX

This page records what the IRIX 6.5 kernel driver does to the chip: the boot probe, how a job's code and parameters are
loaded and started, how it completes and how the chip is stopped. Source: the driver object
`usr/cpu/sysgen/IP32boot/vice.o` of the product `dmedia_eoe.sw.base` on the IRIX 6.5 base foundation disc 1 (N32,
unstripped, SHA-256 `9233b1b5217a67f41f5654e18345c013ea990a5f5f21fe4ff2b1d468a0e6aa50`); addresses are offsets in its
`.text`. Everything is established from that code unless a line says otherwise. Offsets are from the chip window at
`0x17000000` and name the 8-byte register slot. The driver reads and writes a 32-bit register at slot + 4 and a 16-bit
one at slot + 6, which confirms the big-endian lane placement that [vice.md](vice.md) infers. Register and bit names
are those of [registers.md](registers.md).

## Boot probe

`vice_regs_init` (0x1b0c) runs from `viceinit` (0x0).

1. If the hardware inventory already holds a VICE entry, the driver only records the window address.
2. Otherwise it writes `4` (MSP software interrupt) to `VICE_INT_EN` and waits 10 us.
3. It writes 0 to `MSP_SW_INT` and waits 10 us.
4. It reads the CRIME interrupt status at `0x14000010`. If bit 31 is clear, there is no VICE.
5. If bit 31 is set, it writes the value read from `VICE_INT` to `VICE_INT_RESET` and adds the inventory entry with the
   word read from `VICE_ID`.

A model therefore has to latch the software-interrupt cause on any write to `MSP_SW_INT`, raise CRIME input 31 while an
enabled cause is set, and drop it when the cause is cleared. `VICE_INT_EN` is left at 4.

- `MSP_SW_INT`: established. `vice_regs_init` (vice.o, at offset 0x1b0c) stores zero here to raise the software
  interrupt that CRIME then reports, which is how it finds the chip.

### The trigger write

Established: the trigger is one 32-bit store of zero to host offset `0x1bc` (the low word of slot `0x1b8`), at 0x1be4 in
`vice_regs_init`, after the 32-bit store of 4 to `0xe014` (the low word of `VICE_INT_EN`) at 0x1bc8. So a model must set
MSP software interrupt cause (value 4) on that store whatever the value, and raise CRIME input 31 while it is enabled.
Bit 31 of the CRIME status is what the driver then reads at `0x14000010`.

Inferred: from the signal processor's side the same register is selector 23, written with `CTC1 $23`. Selector *n* is
host offset `0x100 + 8n`, so `0x1b8` is selector 23, the register map's number. The other form in the specification,
`CTC1 $31`, would address `0x1f8`, which is `BSP_OUT_BOX` and which the shipped programs read with `CFC1 $31`
([microcode.md](microcode.md#coprocessor-moves-and-register-selectors)). The host write cannot itself show which
selector the processor decodes, but a model that applies one selector formula needs no special case: no shipped program
raises this interrupt.

`viceinit` then registers `viceintr` on CRIME input 31 (`vice_intr_init`, 0x26d4). The device nodes are `vice`,
`vicedbg` and `vicedms` (major 17, minors 0, 15 and 32, from the product's install commands). The library reads the chip
ID through ioctl `0x76782000`, which returns the same `VICE_ID` word.

## Starting a job

The driver starts one queued job at a time (the routine at 0x228c). The job says which processors it uses, what to load
and where its images are in a buffer the library filled. All loading is by processor stores; no DMA is used to load.

1. Parameters: if the job has a parameter block, the driver copies it into data RAM at the offset the job gives, with
   64-bit stores. If it has a start doubleword, it then stores 8 bytes at data RAM `0x8000`.
2. Signal processor, if used:
   1. If code is to be loaded: write 0 to `MSP_CTL_STAT` (reset), then copy the program into the instruction RAM with
      32-bit stores. The destination comes from the job.
   2. Write 2 to `MSP_CTL_STAT` (release reset, not running) and read `VICE_ID` three times as a delay.
   3. Write 7 to `MSP_D_RAM` (all three banks) and the entry address to `MSP_PC`.
3. Bitstream processor, if used:
   1. Write 3 to `BSP_HALT_RESET`, delay, write 2.
   2. If code is to be loaded: copy the program to `+0x4000` with 16-bit stores. It comes from offset `0xd000` of the
      job's buffer.
   3. Write `0xf4` to `BSP_CTL_STAT`, delay, write `0xc0`, delay. The pulse resets both bit counters and the valid-bit
      count and leaves both interrupts masked.
   4. Write 0 to `BSP_CAUSE` and the entry address to `BSP_PC`.
4. If code is to be loaded and the job has tables: copy them to `+0x5000` with 32-bit stores, from offset `0xe000` of
   the job's buffer.
5. Load the job's translation buffer entries.
6. Write 0 to `VICE_INT` (a read-only register), write `0x7c` to `VICE_INT_EN` (both software causes, both processor
   exceptions and bad data; no DMA cause), and read `BSP_OUT_BOX` and `BSP_IN_BOX` to clear their new-message bits.
7. Go: write 3 to `MSP_CTL_STAT`, then 0 to `BSP_HALT_RESET`. With a debugger attached the driver signals it instead and
   leaves the go to it.
8. Arm a 100-tick timeout.

The driver skips the code and table loads when the previous job had the same program and the job asks for reuse. It
does not write `BSP_FIFO_CTL_STAT` or `VICE_CFG` in this path.

- `BSP_CTL_STAT`: established. The start routine in vice.o at offset 0x228c writes `0xf4` and then `0xc0` to reset
  both bit counters and the valid-bit count before each job that uses the bitstream processor.

## Completion and results

Any VICE interrupt while a job is current ends it (`viceintr`, 0x2754).

- The handler reads `VICE_INT` and `MSP_COUNT` and writes the `VICE_INT` value to `VICE_INT_RESET`.
- A signal processor exception is normal when `MSP_ExcpFlag` has its breakpoint bit, so a program reports completion by
  executing `BREAK`. Other flags are printed with `MSP_EPC` and `MSP_BadAddr`, and `MSP_ExcpFlag` is cleared.
- A bitstream processor interrupt is normal when `BSP_CAUSE` reads 4. Any other value is printed as a decode error.
- Unless a user holds the chip lock, the handler then runs the stop sequence below, between every two jobs. A DMA
  error cause is acknowledged again after the stop.
- It copies the 16 bytes at data RAM `0x8000` back into the job as its result, then starts the next job. Data RAM
  therefore has to survive the signal processor's reset.

## Stopping the chip

The stop routine (0x1f70), used after each job and on timeout:

1. Writes 0 to `VICE_INT_EN`.
2. Writes 0 to 128 consecutive 8-byte translation-buffer slots from `+0xf000`. The specification describes 64 entries,
   but the driver uses all 128 for jobs ([jobs.md](jobs.md#the-translation-buffer-has-128-entries-in-irixs-use)).
3. Writes 2 to `MSP_CTL_STAT` and 2 to `BSP_HALT_RESET`.
4. Unless job flag bit 12 (`0x1000`) says to leave DMA alone, runs the DMA sequence below (the helper at 0x1fec).

### Stopping and resetting the DMA channels

In order, with offsets naming the 32-bit access (slot + 4):

| Step | Access | Addresses in `.text` |
|---|---|---|
| 1 | read `DMA_STAT_CH1` (`0x18c`); if bit 0 is **clear**, write 4 (stop) to `DMA_CTL_CH1` (`0x184`) | 0x1ff8-0x2008, 0x2100 |
| 2 | read `DMA_STAT_CH2` (`0x1cc`); if bit 0 is **clear**, write 4 to `DMA_CTL_CH2` (`0x1c4`) | 0x2010-0x2018, 0x210c |
| 3 | for channel 1, if step 1 wrote stop: read `DMA_STAT` until `stat & 0xf00` is `0x100` (halted by stop) | 0x2030-0x2060 |
| 4 | the same for channel 2, if step 2 wrote stop | 0x2084-0x20b4 |
| 5 | write 8 (reset) and then 0 to `DMA_CTL_CH1`, then 8 and then 0 to `DMA_CTL_CH2`, whether or not stop was written | 0x20c4-0x20dc |

- A channel whose bit 0 is clear gets the stop. Bit 0 set means the channel has no transfer in progress, including an
  idle channel that was never started ([microcode](microcode.md#dma_stat-bit-0-before-any-start)), so the driver stops
  only a running one. A status with bit 0 clear, such as `0x31c` or `0x10`, draws a write of 4; an idle channel should
  not read `0x10`.
- Each poll reads the status at most 9 times, with one 64-bit read of CRIME `0x14000020` between reads as the delay
  and no timed wait. If the state never reads 1 the driver prints a message and goes on to the reset.
- The driver never reads `DMA_CTL` and writes it only as the whole values 4, 8 and 0, so it expects nothing of the
  descriptor-pointer bits. A model has to accept 4 written over `0x0011` on an active channel.
- Nothing separates a channel's 8 from its 0 by time. For channel 1 the two stores are adjacent instructions
  (0x20c4, 0x20c8). For channel 2 three instructions lie between them (0x20cc and 0x20dc), none of them a device
  access. These are the only reset writes in the driver.
- Unknown: the minimum time the chip needs reset held. No shipped software shows one. A model should act on a release
  however soon it follows.

The timeout handler records status `0xe000` for the job, stops the chip and raises the driver's own interrupt by setting
bit 31 of the CRIME software interrupt register (`0x14000020`), which `viceintr` clears.

## The host and microcode interface

| Direction | Channel | Meaning |
|---|---|---|
| host to MSP | data RAM, offsets chosen by each job; `0x8000` for the start doubleword | parameter blocks |
| MSP to host | `BREAK` | job finished |
| MSP to host | 16 bytes at data RAM `0x8000` | result |
| MSP to BSP | `BSP_IN_BOX` (`+0x1f0`), bit 15 set by the write | new message |
| BSP to MSP | `BSP_OUT_BOX` (`+0x1f8`), bit 15 set by the write | new message |

The last two rows are from the programs ([microcode.md](microcode.md#coprocessor-moves-and-register-selectors)): the
bitstream programs poll `0x1f0` for bit 15 before reading their parameters from data RAM.

[jobs.md](jobs.md) gives the parameter words, completely for JPEG and in part for the other converters. A model that
executes the programs does not need their meanings.
