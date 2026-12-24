<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_objs.md) | [Up](../../Home.md) | [Next](mmfile.md)

# mm_tiles

Source: `src/mapmaker/mm_tiles.c`

## Data

None.

## Functions

### mmResetTiles

```c
void mmResetTiles(void);
```

Gives the tile builder an empty arena to carve tiles from.

Behavior:

- Allocates 9744 bytes from pool 1 into tilemem, zeroes them and sets tilemem_pos to 0. MUST run before mmLoadTiles.

### mmClearTiles

```c
void mmClearTiles(void);
```

Empties the tile table ahead of registering the tile set.

Behavior:

- Zeroes the 21 pointers of tiles and sets numtiles to 0. Leaves the arena untouched.

### mmAllocTile

```c
TileCell *mmAllocTile(int w, int h, int d);
```

Pointer hazard: Nothing checks the arena size, so the tiles carved since mmResetTiles MUST fit in 9744 bytes.
Pointer hazard: rows holds 4 entries; a larger d writes past it.

Reserves arena space for one tile and lays its level rows out after the header.

Behavior:

- Advances tilemem_pos by 116 + w * h * d bytes, rounded up to a multiple of 4, and points rows[0] to rows[d - 1] at the cell data. It does not store w, h or d in the tile.

Parameters:

- `w`: width in cells
- `h`: height in cells
- `d`: number of levels, 1 to 4

Returns: the new tile inside the arena

### mmMakeTileRotations

```c
void mmMakeTileRotations(TileCell *t);
```

Builds the three other quarter turn orientations of a tile so placement can switch between them.

Behavior:

- Allocates three tiles from the arena, each turned 90 degrees from the one before: cells and their four wall bits (low nibble) are rotated, and door positions and directions follow. Chains them through rot and ends the chain with 0.

Parameters:

- `t`: unrotated source tile with w, h, d, rows and doors set; its rot field is overwritten

### mmLoadTiles

```c
void mmLoadTiles(void);
```

Makes the 21 built in tiles of tileset1 ready for placement.

Behavior:

- Stores each tileset1 entry in tiles, points its upper level rows after its first level, builds its rotations and leaves numtiles at 21. MUST run after mmResetTiles.

---

## Related

- Uses: [game_libc](../../include/game_libc.md), [mm_tiles_layout](../../include/mm_tiles_layout.md)
- Used By: none
- Related Blobs: none
