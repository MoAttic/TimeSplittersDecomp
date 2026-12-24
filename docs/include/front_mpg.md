<!-- cakeunbake:generated, do not edit by hand -->

[Prev](front_layout.md) | [Up](../Home.md) | [Next](front_mpg_layout.md)

# front_mpg

Source: `include/front_mpg.h`

## Data

### struct FrontMpgPageDef

```c
struct FrontMpgPageDef
```

Static definition of a multiplayer front end page, the 16 bytes the front end reads as a PageDef.

Behavior:

- frontPageSet queues a definition, frontTick runs tick each frame and frontGfx runs draw before the page boxes and drawAfter after them.

## Functions

None.

---

## Related

- Uses: [front_layout](front_layout.md), [front_mpg_layout](front_mpg_layout.md), [music_layout](music_layout.md)
- Used By: [src/front/front_mpg](../src/front/front_mpg.md), [music](../src/sound/music.md), [sound](../src/sound/sound.md)
- Related Blobs: none
