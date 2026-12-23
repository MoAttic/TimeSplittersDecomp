<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../anim/anim.md) | [Up](../../Home.md) | [Next](../boss/boss.md)

# bg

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

### struct BgPortal

```c
struct BgPortal
```

No docblock yet.

### struct BgTilePortal

```c
struct BgTilePortal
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

### struct BgGlassHit

```c
struct BgGlassHit
```

No docblock yet.

## Functions

### bgLoad

```c
void bgLoad(char *filename);
```

Loads a prebuilt level background file. Relocates the room, portal, floor, wall, glass and volume tables from file offsets to pointers, then allocates the per level bounding box and room tracking buffers.

Parameters:

- `filename`: Name of the preloaded background file.

Note: Quirk: the bounding box size is held in the lo register to keep the generated multiply.

### isroomvisible

```c
int isroomvisible(int room);
```

Tells whether a room has a visible screen rectangle for the current player.

Parameters:

- `room`: Room number.

Returns: 1 if the clip rectangle is on screen and not empty, otherwise 0.

### isRoomVisibleByAnyPlayer

```c
int isRoomVisibleByAnyPlayer(int room);
```

Tells whether any local player can see a room.

Parameters:

- `room`: Room number.

Returns: 1 if some player has a non empty on screen clip rectangle for the room, otherwise 0.

### bgRoomBBIntersectionNumRooms

```c
int bgRoomBBIntersectionNumRooms(float *bb);
```

Counts the rooms whose bounding boxes overlap a box.

Parameters:

- `bb`: Box as min x, y, z followed by max x, y, z.

Returns: Number of overlapping rooms.

### bgCalcRoomArray

```c
void bgCalcRoomArray(int *rooms, float minx, float maxx, float miny, float maxy, float minz, float maxz);
```

Fills a flag array marking each room whose bounding box overlaps a box.

Parameters:

- `rooms`: Output array indexed by room number minus one, set to 1 or 0.
- `minx`: Box minimum x.
- `maxx`: Box maximum x.
- `miny`: Box minimum y.
- `maxy`: Box maximum y.
- `minz`: Box minimum z.
- `maxz`: Box maximum z.

### bgIsAnyRoomsVisibleByPlayer

```c
int bgIsAnyRoomsVisibleByPlayer(int *rooms, int player);
```

Tells whether any flagged room is visible to a player.

Parameters:

- `rooms`: Flag array indexed by room number minus one.
- `player`: Player index.

Returns: 1 if a flagged room has a non empty on screen clip rectangle, otherwise 0.

### bgVolumeTransform

```c
void bgVolumeTransform(BgVolume *v, BgTransformTile *t, void *m);
```

Moves a trigger volume of a tile into level space. Transforms the position and direction and adds the tile rotation to the volume angle.

Parameters:

- `v`: Volume to transform.
- `t`: Tile placement holding the rotation index.
- `m`: Tile transform matrix.

Note: Quirk: the angle wraps by one subtraction of 360 degrees.

### bgFloorTransform

```c
void bgFloorTransform(BgFloorList *f, void *m);
```

Transforms every vertex of a floor polygon by a matrix.

Parameters:

- `f`: Floor polygon.
- `m`: Transform matrix.

### bgWallTransform

```c
void bgWallTransform(BgWall *w, BgTransformTile *t, void *m);
```

Transforms both end points of a wall and raises its heights by the tile height.

Parameters:

- `w`: Wall to transform.
- `t`: Tile placement supplying the y offset.
- `m`: Transform matrix.

### bgGlassTransform

```c
void bgGlassTransform(BgGlassList *g, void *m);
```

Transforms every vertex of a glass pane list by a matrix.

Parameters:

- `g`: Glass list.
- `m`: Transform matrix.

### bgRoombbTransform

```c
void bgRoombbTransform(float *bounds, const BgRoomTransform *tile, void *matrix);
```

Moves a room bounding box into level space for a tile. Applies the tile rotation to the x and z extents and offsets the box by the tile position.

Parameters:

- `bounds`: Box as min x, y, z followed by max x, y, z, updated in place.
- `tile`: Tile placement with position and rotation 0 to 3.
- `matrix`: Transform matrix, unused.

Note: Quirk: y is only offset, since tiles rotate about the vertical axis.

### bgPortalTransform

```c
void bgPortalTransform(BgPortal *p, void *m);
```

Transforms a portal polygon and its normal into level space.

Parameters:

- `p`: Portal to transform.
- `m`: Transform matrix.

Note: Quirk: the normal is rotated only and not translated.

### bgTileLoad

```c
void bgTileLoad(BgTile *input, BgTransformTile *tile, int tileset);
```

Loads one map maker tile into a tile record. Takes the tile object and pad data, copies the object when several copies of the tile are used, and transforms rooms, floors, walls, glass, portals and volumes into level space. Then loads textures, builds graphics data and registers the tile pads.

Parameters:

- `input`: Tile record to fill.
- `tile`: Placement with id, position, rotation, grid cell, seal and colour.
- `tileset`: Tile set number plus one, unused.

Note: Quirk: the tile object is copied only while more copies of that tile id remain to be loaded. The register pins and empty asm statements keep the generated code order.

### bgTileSetRoomNums

```c
void bgTileSetRoomNums(BgTile *t);
```

Rebases a tile's room numbers to level wide numbers. Adjusts portal rooms and volume rooms by the room base, registers each room object as a prop object and stores the room seal.

Parameters:

- `t`: Tile record with roombase set.

### bgTileSetPortalNums

```c
void bgTileSetPortalNums(BgTile *t);
```

Rebases the portal indices in each room of a tile by the tile portal base.

Parameters:

- `t`: Tile record with portalbase set.

### bgTileSetTextureNums

```c
void bgTileSetTextureNums(BgTile *t);
```

Rebases texture numbers of a tile by the tile texture base. Points each room object at the level texture list and offsets glass pane textures.

Parameters:

- `t`: Tile record with texbase set.

### bgTileLoadLevel

```c
void bgTileLoadLevel(void);
```

Builds a whole level from map maker tiles. Parses the tile chunks, loads each tile, then merges rooms, portals and textures into level wide tables. Joins matching border portals of adjacent tiles, drops portals left open and sets up the bounding boxes, room buffers and initial room light settings.

Note: Quirk: portals match when their normals oppose and their centre and extents coincide. Room light mode and speed come from the tile column.

### bgRoomInitBB

```c
void bgRoomInitBB(void);
```

Computes the floor and wall bounding box of every room from its floor vertices and wall end points.

Note: Quirk: wall height uses the wall height fields for the upper bound and the vertex y for the lower bound.

### bgPortalInitBB

```c
void bgPortalInitBB(void);
```

Computes the bounding box of every portal from its vertices and stores it in the portal data buffer.

### bgPreload

```c
void bgPreload(void);
```

Queues the files the background needs. For the map maker level it counts the tiles used and queues each tile object and pad file, falling back to the first tile set pad. Otherwise it queues the level background file.

Note: Quirk: level 100 is the map maker level.

### bgPreloadTextures

```c
void bgPreloadTextures(void);
```

Queues the textures of the loaded level background file for the second preload pass. Skips the map maker levels 100 to 105.

### bgCreateRoomProps

```c
void bgCreateRoomProps(void);
```

Creates one prop per room and stores them in the room prop table.

### bgTileSetCreateRoomProps

```c
void bgTileSetCreateRoomProps(void);
```

Creates one prop per room for a tile level and sets each prop object flags from the room seal.

### bgRestart

```c
void bgRestart(void);
```

Restarts the background. Rebuilds the room props and resets the hit points and decal marks of every glass pane.

### bgReset

```c
void bgReset(void);
```

Resets the background at level start. Clears the room tables, loads either the tile level or the level file and then restarts.

### bgEnd

```c
void bgEnd(void);
```

Ends the background. Clears the room buffers unless the level is restarting.

### bgGfx

```c
void bgGfx(void);
```

Draws the rooms for the current player. Sorts visible rooms by portal depth and draws them from far to near with opaque then translucent passes, plus decals and glass.

Note: Quirk: the blend mode constants differ in the 1.1 version. The character display buffer is built but never used.

### bgGetRoomsTick

```c
void bgGetRoomsTick(void);
```

Builds the visible room list of each player. Lists rooms by depth, then adds the neighbours of the player room that are not already listed.

Note: Quirk: the list holds at most 212 rooms.

### bgRoomGetLevel

```c
int bgRoomGetLevel(int room);
```

Gets the portal depth of a room for the current player.

Parameters:

- `room`: Room number.

Returns: Depth level, or negative when not reached.

### bgRoomBBIntersection

```c
int bgRoomBBIntersection(float *bb, int *rooms, int max);
```

Collects rooms whose bounding box overlaps a box.

Parameters:

- `bb`: Box as min x, y, z followed by max x, y, z.
- `rooms`: Output room numbers.
- `max`: Capacity of the output.

Returns: Number of rooms found.

### bgFloorBBIntersection

```c
int bgFloorBBIntersection(float *bb, int *rooms, int max);
```

Collects rooms whose floor bounding box overlaps a box.

Parameters:

- `bb`: Box as min x, y, z followed by max x, y, z.
- `rooms`: Output room numbers.
- `max`: Capacity of the output.

Returns: Number of rooms found.

Note: Quirk: the y test compares the room maximum against the box maximum y and not the minimum.

### bgFloorBBIntersectionXZ

```c
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int max);
```

Collects rooms whose floor bounding box overlaps a box on the x and z axes.

Parameters:

- `bb`: Box as min x, y, z followed by max x, y, z.
- `rooms`: Output room numbers.
- `max`: Capacity of the output.

Returns: Number of rooms found.

Note: Quirk: y is only checked against the room minimum.

### bgWallBBIntersection

```c
int bgWallBBIntersection(float *bb, int *rooms, int max);
```

Collects rooms whose wall bounding box overlaps a box.

Parameters:

- `bb`: Box as min x, y, z followed by max x, y, z.
- `rooms`: Output room numbers.
- `max`: Capacity of the output.

Returns: Number of rooms found.

### bgPortalBBIntersection

```c
int bgPortalBBIntersection(float *bb, int *rooms, int max);
```

Collects the rooms on either side of portals whose bounding box overlaps a box. Each room is added once.

Parameters:

- `bb`: Box as min x, y, z followed by max x, y, z.
- `rooms`: Output room numbers.
- `max`: Capacity of the output.

Returns: Number of rooms stored.

### bgGetNeighbours

```c
int bgGetNeighbours(int room, int *neighbours, int max);
```

Lists the rooms joined to a room by portals, without repeats.

Parameters:

- `room`: Room number.
- `neighbours`: Output room numbers.
- `max`: Largest number of portals to read.

Returns: Number of neighbours stored.

### bgGetFloors

```c
void *bgGetFloors(int room);
```

Gets the floor polygon list of a room.

Parameters:

- `room`: Room number.

Returns: Null terminated list of floors.

### bgGetWalls

```c
void *bgGetWalls(int room);
```

Gets the wall list of a room.

Parameters:

- `room`: Room number.

Returns: Null terminated list of walls.

### bgGetGlass

```c
void *bgGetGlass(int room);
```

Gets the glass pane list of a room.

Parameters:

- `room`: Room number.

Returns: Null terminated list of panes, or null.

### bgGetVolume

```c
BgVolume *bgGetVolume(int id);
```

Finds a trigger volume by id.

Parameters:

- `id`: Volume id.

Returns: The volume, or null when none matches.

### bgPortalCalcInit

```c
void bgPortalCalcInit(void);
```

Clears the portal clip rectangles and room depth data for the current player before a portal walk.

Note: Quirk: the initial bottom edge is 256 on the EU version and 224 otherwise.

### bgPortalDisable

```c
void bgPortalDisable(int portal);
```

Disables a portal so it no longer joins rooms for visibility.

Parameters:

- `portal`: Portal index.

### bgPortalEnable

```c
void bgPortalEnable(int portal);
```

Enables a portal that was disabled.

Parameters:

- `portal`: Portal index.

### bgGetPortalFromRooms

```c
int bgGetPortalFromRooms(int r1, int r2);
```

Finds the portal joining two rooms.

Parameters:

- `r1`: First room.
- `r2`: Second room.

Returns: Portal index, or -1 when the rooms are not joined.

### bgPortalDisableFromRooms

```c
void bgPortalDisableFromRooms(int r1, int r2);
```

Disables the portal between two rooms.

Parameters:

- `r1`: First room.
- `r2`: Second room.

Note: Quirk: a missing portal passes index -1 on.

### bgPortalEnableFromRooms

```c
void bgPortalEnableFromRooms(int r1, int r2);
```

Enables the portal between two rooms.

Parameters:

- `r1`: First room.
- `r2`: Second room.

Note: Quirk: a missing portal passes index -1 on.

### bgPortalBackFaceTest

```c
int bgPortalBackFaceTest(int room, const float pos[3], const BgPortal *portal);
```

Tells whether a portal faces away from a point as seen from a room.

Parameters:

- `room`: Room the point is in.
- `pos`: Point to test.
- `portal`: Portal to test.

Returns: 1 when the point is behind the portal plane for that room, otherwise 0.

Note: Quirk: the R5900 arch and noreorder directive keep the scheduled float compare.

### bgPortalCalcBackFace

```c
void bgPortalCalcBackFace(int room);
```

Walks portals from a room and marks the ones the viewer faces as needing no clip.

Parameters:

- `room`: Room to start from.

Note: Quirk: the room stack buffer is used as a visited flag array here.

### bgPortalCalcRoomDepth

```c
void bgPortalCalcRoomDepth(int room, int depth);
```

Assigns the portal depth of each room reachable from a room by facing portals. Keeps the lowest depth and tracks the deepest level.

Parameters:

- `room`: Room to visit.
- `depth`: Depth of this room.

Note: Quirk: a room already on the current path stops the walk to avoid loops.

### bgRoomCalcClip

```c
void bgRoomCalcClip(int room);
```

Computes the screen clip rectangle of a room as the union of the rectangles of the nearer portals. Discards portals that lead to equal or deeper rooms when no nearer portal is visible.

Parameters:

- `room`: Room number.

Note: Quirk: the room the viewer is in uses the whole window.

### bgPortalCalcOutCode

```c
void bgPortalCalcOutCode(BgClipVertex *v);
```

Computes the clip outcode of a vertex against the view frustum sides.

Parameters:

- `v`: Vertex whose code is set. Bits 1 and 2 are top and bottom, 4 and 8 are left and right, 16 is behind the eye.

Note: Quirk: the w sign test uses double compare helpers.

### bgPortalPlaneClip

```c
void bgPortalPlaneClip(const BgClipPolygon *input, BgClipPolygon *output, float axisScale, float wScale, int axis, int mask);
```

Clips a polygon against one frustum plane and writes the result. New crossing points are taken from the scratch vertex pool.

Parameters:

- `input`: Source polygon.
- `output`: Result polygon.
- `axisScale`: Scale for the chosen axis term.
- `wScale`: Scale for the w term.
- `axis`: Vertex float index to use, 0 for x, 1 for y, 3 for w.
- `mask`: Outcode bit tested for this plane.

### bgPortalCalcPos

```c
int bgPortalCalcPos(int room, BgPortalMatrix matrix);
```

Projects the portals of a room to the screen and clips them. Stores the visible screen rectangle of each portal that leads to a shallower room.

Parameters:

- `room`: Room number.
- `matrix`: View and projection matrix.

Returns: Number of portals that stay visible.

Note: Quirk: the clip vertex pool lives in the scratchpad.

### bgPortalTick

```c
void bgPortalTick(void);
```

Runs the per frame portal visibility walk for the current player. Computes depths and clip rectangles room by room.

### bgPortalGfx

```c
void bgPortalGfx(void);
```

Empty. The portal debug drawing was removed.

### bgPortalGfxRoom

```c
void bgPortalGfxRoom(void);
```

Empty. The portal debug drawing was removed.

### bgPortalRectGfx

```c
void bgPortalRectGfx(void);
```

Empty. The portal rectangle debug drawing was removed.

### bgPortalRectGfxRoom

```c
void bgPortalRectGfxRoom(void);
```

Empty. The portal rectangle debug drawing was removed.

### bgVolumeGfx

```c
void bgVolumeGfx(void);
```

Empty. The volume debug drawing was removed.

### bgFloorGfx

```c
void bgFloorGfx(void);
```

Empty. The floor debug drawing was removed.

### bgFloorGfxRoom

```c
void bgFloorGfxRoom(void);
```

Empty. The floor debug drawing was removed.

### bgWallGfx

```c
void bgWallGfx(void);
```

Empty. The wall debug drawing was removed.

### bgWallGfxRoom

```c
void bgWallGfxRoom(void);
```

Empty. The wall debug drawing was removed.

### bgGlassGfxRoom

```c
void bgGlassGfxRoom(int room);
```

Queues the glass panes of a room for drawing. Builds vertex colours that fade out as a pane breaks and adds the vector unit packets.

Parameters:

- `room`: Room number.

Note: Quirk: panes below minus 2 hit points are skipped. The 1.1 version builds per vertex colours and the other versions use one white colour.

### bgPortalCrossed

```c
int bgPortalCrossed(float *from, float *dir, int room, int fromroom, int allowfar);
```

Finds which room a moving point passes into through a portal.

Parameters:

- `from`: Start point.
- `dir`: Movement vector.
- `room`: Room the point starts in.
- `fromroom`: Room just left, ignored as a target.
- `allowfar`: Nonzero lets the crossing be beyond the end of the vector.

Returns: The room entered, or room when no portal is crossed.

### bgLineTest

```c
int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit, float *normal, int *last, int mask, void *ignore, int *panes);
```

Traces a line through the rooms and finds the nearest hit on props or world. Follows portals room to room and records glass panes along the way.

Parameters:

- `start`: Starting room.
- `origin`: Line start.
- `delta`: Line vector.
- `mode`: Zero for a segment, nonzero for a long ray.
- `hit`: Output hit position, or null.
- `normal`: Output unit surface normal, or null.
- `last`: Output final room, or null.
- `mask`: Prop filter mask.
- `ignore`: Prop to ignore.
- `panes`: Output count of glass panes hit, or null.

Returns: The object hit, or 0 for none.

Note: Quirk: glass hits are stored in the shared glass hit list, at most 5.

### bgHittestDistGlass

```c
int bgHittestDistGlass(const float origin[3], const float delta[3], float lengthSquared, const float a[3], const float b[3], const float c[3], const float d[3], float hit[3], float normal[3]);
```

Tests a line against a four corner glass pane. Finds where the line meets the pane plane and checks the point is inside the quad.

Parameters:

- `origin`: Line start.
- `delta`: Line vector.
- `lengthSquared`: Largest squared distance allowed from the start.
- `a`: First corner.
- `b`: Second corner.
- `c`: Third corner.
- `d`: Fourth corner.
- `hit`: Output hit point, or null.
- `normal`: Output unit normal, or null.

Returns: 1 on a hit, otherwise 0.

### bgSmashGlass

```c
void bgSmashGlass(BgSmashPane *pane, const float position[3], const float normal[3], const float direction[3], const float tint[3], float intensity);
```

Breaks a glass pane. Works out the hit position on the pane, spawns shard particles, marks the pane as broken and plays one of four break sounds.

Parameters:

- `pane`: Pane to break.
- `position`: Hit position.
- `normal`: Surface normal.
- `direction`: Direction of the hit.
- `tint`: Shard colour.
- `intensity`: Strength of the shard burst.

Note: Quirk: broken panes get hit points of minus 60, which count up to zero in bgTick.

### bgGlassSwipeTestRoom

```c
void bgGlassSwipeTestRoom(int room, BgSwipeProp *prop, const float origin[3], const float middle[3], const float end[3]);
```

Tests a swing of a melee weapon against the glass of a room. Breaks any pane the segment reaches, unless a wall blocks the way.

Parameters:

- `room`: Room number.
- `prop`: Prop doing the swipe.
- `origin`: Start of the swipe.
- `middle`: Middle point, unused.
- `end`: End of the swipe.

Note: Quirk: the prop is hidden from the line test by clearing flag 0x20 for a moment.

### bgGlassMoveTestRoom

```c
void bgGlassMoveTestRoom(int chrnum, int room, const float pos[3], const float dest[3], float height, float radius);
```

Breaks glass panes a moving character runs into. Adds a smash, a stats count and damage to the character.

Parameters:

- `chrnum`: Character number.
- `room`: Room number.
- `pos`: Start position.
- `dest`: End position.
- `height`: Height above pos to test at.
- `radius`: Body radius.

Note: Quirk: the squared reach is widened by the radius minus 0.03.

### bgGlassLineTestRoom

```c
void bgGlassLineTestRoom(int room, const float origin[3], const float delta[3], int *count);
```

Records the glass panes of a room that a line crosses. Stores the hits in the shared hit list and flags reversed hits.

Parameters:

- `room`: Room number.
- `origin`: Line start.
- `delta`: Line vector.
- `count`: In and out count of stored hits.

Note: Quirk: the list holds 5 hits. Panes with flag 0x100 set the reverse hit flag.

### bgProcessGlasshits

```c
void bgProcessGlasshits(void *prop, int numhits, float *tint, float damage);
```

Applies damage to the glass panes recorded by the last line test. A weakened pane gets a crack decal and a pane that is hurt more is smashed.

Parameters:

- `prop`: Prop that caused the hits.
- `numhits`: Number of recorded hits.
- `tint`: Shard colour.
- `damage`: Damage to apply.

Note: Quirk: the crack threshold has a small random jitter.

### bgAmountGlassLeft

```c
int bgAmountGlassLeft(void);
```

Counts the glass panes that are not broken.

Returns: Number of panes with hit points of zero or more.

### bgAllGlassBroken

```c
int bgAllGlassBroken(void);
```

Tells whether every glass pane in the level is broken.

Returns: 1 when none are left, otherwise 0.

### bgTick

```c
void bgTick(void);
```

Updates broken glass each frame. Counts the broken pane timers up to zero and fades or removes their crack decals.

Note: Quirk: frame time divides by 50 on the EU version and 60 otherwise. Broken panes keep their timer in some game types.

---

## Related

- Uses: [bg_layout](../../include/bg_layout.md), [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
