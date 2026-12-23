<!-- cakeunbake:generated, do not edit by hand -->

[Prev](mm_objs.md) | [Up](../../Home.md) | [Next](mmfile.md)

# mm_tiles

Source: `src/mapmaker/mm_tiles.c`

## Data

### struct TileDoor

```c
struct TileDoor
```

No docblock yet.

### struct Tile

```c
struct Tile
```

No docblock yet.

## Functions

### mmResetTiles

```c
void mmResetTiles(void);
```

Allocates the tile arena and clears it, then rewinds the arena position. Called before tiles are built.

### mmClearTiles

```c
void mmClearTiles(void);
```

Clears the tile pointer table and sets the tile count to zero.

### mmAllocTile

```c
Tile *mmAllocTile(int w, int h, int d);
```

Carves a tile out of the arena and points its level rows at the cell data that follows the header. The size is rounded up to a multiple of four.

Parameters:

- `w`: Width in cells.
- `h`: Height in cells.
- `d`: Number of levels.

Returns: The new tile inside the arena.

### mmMakeTileRotations

```c
void mmMakeTileRotations(Tile *t);
```

Builds the three quarter turn rotations of a tile and chains them through the rot field. Cell wall bits, door positions and door directions are rotated to match.

Parameters:

- `t`: Unrotated source tile. Its rot field becomes the first rotation.

### mmLoadTiles

```c
void mmLoadTiles(void);
```

Registers the 21 built in tiles of the tile set, fixes up their level row pointers and builds their rotations.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
