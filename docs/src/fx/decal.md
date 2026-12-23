<!-- cakeunbake:generated, do not edit by hand -->

[Prev](credits.md) | [Up](../../Home.md) | [Next](imageproc.md)

# decal

Source: `src/fx/decal.c`

## Data

### struct DecalCreateItem

```c
struct DecalCreateItem
```

No docblock yet.

### struct DecalTex

```c
struct DecalTex
```

No docblock yet.

### struct Edge

```c
struct Edge
```

No docblock yet.

### struct DecalHit

```c
struct DecalHit
```

No docblock yet.

### struct DmaTag

```c
struct DmaTag
```

No docblock yet.

## Functions

### decalPreload

```c
void decalPreload(void);
```

Preloads the textures used by decals.

### decalRestart

```c
void decalRestart(void);
```

Restarts the decal system and clears all decal slots and draw lists.

### decalReset

```c
void decalReset(void);
```

Resets the decal system for a new level.

Note: Quirk: two build variants exist and both share this name.

### decalEnd

```c
void decalEnd(void);
```

Ends the decal system.

### decalClipToPoly

```c
int decalClipToPoly(Decal *d, float *normal, int u, int v, Point *vertices, u8 *indices, int count, Edge *edges);
```

Clips a decal to a surface polygon and stores the clipped shape.

Parameters:

- `d`: Decal being built.
- `normal`: Surface normal.
- `u`: First projection axis.
- `v`: Second projection axis.
- `vertices`: Polygon vertices.
- `indices`: Vertex indices of the polygon.
- `count`: Number of indices.
- `edges`: Polygon edge data.

Returns: Nonzero when the decal has visible area left.

### decalGetRoomFromProp

```c
int decalGetRoomFromProp(PropRoom *p);
```

Gets the room a prop sits in for decal purposes.

Parameters:

- `p`: Prop room data.

Returns: The room index.

### decalAddToDrawList

```c
void decalAddToDrawList(Decal *d, int room);
```

Links a decal into the draw list of a room.

Parameters:

- `d`: Decal to add.
- `room`: Room index.

### decalRemoveFromDrawList

```c
int decalRemoveFromDrawList(Decal *d);
```

Unlinks a decal from its room draw list.

Parameters:

- `d`: Decal to remove.

Returns: Nonzero when the decal was found and removed.

### decalAddNewDecal

```c
int decalAddNewDecal(int tex, int u, int v, float scale, int colour, DecalProp *prop, int part, int room, float *pos, float *normal, Point *vertices, u8 *indices, int count, Edge *edges);
```

Allocates a decal slot and fills it from the clipped polygon. Reuses the oldest slot when none is free.

Parameters:

- `tex`: Texture index.
- `u`: First projection axis.
- `v`: Second projection axis.
- `scale`: Decal size scale.
- `colour`: Packed colour.
- `prop`: Prop the decal sticks to, or null.
- `part`: Prop part index.
- `room`: Room index.
- `pos`: Impact position.
- `normal`: Surface normal.
- `vertices`: Surface polygon vertices.
- `indices`: Vertex indices.
- `count`: Number of indices.
- `edges`: Polygon edge data.

Returns: The decal index.

### decalNewDecalMain

```c
void decalNewDecalMain(int kind, DecalProp *prop, float *pos, float *normal);
```

Creates a decal of a kind at a hit point by finding the surface polygon under it.

Parameters:

- `kind`: Decal kind.
- `prop`: Prop that was hit, or null for world.
- `pos`: Impact position.
- `normal`: Surface normal.

### decalNewDecal

```c
void decalNewDecal(int kind, int room, DecalProp *prop, float *pos, float *normal);
```

Creates a decal of a kind in a room.

Parameters:

- `kind`: Decal kind.
- `room`: Room index.
- `prop`: Prop that was hit, or null.
- `pos`: Impact position.
- `normal`: Surface normal.

### decalGetBulletTexScaleCol

```c
void decalGetBulletTexScaleCol(int type, int *tex, float *scale, int *col);
```

Looks up texture, scale and colour for a bullet hole type.

Parameters:

- `type`: Bullet decal type.
- `tex`: Receives the texture index.
- `scale`: Receives the scale.
- `col`: Receives the packed colour.

### decalNewGlassDecal

```c
int decalNewGlassDecal(int type, int room, float *pos, float *normal, Point *vertices, int count);
```

Creates a glass crack decal.

Parameters:

- `type`: Glass decal type.
- `room`: Room index.
- `pos`: Impact position.
- `normal`: Surface normal.
- `vertices`: Pane vertices.
- `count`: Number of vertices.

Returns: The decal index.

### decalRemoveDecal

```c
void decalRemoveDecal(int idx);
```

Removes one decal by index and frees its slot.

Parameters:

- `idx`: Decal index.

Note: Quirk: two build variants exist and one returns a value.

### decalRemoveDecal

```c
int decalRemoveDecal(int idx);
```

Removes one decal by index and frees its slot.

Parameters:

- `idx`: Decal index.

Returns: Result of removing the decal from the draw list.

Note: Quirk: two build variants exist and one returns a value.

### decalRemoveDecalsFromProp

```c
void decalRemoveDecalsFromProp(void *p);
```

Removes every decal attached to a prop.

Parameters:

- `p`: Prop whose decals go.

### decalSetAlphaScale

```c
void decalSetAlphaScale(int idx, float alpha);
```

Sets how opaque a decal draws.

Parameters:

- `idx`: Decal index.
- `alpha`: Alpha scale.

### decalTick

```c
void decalTick(void);
```

Ticks all decals each frame. Fades timed decals and frees expired ones.

### decalRef

```c
static __inline__ void decalRef(void *addr, int count);
```

Keeps a block of memory referenced so the compiler does not drop or reorder it.

Parameters:

- `addr`: Address of the block.
- `count`: Number of items.

### decalDraw

```c
void decalDraw(Decal *d, float alpha);
```

Draws one decal as a textured polygon.

Parameters:

- `d`: Decal to draw.
- `alpha`: Alpha scale for the draw.

### decalGfx

```c
void decalGfx(int room);
```

Draws all decals of a room.

Parameters:

- `room`: Room index.

Note: Quirk: two build variants exist and share this name.

### decalGfxMoving

```c
void decalGfxMoving(void);
```

Draws decals attached to moving props.

Note: Quirk: two build variants exist and share this name.

---

## Related

- Uses: [decal_layout](../../include/decal_layout.md)
- Used By: none
- Related Blobs: none
