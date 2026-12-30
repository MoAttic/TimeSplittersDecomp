<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../bg/bg.md) | [Up](../../Home.md) | [Next](../cam/cam.md)

# boss

Source: `src/boss/boss.c`

## Data

### struct BossSemaParam

```c
struct BossSemaParam
```

Creation parameters of a kernel semaphore.

Behavior:

- Passed to CreateSema by bossMake, which sets only the initial and maximum counts.

### struct BossChcr

```c
struct BossChcr
```

Bit fields of the control register of an EE DMA channel.

Behavior:

- Overlays the register at the start of a channel block; bossMake sets tte on the VIF1 channel.

### struct BossThread

```c
struct BossThread
```

Creation parameters of a kernel thread.

Behavior:

- Filled in by the boot code for the CPU and GS threads and passed to CreateThread.

### struct GsPacket

```c
struct GsPacket
```

Builder state of a GIF packet for the SDK sceGifPk functions.

Behavior:

- Holds four words that sceGifPkInit and the later calls maintain while the screen clear packet is built.

## Functions

### logevent

```c
void logevent(int event);
```

Counts one trace event in place of logging its id.

Behavior:

- Increments lognum. The event id is discarded.

Parameters:

- `event`: Event id chosen by the caller. Not read.

Note: Built only for us-1.1, where the CPU thread, GS thread and GS interrupt handler call it with small ids as a lockup trace.

### bossCheckParm

```c
int bossCheckParm(const char *parm);
```

Looks up a command line switch, ignoring case, and remembers its position for reading values.

Behavior:

- Compares parm with myargv[1] up to myargv[myargc - 1] using strcasecmp and stops at the first match. Sets parmfound to the matching index, or to 0 when none matches.

Parameters:

- `parm`: Switch text to look for. MUST be a NUL terminated string.

Returns: Index of the first matching argument, or 0 when absent.

### bossIsNextParm

```c
int bossIsNextParm(void);
```

Tells whether a value argument follows the last switch found.

Behavior:

- Reads parmfound, myargc and myargv. Changes nothing.

Returns: 1 when parmfound is above 0 and the argument after it exists and does not start with a dash, else 0.

### bossGetNextParm

```c
char *bossGetNextParm(void);
```

Pointer hazard: The caller MUST check bossIsNextParm or the result before it dereferences the string.

Consumes the next value argument of the last switch found.

Behavior:

- When bossIsNextParm holds, increments parmfound and returns that argument, so repeated calls walk a list of values. Otherwise changes nothing.

Returns: The argument string, or 0 when no value follows.

### bossMakeAll

```c
void bossMakeAll(void);
```

Creates every engine subsystem once at boot, in dependency order.

Behavior:

- Calls bossMake, trigMake, memMake over membuffer, then the make functions of packfile, profile, window, joy, sound, music, mcard, mcseq, ilink, cheats, signon, frontmpg and mapmaker.

Note: The size of the memory pool given to memMake differs between eu, us-1.1 and us-2.0.

### sjeGsSetDefDBuff

```c
void sjeGsSetDefDBuff(short psm, short w, short h, short ztest, short zpsm, short clear, int fill);
```

Builds the shared GS double buffer description and applies the engine's display tweaks to it.

Behavior:

- Calls sceGsSetDefDBuff on db. Then sets the low 12 bits (DX) of the display register of both display environments to 676, taking the second from the first, and writes fill to the 64 bit words at byte offsets 192 and 432 of db, the dither register slot of the two draw environments.

Parameters:

- `psm`: GS pixel storage format of the frame buffers.
- `w`: Frame width in pixels.
- `h`: Frame height in pixels.
- `ztest`: Depth test mode passed to sceGsSetDefDBuff.
- `zpsm`: GS pixel storage format of the depth buffer.
- `clear`: Clear flag passed to sceGsSetDefDBuff.
- `fill`: Value stored in both dither register slots.

### sjeGsSetHalfOffset

```c
void sjeGsSetHalfOffset(int buf, int dy);
```

Sets the drawing offset of one buffer for the field about to be shown.

Behavior:

- Calls sceGsSetHalfOffset on the draw environment at db + 0x60 or db + 0x150 with center (2048, 2048).

Parameters:

- `buf`: 0 selects the first draw environment, any other value the second.
- `dy`: Half offset flag, truncated to 16 bits. The vertical blank handler passes 0 or 1.

### sjeGsSwapDBuff

```c
void sjeGsSwapDBuff(int buf);
```

Displays one buffer of the shared double buffer description.

Behavior:

- Calls sceGsSwapDBuff on db, which programs the GS with that buffer's environments.

Parameters:

- `buf`: Index of the buffer to show, 0 or 1.

### bossMake

```c
void bossMake(void);
```

Brings up the IOP, the graphics hardware and the thread synchronisation the game runs on.

Behavior:

- Initialises SIF RPC and the disc, reboots the IOP, loads eight modules, resets GS and DMA, sets dmaVif1 and dmaSpr, clears video memory, builds the double buffer, creates gsstart_sid, gsdone_sid, gsavail_sid and bufffree_sid, and installs the vertical blank and GS interrupt handlers.

Note: The reboot, sync, module load and handler install calls are retried until they succeed, so a persistent failure hangs the boot. The video mode and frame height are PAL 256 in eu and 224 lines in the US builds.

### bossDmaFromSpr

```c
void bossDmaFromSpr(unsigned int spraddr, void *addr, unsigned int size);
```

Copies a block from scratchpad to main memory over the scratchpad DMA channel without waiting.

Behavior:

- Writes the low 28 bits of spraddr to the word at offset 0x80 of the dmaSpr registers and starts sceDmaSendN to addr with size / 16 quadwords.

Parameters:

- `spraddr`: Scratchpad address to read from.
- `addr`: Destination address in main memory.
- `size`: Length in bytes. SHOULD be a multiple of 16, the remainder is not copied.

### bossTurtleCpu

```c
void bossTurtleCpu(void);
```

Placeholder for the CPU slowdown hook of the profiling build.

Behavior:

- Does nothing. bossMainLoop calls it when turtlecpu is set.

### bossTurtleGs

```c
void bossTurtleGs(void);
```

Placeholder for the GS slowdown hook of the profiling build.

Behavior:

- Does nothing. bossMainLoop calls it when turtlegs is set.

### bossRef

```c
static __inline__ void bossRef(void *next, int count);
```

Appends a DMA reference tag to the display list.

Behavior:

- Writes a ref tag at gfxtag and advances the cursor.

Parameters:

- `next`: Packet data. MUST stay valid until the DMA has read it.
- `count`: Length in quadwords.

### bossMainLoop

```c
void bossMainLoop(void);
```

Pointer hazard: The display list is written with no bounds check against its buffer.

Runs one frame of CPU work: ticks the game and builds the display list the GS thread will send.

Behavior:

- Ticks profiling, debug menu, links, rumble, memory and game state, then each local player, setting or clearing that player's bit (0x1000000 << i) in its prop flags. Writes DMA tags through gfxtag from dmalists[curcpudmabuf], clears the screen, draws each local view with its matrix and border, blanks the fourth quadrant for three players, then adds the overlays and the end tag.

Note: Changes currentplayer and the GS and VU setup of each view. us-1.1 also calls logevent and selects a different blend mode for the borders.
Note: Fakematch: paused is never set. Its test makes the compiler leave an empty instruction behind a call, and the scheduler needs that instruction to order the packet length of the view after the first tag. The place is not recovered: a resolved test that ends with memdbAlloc(48), dlSetClip, dlSetZB or dlClearFB before the view loop gives the same bytes as one that ends with lvTickAfter.

### bossScreenDump

```c
void bossScreenDump(void);
```

Placeholder for the screen dump feature.

Behavior:

- Does nothing.

### cpuMain

```c
void cpuMain(void);
```

Runs the CPU thread: loads or restarts a level, then builds frames until the level ends, forever.

Behavior:

- Restarts or resets the subsystems according to restart, then loops bossMainLoop, fills dbinfo for the built list, flips curcpudmabuf, sets cpudone and waits on bufffree_sid for the GS side and the link. When lvend is set, ends profiling and the game and starts the next level.

Note: The first 6 frames after a load stay marked busy and skip the first buffer wait, so they are not sent to the GS. us-1.1 also requests level 102 after 10 frames of level 104.

### lockupalarm

```c
void lockupalarm(int id, int time, int arg);
```

Alarm callback that releases the GS thread when a display list never signals completion.

Behavior:

- Stores arg in alarm_activated and signals gsdone_sid from interrupt context. us-1.1 also writes the trace values 1 and 2 to li5 around the signal.

Parameters:

- `id`: Alarm id. Not read.
- `time`: Alarm time. Not read.
- `arg`: Value given to SetAlarm, here the display list address. MUST be nonzero to be seen as a timeout.

### gsMain

```c
void gsMain(void);
```

Runs the GS thread: waits for a finished display list, sends it to the GS and times the frame.

Behavior:

- Loops forever on gsstart_sid. For the first two sends of a list it starts an alarm, sends dmalists[curgsdmabuf] over dmaVif1 and waits on gsdone_sid, running the depth buffer copy and test before the first. It updates gsdone, the GS frame times and ucodecycles, programs EE timers 0 and 1, and signals bufffree_sid when cpudone is set.

Note: After a DMA timeout us-1.1 spins forever. The other builds count it in numdmafail and reset DMA channel 1, VIF1, GIF and the GS status.

### vblIntHandler

```c
int vblIntHandler(void);
```

Vertical blank handler that flips the display and hands the next ready list to the GS thread.

Behavior:

- When the GS thread is idle, flips lastfrbuf, sets the field offset, swaps buffers, and signals gsstart_sid for a list that is not busy and at least 2 frames old (modulo 128), preferring the newer frame number when both are. Otherwise sets framedropcount to 30. Always calls timeTickRetrace, then runs sync and ei.

Returns: Always 1.

Note: While framedropcount counts down the field offset is held at 0. Except in us-1.1, idle also requires iPollSema on gsavail_sid to succeed.

### gsIntHandler

```c
int gsIntHandler(void);
```

GS interrupt handler that reports a display list as drawn.

Behavior:

- Writes 1 to the GS CSR register to acknowledge the signal event, signals gsdone_sid, then runs sync and ei. us-1.1 first calls logevent.

Returns: Always 1.

### checkstring

```c
void checkstring(const char *s);
```

Walks the length of a localised string. A leftover check with no result.

Behavior:

- When s is not null, takes strlen and counts it down in an empty loop. Writes nothing.

Parameters:

- `s`: NUL terminated string, or null.

Note: Built for every version except us-1.1.

### main

```c
int main(int argc, char **argv);
```

Original bug: The link switch passes bossGetNextParm to atoi unchecked, so a missing value passes null.

Pointer hazard: The bot count is not range checked against the characters array of bossgameparms.

Boots the engine, reads the command line into the game setup and starts the CPU and GS threads.

Behavior:

- Uses defaultargs when argc is below 2, runs bossMakeAll, seeds the random generator, fills bossgameparms from the level, player count, bot count, link and prop view arguments, fills both thread stacks with a marker, creates and starts cpu_tid and gs_tid, enables the VBlank and GS interrupts, then sleeps. Calls exit(0) on a player count outside 1 to 4 or an incomplete prop view.

Parameters:

- `argc`: Argument count.
- `argv`: Argument strings: level name, player count and bot count, then optional switches.

Returns: 0, only if SleepThread returns.

### clearvram

```c
void clearvram(int red, int green, int blue, int alpha);
```

Fills the whole of GS video memory with one color.

Behavior:

- Builds a GIF packet at base_ptr that sets up a 1024 x 1024 frame at address 0 and draws a sprite over it, flushes the cache, sends it on DMA channel 2 and waits for the GS path to finish.

Parameters:

- `red`: Red, only the low 8 bits are used.
- `green`: Green, only the low 8 bits are used.
- `blue`: Blue, only the low 8 bits are used.
- `alpha`: Alpha, only the low 8 bits are used.

---

## Related

- Uses: [boss_layout](../../include/boss_layout.md), [player_layout](../../include/player_layout.md), [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
