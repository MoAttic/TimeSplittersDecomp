<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Credits) | [Up](Home) | [Next](Imageproc)

# Decal

Source: `src/fx/decal.c`

## Data

### struct PropRoom

```c
struct PropRoom
```

No docblock yet.

### struct DecalPoly

```c
struct DecalPoly
```

No docblock yet.

### struct DecalFace

```c
struct DecalFace
```

No docblock yet.

### struct DecalRange

```c
struct DecalRange
```

No docblock yet.

### struct DecalMesh

```c
struct DecalMesh
```

No docblock yet.

### struct DecalPart

```c
struct DecalPart
```

No docblock yet.

### struct DecalCreateTarget

```c
struct DecalCreateTarget
```

No docblock yet.

### struct DecalCreateItem

```c
struct DecalCreateItem
```

No docblock yet.

### struct Decal

```c
struct Decal
```

No docblock yet.

### struct DecalTex

```c
struct DecalTex
```

No docblock yet.

### struct DecalTexName

```c
struct DecalTexName
```

No docblock yet.

### struct Edge

```c
struct Edge
```

No docblock yet.

### struct DecalProp

```c
struct DecalProp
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

No docblock yet.

### decalRestart

```c
void decalRestart(void);
```

No docblock yet.

### decalReset

```c
void decalReset(void);
```

No docblock yet.

### decalEnd

```c
void decalEnd(void);
```

No docblock yet.

### decalClipToPoly

```c
int decalClipToPoly(Decal *d, float *normal, int u, int v, Point *vertices, u8 *indices, int count, Edge *edges);
```

No docblock yet.

### decalGetRoomFromProp

```c
int decalGetRoomFromProp(PropRoom *p);
```

No docblock yet.

### decalAddToDrawList

```c
void decalAddToDrawList(Decal *d, int room);
```

No docblock yet.

### decalRemoveFromDrawList

```c
int decalRemoveFromDrawList(Decal *d);
```

No docblock yet.

### decalAddNewDecal

```c
int decalAddNewDecal(int tex, int u, int v, float scale, int colour, DecalProp *prop, int part, int room, float *pos, float *normal, Point *vertices, u8 *indices, int count, Edge *edges);
```

No docblock yet.

### decalNewDecalMain

```c
void decalNewDecalMain(int kind, DecalProp *prop, float *pos, float *normal);
```

No docblock yet.

### decalNewDecal

```c
void decalNewDecal(int kind, int room, DecalProp *prop, float *pos, float *normal);
```

No docblock yet.

### decalGetBulletTexScaleCol

```c
void decalGetBulletTexScaleCol(int type, int *tex, float *scale, int *col);
```

No docblock yet.

### decalNewGlassDecal

```c
int decalNewGlassDecal(int type, int room, float *pos, float *normal, Point *vertices, int count);
```

No docblock yet.

### decalRemoveDecal

```c
void decalRemoveDecal(int idx);
```

No docblock yet.

### decalRemoveDecal

```c
int decalRemoveDecal(int idx);
```

No docblock yet.

### decalRemoveDecalsFromProp

```c
void decalRemoveDecalsFromProp(void *p);
```

No docblock yet.

### decalSetAlphaScale

```c
void decalSetAlphaScale(int idx, float alpha);
```

No docblock yet.

### decalTick

```c
void decalTick(void);
```

No docblock yet.

### decalRef

```c
static __inline__ void decalRef(void *addr, int count);
```

No docblock yet.

### decalDraw

```c
void decalDraw(Decal *d, float alpha);
```

No docblock yet.

### decalGfx

```c
void decalGfx(int room);
```

No docblock yet.

### decalGfxMoving

```c
void decalGfxMoving(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
