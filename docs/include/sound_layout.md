<!-- cakeunbake:generated, do not edit by hand -->

[Prev](signon_layout.md) | [Up](../Home.md) | [Next](soundtool.md)

# sound_layout

Source: `include/sound_layout.h`

## Data

### struct SoundEntry

```c
struct SoundEntry
```

One entry of the static sound table as playback uses it: file, envelope, pitch, volume, flags and where the sample is in sound memory.

Behavior:

- Alias of the SoundDef array sounds (1215 entries). The definition values are static data; soundReset, soundLoad and soundResetAfter maintain bufOffset, data, size and flag 0x80.

### struct SoundPlayer

```c
struct SoundPlayer
```

View of a player record with the eye position and view matrix used to attenuate and pan sounds.

Behavior:

- The global players pointer is typed this way in the sound code; records are owned by the player module.

Invariants:

- The size is 1820 bytes, the players stride.

### struct SoundSlot

```c
struct SoundSlot
```

The sound table entry as the delayed sound streaming code uses it, with the sample address held as a pointer.

Behavior:

- Another alias of the sounds array (soundslots). soundTick fills data and size on demand from the file system and records the sound memory address before playing.

## Functions

None.

---

## Related

- Uses: [preload_layout](preload_layout.md)
- Used By: [sound](../src/sound/sound.md)
- Related Blobs: none
