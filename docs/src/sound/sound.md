<!-- cakeunbake:generated, do not edit by hand -->

[Prev](music.md) | [Up](../../Home.md) | [Next](soundtool.md)

# sound

Source: `src/sound/sound.c`

## Data

### struct SoundBuffer

```c
struct SoundBuffer
```

No docblock yet.

### struct SoundBatchEntry

```c
struct SoundBatchEntry
```

No docblock yet.

### struct LoopSound

```c
struct LoopSound
```

No docblock yet.

### struct DelaySound

```c
struct DelaySound
```

No docblock yet.

### struct SoundEffectAttr

```c
struct SoundEffectAttr
```

No docblock yet.

## Functions

### soundMake

```c
void soundMake(void);
```

Allocates the IOP buffers and sets up the sound hardware at boot.

Note: Exits when an IOP heap allocation fails.

### soundSelectBuffer

```c
void soundSelectBuffer(int idx);
```

Selects the sound memory buffer that later loads go into.

Parameters:

- `idx`: Buffer index.

### soundResetBuffer

```c
void soundResetBuffer(int idx);
```

Empties a sound buffer so loading starts at its beginning again.

Parameters:

- `idx`: Buffer index.

### soundCreateBuffer

```c
void soundCreateBuffer(int idx, u32 start, u32 end);
```

Defines the span of a sound buffer in sound memory and empties it.

Parameters:

- `idx`: Buffer index.
- `start`: First address of the span.
- `end`: End address of the span, exclusive.

### soundRestart

```c
void soundRestart(void);
```

Resets the delayed sound slots and voice state at the start of a level.

### soundReset

```c
void soundReset(void);
```

Lays out the sound memory buffers for the level type and clears the load state.

Note: The menu levels 101 to 105 use different buffer layouts.

### soundRestartAfter

```c
void soundRestartAfter(void);
```

Empty hook run after soundRestart.

### soundResetAfter

```c
void soundResetAfter(void);
```

Points each preloaded sound entry at its loaded data.

### soundPreload

```c
void soundPreload(void);
```

Queues the sound files a level needs.

Note: Does nothing on level 104, and loads all sounds on levels 101 to 103 and 105.

### soundEnd

```c
void soundEnd(void);
```

Silences both sound cores at the end of a level.

### soundSetChannel

```c
void soundSetChannel(int core, int voice);
```

Selects the core and voice that later batch commands address.

Parameters:

- `core`: Sound core, 0 or 1.
- `voice`: Voice number on the core.

### soundBatchAdd

```c
void soundBatchAdd(u16 cmd, u16 reg, u32 val);
```

Queues a command for the sound hardware to run in the next batch.

Parameters:

- `cmd`: Command code.
- `reg`: Register to write.
- `val`: Value to write.

Note: Silently drops the command when 200 are already queued.

### soundBatchExec

```c
void soundBatchExec(void);
```

Sends the queued commands to the IOP in one transfer.

### soundBatchReset

```c
void soundBatchReset(void);
```

Empties the command batch.

### soundCalcVol

```c
void soundCalcVol(SoundEntry *entry, float *pos, int *left, int *right, float dist, int range);
```

Computes the left and right volume of a sound from its distance to the listeners.

Parameters:

- `entry`: Sound definition being played.
- `pos`: Position of the sound.
- `left`: Receives the left volume.
- `right`: Receives the right volume.
- `dist`: Distance at which the sound fades out.
- `range`: Range selector in the sound's volume table.

### announceTick

```c
void announceTick(void);
```

Counts down and plays the next random announcer line during a match.

Note: The delay range differs for eu because of the 50 Hz frame rate.

### soundTick

```c
void soundTick(void);
```

Per frame update that runs delayed sounds, loop sounds and the command batch.

### soundLoad

```c
void soundLoad(int snd);
```

Loads one sound into sound memory unless it is already loaded.

Parameters:

- `snd`: Sound number.

### soundStop

```c
void soundStop(int ch);
```

Stops a voice by channel number.

Parameters:

- `ch`: Channel number, the core is its low bit and the voice the rest.

### soundDelayStop

```c
void soundDelayStop(int idx);
```

Cancels a delayed sound and stops its voice if it started.

Parameters:

- `idx`: Delay slot, negative for none.

### soundStart

```c
int soundStart(int snd, float *pos);
```

Starts a sound with the default range and distance.

Parameters:

- `snd`: Sound number.
- `pos`: Position of the sound, or null for a non positional sound.

Returns: Channel number used, or -1 when the sound was not started.

### getNextChannel

```c
void getNextChannel(int *pc, int *pv);
```

Hands out the next voice in rotation across the two cores.

Parameters:

- `pc`: Receives the core.
- `pv`: Receives the voice.

### soundStartRange

```c
int soundStartRange(int snd, float *pos, int range, float dist);
```

Starts a sound with a given volume range and fade distance.

Parameters:

- `snd`: Sound number.
- `pos`: Position of the sound, or null for a non positional sound.
- `range`: Range selector.
- `dist`: Distance at which the sound fades out.

Returns: Channel number used, or -1 when the sound was not started.

### soundDelayStartEx

```c
int soundDelayStartEx(int snd, float *pos, int vol, int delay);
```

Schedules a sound to start after a delay.

Parameters:

- `snd`: Sound number.
- `pos`: Position of the sound.
- `vol`: Volume.
- `delay`: Delay in frames.

Returns: Delay slot used, or -1 when all are busy.

### soundStartLoop

```c
int soundStartLoop(int snd, float *pos);
```

Starts a looping sound with the default distance.

Parameters:

- `snd`: Sound number.
- `pos`: Position of the sound.

Returns: Channel number of the loop, or 0 when none was free.

### soundStartLoopRange

```c
int soundStartLoopRange(int snd, float *pos, float dist);
```

Starts a looping sound with a given fade distance.

Parameters:

- `snd`: Sound number.
- `pos`: Position of the sound.
- `dist`: Distance at which the sound fades out.

Returns: Channel number of the loop, or 0 when six loops already run.

### soundSetLoopPos

```c
void soundSetLoopPos(int ch, float *pos);
```

Updates the position of a loop sound and marks it active this frame.

Parameters:

- `ch`: Channel number of the loop.
- `pos`: New position.

### soundAddPreLoad

```c
void soundAddPreLoad(int snd);
```

Marks a sound for preloading and queues its file.

Parameters:

- `snd`: Sound number.

---

## Related

- Uses: [sound_layout](../../include/sound_layout.md)
- Used By: none
- Related Blobs: none
