<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../bg/bg.md) | [Up](../../Home.md) | [Next](marker.md)

# boss

Source: `src/boss/boss.c`

## Data

### struct BossSemaParam

```c
struct BossSemaParam
```

No docblock yet.

### struct BossChcr

```c
struct BossChcr
```

No docblock yet.

### struct BossTag

```c
struct BossTag
```

No docblock yet.

### struct BossDbInfo

```c
struct BossDbInfo
```

No docblock yet.

### struct BossParms

```c
struct BossParms
```

No docblock yet.

## Functions

### logevent

```c
void logevent(int event);
```

Counts a logged event in lognum. The event id itself is dropped.

Parameters:

- `event`: Event id passed by the caller, unused.

Note: Only built for us-1.1, where the GS thread calls it with small ids as a lockup trace.

### bossCheckParm

```c
int bossCheckParm(const char *parm);
```

Looks for a command line argument by name, case insensitively, and remembers where it was found.

Parameters:

- `parm`: Argument text to look for.

Returns: Index of the matching argument, or 0 when absent.

Note: Sets parmfound to the index or 0, so bossIsNextParm and bossGetNextParm read the value that follows.

### bossIsNextParm

```c
int bossIsNextParm(void);
```

Tells whether the argument after the last found one is a value rather than another switch.

Returns: 1 when a value follows and does not start with a dash, else 0.

### bossGetNextParm

```c
char *bossGetNextParm(void);
```

Consumes and returns the value argument after the last found switch.

Returns: The value string, or 0 when none follows.

Note: Advances parmfound, so repeated calls walk a list of values.

### bossMakeAll

```c
void bossMakeAll(void);
```

Boot time constructor chain that creates every engine subsystem in dependency order.

Note: The memory pool size differs per version, with a different buffer length for eu, us-1.1 and us-2.0.

### sjeGsSetDefDBuff

```c
void sjeGsSetDefDBuff(short psm, short w, short h, short ztest, short zpsm, short clear, int fill);
```

Sets up the default GS double buffer description and patches in the engine's fill color and tweaks.

Parameters:

- `psm`: Pixel storage format of the frame buffers.
- `w`: Frame width in pixels.
- `h`: Frame height in pixels.
- `ztest`: Z test mode.
- `zpsm`: Z buffer pixel storage format.
- `clear`: Non zero to clear the frame buffer on swap.
- `fill`: Fill color written to both clear packets.

Note: Forces a fixed value into the low 12 bits of a register word and mirrors it into the matching word of the second context.

### sjeGsSetHalfOffset

```c
void sjeGsSetHalfOffset(int buf, int dy);
```

Sets the GS half pixel drawing offset for one of the two draw buffers.

Parameters:

- `buf`: Which buffer to use, 0 or 1.
- `dy`: Vertical offset to add.

### sjeGsSwapDBuff

```c
void sjeGsSwapDBuff(int buf);
```

Swaps the double buffers on the shared display buffer description.

Parameters:

- `buf`: Index of the buffer to show.

### bossMake

```c
void bossMake(void);
```

Reboots the IOP, loads its eight modules, and creates the four frame sync semaphores and the vblank and GS interrupt handlers.

### bossDmaFromSpr

```c
void bossDmaFromSpr(unsigned int spraddr, void *addr, unsigned int size);
```

Sends a block of scratchpad memory to main memory over the SPR DMA channel.

Parameters:

- `spraddr`: Scratchpad address to read from.
- `addr`: Destination address in main memory.
- `size`: Size in bytes, a multiple of 16.

Note: The size is converted to quadwords before the transfer.

### bossTurtleCpu

```c
void bossTurtleCpu(void);
```

Empty hook left from the profiling build of the CPU thread.

### bossTurtleGs

```c
void bossTurtleGs(void);
```

Empty hook left from the profiling build of the GS thread.

### bossMainLoop

```c
void bossMainLoop(void);
```

Runs one frame of CPU side work, ticking input, sound, game state and building the display list for the GS thread.

### bossScreenDump

```c
void bossScreenDump(void);
```

Empty stub of the screen dump feature.

### cpuMain

```c
void cpuMain(void);
```

Entry point of the CPU thread, an endless loop that handles restarts, level setup and then the frame loop.

### lockupalarm

```c
void lockupalarm(int id, int time, int arg);
```

Alarm handler that wakes the GS thread when it appears stuck.

Parameters:

- `id`: Alarm id, unused.
- `time`: Elapsed time, unused.
- `arg`: Value to publish in alarm_activated.

Note: In us-1.1 it also stamps a trace marker around the semaphore signal.

### gsMain

```c
void gsMain(void);
```

Entry point of the GS thread, which waits for a finished display list and sends it to the GS.

### vblIntHandler

```c
int vblIntHandler(void);
```

Vertical blank interrupt handler that flips the frame buffer and kicks off the next GS display list when one is ready.

Returns: Handler status value for the interrupt dispatcher.

---

## Related

- Uses: [boss_layout](../../include/boss_layout.md), [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
