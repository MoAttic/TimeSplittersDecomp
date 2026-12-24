<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_objs_layout.md) | [Up](../Home.md) | [Next](mm_types.md)

# mm_tiles_layout

Source: `include/mm_tiles_layout.h`

## Data

### struct DoorSlot

```c
struct DoorSlot
```

One doorway on the edge of a map editor tile, in cell coordinates.

Behavior:

- Stored inline in TileCell. mmMakeTileRotations derives the rotated doors from the source tile's, turning both position and direction.

### struct TileCell

```c
struct TileCell
```

Pointer hazard: The arena allocation is not bounds checked.

Grid description of one map editor tile: its size, per level wall cells and doorways.

Behavior:

- The 21 built in records of tileset1 are registered in the tiles table by mmLoadTiles. Their rotations are carved from the 9744 byte tilemem arena by mmAllocTile, which places the cell bytes directly after the header; nothing frees them individually.

Invariants:

- rows[i] for i from 1 to d minus 1 equals rows[i-1] plus w times h.

## Functions

None.

---

## Related

- Uses: none
- Used By: [mm_objs_layout](mm_objs_layout.md), [mm_tiles](../src/mapmaker/mm_tiles.md)
- Related Blobs: none
