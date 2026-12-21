<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Music) | [Up](Home) | [Next](Soundtool)

# Sound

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

### struct SoundPreloadFile

```c
struct SoundPreloadFile
```

No docblock yet.

### struct SoundEntry

```c
struct SoundEntry
```

No docblock yet.

### struct SoundEffectAttr

```c
struct SoundEffectAttr
```

No docblock yet.

### struct SoundPlayer

```c
struct SoundPlayer
```

No docblock yet.

### struct SoundSlot

```c
struct SoundSlot
```

No docblock yet.

## Functions

### soundMake

```c
void soundMake(void);
```

No docblock yet.

### soundSelectBuffer

```c
void soundSelectBuffer(int idx);
```

No docblock yet.

### soundResetBuffer

```c
void soundResetBuffer(int idx);
```

No docblock yet.

### soundCreateBuffer

```c
void soundCreateBuffer(int idx, u32 start, u32 end);
```

No docblock yet.

### soundRestart

```c
void soundRestart(void);
```

No docblock yet.

### soundReset

```c
void soundReset(void);
```

No docblock yet.

### soundRestartAfter

```c
void soundRestartAfter(void);
```

No docblock yet.

### soundResetAfter

```c
void soundResetAfter(void);
```

No docblock yet.

### soundPreload

```c
void soundPreload(void);
```

No docblock yet.

### soundEnd

```c
void soundEnd(void);
```

No docblock yet.

### soundSetChannel

```c
void soundSetChannel(int core, int voice);
```

No docblock yet.

### soundBatchAdd

```c
void soundBatchAdd(u16 cmd, u16 reg, u32 val);
```

No docblock yet.

### soundBatchExec

```c
void soundBatchExec(void);
```

No docblock yet.

### soundBatchReset

```c
void soundBatchReset(void);
```

No docblock yet.

### soundCalcVol

```c
void soundCalcVol(SoundEntry *entry, float *pos, int *left, int *right, float dist, int range);
```

No docblock yet.

### announceTick

```c
void announceTick(void);
```

No docblock yet.

### soundTick

```c
void soundTick(void);
```

No docblock yet.

### soundLoad

```c
void soundLoad(int snd);
```

No docblock yet.

### soundStop

```c
void soundStop(int ch);
```

No docblock yet.

### soundDelayStop

```c
void soundDelayStop(int idx);
```

No docblock yet.

### soundStart

```c
int soundStart(int snd, float *pos);
```

No docblock yet.

### getNextChannel

```c
void getNextChannel(int *pc, int *pv);
```

No docblock yet.

### soundStartRange

```c
int soundStartRange(int snd, float *pos, int range, float dist);
```

No docblock yet.

### soundDelayStartEx

```c
int soundDelayStartEx(int snd, float *pos, int vol, int delay);
```

No docblock yet.

### soundStartLoop

```c
int soundStartLoop(int snd, float *pos);
```

No docblock yet.

### soundStartLoopRange

```c
int soundStartLoopRange(int snd, float *pos, float dist);
```

No docblock yet.

### soundSetLoopPos

```c
void soundSetLoopPos(int ch, float *pos);
```

No docblock yet.

### soundAddPreLoad

```c
void soundAddPreLoad(int snd);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
