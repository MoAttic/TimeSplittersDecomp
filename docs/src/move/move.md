<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../menu/menu.md) | [Up](../../Home.md) | [Next](../ob/ob.md)

# move

Source: `src/move/move.c`

## Data

### struct FloorVert

```c
struct FloorVert
```

No docblock yet.

### struct Floor

```c
struct Floor
```

No docblock yet.

## Functions

### calcfloorheight

```c
float calcfloorheight(float *a, float *b, float *c, float x, float z);
```

Finds the height of the plane through three points at a position.

Parameters:

- `a`: First corner.
- `b`: Second corner.
- `c`: Third corner.
- `x`: Position x.
- `z`: Position z.

Returns: The height.

### moveInsideFloor

```c
static inline int moveInsideFloor(Floor *f, float *pos, float z);
```

Tests whether a position lies inside a floor polygon.

Parameters:

- `f`: Floor polygon.
- `pos`: Position to test.
- `z`: Z of the previous vertex check, usually the position z.

Returns: Nonzero when inside.

### moveFindFloorHeight

```c
float moveFindFloorHeight(Floor **floors, int mask, float *pos, Floor **pfloor);
```

Finds the highest floor below a position among a list of floors.

Parameters:

- `floors`: Null terminated floor list.
- `mask`: Floor layer mask.
- `pos`: Position to test.
- `pfloor`: Receives the floor found.

Returns: The floor height.

### moveFindFloorRoom

```c
float moveFindFloorRoom(int room, float *pos, int *pflags, void **pprop);
```

Finds the floor height of a room at a position, including floors that props carry.

Parameters:

- `room`: Room number.
- `pos`: Position to test.
- `pflags`: Receives the floor flags.
- `pprop`: Receives the prop that carries the floor.

Returns: The floor height.

### moveFindRoom

```c
int moveFindRoom(float *pos, float height, float rad);
```

Finds the room that holds a position. Tests the rooms around the bounding box in turn.

Parameters:

- `pos`: Position to test.
- `height`: Height of the body.
- `rad`: Radius of the body.

Returns: The room number.

### moveFindFloor

```c
float moveFindFloor(float *pos, int *pflags, void **pprop, float yoff, float rad);
```

Finds the floor height under a position across the rooms it touches.

Parameters:

- `pos`: Position to test.
- `pflags`: Receives the floor flags.
- `pprop`: Receives the prop that carries the floor.
- `yoff`: Height offset of the test.
- `rad`: Radius of the body.

Returns: The floor height.

### DistFromWallSq

```c
float DistFromWallSq(float *pos, float *wall, float height, float *normal, float limit);
```

Gets the squared distance from a position to a wall segment.

Parameters:

- `pos`: Position to test.
- `wall`: Wall data.
- `height`: Height of the body.
- `normal`: Receives the wall normal.
- `limit`: Squared distance limit.

Returns: The squared distance.

### MoveTestWall

```c
void MoveTestWall(float **walls, int mask, float *bounds, float *pos, float radius, float height, float *move, float *fraction, float *normal, float *distance, float *nearest);
```

Tests a move against a list of walls and finds the nearest hit.

Parameters:

- `walls`: Null terminated wall list.
- `mask`: Wall layer mask.
- `bounds`: Bounding box of the move.
- `pos`: Start position.
- `radius`: Radius of the body.
- `height`: Height of the body.
- `move`: Move vector.
- `fraction`: Receives the hit fraction of the move.
- `normal`: Receives the wall normal.
- `distance`: Receives the squared distance.
- `nearest`: Receives the nearest point.

### moveTest

```c
int moveTest(int id, float *from, float *to, float height, float radius, float *out, int *room, int update);
```

Tests a move for a character against walls and floors and slides along what it hits.

Parameters:

- `id`: Character index.
- `from`: Start position.
- `to`: Wanted end position.
- `height`: Height of the body.
- `radius`: Radius of the body.
- `out`: Receives the final position.
- `room`: Room number, updated.
- `update`: Nonzero to write the result back to the character.

Returns: Nonzero when the move was blocked.

### moveTestDoSlide

```c
int moveTestDoSlide(int id, float *from, float *to, int *room, int mask, float radius, float height);
```

Retries a blocked move by sliding along the wall that was hit.

Parameters:

- `id`: Character index.
- `from`: Start position.
- `to`: Wanted end position, updated.
- `room`: Room number, updated.
- `mask`: Layer mask.
- `radius`: Radius of the body.
- `height`: Height of the body.

Returns: Nonzero when the character moved.

### moveCylGfx

```c
void moveCylGfx(float x, float y, float z, float height, float radius);
```

Queues a display list that draws a debug cylinder.

Parameters:

- `x`: Center x.
- `y`: Base y.
- `z`: Center z.
- `height`: Cylinder height.
- `radius`: Cylinder radius.

---

## Related

- Uses: [move_layout](../../include/move_layout.md)
- Used By: none
- Related Blobs: none
