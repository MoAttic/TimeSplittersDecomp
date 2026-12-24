<!-- cakeunbake:generated, do not edit by hand -->

[Prev](anim_layout.md) | [Up](../Home.md) | [Next](blastring_layout.md)

# bg_layout

Source: `include/bg_layout.h`

## Data

### struct BgLoadOb

```c
struct BgLoadOb
```

Head of a room geometry object inside a level or tile file, as the background loader patches it.

Behavior:

- The object lives in the preloaded file data (or in a heap copy of a tile). bgLoad and bgTileLoad relocate it, point it at the level texture list and set the loaded flag; it is then registered as the object of room prop id 512 + room.

### struct BgGlassList

```c
struct BgGlassList
```

View of one glass pane as a counted list of 40-byte vertices, used to transform a tile's glass into level space.

Behavior:

- bgTileLoad casts each pane of a room to this type and bgGlassTransform multiplies the first three floats of every item by the tile matrix. It overlays BgSmashPane and GlassPanel: count is the word at offset 12 and items are the pane vertices.

### struct BgTileVolume

```c
struct BgTileVolume
```

Trigger volume record of a map maker tile, seen only for its id and room.

Behavior:

- bgTileLoad points the tile at the volume array inside the tile file. The same records are transformed through BgVolume, and bgTileSetRoomNums rebases their room numbers.

Invariants:

- The record is 44 bytes, the same size as BgVolume.

### struct BgVolume

```c
struct BgVolume
```

Original bug: bgTileLoadLevel adds each tile's volume count to bgNumVolumes but never builds levelvolumes, which bgReset left null. On a map maker level whose tiles carry volumes, bgGetVolume reads through a null array.

A placed trigger volume of a level, with a position, a direction and a heading.

Behavior:

- For file levels bgLoad points levelvolumes at the array inside the background file and bgGetVolume searches it by id. prop.c reads the same record as DoorVolume to place doors.

Note: bgVolumeTransform adds a rotation in degrees to ang, while doorNewInVolume converts the same value from radians to degrees.

### struct BgRoomOb

```c
struct BgRoomOb
```

View of a room prop's object instance that exposes its layer mask.

Behavior:

- Reached through BgRoomProp.ob. bgTileSetCreateRoomProps writes the room's door seal mask here, and the movement code reads the same halfword (as RoomDef.numfloors) to filter floors and walls by layer.

### struct BgRoomProp

```c
struct BgRoomProp
```

View of the prop that stands for one room, used while creating the room props.

Behavior:

- bgCreateRoomProps and bgTileSetCreateRoomProps create one prop per room with propNew (ids from 513), initialise it through this view and store it in roomprops. The prop is a Prop owned by the prop system.

### struct BgRoomGlassState

```c
struct BgRoomGlassState
```

Original bug: bgRestart visits room indices 0 to bgNumRooms - 1 although rooms are numbered from 1, so the panes of the last room are not reset.

View of a glass pane as its damage value and its four crack decals.

Behavior:

- bgRestart resets every pane it visits and bgTick advances broken panes and fades or removes their decals. It overlays BgSmashPane and GlassPanel on the same 196-byte record in the level data.

### struct RoomPlayer

```c
struct RoomPlayer
```

View of a player record that exposes the list of rooms that player can currently see.

Behavior:

- The players array is allocated by the player module with 1820 bytes per player. bgGetRoomsTick rebuilds count and rooms each tick: rooms with a visible screen rectangle ordered from deepest portal level to nearest, followed by missing portal neighbours of the player's own room.

Invariants:

- count never exceeds 212 when neighbours are appended.

### struct BgPortalBounds

```c
struct BgPortalBounds
```

Axis-aligned bounding box part of one portal's 48-byte record in portaldata.

Behavior:

- bgPortalInitBB fills the boxes at level load (through a BgRoomBB cast) and bgPortalBBIntersection tests against them. Records are indexed by portal number starting at 1; the buffer is allocated by the level loader.

### struct BgPortalClip

```c
struct BgPortalClip
```

Per-frame screen rectangle and visibility state part of one portal's record in portaldata.

Behavior:

- bgPortalCalcInit resets every record each visibility pass, bgPortalCalcPos stores the projected rectangle and bgRoomCalcClip merges rectangles of nearer portals into a room rectangle. The state is overwritten for each player in turn.

### struct BgPortalBackFaceState

```c
struct BgPortalBackFaceState
```

View of a portal record in portaldata used by the back face walk.

Behavior:

- bgPortalCalcBackFace clears needsClip for each enabled portal that faces the viewer. It overlays the BgPortalClip record of the same portal.

### struct BgPortalPlayer

```c
struct BgPortalPlayer
```

View of the current player record with the camera room and matrices that the portal walk needs.

Behavior:

- bgPortalTick casts currentplayer to this type, picks the start room and multiplies the two matrices to project the portals. The matrices are not owned by this view.

### struct GlassTexture

```c
struct GlassTexture
```

View of a loaded texture record that exposes the DMA packet which selects the texture.

Behavior:

- Reached through thistexbuf when bgGlassGfxRoom queues a pane. The 40-byte records are EmImage entries of the current texture cache, filled by emLoadTexture.

### struct BgSmashVertex

```c
struct BgSmashVertex
```

One 40-byte corner of a glass pane, seen for its position only.

Behavior:

- Used by the hit test, the break code and the shard particle call; the vertices live in the pane record in level data.

### struct BgSmashPane

```c
struct BgSmashPane
```

A breakable four-cornered glass pane as the collision and breaking code sees it.

Behavior:

- Panes live in the level or tile file and are listed by the null-terminated glass array of their room. bgSmashGlass breaks a pane, bgProcessGlasshits damages it, bgRestart restores it through BgRoomGlassState and bgTick counts it back to 0.

Note: Only panes with hp of 0 or more take part in hit tests.

### struct BgSwipeProp

```c
struct BgSwipeProp
```

View of the prop making a melee swing, with the fields the glass swipe test uses.

Behavior:

- bgGlassSwipeTestRoom receives a Prop through this type. It clears flag 0x20 around its line-of-sight test so the prop does not block itself, then sets the flag again.

Note: The flag is set again even if it was clear on entry.

### struct BgMoveDamage

```c
struct BgMoveDamage
```

View of a character model's per-part damage data used to pick a part hit by glass.

Behavior:

- Reached from BgMoveChr.damage; bgGlassMoveTestRoom scans it for the first part with a zero entry.

### struct BgMoveChr

```c
struct BgMoveChr
```

View of a character's object instance with its part count and damage data.

Behavior:

- Reached from BgMoveProp.chr when a moving character breaks glass. Nothing is written through it.

### struct BgMoveProp

```c
struct BgMoveProp
```

View of a character's prop used to reach its object instance.

Behavior:

- Reached from BgMoveChrInfo.prop by bgGlassMoveTestRoom, which also passes the pointer to propDamage.

### struct BgMoveChrInfo

```c
struct BgMoveChrInfo
```

View of one 4624-byte character record that exposes the character's prop.

Behavior:

- bg.c declares chrinfo with this type and indexes it by character number when a moving character runs into glass. The records are owned by the character code.

### struct GlassPaneD

```c
struct GlassPaneD
```

View of a glass pane as its crack decal slots.

Behavior:

- bgProcessGlasshits uses it to put a new crack decal into the first free slot. It overlays offset 176 of the pane record.

### struct BgGameParms

```c
struct BgGameParms
```

View of the current game settings with the two values that control whether broken glass comes back.

Behavior:

- bg.c declares curgameparms with this type and only bgTick reads it. In game type 7, or with flag 0x40 set, a broken pane stops counting up half a second after it broke and so stays broken.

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

### struct BgRoomTransform

```c
struct BgRoomTransform
```

View of a tile placement with just the translation and quarter-turn needed to move a room box.

Behavior:

- bgTileLoad casts its BgTransformTile to this type for bgRoombbTransform, which only reads it.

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

### struct GlassVertex

```c
struct GlassVertex
```

One drawable corner of a glass pane: position, texture coordinates and colour.

Behavior:

- Part of the pane record in level data; bgGlassGfxRoom copies it into the vertex packet.

### struct GlassPanel

```c
struct GlassPanel
```

A glass pane as the renderer sees it: damage value, texture, material and four vertices.

Behavior:

- bgGlassGfxRoom walks the room's pane list through this type. Panes with hp below -2 are not drawn and those from -2 to 0 fade back in.

Note: A material other than 0 or 1 leaves the program selector at its earlier or uninitialised value.

### struct GlassTag

```c
struct GlassTag
```

A source chain DMA tag written into the draw list.

Behavior:

- gfxtag points at the next free tag; drawing code fills it and advances it. bgGlassGfxRoom only emits reference tags (id 48).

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

- Uses: [preload_layout](preload_layout.md)
- Used By: [bg](../src/bg/bg.md)
- Related Blobs: none
