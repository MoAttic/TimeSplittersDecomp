<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Anim) | [Up](Home) | [Next](Boss)

# Bg

Source: `src/bg/bg.c`

## Data

### struct BgGlass

```c
struct BgGlass
```

No docblock yet.

### struct BgRoom

```c
struct BgRoom
```

No docblock yet.

### struct BgLoadOb

```c
struct BgLoadOb
```

No docblock yet.

### struct BgFloorList

```c
struct BgFloorList
```

No docblock yet.

### struct BgWall

```c
struct BgWall
```

No docblock yet.

### struct BgGlassList

```c
struct BgGlassList
```

No docblock yet.

### struct BgPortal

```c
struct BgPortal
```

No docblock yet.

### struct BgTileVolume

```c
struct BgTileVolume
```

No docblock yet.

### struct BgTilePortal

```c
struct BgTilePortal
```

No docblock yet.

### struct BgVolume

```c
struct BgVolume
```

No docblock yet.

### struct BgTransformTile

```c
struct BgTransformTile
```

No docblock yet.

### struct RoomData

```c
struct RoomData
```

No docblock yet.

### struct BgTile

```c
struct BgTile
```

No docblock yet.

### struct BgRoomOb

```c
struct BgRoomOb
```

No docblock yet.

### struct BgRoomProp

```c
struct BgRoomProp
```

No docblock yet.

### struct BgRoomProps

```c
struct BgRoomProps
```

No docblock yet.

### struct BgRoomBB

```c
struct BgRoomBB
```

No docblock yet.

### struct Preload

```c
struct Preload
```

No docblock yet.

### struct BgRoomTransform

```c
struct BgRoomTransform
```

No docblock yet.

### struct BgChunk

```c
struct BgChunk
```

No docblock yet.

### struct BgInitialLight

```c
struct BgInitialLight
```

No docblock yet.

### struct BgPoint

```c
struct BgPoint
```

No docblock yet.

### struct BgTextureRef

```c
struct BgTextureRef
```

No docblock yet.

### struct BgRoomGlassState

```c
struct BgRoomGlassState
```

No docblock yet.

### struct RoomPlayer

```c
struct RoomPlayer
```

No docblock yet.

### struct BgPortalBounds

```c
struct BgPortalBounds
```

No docblock yet.

### struct BgPortalClip

```c
struct BgPortalClip
```

No docblock yet.

### struct BgPortalBackFaceState

```c
struct BgPortalBackFaceState
```

No docblock yet.

### struct BgClipVertex

```c
struct BgClipVertex
```

No docblock yet.

### struct BgClipPolygon

```c
struct BgClipPolygon
```

No docblock yet.

### struct BgPortalView

```c
struct BgPortalView
```

No docblock yet.

### struct GlassVertex

```c
struct GlassVertex
```

No docblock yet.

### struct GlassPanel

```c
struct GlassPanel
```

No docblock yet.

### struct GlassTag

```c
struct GlassTag
```

No docblock yet.

### struct GlassTexture

```c
struct GlassTexture
```

No docblock yet.

### struct GlassTextureBuffer

```c
struct GlassTextureBuffer
```

No docblock yet.

### struct BgLineVector

```c
struct BgLineVector
```

No docblock yet.

### struct BgSmashVertex

```c
struct BgSmashVertex
```

No docblock yet.

### struct BgSmashPane

```c
struct BgSmashPane
```

No docblock yet.

### struct BgSwipeProp

```c
struct BgSwipeProp
```

No docblock yet.

### struct BgMoveDamage

```c
struct BgMoveDamage
```

No docblock yet.

### struct BgMoveChr

```c
struct BgMoveChr
```

No docblock yet.

### struct BgMoveProp

```c
struct BgMoveProp
```

No docblock yet.

### struct BgMoveChrInfo

```c
struct BgMoveChrInfo
```

No docblock yet.

### struct BgGlassHit

```c
struct BgGlassHit
```

No docblock yet.

### struct GlassPaneD

```c
struct GlassPaneD
```

No docblock yet.

### struct BgGameParms

```c
struct BgGameParms
```

No docblock yet.

## Functions

### bgLoad

```c
void bgLoad(char *filename);
```

No docblock yet.

### isroomvisible

```c
int isroomvisible(int room);
```

No docblock yet.

### isRoomVisibleByAnyPlayer

```c
int isRoomVisibleByAnyPlayer(int room);
```

No docblock yet.

### bgRoomBBIntersectionNumRooms

```c
int bgRoomBBIntersectionNumRooms(float *bb);
```

No docblock yet.

### bgCalcRoomArray

```c
void bgCalcRoomArray(int *rooms, float minx, float maxx, float miny, float maxy, float minz, float maxz);
```

No docblock yet.

### bgIsAnyRoomsVisibleByPlayer

```c
int bgIsAnyRoomsVisibleByPlayer(int *rooms, int player);
```

No docblock yet.

### bgVolumeTransform

```c
void bgVolumeTransform(BgVolume *v, BgTransformTile *t, void *m);
```

No docblock yet.

### bgFloorTransform

```c
void bgFloorTransform(BgFloorList *f, void *m);
```

No docblock yet.

### bgWallTransform

```c
void bgWallTransform(BgWall *w, BgTransformTile *t, void *m);
```

No docblock yet.

### bgGlassTransform

```c
void bgGlassTransform(BgGlassList *g, void *m);
```

No docblock yet.

### bgRoombbTransform

```c
void bgRoombbTransform(float *bounds, const BgRoomTransform *tile, void *matrix);
```

No docblock yet.

### bgPortalTransform

```c
void bgPortalTransform(BgPortal *p, void *m);
```

No docblock yet.

### bgTileLoad

```c
void bgTileLoad(BgTile *input, BgTransformTile *tile, int tileset);
```

No docblock yet.

### bgTileSetRoomNums

```c
void bgTileSetRoomNums(BgTile *t);
```

No docblock yet.

### bgTileSetPortalNums

```c
void bgTileSetPortalNums(BgTile *t);
```

No docblock yet.

### bgTileSetTextureNums

```c
void bgTileSetTextureNums(BgTile *t);
```

No docblock yet.

### bgTileLoadLevel

```c
void bgTileLoadLevel(void);
```

No docblock yet.

### bgRoomInitBB

```c
void bgRoomInitBB(void);
```

No docblock yet.

### bgPortalInitBB

```c
void bgPortalInitBB(void);
```

No docblock yet.

### bgPreload

```c
void bgPreload(void);
```

No docblock yet.

### bgPreloadTextures

```c
void bgPreloadTextures(void);
```

No docblock yet.

### bgCreateRoomProps

```c
void bgCreateRoomProps(void);
```

No docblock yet.

### bgTileSetCreateRoomProps

```c
void bgTileSetCreateRoomProps(void);
```

No docblock yet.

### bgRestart

```c
void bgRestart(void);
```

No docblock yet.

### bgReset

```c
void bgReset(void);
```

No docblock yet.

### bgEnd

```c
void bgEnd(void);
```

No docblock yet.

### bgGfx

```c
void bgGfx(void);
```

No docblock yet.

### bgGetRoomsTick

```c
void bgGetRoomsTick(void);
```

No docblock yet.

### bgRoomGetLevel

```c
int bgRoomGetLevel(int room);
```

No docblock yet.

### bgRoomBBIntersection

```c
int bgRoomBBIntersection(float *bb, int *rooms, int max);
```

No docblock yet.

### bgFloorBBIntersection

```c
int bgFloorBBIntersection(float *bb, int *rooms, int max);
```

No docblock yet.

### bgFloorBBIntersectionXZ

```c
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int max);
```

No docblock yet.

### bgWallBBIntersection

```c
int bgWallBBIntersection(float *bb, int *rooms, int max);
```

No docblock yet.

### bgPortalBBIntersection

```c
int bgPortalBBIntersection(float *bb, int *rooms, int max);
```

No docblock yet.

### bgGetNeighbours

```c
int bgGetNeighbours(int room, int *neighbours, int max);
```

No docblock yet.

### bgGetFloors

```c
void *bgGetFloors(int room);
```

No docblock yet.

### bgGetWalls

```c
void *bgGetWalls(int room);
```

No docblock yet.

### bgGetGlass

```c
void *bgGetGlass(int room);
```

No docblock yet.

### bgGetVolume

```c
BgVolume *bgGetVolume(int id);
```

No docblock yet.

### bgPortalCalcInit

```c
void bgPortalCalcInit(void);
```

No docblock yet.

### bgPortalDisable

```c
void bgPortalDisable(int portal);
```

No docblock yet.

### bgPortalEnable

```c
void bgPortalEnable(int portal);
```

No docblock yet.

### bgGetPortalFromRooms

```c
int bgGetPortalFromRooms(int r1, int r2);
```

No docblock yet.

### bgPortalDisableFromRooms

```c
void bgPortalDisableFromRooms(int r1, int r2);
```

No docblock yet.

### bgPortalEnableFromRooms

```c
void bgPortalEnableFromRooms(int r1, int r2);
```

No docblock yet.

### bgPortalBackFaceTest

```c
int bgPortalBackFaceTest(int room, const float pos[3], const BgPortal *portal);
```

No docblock yet.

### bgPortalCalcBackFace

```c
void bgPortalCalcBackFace(int room);
```

No docblock yet.

### bgPortalCalcRoomDepth

```c
void bgPortalCalcRoomDepth(int room, int depth);
```

No docblock yet.

### bgRoomCalcClip

```c
void bgRoomCalcClip(int room);
```

No docblock yet.

### bgPortalCalcOutCode

```c
void bgPortalCalcOutCode(BgClipVertex *v);
```

No docblock yet.

### bgPortalPlaneClip

```c
void bgPortalPlaneClip(const BgClipPolygon *input, BgClipPolygon *output, float axisScale, float wScale, int axis, int mask);
```

No docblock yet.

### bgPortalCalcPos

```c
int bgPortalCalcPos(int room, BgPortalMatrix matrix);
```

No docblock yet.

### bgPortalTick

```c
void bgPortalTick(void);
```

No docblock yet.

### bgPortalGfx

```c
void bgPortalGfx(void);
```

No docblock yet.

### bgPortalGfxRoom

```c
void bgPortalGfxRoom(void);
```

No docblock yet.

### bgPortalRectGfx

```c
void bgPortalRectGfx(void);
```

No docblock yet.

### bgPortalRectGfxRoom

```c
void bgPortalRectGfxRoom(void);
```

No docblock yet.

### bgVolumeGfx

```c
void bgVolumeGfx(void);
```

No docblock yet.

### bgFloorGfx

```c
void bgFloorGfx(void);
```

No docblock yet.

### bgFloorGfxRoom

```c
void bgFloorGfxRoom(void);
```

No docblock yet.

### bgWallGfx

```c
void bgWallGfx(void);
```

No docblock yet.

### bgWallGfxRoom

```c
void bgWallGfxRoom(void);
```

No docblock yet.

### bgGlassGfxRoom

```c
void bgGlassGfxRoom(int room);
```

No docblock yet.

### bgPortalCrossed

```c
int bgPortalCrossed(float *from, float *dir, int room, int fromroom, int allowfar);
```

No docblock yet.

### bgLineTest

```c
int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit, float *normal, int *last, int mask, void *ignore, int *panes);
```

No docblock yet.

### bgHittestDistGlass

```c
int bgHittestDistGlass(const float origin[3], const float delta[3], float lengthSquared, const float a[3], const float b[3], const float c[3], const float d[3], float hit[3], float normal[3]);
```

No docblock yet.

### bgSmashGlass

```c
void bgSmashGlass(BgSmashPane *pane, const float position[3], const float normal[3], const float direction[3], const float tint[3], float intensity);
```

No docblock yet.

### bgGlassSwipeTestRoom

```c
void bgGlassSwipeTestRoom(int room, BgSwipeProp *prop, const float origin[3], const float middle[3], const float end[3]);
```

No docblock yet.

### bgGlassMoveTestRoom

```c
void bgGlassMoveTestRoom(int chrnum, int room, const float pos[3], const float dest[3], float height, float radius);
```

No docblock yet.

### bgGlassLineTestRoom

```c
void bgGlassLineTestRoom(int room, const float origin[3], const float delta[3], int *count);
```

No docblock yet.

### bgProcessGlasshits

```c
void bgProcessGlasshits(void *prop, int numhits, float *tint, float damage);
```

No docblock yet.

### bgAmountGlassLeft

```c
int bgAmountGlassLeft(void);
```

No docblock yet.

### bgAllGlassBroken

```c
int bgAllGlassBroken(void);
```

No docblock yet.

### bgTick

```c
void bgTick(void);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
