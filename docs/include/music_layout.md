<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mprec_layout.md) | [Up](../Home.md) | [Next](newlib_reent.md)

# music_layout

Source: `include/music_layout.h`

## Data

### struct MusicGameVar

```c
struct MusicGameVar
```

View of a 40-byte game variable that exposes its current value.

Behavior:

- Used for the music enable and music volume variables, which the front end owns and edits; the music code only reads them.

## Functions

None.

---

## Related

- Uses: none
- Used By: [include/front_mpg](front_mpg.md), [music](../src/sound/music.md)
- Related Blobs: none
