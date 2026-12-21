<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Menu) | [Up](Home) | [Next](Ob)

# Move

Source: `src/move/move.c`

## Data

### struct RoomDef

```c
struct RoomDef
```

No docblock yet.

### struct BgRoom

```c
struct BgRoom
```

No docblock yet.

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

### struct SlideChr

```c
struct SlideChr
```

No docblock yet.

### struct MoveTag

```c
struct MoveTag
```

No docblock yet.

## Functions

### calcfloorheight

```c
float calcfloorheight(float *a, float *b, float *c, float x, float z);
```

No docblock yet.

### moveInsideFloor

```c
static inline int moveInsideFloor(Floor *f, float *pos, float z);
```

No docblock yet.

### moveFindFloorHeight

```c
float moveFindFloorHeight(Floor **floors, int mask, float *pos, Floor **pfloor);
```

No docblock yet.

### moveFindFloorRoom

```c
float moveFindFloorRoom(int room, float *pos, int *pflags, void **pprop);
```

No docblock yet.

### moveFindRoom

```c
int moveFindRoom(float *pos, float height, float rad);
```

No docblock yet.

### moveFindFloor

```c
float moveFindFloor(float *pos, int *pflags, void **pprop, float yoff, float rad);
```

No docblock yet.

### DistFromWallSq

```c
float DistFromWallSq(float *pos, float *wall, float height, float *normal, float limit);
```

No docblock yet.

### MoveTestWall

```c
void MoveTestWall(float **walls, int mask, float *bounds, float *pos, float radius, float height, float *move, float *fraction, float *normal, float *distance, float *nearest);
```

No docblock yet.

### moveTest

```c
int moveTest(int id, float *from, float *to, float height, float radius, float *out, int *room, int update);
```

No docblock yet.

### moveTestDoSlide

```c
int moveTestDoSlide(int id, float *from, float *to, int *room, int mask, float radius, float height);
```

No docblock yet.

### moveCylGfx

```c
void moveCylGfx(float x, float y, float z, float height, float radius);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
