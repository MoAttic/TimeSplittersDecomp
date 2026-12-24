<!-- cakeunbake:generated, do not edit by hand -->

[Prev](music.md) | [Up](../../Home.md) | [Next](soundtool.md)

# sound

Source: `src/sound/sound.c`

## Data

### struct SoundBuffer

```c
struct SoundBuffer
```

Allocation cursor of one region of sound memory.

Behavior:

- soundbuffers holds five; soundLoad and the delayed sound loader place data at cur of the selected one.

Invariants:

- cur and rem MUST move together; soundResetBuffer restores both.

### struct SoundBatchEntry

```c
struct SoundBatchEntry
```

One queued sound driver command.

Behavior:

- soundBatchAdd fills soundbatch with these and soundBatchExec sends the array to the IOP.

### struct LoopSound

```c
struct LoopSound
```

State of one looping sound voice.

Behavior:

- soundStartLoopRange fills one of loopsounds; soundTick recomputes the volume of each positional one.

### struct DelaySound

```c
struct DelaySound
```

One sound waiting to start after a countdown.

Behavior:

- soundDelayStartEx claims one of delaysounds; soundTick advances its state until the sound plays.

Invariants:

- A slot is free only while active and delay are both 0.

### struct SoundEffectAttr

```c
struct SoundEffectAttr
```

Effect settings of one sound core, as the remote driver reads them.

Behavior:

- soundRestart fills one and passes its address to sceSdRemote for each core.

Note: soundRestart sets only mode and the two depths.

## Functions

### soundMake

```c
void soundMake(void);
```

Sets up the IOP buffers and the sound driver at boot.

Behavior:

- Initialises the IOP heap, allocates the 0x40000 byte load buffer and the 1600 byte command buffer, starts the remote sound driver and issues its initial setup calls.

Note: Calls exit(-1) when either IOP allocation fails.

### soundSelectBuffer

```c
void soundSelectBuffer(int idx);
```

Chooses the sound memory buffer that later loads fill.

Behavior:

- Sets thissoundbuf.

Parameters:

- `idx`: buffer index, 0 to 4; not range checked

### soundResetBuffer

```c
void soundResetBuffer(int idx);
```

Empties one sound memory buffer for reuse.

Behavior:

- Sets the buffer's write position to its start and its remaining space to its size. Loaded entries keep their addresses.

Parameters:

- `idx`: buffer index, 0 to 4; not range checked

### soundCreateBuffer

```c
void soundCreateBuffer(int idx, u32 start, u32 end);
```

Defines the sound memory span of a buffer and empties it.

Behavior:

- Stores the start and size of the span and resets the buffer.

Parameters:

- `idx`: buffer index, 0 to 4; not range checked
- `start`: first sound memory address of the span
- `end`: address just past the span; MUST NOT be below `start`

### soundRestart

```c
void soundRestart(void);
```

Returns the sound system to its start-of-level state.

Behavior:

- Frees all delayed and loop sound slots, clears the transfer flag, keys off and reconfigures both sound cores, queues the preload of special sounds tagged for this level and resets the announcer.

Note: The command batch and the voice rotation are not reset.

### soundReset

```c
void soundReset(void);
```

Lays out sound memory for a new level and forgets loaded sounds.

Behavior:

- Creates buffers 0 to 2 with a level 102 layout, or buffers 0 to 3 otherwise, clears every entry's sound address and preload mark, then calls soundRestart.

Note: Buffer 3 lies inside the address span of buffer 0.

### soundRestartAfter

```c
void soundRestartAfter(void);
```

Empty retail hook for work after a sound restart.

Behavior:

- Does nothing and has no side effects.

### soundResetAfter

```c
void soundResetAfter(void);
```

Pointer hazard: The preload lookup result is not checked for null.

Binds preloaded file data to the sound entries that asked for it.

Behavior:

- For each entry with preload mark 0x80 copies the file's data address and size from the preload system; zeroes both on every other entry. Then calls soundRestartAfter.

### soundPreload

```c
void soundPreload(void);
```

Loads the sounds a level needs into sound memory.

Behavior:

- Loads nothing on level 104. On levels 101 to 103 and 105 loads entries flagged 4. On other levels loads entries with none of flags 1, 2, 8 and 16, plus flag 8 entries without flag 16 whose level byte matches.

Note: Every load is immediate and blocking, into the currently selected buffer.

### soundEnd

```c
void soundEnd(void);
```

Silences both sound cores when a level ends.

Behavior:

- Issues a remote key-off for all 24 voices of each core.

### soundSetChannel

```c
void soundSetChannel(int core, int voice);
```

Forces later sound starts onto one voice.

Behavior:

- Stores the override used by soundStartRange. A negative voice restores automatic rotation.

Parameters:

- `core`: sound core, 0 or 1; -1 with `voice` -1
- `voice`: voice on that core, 0 to 23, or -1 to remove the override

Note: Callers SHOULD remove the override with (-1, -1) after their start.

### soundBatchAdd

```c
void soundBatchAdd(u16 cmd, u16 reg, u32 val);
```

Queues one sound register command for the next batch.

Behavior:

- Writes the entry to soundbatch through the uncached address mirror and advances the count.

Parameters:

- `cmd`: batch function code; 1, 2 and 3 are used in this file
- `reg`: register selector including core and voice bits
- `val`: value to write

Note: The command is silently dropped when 200 are already queued.

### soundBatchExec

```c
void soundBatchExec(void);
```

Sends the queued sound commands to the IOP for execution.

Behavior:

- When the batch is not empty, copies it to the IOP command buffer and asks the driver to process it. The count is left unchanged; callers MUST reset it with soundBatchReset.

### soundBatchReset

```c
void soundBatchReset(void);
```

Discards all queued sound commands.

Behavior:

- Sets the batch count to 0.

### soundCalcVol

```c
void soundCalcVol(SoundEntry *entry, float *pos, int *left, int *right, float dist, int range);
```

Pointer hazard: Panning divides by the horizontal distance to the sound with no zero check.

Computes a sound's stereo volume from the listeners' positions.

Behavior:

- Starts at `range` and adds the entry volume percentage of the headroom up to 8191, faded linearly over the distance to the nearest player. With one player it pans by the sound's direction in the view. Both sides are then scaled by the sound option volume (n/16).

Parameters:

- `entry`: sound definition; its rangeScale field is the volume percentage
- `pos`: world position, or null for full, centred, unfaded volume
- `left`: receives the left volume
- `right`: receives the right volume
- `dist`: distance at which the faded part reaches zero; MUST be positive when `pos` is set
- `range`: volume floor, 0 to 8191, that distance does not reduce

Note: `left` and `right` are not written when `pos` is set and no player distance is below FLT_MAX.

### announceTick

```c
void announceTick(void);
```

Original bug: A countdown that ends on exactly 0 is not re-rolled, so the next call queues a second line at once.

Plays a random level announcer line at random intervals.

Behavior:

- Counts down by updateframesi from a random 0 to 40 second delay, then on levels 10, 11, 12, 16, 18 and 27 queues a line different from the last one and records it. Other levels record -1 and play nothing.

Note: The delay uses 60 frames per second, or 50 on eu.

### soundTick

```c
void soundTick(void);
```

Original bug: A streamed sound of size 0 or less frees its slot without clearing transinprogress, blocking later transfers until soundRestart.

Pointer hazard: A streamed file that fileGetMem cannot find still starts a transfer from a null pointer.

Runs the per-frame sound update.

Behavior:

- Ticks the announcer, advances each delayed sound through waiting, on-demand transfer and start, refreshes the volume of positional loops, then sends and clears the command batch.

Note: Sounds flagged 2 or 16 are streamed into sound memory just before playing; only one transfer runs at a time.

### soundLoad

```c
void soundLoad(int snd);
```

Pointer hazard: The buffer's remaining space is not checked.

Loads one sound into the selected sound memory buffer.

Behavior:

- Returns at once if the entry already has a sound address. Otherwise reads the file through scratchbuffer, drops its 64 byte header, pads the body to 64 bytes, uploads it through the IOP, waits for the transfer and records address and size.

Parameters:

- `snd`: sound number, 0 to 1214

Note: Padding repeats the last 16 bytes; a body length that is not a multiple of 16 never terminates the loop.

### soundStop

```c
void soundStop(int ch);
```

Queues a key-off for one voice.

Behavior:

- Adds a batch command; the voice stops when the batch is next executed.

Parameters:

- `ch`: channel as returned by soundStart: core in bit 0, voice in the bits above

### soundDelayStop

```c
void soundDelayStop(int idx);
```

Original bug: A sound still counting down stays active and will play anyway.

Releases a delayed sound slot and stops its voice if started.

Behavior:

- Stops the recorded channel when one exists and clears the slot's hold flag.

Parameters:

- `idx`: slot returned by soundDelayStartEx, or negative to do nothing

### soundStart

```c
int soundStart(int snd, float *pos);
```

Plays a sound with the standard volume floor and fade distance.

Behavior:

- Calls soundStartRange with floor 1024 and distance 50.

Parameters:

- `snd`: sound number, 0 to 1214
- `pos`: world position, or null for a non-positional sound

Returns: the channel used, or -1 when the sound was not started

### getNextChannel

```c
void getNextChannel(int *pc, int *pv);
```

Hands out the next voice of the one-shot rotation.

Behavior:

- Returns the current core and voice, then advances through voices 11 to 23 of core 0 and 0 to 23 of core 1. A voice still playing is not skipped.

Parameters:

- `pc`: receives the core, 0 or 1
- `pv`: receives the voice number

### soundStartRange

```c
int soundStartRange(int snd, float *pos, int range, float dist);
```

Plays a one-shot sound with a chosen volume floor and fade distance.

Behavior:

- Refuses when sound is off, the sound was already requested this frame, or it is not loaded. Otherwise queues volume, pitch, envelope, address and key-on commands on the override or next rotation voice.

Parameters:

- `snd`: sound number, 0 to 1214; not range checked
- `pos`: world position, or null for a non-positional sound
- `range`: volume floor passed to soundCalcVol, 0 to 8191
- `dist`: fade distance passed to soundCalcVol

Returns: the channel as core | voice << 1, or -1 when refused

### soundDelayStartEx

```c
int soundDelayStartEx(int snd, float *pos, int vol, int delay);
```

Schedules a sound to start after a countdown.

Behavior:

- Claims the first of 10 slots that is inactive and not held, and copies the position. soundTick counts down and then plays it.

Parameters:

- `snd`: sound number, 0 to 1214
- `pos`: world position, copied, or null for a non-positional sound
- `vol`: countdown in ticks before the start, not a volume
- `delay`: hold flag; non-zero keeps the slot reserved after playing until soundDelayStop

Returns: the slot index, or -1 when no slot is free

### soundStartLoop

```c
int soundStartLoop(int snd, float *pos);
```

Starts a looping sound with the standard fade distance.

Behavior:

- Calls soundStartLoopRange with distance 50.

Parameters:

- `snd`: sound number, 0 to 1214
- `pos`: position of the loop, or null for a fixed non-positional loop

Returns: the loop voice 5 to 10, or 0 when all six are taken

### soundStartLoopRange

```c
int soundStartLoopRange(int snd, float *pos, float dist);
```

Starts a looping sound on one of the six reserved loop voices.

Behavior:

- Records the loop, plays the sound on the next of voices 5 to 10 of core 0 and counts it. soundTick then updates the volume of positional loops. Slots are released only by soundRestart.

Parameters:

- `snd`: sound number, 0 to 1214
- `pos`: position of the loop, or null for a fixed non-positional loop
- `dist`: fade distance used by the per-frame volume updates; the initial start uses 50

Returns: the loop voice 5 to 10, or 0 when all six are taken

### soundSetLoopPos

```c
void soundSetLoopPos(int ch, float *pos);
```

Pointer hazard: `ch` is not checked; the 0 failure value indexes outside the loop table.

Moves a looping sound to a new position.

Behavior:

- Stores the position and marks the loop positional, so soundTick recomputes its volume every frame.

Parameters:

- `ch`: non-zero value returned by soundStartLoop or soundStartLoopRange
- `pos`: new world position

### soundAddPreLoad

```c
void soundAddPreLoad(int snd);
```

Requests that a sound's file be preloaded with the level.

Behavior:

- Queues the file with the preload system and sets preload mark 0x80, which soundResetAfter consumes.

Parameters:

- `snd`: sound number, 0 to 1214; not range checked

---

## Related

- Uses: [include/front_mpg](../../include/front_mpg.md), [sound_layout](../../include/sound_layout.md)
- Used By: none
- Related Blobs: none
