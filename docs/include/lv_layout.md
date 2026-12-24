<!-- cakeunbake:generated, do not edit by hand -->

[Prev](loading_layout.md) | [Up](../Home.md) | [Next](lvsetup_layout.md)

# lv_layout

Source: `include/lv_layout.h`

## Data

### struct LvPlayer

```c
struct LvPlayer
```

Player object as the level loop sees it: screen window, state, prop and view matrix.

Behavior:

- The type of currentplayer in lv.c, an overlay on the player record owned by the player system. lv.c reads it each frame to set up and draw that player's view.

### struct LvSoundPosition

```c
struct LvSoundPosition
```

World position of a looping ambient sound of a level.

Behavior:

- The level11Ambient, level21Ambient and level17Ambient objects are constants of this type; lv.c copies one to the stack and passes it to soundStartLoopRange.

## Functions

None.

---

## Related

- Uses: [credits_layout](credits_layout.md), [dmatag](dmatag.md)
- Used By: [lv](../src/lv/lv.md)
- Related Blobs: none
