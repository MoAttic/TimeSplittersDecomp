<!-- cakeunbake:generated, do not edit by hand -->

[Prev](credits.md) | [Up](../../Home.md) | [Next](imageproc.md)

# decal

Source: `src/fx/decal.c`

## Data

None.

## Functions

### decalPreload

```c
void decalPreload(void);
```

Preloads the textures used by decals.

Behavior:

- Queues the twelve names of s_DecalTextures for preload.

### decalRestart

```c
void decalRestart(void);
```

Frees every decal slot and empties the draw lists and the request queue.

Behavior:

- Sizes the room groups from bgNumRooms, marks all slots free and looks up the texture numbers. Outside US 1.1 the slots per group are capped at 75.

Note: decalPreload MUST have queued the textures first.

### decalReset

```c
void decalReset(void);
```

Allocates the decal pool for a new level (US 1.1).

Behavior:

- Allocates and zeroes 500 slots with memAlloc, then calls decalRestart.

### decalEnd

```c
void decalEnd(void);
```

Drops the decal pool pointer.

Behavior:

- Clears s_Decals unless a level restart is pending.

### decalClipToPoly

```c
int decalClipToPoly(Decal *d, float *normal, int u, int v, Point *vertices, u8 *indices, int count, Edge *edges);
```

Pointer hazard: The clip buffers hold 8 vertices and are not bounds checked.

Clips a decal to a surface polygon and assigns its texture coordinates.

Behavior:

- Cuts the quad by each polygon edge, keeping the inner side, writes the result into d and records the edges that cut it.

Parameters:

- `d`: Decal holding the unclipped quad; receives the clipped points, texture coordinates and count.
- `normal`: Surface normal.
- `u`: Corner index, 0 to 3, choosing the quad side that u is measured from.
- `v`: Corner index, 0 to 3, choosing the quad side that v is measured from.
- `vertices`: Vertex positions of the surface.
- `indices`: Vertex indices of the polygon.
- `count`: Number of indices.
- `edges`: Receives up to 8 cutting edges, ended by from -1 when shorter; MAY be null.

Returns: Nonzero when at least 3 vertices remain.

### decalGetRoomFromProp

```c
int decalGetRoomFromProp(Prop *p);
```

Gets the room a prop belongs to for decal purposes.

Behavior:

- Maps moving props (type 256) to the pseudo room s_MovingPropRoom.

Parameters:

- `p`: The prop.

Returns: The room index.

### decalAddToDrawList

```c
void decalAddToDrawList(Decal *d, int room);
```

Links a decal into the draw list of a room.

Behavior:

- Puts d at the head of the list and recomputes the alpha of every slot in the room group, fading those next due for reuse.

Parameters:

- `d`: Unlinked decal.
- `room`: Room index.

### decalRemoveFromDrawList

```c
int decalRemoveFromDrawList(Decal *d);
```

Unlinks a decal from its room draw list.

Behavior:

- Fixes the neighbour links or the list head and sets drawRoom to 0.

Parameters:

- `d`: Decal to remove.

Returns: Unspecified, no value is set; callers MUST NOT use it.

### decalAddNewDecal

```c
int decalAddNewDecal(int tex, int u, int v, float scale, int colour, Prop *prop, int part, int room, float *pos, float *normal, Point *vertices, u8 *indices, int count, Edge *edges);
```

Pointer hazard: With non null edges and a cut polygon, prop MUST be non null.

Fills the next slot of a room group with a new mark.

Behavior:

- Builds a square around pos, clips it to the polygon and, on success, advances the group ring. Keeps the whole square when all four corners hit the prop model.

Parameters:

- `tex`: Index into s_DecalTextures.
- `u`: Corner index, 0 to 3, that orients the u coordinate.
- `v`: Corner index, 0 to 3, that orients the v coordinate.
- `scale`: Size factor applied to the texture base size.
- `colour`: Packed 24 bit tint.
- `prop`: Prop the mark sticks to, or null. A type 2 prop is not stored.
- `part`: Prop part matrix index; stored only with a prop.
- `room`: Room index.
- `pos`: Impact position.
- `normal`: Surface normal.
- `vertices`: Vertex positions of the surface.
- `indices`: Vertex indices of the polygon.
- `count`: Number of indices.
- `edges`: Receives the cutting edges; MAY be null.

Returns: The slot index, or -1 when clipping leaves no visible area.

### decalNewDecalMain

```c
void decalNewDecalMain(int kind, Prop *prop, float *pos, float *normal);
```

Queues a mark request for the prop instance hit last.

Behavior:

- Stores the hit in prop space in s_DecalCreateList and commits it only if a short background line test through pos succeeds. A full ring drops its oldest request.

Parameters:

- `kind`: Bullet decal type.
- `prop`: Prop that was hit; null and unsupported types are ignored.
- `pos`: Impact position.
- `normal`: Surface normal.

### decalProbesSurfaces

```c
static inline int decalProbesSurfaces(int kind);
```

Tells whether a bullet decal type is placed by probing around the impact.

Behavior:

- Returns 1 for types 8 to 18 and 0 for every other type.

Parameters:

- `kind`: Bullet decal type.

Returns: Nonzero when the type probes the surrounding surfaces.

### decalNewDecal

```c
void decalNewDecal(int kind, int room, Prop *prop, float *pos, float *normal);
```

Requests the marks of one bullet impact.

Behavior:

- Types 8 to 18 probe half a unit along both directions of each axis and queue a mark for each distinct surface found. Other types queue one mark on prop.

Parameters:

- `kind`: Bullet decal type.
- `room`: Room searched by the probes.
- `prop`: Prop that was hit, or null.
- `pos`: Impact position; the probing types shift it 0.01 along normal when prop is non null.
- `normal`: Surface normal.

### decalGetBulletTexScaleCol

```c
void decalGetBulletTexScaleCol(int type, int *tex, float *scale, int *col);
```

Looks up texture, scale and colour for a bullet decal type.

Behavior:

- Picks a random texture within the type range. With cheat bit 16 allowed, selected and unlocked, uses paint splat textures and a colour per type.

Parameters:

- `type`: Bullet decal type.
- `tex`: Receives the texture index.
- `scale`: Receives the size factor.
- `col`: Receives the packed colour, white without the cheat.

### decalNewGlassDecal

```c
int decalNewGlassDecal(int type, int room, float *pos, float *normal, Point *vertices, int count);
```

Creates a glass crack decal at once.

Behavior:

- Picks one of the five glass textures and calls decalAddNewDecal without a prop or edge record. The paint cheat replaces the texture and colour.

Parameters:

- `type`: Bullet decal type, used only by the cheat.
- `room`: Room index.
- `pos`: Impact position.
- `normal`: Surface normal.
- `vertices`: Pane vertices.
- `count`: Number of vertices; at most 10 are used.

Returns: The slot index, or -1.

### decalRemoveDecal

```c
void decalRemoveDecal(int idx);
```

Pointer hazard: There is no upper bound check.

Frees one decal slot (US 1.1).

Behavior:

- Marks the slot free; negative indices are ignored.

Parameters:

- `idx`: Slot index.

### decalRemoveDecal

```c
int decalRemoveDecal(int idx);
```

Frees one decal slot.

Behavior:

- Marks the slot free and unlinks it from its draw list; out of range indices are ignored.

Parameters:

- `idx`: Slot index.

Returns: Unspecified; callers MUST NOT use it.

### decalRemoveDecalsFromProp

```c
void decalRemoveDecalsFromProp(void *p);
```

Removes every decal and queued request of a prop.

Behavior:

- Frees matching slots, unlinking them outside US 1.1, and cancels queued requests that target the prop.

Parameters:

- `p`: Prop whose marks go.

### decalSetAlphaScale

```c
void decalSetAlphaScale(int idx, float alpha);
```

Sets how opaque a decal draws.

Behavior:

- Writes the opacity factor of the slot.

Parameters:

- `idx`: Slot index; not bounds checked.
- `alpha`: Opacity factor.

### decalTick

```c
void decalTick(void);
```

Original bug: On US 1.1 a cancelled request is not skipped: the read index stays on it until new requests fill the ring.

Pointer hazard: A null face record would repeat the work loop without advancing.

Builds the marks of the oldest queued request.

Behavior:

- Processes at most one request per call: marks the hit polygon, then follows clipped edges onto adjacent faces of the model, on up to 10 polygons.

### decalRef

```c
static __inline__ void decalRef(void *addr, int count);
```

Appends a DMA reference tag to the display list.

Behavior:

- Writes a ref tag at gfxtag and advances the cursor. The data MUST stay valid until the DMA has read it.

Parameters:

- `addr`: Packet data.
- `count`: Length in quadwords.

### decalDraw

```c
void decalDraw(Decal *d, float alpha);
```

Draws one decal as a textured polygon.

Behavior:

- Projects the vertices and queues a GS packet. Skips marks that are off screen, cross the depth range or have a degenerate first edge.

Parameters:

- `d`: Decal to draw.
- `alpha`: Fade factor, multiplied with the opacity of the slot.

### decalGfx

```c
void decalGfx(int room);
```

Draws the decals of a room (US 1.1).

Behavior:

- Scans the slots of the room group and fades the eleven next due for reuse.

Parameters:

- `room`: Room index.

### decalGfxMoving

```c
void decalGfxMoving(void);
```

Draws the decals on moving props (US 1.1).

Behavior:

- Scans the slots of the group of s_MovingPropRoom.

---

## Related

- Uses: [decal_layout](../../include/decal_layout.md)
- Used By: none
- Related Blobs: none
