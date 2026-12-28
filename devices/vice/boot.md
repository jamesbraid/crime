# VICE bring-up, job start and completion under IRIX

This page records what the IRIX 6.5 kernel driver does to the chip: the boot probe, how a job's code and parameters are
loaded and started, how it completes and how the chip is stopped. Source: the driver object
`usr/cpu/sysgen/IP32boot/vice.o` of the product `dmedia_eoe.sw.base` on the IRIX 6.5 base foundation disc 1 (N32,
unstripped, SHA-256 `9233b1b5217a67f41f5654e18345c013ea990a5f5f21fe4ff2b1d468a0e6aa50`); addresses are offsets in its
`.text`. Everything is established from that code unless a line says otherwise. Offsets are from the chip window at
`0x17000000` and name the 8-byte register slot. The driver reads and writes a 32-bit register at slot + 4 and a 16-bit
one at slot + 6, which confirms the big-endian lane placement that [vice.md](vice.md) infers. Register and bit names
are those of [registers.md](registers.md). The behaviour checklist for the unit, this page included, is on
[the VICE page](README.md#behaviour-checklist).

Also asked as: the VICE probe, how IRIX starts a VICE job, loading VICE microcode, `vice.o`, `viceinit`, `viceintr`,
the VICE job timeout and the VICE DMA reset sequence.

## Boot probe

`vice_regs_init` (0x1b0c) runs from `viceinit` (0x0). The kernel runs the same sequence earlier, from `add_cpuboard`
(established, 6.5.30 `kernel.o` 0x8168), so on a normal boot the driver finds the entry already there.

1. If the hardware inventory already holds a VICE entry, the driver only records the window address.
2. Otherwise it writes `4` (MSP software interrupt) to `VICE_INT_EN` and waits 10 us.
3. It writes 0 to `MSP_SW_INT` and waits 10 us.
4. It reads the CRIME interrupt status at `0x14000010`. If bit 31 is clear, there is no VICE.
5. If bit 31 is set, it writes the value read from `VICE_INT` to `VICE_INT_RESET` and adds the inventory entry with the
   word read from `VICE_ID`.

The probe only writes to the chip before CRIME has confirmed it: a read from the window of an O2 without VICE never
returns, because CRIME waits for the chip (established, IRIX source, the installed header `vice/vice_drv.h`). A machine
without the chip has to accept the two writes.

A model therefore has to latch the software-interrupt cause on any write to `MSP_SW_INT`, raise CRIME input 31 while an
enabled cause is set, and drop it when the cause is cleared. `VICE_INT_EN` is left at 4.

- `MSP_SW_INT` (`+0x1b8`): established. The probe stores a 32-bit zero at `+0x1bc` (0x1be4); the store's effect is to
  raise the MSP software interrupt cause, which the driver then sees as CRIME input 31 and clears through
  `VICE_INT_RESET`.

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

The driver starts one queued job at a time (the routine at 0x228c). The job carries flags, which say what to load
and run, and offsets into a buffer the library filled. All loading is by processor stores; no DMA is used to load.

| Job flag | Meaning |
|---|---|
| `0x1` | run the signal processor |
| `0x2` | run the bitstream processor |
| `0x4` | load tables |
| `0x8` | take the parameter block from the job itself instead of the buffer |
| `0x10` | code need not be reloaded |
| `0x20` | also store the first 8 bytes of the job's own parameter block at data RAM `0x8000` |
| `0x40` | report the clock counter at completion instead of the elapsed count |
| `0x1000` | do not reset the DMA channels when stopping |

1. Parameters: copy the block to data RAM at the offset the job gives, with 64-bit stores (0x25d8-0x265c). The source
   is the job (flag `0x8`) or offset `0xb000` of its buffer. Flag `0x20` then stores 8 bytes from the job's own block
   at data RAM `0x8000`.
2. Signal processor, if used (0x2308-0x23ac):
   1. If code is to be loaded: write 0 to `MSP_CTL_STAT` (reset), then copy the program into the instruction RAM with
      32-bit stores. Source offset, destination and length come from the job.
   2. Write 2 to `MSP_CTL_STAT` (release reset, not running) and read `VICE_ID` once, as a delay.
   3. Write 7 to `MSP_D_RAM` (all three banks) and the entry address to `MSP_PC`.
3. Bitstream processor, if used (0x23b8-0x24c0):
   1. Write 3 to `BSP_HALT_RESET`, read `VICE_ID` once, write 2.
   2. If code is to be loaded: copy the program to `+0x4000` with 16-bit stores, from offset `0xd000` of the job's
      buffer.
   3. Write `0xf4` to `BSP_CTL_STAT`, read `VICE_ID`, write `0xc0`, read `VICE_ID`.
   4. Write 0 to `BSP_CAUSE` (a read-only register) and the entry address to `BSP_PC`, as a 32-bit store at `+0x144`.
4. If code is to be loaded and flag `0x4` is set: copy the tables to `+0x5000` with 32-bit stores, from offset `0xe000`
   of the job's buffer.
5. Write all 128 translation-buffer slots from `+0xf000` (0x2660): each nonzero page frame number in the job's table
   becomes `(frame << 12) | 3` (valid and writable) after bit 19 of the frame is cleared, and a zero stays zero.
6. Write 0 to `VICE_INT` (a read-only register), write `0x7c` to `VICE_INT_EN` (both software causes, both processor
   exceptions and bad data; no DMA cause), and read `BSP_OUT_BOX` and `BSP_IN_BOX` to clear their new-message bits.
7. Go (0x21d0): record `MSP_COUNT`, write 3 to `MSP_CTL_STAT`, then 0 to `BSP_HALT_RESET`. A debugger that has asked
   for a start signal is signalled instead, and starts the job itself.
8. Arm a 100-tick timeout, unless a debugger is attached.

The code and table loads are skipped when the job has flag `0x10` and the same owner (job word 0) as the one before it.
The driver does not write `BSP_FIFO_CTL_STAT` or `VICE_CFG` in this path.

- `BSP_CTL_STAT` (`+0x110`): established. The driver's 16-bit stores at `+0x116` of `0xf4` (0x2444) then `0xc0` (0x2480)
  take bits 5, 4 and 2 from one to zero, which resets the output counter, the input counter and the valid-bit count,
  and leave the bit 7 and 6 interrupt masks set ([bit layout](vice.md#bitstream-processor-and-mailboxes)).

## Completion and results

A VICE interrupt while a job is current ends it (`viceintr`, 0x2754).

- The handler reads `VICE_INT` and `MSP_COUNT` and writes the `VICE_INT` value to `VICE_INT_RESET`. If `VICE_INT` reads
  zero it does nothing more. The job's status is that value, and its clock count is the `MSP_COUNT` difference since the
  go, so the counter has to run (flag `0x40` returns the raw value).
- With a debugger attached, the handler signals it and leaves the job current.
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

The timeout handler (0x215c) stops the chip and raises the driver's own interrupt by setting bit 31 of the CRIME
software interrupt register (`0x14000020`). `viceintr` clears that bit and records status `0xe000` for the job.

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

## Cold read

Last read at 5ecfa107c532 on 2026-12-28, this page against the QEMU model: 0 non-hardware gaps left.

The model is `sgi-vice` on `sgi-origami` at b9ee65669ee1. It takes every access on the driver's probe, start and stop
paths described here: the software-interrupt strobe at `+0x1bc`, the discarded writes to `VICE_INT` and `BSP_CAUSE`,
all 128 translation slots, and a DMA reset released by the next store. With `vice=off` the O2 machine accepts writes to
the window and fails reads; the probe only writes there. Its one approximation on these paths is that a cause stays hidden until
DMA transfers already under way have ended.

Left for hardware or a chip document:

- The minimum time a DMA channel needs reset held.
- Whether the one `VICE_ID` read is needed as a delay, and how long it takes.
- What a fitted part does with the writes to the read-only `VICE_INT` and `BSP_CAUSE`; the driver expects nothing of
  them.
- The reset values of `BSP_CTL_STAT` and `BSP_HALT_RESET`, where the specification contradicts itself
  ([conflicts](vice.md#conflicts-and-open-points)); the driver writes both before it uses them.
