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

Opens a music stream file on the disc by tune number.

Parameters:

- `tune`: Tune number, 0 for none.

Note: The file is named after the tune number plus 1000 and the stream state is marked open.

### musicClose

```c
static void musicClose(void);
```

Closes the open music stream and clears the current tune.

### musicGetState

```c
static int musicGetState(void);
```

Gets the music state flag.

Returns: 1 when the stream was paused, else 0.

### musicStart

```c
static void musicStart(void);
```

Starts or resumes the music stream.

Note: Uses a resume command when the state is paused and a start command otherwise.

### musicStop

```c
static void musicStop(void);
```

Pauses the music stream when it is playing.

### musicPrintState

```c
void musicPrintState(void);
```

Empty stub of the music state printout.

### musicDefinitelyStopped

```c
int musicDefinitelyStopped(void);
```

Asks the stream server whether the music has fully stopped.

Returns: 1 when stopped, else 0.

### musicStopClose

```c
static void musicStopClose(void);
```

Stops the music stream when playing and closes it.

### musicSetVol

```c
void musicSetVol(int vol, int immediate);
```

Sets the music volume of both channels.

Parameters:

- `vol`: Volume with the left channel in the high half and the right in the low half.
- `immediate`: Non zero to apply at once instead of fading.

### musicSetFrontEndVolume

```c
void musicSetFrontEndVolume(void);
```

Sets the music volume from the options, with the music switch able to mute it.

### musicMake

```c
void musicMake(void);
```

Connects to the stream server and sets its initial mode.

### musicRestart

```c
void musicRestart(void);
```

Chooses the tune of the level and starts it, unless music is switched off.

### musicReset

```c
void musicReset(void);
```

Resets the music, which is the same work as a restart.

### musicEnd

```c
void musicEnd(void);
```

Stops and closes the music when a tune is playing.

### musicTick

```c
void musicTick(void);
```

Fades the music volume toward its target each frame.

---

## Related

- Uses: [music_layout](../../include/music_layout.md)
- Used By: none
- Related Blobs: none
