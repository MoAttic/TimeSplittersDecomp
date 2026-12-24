<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pad.md) | [Up](../Home.md) | [Next](particle_layout.md)

# pad_layout

Source: `include/pad_layout.h`

## Data

### struct PadTile

```c
struct PadTile
```

Placement of one tile whose pads are added to the level.

Behavior:

- Passed by the tile level loader in bg.c to padAddTilePads; read only.

### struct PiWindow

```c
struct PiWindow
```

Pad module view of the drawing window.

Behavior:

- Overlays the global window; only the top left corner is read, to place debug text.

## Functions

None.

---

## Related

- Uses: [challenge_layout](challenge_layout.md), [preload_layout](preload_layout.md)
- Used By: [include/pad](pad.md), [src/pad/pad](../src/pad/pad.md)
- Related Blobs: none
