<!-- cakeunbake:generated, do not edit by hand -->

[Prev](game_layout.md) | [Up](../Home.md) | [Next](glue_layout.md)

# game_libc

Source: `include/game_libc.h`

## Data

### struct freadFILE

```c
struct freadFILE
```

The first two members of a stdio stream, the read pointer and unread count, as fread needs them.

Behavior:

- A view of a C library FILE owned by the stdio layer. fread copies from the buffer and calls __srefill to replenish it.

## Functions

None.

---

## Related

- Uses: none
- Used By: [image](../src/em/image.md), [file](../src/file/file.md), [inflate](../src/file/inflate.md), [src/front/front_mpg](../src/front/front_mpg.md), [gui](../src/front/gui.md), [mcseq](../src/front/mcseq.md), [src/game/signon](../src/game/signon.md), [joy](../src/joy/joy.md), [mm_tiles](../src/mapmaker/mm_tiles.md), [mmfile](../src/mapmaker/mmfile.md), [src/mcard/mcard](../src/mcard/mcard.md)
- Related Blobs: none
