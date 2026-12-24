<!-- cakeunbake:generated, do not edit by hand -->

[Prev](pad.md) | [Up](../Home.md) | [Next](particle_layout.md)

# pad_layout

Source: `include/pad_layout.h`

## Data

### struct PadGameParms

```c
struct PadGameParms
```

View of the match parameters giving the game mode.

Behavior:

- Overlays curgameparms; read only.

### struct PadPlayer

```c
struct PadPlayer
```

View of the current player's position and view direction.

Behavior:

- generatepad reads it to create a pad where the player stands.

### struct PadPreload

```c
struct PadPreload
```

Preloaded file entry giving a pad file's data.

Behavior:

- Returned by preloadGetFile; the preload system owns the entry and data.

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

- Uses: none
- Used By: [include/pad](pad.md), [src/pad/pad](../src/pad/pad.md)
- Related Blobs: none
