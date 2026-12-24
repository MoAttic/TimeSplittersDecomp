<!-- cakeunbake:generated, do not edit by hand -->

[Prev](sound_layout.md) | [Up](../Home.md) | [Next](soundtool_layout.md)

# soundtool

Source: `include/soundtool.h`

## Data

### struct SoundDef

```c
struct SoundDef
```

Definition of one game sound, edited by the sound tool and saved back as source text.

Behavior:

- The static sounds array holds 1215 of them. Playback code aliases the same memory as SoundEntry, reusing the last three words for load state.

Note: In the running game loopStart, loopEnd and len hold the sound memory address, the EE data address and the byte size.

## Functions

None.

---

## Related

- Uses: [soundtool_layout](soundtool_layout.md)
- Used By: [src/sound/soundtool](../src/sound/soundtool.md)
- Related Blobs: none
