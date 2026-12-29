<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../menu/menu.md) | [Up](../../Home.md) | [Next](../ob/ob.md)

# move

Source: `src/move/move.c`

## Data

None.

## Functions

### calcfloorheight

```c
float calcfloorheight(float *a, float *b, float *c, float x, float z);
```

Pointer hazard: The points MUST NOT form a vertical or degenerate plane, which divides by zero.

Finds the height of the plane through three points at a horizontal position.

Behavior:

- Computes the plane normal from two edges and solves the plane for y. Changes nothing.

Parameters:

- `a`: First point as x, y, z.
- `b`: Second point as x, y, z.
- `c`: Third point as x, y, z.
- `x`: Position x.
- `z`: Position z.

Returns: The plane height at (x, z).

### moveInsideFloor

```c
static inline int moveInsideFloor(Floor *f, float *pos, float z);
```

Tests whether a position lies inside a floor polygon seen from above.

Behavior:

- Counts edge crossings in the x, z plane. Changes nothing.

Parameters:

- `f`: Floor polygon with at least one vertex.
- `pos`: Position as x, y, z. y is ignored.
- `z`: Position z, used to classify the last vertex. Callers pass pos[2].

Returns: 1 when inside, else 0.

### moveFindFloorHeight

```c
float moveFindFloorHeight(Floor **floors, int mask, float *pos, Floor **pfloor);
```

Finds the highest floor under a position among a list of floor polygons.

Behavior:

- Skips floors whose nonzero layer bits miss mask. A floor with flag 0x10 is flat at the height of its first vertex, others use the plane of their first three vertices. Keeps the highest height below pos[1] whose polygon contains the position.

Parameters:

- `floors`: Null terminated array of floor pointers.
- `mask`: Layer bits. With 0, only floors with no layer bits are tested.
- `pos`: Position as x, y, z. Only floors below pos[1] count.
- `pfloor`: Receives the chosen floor, or 0 when none. May be null.

Returns: The floor height, or the starting value when no floor is found: the word just below lastfloorheight, -FLT_MAX in the built image.

### moveFindFloorRoom

```c
float moveFindFloorRoom(int room, float *pos, int *pflags, void **pprop);
```

Finds the highest floor under a position in one room, counting floors carried by props.

Behavior:

- Tests the room's floor list with the layer bits from its room definition, then propFindFloorHeightRoom, and keeps the higher result.

Parameters:

- `room`: Room number, indexes roomprops.
- `pos`: Position as x, y, z.
- `pflags`: Receives the chosen floor polygon pointer as an int, or 0 when none. May be null.
- `pprop`: Receives the prop whose floor won, or 0 for a room floor. May be null.

Returns: The floor height, or a very low value when there is no floor.

### moveFindRoom

```c
int moveFindRoom(float *pos, float height, float rad);
```

Finds the room that holds a body standing at a position.

Behavior:

- Takes up to 20 rooms whose floor bounds overlap the body box, picks the highest floor under pos[1] + height, then walks bgPortalCrossed from that floor point toward pos until no more portals are crossed. Sets lastfloorheight to the floor height when the room is above 0.

Parameters:

- `pos`: Feet position as x, y, z.
- `height`: Height of the test point above pos.
- `rad`: Horizontal half size of the search box.

Returns: The room number, or 0 when no floor is found.

### moveFindFloor

```c
float moveFindFloor(float *pos, int *pflags, void **pprop, float yoff, float rad);
```

Finds the floor under a body across every room its box touches.

Behavior:

- Takes up to 20 rooms whose floor bounds overlap the box and keeps the highest moveFindFloorRoom result below pos[1] + yoff. Changes nothing else.

Parameters:

- `pos`: Feet position as x, y, z.
- `pflags`: Receives the floor polygon pointer as an int, or 0. May be null.
- `pprop`: Receives the prop that carries the floor, or 0. May be null.
- `yoff`: Height of the test point above pos.
- `rad`: Horizontal half size of the search box.

Returns: The floor height, or -1.0 when no floor is found.

### distFromWallSq

```c
float distFromWallSq(float *pos, float *wall, float height, float *normal, float limit);
```

Pointer hazard: A zero length wall with normal requested divides by zero.

Measures the squared horizontal distance from a position to the front of a wall segment.

Behavior:

- Projects the position on the segment from wall words 1 and 3 to words 5 and 7, clamped to its ends. Writes normal only when the result is below limit.

Parameters:

- `pos`: Position as x, y, z. y is ignored.
- `wall`: Wall record as floats.
- `height`: Not read.
- `normal`: Receives the unit wall normal as x, z. May be null.
- `limit`: Squared distance below which normal is written.

Returns: The squared distance, or FLT_MAX when the position is behind the wall.

### moveTestWall

```c
void moveTestWall(float **walls, int mask, float *bounds, float *pos, float radius, float height, float *move, float *fraction, float *normal, float *distance, float *nearest);
```

Sweeps a circular body against a wall list and reports the first hit and the closest overlap.

Behavior:

- Walls with nonzero layer bits must share one with mask. With a zero move it measures overlap with walls around the body. Otherwise it sweeps walls overlapping bounds, keeps the smallest hit fraction and tracks the closest wall within the radius. Writes only the non null outputs.

Parameters:

- `walls`: Null terminated array of wall records.
- `mask`: Layer bits.
- `bounds`: Box of the whole move as min x, y, z then max x, y, z.
- `pos`: Start position as x, y, z.
- `radius`: Body radius.
- `height`: Body height.
- `move`: Displacement as x, z.
- `fraction`: Fraction of the move before the first hit, 1.0 when none.
- `normal`: Normal x, z of the wall hit. Valid only when fraction is below 1.
- `distance`: Distance to the closest overlapping wall, or radius when none.
- `nearest`: Normal x, z of that closest wall. Valid only when distance is below radius.

Note: Quirk: in a sweep, a wall whose fraction is at most 1 but not below the best so far is not checked for overlap.

### moveTest

```c
int moveTest(int id, float *from, float *to, float height, float radius, float *out, int *room, int update);
```

Pointer hazard: With no swept hit, s_HitNormFrac receives an uninitialised stack value.

Moves a character toward a target, stopping at walls and props and settling it on the floor.

Behavior:

- Tests walls and props between from and to. Always writes to when blocked, and out when given, slid along what was hit. Sets the height from the floor, the chr's part and hit fields and s_HitNormFrac. With update set, also writes the chr's blocked, floor, room and prop and breaks glass.

Parameters:

- `id`: Index into chrinfo.
- `from`: Start position as x, y, z.
- `to`: Wanted position. Receives the stopping position.
- `height`: Body height.
- `radius`: Body radius.
- `out`: Receives the slid position, or null to stop without sliding.
- `room`: Receives the floor value moveFindFloor gives in pflags. May be null.
- `update`: Nonzero to commit the result to the character.

Returns: Bits: 1 final height set by the floor, 2 blocked, 4 swept hit, 8 overlapping an obstacle.

### moveKeepHit

```c
static inline void moveKeepHit(CnChr *chr, int hit, int part);
```

Puts back the hit and part of a character when a later movement pass cleared them.

Behavior:

- Writes hit and part into the character only when hit is nonzero and the character's hit is zero.

Parameters:

- `chr`: Character record to restore.
- `hit`: Hit flag saved after the first pass.
- `part`: Part saved with that hit.

### moveTestDoSlide

```c
int moveTestDoSlide(int id, float *from, float *to, int *room, int mask, float radius, float height);
```

Moves a character with extra sliding passes so players glide along walls and do not jitter.

Behavior:

- Calls moveTest and writes the slid result to to. Characters with id at or above lvnumplayers get one recheck. Players may get further slide passes, and a move shorter than a small threshold is undone, restoring the previous floor and room when the room was nonzero. Keeps the first test's hit and part when later passes clear them.

Parameters:

- `id`: Index into chrinfo. Ids below lvnumplayers are players.
- `from`: Start position as x, y, z.
- `to`: Wanted position. Receives the final position.
- `room`: Receives the floor value of the last test or the restored one. May be null.
- `mask`: Forwarded to moveTest as its update flag.
- `radius`: Forwarded to moveTest as the body height.
- `height`: Forwarded to moveTest as the body radius.

Returns: The moveTest bits of the last pass, with bit 1 added when a restored floor sets the height.

Note: The names radius and height are the reverse of their use: enemy callers pass 1.8 as radius and the body radius as height.

### moveCylGfx

```c
void moveCylGfx(float x, float y, float z, float height, float radius);
```

Queues a debug drawing of an upright eight sided cylinder.

Behavior:

- Allocates 784 bytes with memdbAlloc, links them into the display list through gfxtag, and writes GIF tags, 32 vertices, 32 colors and a VU program start between two dlSetClipTag calls.

Parameters:

- `x`: Center x.
- `y`: Base height.
- `z`: Center z.
- `height`: Height above the base.
- `radius`: Cylinder radius.

---

## Related

- Uses: [chr_layout](../../include/chr_layout.md), [move_layout](../../include/move_layout.md)
- Used By: none
- Related Blobs: none
