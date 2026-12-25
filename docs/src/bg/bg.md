<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../anim/anim.md) | [Up](../../Home.md) | [Next](../boss/boss.md)

# bg

Source: `src/bg/bg.c`

## Data

None.

## Functions

### bgLoad

```c
void bgLoad(char *filename);
```

Pointer hazard: The level tables point into the preloaded file, which MUST stay resident and MUST NOT be loaded twice. A file without volumes leaves `bgNumVolumes` at its old value.
Pointer hazard: The preload lookup result is not checked, so `filename` MUST have been preloaded.

Loads the prebuilt background of a level and prepares its visibility data.

Behavior:

- Turns the file offsets of the rooms, portals, floors, walls, glass and volumes into pointers, flags floors whose first three vertices share a height (0x10), registers each room object as prop object 512 plus room, counts rooms and portals, allocates the bounding box, room data, room stack, portal data and room prop buffers and computes the bounds.

Parameters:

- `filename`: name of a background file that was preloaded.

### isroomvisible

```c
int isroomvisible(int room);
```

Tells whether the current player can see a room after the portal walk.

Behavior:

- Tests the room's screen clip rectangle for being on screen and non empty.

Parameters:

- `room`: room number, 1 to `bgNumRooms`.

Returns: 1 if visible, otherwise 0.

### isRoomVisibleByAnyPlayer

```c
int isRoomVisibleByAnyPlayer(int room);
```

Tells whether any local player can see a room, for work that must run when it is on any screen.

Behavior:

- Tests the clip rectangle of the room for each of `lvnumplayers` players.

Parameters:

- `room`: room number, 1 to `bgNumRooms`.

Returns: 1 if some player sees it, otherwise 0.

### bgRoomBBIntersectionNumRooms

```c
int bgRoomBBIntersectionNumRooms(float *bb);
```

Counts the rooms a box touches.

Behavior:

- Compares the box with each room's `bbmin` and `bbmax`. Touching counts.

Parameters:

- `bb`: box as minimum x, y, z then maximum x, y, z.

Returns: number of overlapping rooms.

### bgCalcRoomArray

```c
void bgCalcRoomArray(int *rooms, float minx, float maxx, float miny, float maxy, float minz, float maxz);
```

Marks which rooms a box touches, for later visibility queries.

Behavior:

- Writes one flag per room.

Parameters:

- `rooms`: `bgNumRooms` entries, indexed by room number minus one, set to 1 or 0.
- `minx`: box minimum x.
- `maxx`: box maximum x.
- `miny`: box minimum y.
- `maxy`: box maximum y.
- `minz`: box minimum z.
- `maxz`: box maximum z.

### bgIsAnyRoomsVisibleByPlayer

```c
int bgIsAnyRoomsVisibleByPlayer(int *rooms, int player);
```

Tells whether a player can see any room of a marked set.

Behavior:

- Tests the clip rectangles of the flagged rooms.

Parameters:

- `rooms`: flags as written by `bgCalcRoomArray`.
- `player`: player index.

Returns: 1 if one flagged room is on screen, otherwise 0.

### bgVolumeTransform

```c
void bgVolumeTransform(BgVolume *v, BgTransformTile *t, void *m);
```

Moves a trigger volume from tile space into level space.

Behavior:

- Transforms the position, rotates the direction and adds the tile rotation to the angle.

Parameters:

- `v`: volume, updated in place.
- `t`: tile placement that gives the rotation index.
- `m`: tile transform matrix.

Note: The angle is wrapped by a single subtraction of 360 degrees.

### bgFloorTransform

```c
void bgFloorTransform(BgFloorList *f, void *m);
```

Moves a floor polygon from tile space into level space.

Behavior:

- Transforms every vertex in place.

Parameters:

- `f`: floor polygon.
- `m`: tile transform matrix.

### bgWallTransform

```c
void bgWallTransform(BgWall *w, BgTransformTile *t, void *m);
```

Moves a wall from tile space into level space.

Behavior:

- Transforms both end points and adds the tile y to both heights.

Parameters:

- `w`: wall, updated in place.
- `t`: tile placement that gives the height offset.
- `m`: tile transform matrix.

### bgGlassTransform

```c
void bgGlassTransform(BgGlassList *g, void *m);
```

Moves the points of a tile's glass record into level space.

Behavior:

- Transforms every item in place.

Parameters:

- `g`: glass record with its item count.
- `m`: tile transform matrix.

### bgRoombbTransform

```c
void bgRoombbTransform(float *bounds, const BgRoomTransform *tile, void *matrix);
```

Moves a room bounding box from tile space into level space.

Behavior:

- Rotates the x and z extents in quarter turns, keeping minimum below maximum, and offsets the box by the tile position.

Parameters:

- `bounds`: minimum x, y, z then maximum x, y, z.
- `tile`: placement with position and rotation 0 to 3. Other rotations leave the box unchanged.
- `matrix`: unused.

### bgPortalTransform

```c
void bgPortalTransform(BgPortal *p, void *m);
```

Moves a portal from tile space into level space.

Behavior:

- Transforms every vertex and rotates the normal in place.

Parameters:

- `p`: portal.
- `m`: tile transform matrix.

### bgTileLoad

```c
void bgTileLoad(BgTile *t, BgTransformTile *tile, int tileset);
```

Pointer hazard: It consumes `numeachtile`, so `bgPreload` MUST have run for this level load.
Pointer hazard: The last placement of a tile type is relocated inside the preloaded file and the record points into it, so that file MUST stay resident. Earlier placements take a heap copy.

Instantiates one map maker tile at its place in the level.

Behavior:

- Fills the tile record from the preloaded object file, copying it when more copies of the tile remain to be placed. It transforms rooms, floors, walls, glass, portals and volumes into level space, applies the tile colour, loads textures, builds graphics data and adds the tile pads.

Parameters:

- `t`: tile record to fill.
- `tile`: placement: tile id, position, rotation, grid cell, seal and colour.
- `tileset`: unused.

### bgTileSetRoomNums

```c
void bgTileSetRoomNums(BgTile *t);
```

Pointer hazard: `roomseals` is cleared for 200 entries only and the index is not checked.

Renumbers a tile's room references to level wide room numbers.

Behavior:

- Adds `roombase` to portal and volume rooms, registers each room object as a prop object and records the tile seal for each room.

Parameters:

- `t`: tile record with `roombase` set.

### bgTileSetPortalNums

```c
void bgTileSetPortalNums(BgTile *t);
```

Renumbers a tile's portal references to level wide portal numbers.

Behavior:

- Adds `portalbase` to every entry of each room's portal list.

Parameters:

- `t`: tile record with `portalbase` set.

### bgTileSetTextureNums

```c
void bgTileSetTextureNums(BgTile *t);
```

Renumbers a tile's textures into the level wide texture list.

Behavior:

- Points each room object at `leveltextures` with `texbase` as offset and adds `texbase` to every glass texture.

Parameters:

- `t`: tile record with `texbase` set.

### bgTileLoadLevel

```c
void bgTileLoadLevel(void);
```

Pointer hazard: The layout chunk 0x1324627 MUST precede the tile chunk 0x1324628, as it gives the tile count that sizes the tile records. The records are freed before returning.

Assembles a map maker level from the tile layout in `mmtempbuffer`.

Behavior:

- Loads every tile, merges their rooms, portals and textures into level tables, joins open portals of neighbouring tiles that coincide and face each other, removes portals still open from the room lists, allocates the room buffers and sets the initial light of each room.

Note: Portals coincide when centre, minimum and maximum agree within a squared distance of 0.0001. The room light mode and speed come from the tile's grid column.

### bgRoomInitBB

```c
void bgRoomInitBB(void);
```

Pointer hazard: Every room MUST have floor and wall lists, as null lists are not checked.

Precomputes the floor and wall extents of each room for fast box queries.

Behavior:

- Writes `roombb`. Wall extents take their top from the wall heights and their bottom from the vertex y.

### bgPortalInitBB

```c
void bgPortalInitBB(void);
```

Precomputes the extents of each portal for box queries.

Behavior:

- Writes the bounding box of every portal into `portaldata`.

### bgPreload

```c
void bgPreload(void);
```

Queues the files that the level background needs.

Behavior:

- On map maker level 100 it counts the tiles in `mmtempbuffer` and queues each used tile object and pad file, taking the pad of tile set 1 when the chosen set has none. On other levels it queues the level background file.

### bgPreloadTextures

```c
void bgPreloadTextures(void);
```

Queues the textures of the level background for the second preload pass.

Behavior:

- Reads the texture list of the preloaded level file, sets `leveltextures` and queues each texture. Does nothing for levels 100 to 105.

### bgCreateRoomProps

```c
void bgCreateRoomProps(void);
```

Gives every room the prop that draws and line tests it.

Behavior:

- Creates one prop per room at the origin and stores it in `roomprops` by room number. Entry 0 is cleared.

### bgTileSetCreateRoomProps

```c
void bgTileSetCreateRoomProps(void);
```

Creates the room props of a map maker level, carrying over the room seals.

Behavior:

- As `bgCreateRoomProps`, then sets each object's flags from `roomseals`.

### bgRestart

```c
void bgRestart(void);
```

Original bug: The glass loop runs over rooms 0 to `bgNumRooms - 1`, so the panes of the last room are not reset.

Restores the background to its start of level state.

Behavior:

- Recreates the room props and resets the hit points and crack decal slots of glass panes.

### bgReset

```c
void bgReset(void);
```

Loads the background of the level being started.

Behavior:

- Clears the background pointers and depth maxima, loads the tile level (100) or the level file and then calls `bgRestart`.

### bgEnd

```c
void bgEnd(void);
```

Drops the background buffer pointers when the level ends.

Behavior:

- Nulls them unless `restart` is set. Nothing is freed here.

### bgGfx

```c
void bgGfx(void);
```

Draws the level around the current player.

Behavior:

- Groups rooms by portal depth and draws the visible ones from deepest to nearest, each with an opaque and a translucent pass plus decals and glass, along with a few fixed prop rooms. Restores the depth mode.

Note: The depth is capped at 24. A debug string of drawn rooms is built and never used.

### bgGetRoomsTick

```c
void bgGetRoomsTick(void);
```

Rebuilds each player's list of rooms that matter this frame.

Behavior:

- Lists the visible rooms from deepest to nearest, then adds the portal neighbours of the player's own room that are missing.

Note: A list holds at most 212 rooms and at most 20 portals of the own room are read.

### bgRoomGetLevel

```c
int bgRoomGetLevel(int room);
```

Gets how many portals away a room is for the current player.

Behavior:

- Reads the result of the last portal walk.

Parameters:

- `room`: room number.

Returns: portal depth, or -1 when the walk did not reach it.

### bgRoomBBIntersection

```c
int bgRoomBBIntersection(float *bb, int *rooms, int max);
```

Collects the rooms whose geometry bounds touch a box.

Behavior:

- Stops once `max` rooms are stored.

Parameters:

- `bb`: box as minimum x, y, z then maximum x, y, z.
- `rooms`: room numbers.
- `max`: capacity of `rooms`. It MUST be positive.

Returns: number of rooms stored.

### bgFloorBBIntersection

```c
int bgFloorBBIntersection(float *bb, int *rooms, int max);
```

Original bug: The upper floor bound is compared with the box maximum y, so a room whose floors end inside the box height is missed.

Collects the rooms whose floor bounds cover a box.

Behavior:

- Stops once `max` rooms are stored.

Parameters:

- `bb`: box as minimum x, y, z then maximum x, y, z.
- `rooms`: room numbers.
- `max`: capacity of `rooms`. It MUST be positive.

Returns: number of rooms stored.

### bgFloorBBIntersectionXZ

```c
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int max);
```

Collects the rooms whose floors lie under a box, for queries from above.

Behavior:

- Overlap on x and z. On y a room is rejected only when its lowest floor is above the box. Stops at `max`.

Parameters:

- `bb`: box as minimum x, y, z then maximum x, y, z.
- `rooms`: room numbers.
- `max`: capacity of `rooms`. It MUST be positive.

Returns: number of rooms stored.

### bgWallBBIntersection

```c
int bgWallBBIntersection(float *bb, int *rooms, int max);
```

Collects the rooms whose wall bounds touch a box.

Behavior:

- Stops once `max` rooms are stored.

Parameters:

- `bb`: box as minimum x, y, z then maximum x, y, z.
- `rooms`: room numbers.
- `max`: capacity of `rooms`. It MUST be positive.

Returns: number of rooms stored.

### bgPortalBBIntersection

```c
int bgPortalBBIntersection(float *bb, int *rooms, int max);
```

Collects the rooms joined by the portals that a box touches.

Behavior:

- Adds both rooms of each touching portal, without repeats, up to `max`.

Parameters:

- `bb`: box as minimum x, y, z then maximum x, y, z.
- `rooms`: room numbers.
- `max`: capacity of `rooms`.

Returns: number of rooms stored.

### bgGetNeighbours

```c
int bgGetNeighbours(int room, int *neighbours, int max);
```

Lists the rooms directly joined to a room.

Behavior:

- Follows the room's portals and drops repeats.

Parameters:

- `room`: room number.
- `neighbours`: room numbers, with space for `max` entries.
- `max`: most portals to read.

Returns: number of neighbours stored.

### bgGetFloors

```c
void *bgGetFloors(int room);
```

Gives the floors of a room.

Behavior:

- Reads the level room table.

Parameters:

- `room`: room number.

Returns: null terminated floor pointer list.

### bgGetWalls

```c
void *bgGetWalls(int room);
```

Gives the walls of a room.

Behavior:

- Reads the level room table.

Parameters:

- `room`: room number.

Returns: null terminated wall pointer list.

### bgGetGlass

```c
void *bgGetGlass(int room);
```

Gives the glass panes of a room.

Behavior:

- Reads the level room table.

Parameters:

- `room`: room number.

Returns: null terminated pane pointer list, or null when the room has none.

### bgGetVolume

```c
BgVolume *bgGetVolume(int id);
```

Finds a level trigger volume by its id.

Behavior:

- Linear search of `levelvolumes`.

Parameters:

- `id`: volume id.

Returns: the first match, or null.

### bgPortalCalcInit

```c
void bgPortalCalcInit(void);
```

Clears the current player's visibility state ahead of a portal walk.

Behavior:

- Empties every portal clip rectangle, sets every room to depth -1, clears the room stack and resets the deepest level.

Note: The empty rectangle starts at top 256 on EU and 224 elsewhere.

### bgPortalDisable

```c
void bgPortalDisable(int portal);
```

Closes a portal so visibility no longer passes through it, as for a shut door.

Behavior:

- Sets portal flag bit 0.

Parameters:

- `portal`: portal number, 1 based. It MUST be valid.

### bgPortalEnable

```c
void bgPortalEnable(int portal);
```

Reopens a closed portal.

Behavior:

- Clears portal flag bit 0.

Parameters:

- `portal`: portal number, 1 based. It MUST be valid.

### bgGetPortalFromRooms

```c
int bgGetPortalFromRooms(int r1, int r2);
```

Finds the portal that joins two rooms.

Behavior:

- Searches the portals of `r1`.

Parameters:

- `r1`: first room.
- `r2`: second room.

Returns: portal number, or -1 when they are not joined.

### bgPortalDisableFromRooms

```c
void bgPortalDisableFromRooms(int r1, int r2);
```

Pointer hazard: Unjoined rooms pass -1 on and write through an invalid portal entry.

Closes the portal between two rooms.

Behavior:

- Looks the portal up and passes it to `bgPortalDisable`.

Parameters:

- `r1`: first room.
- `r2`: second room. The rooms MUST share a portal.

### bgPortalEnableFromRooms

```c
void bgPortalEnableFromRooms(int r1, int r2);
```

Pointer hazard: Unjoined rooms pass -1 on and write through an invalid portal entry.

Reopens the portal between two rooms.

Behavior:

- Looks the portal up and passes it to `bgPortalEnable`.

Parameters:

- `r1`: first room.
- `r2`: second room. The rooms MUST share a portal.

### bgPortalBackFaceTest

```c
int bgPortalBackFaceTest(int room, const float pos[3], const BgPortal *portal);
```

Tells whether a portal faces the wrong way to be looked through from a room.

Behavior:

- Takes the signed distance of the point from the portal plane and reads its sign according to which side `room` is.

Parameters:

- `room`: room the viewer is in, one of the two the portal joins.
- `pos`: viewer position, three floats.
- `portal`: portal to test.

Returns: 1 when back facing (distance above 0 for `r1`, below 0 otherwise), else 0.

### bgPortalCalcBackFace

```c
void bgPortalCalcBackFace(int room);
```

Flags the portals that the current player could possibly look through.

Behavior:

- Walks rooms from `room` across enabled, front facing portals and clears `needsClip` on each.

Parameters:

- `room`: room to start from.

Note: `roomstack` serves as the visited flags and MUST be zeroed first.

### bgPortalCalcRoomDepth

```c
void bgPortalCalcRoomDepth(int room, int depth);
```

Assigns portal depths so rooms can be clipped and drawn in order.

Behavior:

- Depth first walk over flagged, front facing portals. A room takes the depth when it exceeds the stored one and `maxlevel` follows. The start room keeps depth 0.

Parameters:

- `room`: room to visit.
- `depth`: its distance in portals along the current path.

Note: The greatest depth of any path wins. `roomstack` holds the current path to stop loops.

### bgRoomCalcClip

```c
void bgRoomCalcClip(int room);
```

Sets the screen rectangle through which a room can be seen.

Behavior:

- The start room gets the whole window. Others get the union of the rectangles of live portals to shallower rooms. With none, its portals to equal or deeper rooms are marked dead.

Parameters:

- `room`: room number with a depth assigned.

### bgPortalCalcOutCode

```c
void bgPortalCalcOutCode(BgClipVertex *v);
```

Classifies a clip space vertex against the sides of the current clip window.

Behavior:

- Sets `code` from the four fraction globals: 1 top, 2 bottom, 4 left, 8 right, 16 behind the eye.

Parameters:

- `v`: vertex whose code is written.

### bgPortalPlaneClip

```c
void bgPortalPlaneClip(const BgClipPolygon *input, BgClipPolygon *output, float axisScale, float wScale, int axis, int mask);
```

Pointer hazard: An empty `input` leaves `output` untouched, keeping whatever it held before.

Clips a portal polygon against one plane of the view volume.

Behavior:

- Keeps vertices whose outcode lacks `mask` and adds interpolated crossing vertices from the pool `tpd`, then closes the output polygon.

Parameters:

- `input`: polygon whose vertex after the last repeats the first.
- `output`: clipped polygon.
- `axisScale`: multiplier of the chosen coordinate in the plane distance.
- `wScale`: multiplier of w in the plane distance.
- `axis`: float index of the coordinate, 0 x, 1 y, 3 w.
- `mask`: outcode bit of this plane.

### bgPortalCalcPos

```c
int bgPortalCalcPos(int room, BgPortalMatrix matrix);
```

Pointer hazard: A clip polygon holds 20 pointers including the closing one, and the vertex count of a portal is not checked against it.

Projects the portals leading onward from a room and clips them to what that room shows.

Behavior:

- For each portal to an equal or deeper room, clips it against the room rectangle and stores its screen bounds, or marks it dead when nothing remains.

Parameters:

- `room`: room number. Does nothing when its rectangle is empty.
- `matrix`: view and projection matrix.

Returns: number of portals that stay visible.

Note: Clip vertices live in the scratchpad. The first 20 pool entries hold the projected portal and clipping takes new vertices from entry 20 on.

### bgPortalTick

```c
void bgPortalTick(void);
```

Runs the portal visibility walk of the current player for this frame.

Behavior:

- Starting at the view room, or the fallback room when that is 0, flags facing portals, assigns depths and then computes room rectangles and portal bounds in depth order.

### bgPortalGfx

```c
void bgPortalGfx(void);
```

Portal debug drawing hook.

Behavior:

- Does nothing.

### bgPortalGfxRoom

```c
void bgPortalGfxRoom(void);
```

Per room portal debug drawing hook.

Behavior:

- Does nothing.

### bgPortalRectGfx

```c
void bgPortalRectGfx(void);
```

Portal rectangle debug drawing hook.

Behavior:

- Does nothing.

### bgPortalRectGfxRoom

```c
void bgPortalRectGfxRoom(void);
```

Per room portal rectangle debug drawing hook.

Behavior:

- Does nothing.

### bgVolumeGfx

```c
void bgVolumeGfx(void);
```

Volume debug drawing hook.

Behavior:

- Does nothing.

### bgFloorGfx

```c
void bgFloorGfx(void);
```

Floor debug drawing hook.

Behavior:

- Does nothing.

### bgFloorGfxRoom

```c
void bgFloorGfxRoom(void);
```

Per room floor debug drawing hook.

Behavior:

- Does nothing.

### bgWallGfx

```c
void bgWallGfx(void);
```

Wall debug drawing hook.

Behavior:

- Does nothing.

### bgWallGfxRoom

```c
void bgWallGfxRoom(void);
```

Per room wall debug drawing hook.

Behavior:

- Does nothing.

### bgGlassGfxRoom

```c
void bgGlassGfxRoom(int room);
```

Pointer hazard: The pane list is not checked for null, and a material other than 0 or 1 leaves the program choice unset.

Draws the glass of a room, fading reforming panes back in.

Behavior:

- Appends vector unit packets for each pane with hit points of -2 or more. Alpha rises from 0 at -2 to full at 0.

Parameters:

- `room`: room number.

Note: US 1.1 takes per vertex colours. The other builds use plain white.

### bgPortalCrossed

```c
int bgPortalCrossed(float *from, float *dir, int room, int fromroom, int allowfar);
```

Finds the room a moving point enters, to keep room numbers current.

Behavior:

- Returns the far room of the first front facing portal whose polygon the vector passes through.

Parameters:

- `from`: start point, three floats.
- `dir`: movement vector, three floats.
- `room`: room of the start point.
- `fromroom`: room just left, never returned through a portal.
- `allowfar`: nonzero also accepts crossings beyond the end of the vector.

Returns: the room entered, or `room` when none is crossed.

### bgLineTest

```c
int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit, float *normal, int *last, int mask, void *ignore, int *panes);
```

Finds the first thing a line hits, following it from room to room.

Behavior:

- Tests the props of each room, records crossed glass and moves through portals until something is hit or no portal is crossed. Clears `glasshitreverse` first.

Parameters:

- `start`: room of the line start. 0 searches nothing.
- `origin`: start point.
- `delta`: line vector.
- `mode`: 0 for the segment, nonzero for an unbounded ray.
- `hit`: hit point. It MAY be null and is written only on a hit.
- `normal`: unit normal at the hit. It MAY be null and is written only on a hit.
- `last`: room where the walk ended. It MAY be null.
- `mask`: prop filter passed to `propLineTestRoom`.
- `ignore`: prop to skip.
- `panes`: number of glass records stored in `glasshits`, at most 5. It MAY be null.

Returns: the object hit, or 0.

Note: Glass does not stop the line, and panes behind the hit in a searched room are recorded too.

### bgHittestDistGlass

```c
int bgHittestDistGlass(const float origin[3], const float delta[3], float lengthSquared, const float a[3], const float b[3], const float c[3], const float d[3], float hit[3], float normal[3]);
```

Tests a line against one four cornered glass pane.

Behavior:

- Intersects the line with the plane of the first three corners and checks that the point lies inside the quad and within range.

Parameters:

- `origin`: line start.
- `delta`: line vector.
- `lengthSquared`: hits at this squared distance or farther are rejected.
- `a`: first corner.
- `b`: second corner.
- `c`: third corner.
- `d`: fourth corner.
- `hit`: hit point. It MAY be null.
- `normal`: unit plane normal. It MAY be null.

Returns: 1 on a hit, otherwise 0.

### bgSmashGlass

```c
void bgSmashGlass(BgSmashPane *pane, const float position[3], const float normal[3], const float direction[3], const float tint[3], float intensity);
```

Shatters a pane.

Behavior:

- Spawns glass shards from the hit position, sets hit points to -60 and plays one of sounds 201 to 204 at the first corner.

Parameters:

- `pane`: pane to break.
- `position`: hit point.
- `normal`: surface normal.
- `direction`: direction of the blow.
- `tint`: shard colour.
- `intensity`: strength of the shard burst.

Note: Hit points climb back to 0 in `bgTick`, which restores the pane.

### bgGlassSwipeTestRoom

```c
void bgGlassSwipeTestRoom(int room, BgSwipeProp *prop, const float origin[3], const float middle[3], const float end[3]);
```

Lets a melee swing break the glass it reaches.

Behavior:

- Smashes each intact pane crossed by the line from `origin` to `end` when no wall blocks the way. A prop of type 8 gains statistic 32.

Parameters:

- `room`: room to test.
- `prop`: prop swinging.
- `origin`: start of the swipe.
- `middle`: unused.
- `end`: end of the swipe.

Note: Flag 0x20 of the prop is cleared for the wall test and then always set.

### bgGlassMoveTestRoom

```c
void bgGlassMoveTestRoom(int chrnum, int room, const float pos[3], const float dest[3], float height, float radius);
```

Pointer hazard: Speed divides by `updateframesf`, which MUST be nonzero.

Breaks the glass a moving character runs into and hurts that character.

Behavior:

- Smashes each intact pane in reach, counts statistic 32, marks the first unhit body part and applies damage of speed plus 0.1.

Parameters:

- `chrnum`: index into `chrinfo`.
- `room`: room to test.
- `pos`: position before the move.
- `dest`: position after the move.
- `height`: test height above `pos`.
- `radius`: body radius that widens the reach.

### bgGlassLineTestRoom

```c
void bgGlassLineTestRoom(int room, const float origin[3], const float delta[3], int *count);
```

Records the intact panes of a room that a line segment crosses.

Behavior:

- Appends each to `glasshits`, at most 5, and sets `glasshitreverse` when a crossed pane has flag 0x100.

Parameters:

- `room`: room to test.
- `origin`: line start.
- `delta`: line vector.
- `count`: number of records stored so far.

### bgProcessGlasshits

```c
void bgProcessGlasshits(void *prop, int numhits, float *tint, float damage);
```

Applies weapon damage to the panes recorded by the last line test.

Behavior:

- Adds the damage to each pane's hit points. Below the crack threshold it adds a crack decal if one of 4 slots is free, otherwise it smashes the pane.

Parameters:

- `prop`: value handed to `decalNewGlassDecal`. Bullet callers pass the bullet type.
- `numhits`: number of entries of `glasshits` to process.
- `tint`: shard colour.
- `damage`: damage to add.

Note: The crack threshold is 0.5 less a random amount up to 0.1.

### bgAmountGlassLeft

```c
int bgAmountGlassLeft(void);
```

Counts the panes still standing in the level.

Behavior:

- Scans all rooms for panes with hit points of 0 or more.

Returns: number of unbroken panes.

### bgAllGlassBroken

```c
int bgAllGlassBroken(void);
```

Tells whether the level has no glass standing.

Behavior:

- Uses `bgAmountGlassLeft`.

Returns: 1 when none remain, otherwise 0.

### bgTick

```c
void bgTick(void);
```

Ages broken glass so it can reform and clears away its cracks.

Behavior:

- Adds the elapsed seconds to the hit points of each broken pane up to 0, fades its crack decals over the first half second and then removes them.

Note: After that half second, game type 7 or flag 0x40 keeps the pane broken. EU counts 50 frames per second.

---

## Related

- Uses: [bg_layout](../../include/bg_layout.md), [gun_layout](../../include/gun_layout.md), [player_layout](../../include/player_layout.md), [prop_layout](../../include/prop_layout.md), [ps2regs](../../include/ps2regs.md)
- Used By: none
- Related Blobs: none
