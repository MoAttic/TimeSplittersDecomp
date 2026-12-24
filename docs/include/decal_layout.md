<!-- cakeunbake:generated, do not edit by hand -->

[Prev](debugmenu_layout.md) | [Up](../Home.md) | [Next](demo_layout.md)

# decal_layout

Source: `include/decal_layout.h`

## Data

### struct PropRoom

```c
struct PropRoom
```

Room view of a prop, used to choose which room's decal slots and draw list a mark on that prop belongs to.

Behavior:

- decalTick casts the hit model's owner pointer to this type and passes it to decalGetRoomFromProp. The memory belongs to the prop system; decal code only reads it. The layout lines up with the first four words of DecalProp.

### struct DecalPoly

```c
struct DecalPoly
```

One convex polygon of a model chunk that a bullet mark can be clipped against: vertex count, face normal and vertex index list.

Behavior:

- Part of the loaded model data reached through DecalFace::polys; decal code only reads it and never frees it. decalTick passes indices and count to decalAddNewDecal, and uses normal to reject neighbour polygons that do not suit the mark. Indices are relative to the first vertex of the chunk (DecalRange::start).

### struct DecalFace

```c
struct DecalFace
```

Collision record of one model chunk: its bounding box, the choice between the part's two geometry sets, and its polygons.

Behavior:

- DecalPart::faces points to an array of these that runs parallel to the chunk list of the chosen geometry set. The data belongs to the loaded model; decal code only reads it. decalTick compares min and max with the box of a clipped edge to find chunks the mark may continue onto.

### struct DecalRange

```c
struct DecalRange
```

One chunk descriptor of a model part, read by decal code for the chunk's first vertex and the end-of-list test.

Behavior:

- Elements of the arrays at DecalPart::ranges, part of the loaded model data. decalTick adds start to the mesh vertex pointer to get the base that polygon indices refer to, and walks an array until end is negative.

### struct DecalMesh

```c
struct DecalMesh
```

One of the two geometry sets of a model part, seen only for its vertex positions.

Behavior:

- Embedded twice in DecalPart. The pointed-to vertices belong to the loaded model and are only read by decal code.

### struct DecalPartHeader

```c
struct DecalPartHeader
```

Byte view of the first word of a model part record, used to fetch the index of the matrix that places the part.

Behavior:

- decal.c casts a DecalPart pointer to this type in decalNewDecalMain and decalTick. It aliases DecalPart::id and owns nothing.

### struct DecalPart

```c
struct DecalPart
```

Pointer hazard: A pointer of this type to the model header is not a part record; only its id field is meaningful.

One part record of a hit model as decal code sees it: geometry sets, chunk lists, hit mask and collision faces.

Behavior:

- Records are stored in an array that ends where the model header begins (DecalCreateTarget::parts), so the first is found by stepping back by the part count. The header itself is also accessed through this type, only to read that count from id. The data belongs to the loaded model and is read only here.

### struct DecalCreateTarget

```c
struct DecalCreateTarget
```

Pointer hazard: The pointer in a queued request is only safe while the instance lives; code that destroys a prop MUST call decalRemoveDecalsFromProp.

The model instance that a bullet hit, as recorded by the last line test, with what is needed to mark it.

Behavior:

- obGetLastHitInst returns the instance; decal code holds it in the pending queue (DecalCreateItem::target) and never allocates or frees it. decalRemoveDecalsFromProp clears queued entries whose prop is going away. DecalProp::model uses the same type to reach the part matrices at draw time.

### struct Decal

```c
struct Decal
```

Pointer hazard: A slot index is not a stable handle: the ring overwrites old slots, while bg.c keeps indices for glass panes and later fades or removes whatever then occupies them.

One slot of the bullet mark pool: a clipped textured polygon on the world or on a prop. The field set differs between US 1.1 and the other builds.

Behavior:

- decalReset allocates the pool s_Decals with memAlloc (500 slots on US 1.1; 500, 400, 265 or 200 by player count elsewhere) and decalEnd drops the pointer. Slots are grouped by 8 rooms and each group is reused as a ring by decalAddNewDecal. A slot is free when room is -1. Outside US 1.1, used slots are also linked into one draw list per room.

Invariants:

- count is at least 3 for a stored mark. In the builds with next and prev, a slot is unlinked from its room list before it is reused.

### struct DecalTexName

```c
struct DecalTexName
```

Pointer hazard: The lookup result is used without a null check; the name MUST have been queued by decalPreload first.

View of a texture preload entry that exposes the texture number assigned to a named decal texture.

Behavior:

- decalRestart casts the result of preloadGetTexName to this type and copies tex into s_DecalTextures. The entry belongs to the preload list.

### struct DecalProp

```c
struct DecalProp
```

Pointer hazard: Marks keep a pointer to the prop; its owner MUST call decalRemoveDecalsFromProp before the prop is freed or reused.

Prop object fields that decal code reads to accept a hit, convert it into prop space and draw marks that follow the prop.

Behavior:

- An overlay on the prop system's object: bgLineTest hits and Decal::prop are cast to it. Decal code never writes, allocates or frees it.

### struct DecalCreateItem

```c
struct DecalCreateItem
```

A queued request to create a bullet mark on a model, captured at impact time and processed on a later tick.

Behavior:

- s_DecalCreateList is a ring of 15 entries. decalNewDecalMain fills the entry at the write index and commits it only if the background line test succeeds; decalTick consumes one entry per call. A null target cancels an entry.

Note: When the ring is full the oldest request is dropped before the new one is confirmed, so a rejected hit can still discard a pending mark.

### struct DecalTex

```c
struct DecalTex
```

Table entry for one of the twelve bullet mark textures: file name, loaded texture number and base size.

Behavior:

- s_DecalTextures is static data. decalPreload queues each name and decalRestart fills in id. Indices 0 to 4 serve ordinary bullet hits, 5 to 9 glass cracks, and 10 and 11 the coloured marks of the cheat in decalGetBulletTexScaleCol.

### struct Edge

```c
struct Edge
```

A polygon edge that cut a mark while it was clipped, recorded so the mark can be continued on the adjacent surface.

Behavior:

- decalTick provides an array of 8 on its stack; decalClipToPoly fills it, at most one entry per polygon edge, and ends a shorter list with from equal to -1.

### struct DecalHit

```c
struct DecalHit
```

One surface polygon that the mark being built has to be drawn on, with the projection point and normal to use for it.

Behavior:

- decalTick keeps up to 10 on its stack as a work list: the first is the polygon that was hit and the rest are neighbours found across clipped edges. The list also prevents a polygon from being marked twice.

### struct DecalPlayer

```c
struct DecalPlayer
```

Player object fields that mark drawing needs: the camera position and the world to clip matrix.

Behavior:

- The type of currentplayer inside decal.c, an overlay on the player record owned by the player system. Read only, by decalDraw.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md)
- Used By: [decal](../src/fx/decal.md)
- Related Blobs: none
