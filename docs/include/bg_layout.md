<!-- cakeunbake:generated, do not edit by hand -->

[Prev](anim_layout.md) | [Up](../Home.md) | [Next](blastring_layout.md)

# bg_layout

Source: `include/bg_layout.h`

## Data

### struct BgLoadOb

```c
struct BgLoadOb
```

Room geometry object inside a level or tile file: a model header followed by the loaded flag.

Behavior:

- The object lives in the preloaded file data (or in a heap copy of a tile). bgLoad and bgTileLoad relocate it, point it at the level texture list and set the loaded flag; it is then registered as the object of room prop id 512 + room.

### struct BgGlassList

```c
struct BgGlassList
```

View of one glass pane as a counted list of 40-byte vertices, used to transform a tile's glass into level space.

Behavior:

- bgTileLoad casts each pane of a room to this type and bgGlassTransform multiplies the first three floats of every item by the tile matrix. It overlays BgSmashPane: count is the word at offset 12 and items are the pane vertices.

### struct BgVolume

```c
struct BgVolume
```

Original bug: bgTileLoadLevel adds each tile's volume count to bgNumVolumes but never builds levelvolumes, which bgReset left null. On a map maker level whose tiles carry volumes, bgGetVolume reads through a null array.

A placed trigger volume of a level or map maker tile, with a position, a direction and a heading.

Behavior:

- For file levels bgLoad points levelvolumes at the array inside the background file and bgGetVolume searches it by id. bgTileLoad points a tile at the array inside the tile file, transforms it and bgTileSetRoomNums rebases the room numbers. prop.c reads the same record as DoorVolume to place doors.

Invariants:

- The record is 44 bytes.

Note: bgVolumeTransform adds a rotation in degrees to ang, while doorNewInVolume converts the same value from radians to degrees.

### struct RoomPlayer

```c
struct RoomPlayer
```

View of a player record with the rooms that player can see and what the portal walk starts from.

Behavior:

- The players array is allocated by the player module with 1820 bytes per player. bgGetRoomsTick rebuilds count and rooms each tick: rooms with a visible screen rectangle ordered from deepest portal level to nearest, followed by missing portal neighbours of the player's own room. bgPortalTick casts currentplayer to this type, picks the start room and multiplies the two matrices to project the portals.

Invariants:

- count never exceeds 212 when neighbours are appended.

### struct BgPortalRecord

```c
struct BgPortalRecord
```

One portal's 48-byte record in portaldata: its bounding box and its per-frame screen rectangle and state.

Behavior:

- bgPortalInitBB fills the boxes at level load (through a BgRoomBB cast) and bgPortalBBIntersection tests against them. bgPortalCalcInit resets the state each visibility pass, bgPortalCalcPos stores the projected rectangle, bgPortalCalcBackFace clears needsClip and bgRoomCalcClip merges rectangles of nearer portals into a room rectangle. The state is overwritten for each player in turn. Records are indexed by portal number starting at 1; the buffer is allocated by the level loader.

### struct GlassVertex

```c
struct GlassVertex
```

One drawable corner of a glass pane: position, texture coordinates and colour.

Behavior:

- Part of the pane record in level data; the hit test, the break code and the shard particle call use the position and bgGlassGfxRoom copies the whole vertex into the vertex packet.

### struct BgSmashPane

```c
struct BgSmashPane
```

Original bug: bgRestart visits room indices 0 to bgNumRooms - 1 although rooms are numbered from 1, so the panes of the last room are not reset.

A breakable four-cornered glass pane in a room of a level or tile file.

Behavior:

- Panes are listed by the null-terminated glass array of their room. bgSmashGlass breaks a pane, bgProcessGlasshits damages it and adds crack decals, bgRestart restores it, bgTick counts it back to 0 and fades its decals and bgGlassGfxRoom draws it. Panes with hp below -2 are not drawn and those from -2 to 0 fade back in.

Note: Only panes with hp of 0 or more take part in hit tests. A material other than 0 or 1 leaves the drawing program selector at its earlier or uninitialised value.

### struct BgGlass

```c
struct BgGlass
```

Common head of a glass pane record: damage value and texture index.

Behavior:

- BgRoom.glass lists panes with this type. The loader relocates the pointers, bgTileSetTextureNums rebases tex and bgAmountGlassLeft counts the solid panes. The full record is BgSmashPane.

### struct BgRoom

```c
struct BgRoom
```

One room of a level: its geometry object, portal list, collision floors and walls, glass panes and bounds.

Behavior:

- levelrooms is indexed by room number from 1. bgLoad points it into the background file; bgTileLoadLevel allocates it and copies the tile rooms into it. The pointed-to data stays in the file or tile buffers, not owned per room.

Invariants:

- The record is 44 bytes, and a null ob ends the room table of a file or tile.

### struct BgFloorList

```c
struct BgFloorList
```

One collision floor polygon of a room.

Behavior:

- The record sits in the level or tile data and is listed by BgRoom.floors. The loader relocates the pointer and transforms tile floors into level space; movement code reads the same record as Floor.

Note: Only bgLoad sets the level-floor bit, and it judges by the first three vertices.

### struct BgWall

```c
struct BgWall
```

One vertical collision wall between two end points with its own top heights.

Behavior:

- The record sits in the level or tile data and is listed by BgRoom.walls. bgTileLoad transforms tile walls into level space; movement code reads it as a float array.

### struct BgPortal

```c
struct BgPortal
```

Pointer hazard: bgPortalDisableFromRooms and bgPortalEnableFromRooms pass the -1 of a failed lookup on as an index, writing through levelportals[-1]. Callers MUST name rooms that share a portal.

A convex polygon opening that joins two rooms for visibility and movement.

Behavior:

- levelportals holds pointers to portals, numbered from 1, inside the level or tile data. bgTileLoadLevel joins open tile border portals that coincide with opposing normals and removes the unmatched ones from the room lists.

### struct BgTilePortal

```c
struct BgTilePortal
```

The room pair at the start of a portal, as tile room renumbering sees it.

Behavior:

- bgTileSetRoomNums adds the tile's roombase to both numbers. The record is the head of a BgPortal.

### struct BgTransformTile

```c
struct BgTransformTile
```

Placement of one map maker tile: which tile, where, how rotated, which doors are sealed and how it is lit.

Behavior:

- bgTileLoadLevel decodes it on the stack from each saved MapTile record and passes it to bgTileLoad and the pad loader; it is not kept.

Note: gridx and gridz come from the record's light effect and light phase bytes, not from grid coordinates.

### struct RoomData

```c
struct RoomData
```

Per-player visibility of one room: portal depth and the screen rectangle it is visible through.

Behavior:

- roomdata holds one array per player, indexed by room number, allocated at level load and rewritten every bgPortalTick for the current player.

Invariants:

- A room is visible when maxx is at least 0, minx is below 640 and minx is below maxx.

### struct BgTile

```c
struct BgTile
```

Working record of one loaded map maker tile before it is merged into the level tables.

Behavior:

- bgTileLoadLevel allocates an array of these, bgTileLoad fills each with pointers into the tile data, the three renumbering passes apply the bases, the tables are copied into the level arrays and the array is freed. The tile data it points to stays allocated.

### struct BgRoomProps

```c
struct BgRoomProps
```

The room prop table: a slot 0 header followed by one prop pointer per room.

Behavior:

- roomprops is allocated at level load with bgNumRooms + 1 words, filled by the room prop creators and dropped by bgEnd unless the level is restarting. The props belong to the prop system.

### struct BgRoomBB

```c
struct BgRoomBB
```

Original bug: bgFloorBBIntersection compares bbmax y with the query maximum y instead of the query minimum, so it rejects rooms whose floors lie below the top of the box.

Bounding boxes of one room's floor polygons and of its walls.

Behavior:

- roombb is indexed by room number and filled once by bgRoomInitBB; the box queries read it. bgPortalInitBB reuses the first two fields, with the same 48-byte stride, for portal boxes in portaldata.

Note: An empty set leaves the minimum at the largest float and the maximum at its negative.

### struct BgChunk

```c
struct BgChunk
```

Header of one tagged chunk in a saved map maker map.

Behavior:

- bgPreload and bgTileLoadLevel walk the chunks in mmtempbuffer, starting 8 bytes in and stopping at the end tag or at offset 8188.

### struct BgInitialLight

```c
struct BgInitialLight
```

Starting light animation of one room on a map maker level.

Behavior:

- bgTileLoadLevel allocates one per room into roomlightinitial (indexed by room number minus 1) from each tile's light settings; the room light code reads it as RoomLightInitial. bgReset clears the pointer before loading, so file levels have none.

### struct BgPoint

```c
struct BgPoint
```

A three-component point used while comparing two tile border portals.

Behavior:

- bgTileLoadLevel accumulates portal centres and extents in stack copies; the constants bgMinStart and bgMaxStart seed the maximum and minimum searches.

### struct BgTextureRef

```c
struct BgTextureRef
```

One entry of a level texture list: a texture number that becomes a cache slot, plus load options.

Behavior:

- The list is in the background or tile data, ended by a negative number. Loading a texture overwrites number with its texture cache slot, which is what drawing then uses.

### struct BgClipVertex

```c
struct BgClipVertex
```

A portal vertex in clip space with its outcode against the current room rectangle.

Behavior:

- bgPortalCalcPos places them in the scratchpad through tpd; entries 0 upwards are the portal's own vertices and new crossing points are taken from index 20. They are valid for one portal only.

### struct BgClipPolygon

```c
struct BgClipPolygon
```

Pointer hazard: There is room for 20 pointers including the repeated one and clipping does not check it.

A polygon being clipped, as an ordered list of vertex pointers.

Behavior:

- bgPortalCalcPos keeps two on the stack and bgPortalPlaneClip copies back and forth between them, one frustum plane at a time.

Invariants:

- vertices[count] repeats vertices[0] so each edge can be read as a pair.

### struct GlassTextureBuffer

```c
struct GlassTextureBuffer
```

View of the current texture cache that exposes its texture records.

Behavior:

- thistexbuf is the TexCache selected by the texture module; bgGlassGfxRoom indexes its records by cache slot.

### struct BgLineVector

```c
struct BgLineVector
```

A three-float vector used as the surface normal during a room line test.

Behavior:

- bgLineTest starts from the constant bgLineUp (straight up) and overwrites it with the normal of the nearest prop hit before normalising it for the caller.

### struct BgGlassHit

```c
struct BgGlassHit
```

One glass pane crossed by the last line test.

Behavior:

- bgLineTest collects up to 5 in the shared glasshits array and bgProcessGlasshits applies the damage afterwards. The next line test overwrites them.

## Functions

None.

---

## Related

- Uses: [dmatag](dmatag.md), [em_layout](em_layout.md), [game_layout](game_layout.md), [ob_layout](ob_layout.md), [preload_layout](preload_layout.md)
- Used By: [bg](../src/bg/bg.md)
- Related Blobs: none
