<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../propsetup/propsetup.md) | [Up](../../Home.md) | [Next](sound.md)

# music

Source: `src/sound/music.c`

## Data

None.

## Functions

### musicOpen

```c
static void musicOpen(int tune);
```

Opens the disc music file of a tune on the stream server.

Behavior:

- For a non-zero tune, writes `cdrom0:\MUSIC\<tune+1000>.MSC;1` to streamFilename, sends stream command 0x8020 with it and marks the stream open. Tune 0 does nothing.

Parameters:

- `tune`: tune number; 0 means no music

### musicClose

```c
static void musicClose(void);
```

Closes the music stream and forgets the current tune.

Behavior:

- Sends stream command 48 only when a stream is marked open, clears the open mark, and always sets tunenum to 0.

### musicGetState

```c
static int musicGetState(void);
```

Reports the recorded playback state of the music.

Behavior:

- Reads the local state without asking the stream server.

Returns: 0 when stopped or never started, 1 when paused, 2 after a start or resume

### musicStart

```c
static void musicStart(void);
```

Starts the music stream, resuming it if it was paused.

Behavior:

- Sends stream command 0x8060 when the state is paused (1) and 0x8050 otherwise, then records state 2.

### musicStop

```c
static void musicStop(void);
```

Pauses the music stream if the server reports it as playing.

Behavior:

- Queries status with command 0x80e0; only on status 0x5000 it sends command 0x8070 and records state 1. The tune and the stream stay open.

### musicPrintState

```c
void musicPrintState(void);
```

Empty retail stub of a music state printout.

Behavior:

- Does nothing and has no side effects.

### musicDefinitelyStopped

```c
int musicDefinitelyStopped(void);
```

Asks the stream server whether the music has fully stopped.

Behavior:

- Sends status command 0x80e0 over RPC; changes no local state.

Returns: 1 when the server status is 0, else 0

### musicStopClose

```c
static void musicStopClose(void);
```

Stops playback and marks the music stream as closed.

Behavior:

- When status command 0x80e0 returns 0x5000, sends command 0x80f0 and records state 0. Always clears the open mark and tunenum.

Note: The close command 48 that musicClose sends is not sent here.

### musicSetVol

```c
void musicSetVol(int vol, int immediate);
```

Sends one music volume level to both channels.

Behavior:

- Packs `vol` into both halves of one word and sends it with stream command 192 when `immediate` is non-zero, else command 176.

Parameters:

- `vol`: volume of one channel; MUST fit 16 bits. An already packed pair of equal halves yields the same word.
- `immediate`: selects command 192 (non-zero) or 176 (zero)

### musicSetFrontEndVolume

```c
void musicSetFrontEndVolume(void);
```

Applies the music volume chosen in the options.

Behavior:

- Scales gv_musicvolume by 0x3fff/16, uses 0 when gv_playmusic is off, halves the result on level 102, and sends it through musicSetVol with command 176.

### musicMake

```c
void musicMake(void);
```

Connects to the stream server and initialises it.

Behavior:

- Binds the stream RPC and, on success, sends command 0x7ff0 and then command 0x8000 with value 0x60000. A failed bind is ignored.

### musicRestart

```c
void musicRestart(void);
```

Starts the current level's tune from the beginning.

Behavior:

- Sets tunenum from lvGetTuneNum, or 0 when gv_playmusic is off. For a non-zero tune it opens the file, sends commands 128 (value 0) and 129 (value 1), applies the options volume and starts playback.

Note: A previously open stream is not closed first.

### musicReset

```c
void musicReset(void);
```

Restarts the level music as part of a reset.

Behavior:

- Calls musicRestart and has the same side effects.

### musicEnd

```c
void musicEnd(void);
```

Shuts the music down when a tune is selected.

Behavior:

- Calls musicStopClose if tunenum is non-zero, else does nothing.

### musicTick

```c
void musicTick(void);
```

Ramps the music volume toward its target, one step per call.

Behavior:

- When a tune is selected and the current level differs from the target, moves it 256 units closer without overshooting and sends it with musicSetVol in immediate mode.

Note: Both levels start at 0x3fff and nothing changes the target, so no volume is ever sent by this function.

---

## Related

- Uses: [include/front_mpg](../../include/front_mpg.md), [music_layout](../../include/music_layout.md)
- Used By: none
- Related Blobs: none
