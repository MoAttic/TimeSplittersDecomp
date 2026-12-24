#ifndef BG_LAYOUT_H
#define BG_LAYOUT_H

#include "preload_layout.h"

/**
 * Head of a room geometry object inside a level or tile file, as the background loader patches it.
 * @behavior The object lives in the preloaded file data (or in a heap copy of a tile). bgLoad and bgTileLoad relocate
 * it, point it at the level texture list and set the loaded flag; it is then registered as the object of room prop id
 * 512 + room.
 */
struct BgLoadOb {
    /** Object data this view does not access; keeps textures at offset 12. */
    int pad0[3];
    /** Texture list the object draws with; set to leveltextures by bgLoad and to the tile's own list by bgTileLoad. */
    void *textures;
    /** Object data this view does not access; keeps loaded at offset 36. */
    int pad10[5];
    /** Set to 1 by the loader before the object is used. */
    int loaded;
};

/**
 * View of one glass pane as a counted list of 40-byte vertices, used to transform a tile's glass into level space.
 * @behavior bgTileLoad casts each pane of a room to this type and bgGlassTransform multiplies the first three floats of
 * every item by the tile matrix. It overlays BgSmashPane and GlassPanel: count is the word at offset 12 and items are
 * the pane vertices.
 */
typedef struct {
    /** The pane's hit points, texture and material words. */
    unsigned char pad0[12];
    /** Number of vertices to transform; read as unsigned. */
    int count;
    /** The vertices, 40 bytes each; only the leading x, y, z position is changed. */
    unsigned char items[1][40];
} BgGlassList;

/**
 * Trigger volume record of a map maker tile, seen only for its id and room.
 * @behavior bgTileLoad points the tile at the volume array inside the tile file. The same records are transformed
 * through BgVolume, and bgTileSetRoomNums rebases their room numbers.
 * @invariant The record is 44 bytes, the same size as BgVolume.
 */
typedef struct {
    /** Volume id; not accessed through this type. */
    int id;
    /** Room number local to the tile until bgTileSetRoomNums adds the tile's roombase. */
    int room;
    /** Position, direction and angle data, accessed through BgVolume. */
    unsigned char pad8[36];
} BgTileVolume;

/**
 * A placed trigger volume of a level, with a position, a direction and a heading.
 * @behavior For file levels bgLoad points levelvolumes at the array inside the background file and bgGetVolume searches
 * it by id. prop.c reads the same record as DoorVolume to place doors.
 * @note bgVolumeTransform adds a rotation in degrees to ang, while doorNewInVolume converts the same value from radians
 * to degrees.
 * @bug bgTileLoadLevel adds each tile's volume count to bgNumVolumes but never builds levelvolumes, which bgReset left
 * null. On a map maker level whose tiles carry volumes, bgGetVolume reads through a null array.
 */
typedef struct {
    /** Id that bgGetVolume matches. */
    int id;
    /** Holds the room number that BgTileVolume exposes. */
    unsigned char pad4[4];
    /** World position; transformed by the tile matrix for tile volumes. */
    float pos[3];
    /** Direction vector; only rotated by the tile matrix. */
    float dir[3];
    /** Read as the pitch angle through DoorVolume. */
    unsigned char pad20[4];
    /**
     * Heading (yaw) angle; bgVolumeTransform adds the tile rotation and subtracts 360 once if the result reaches 360.
     */
    float ang;
    /** Not read or written; pads the record to 44 bytes. */
    unsigned char pad28[4];
} BgVolume;

/**
 * View of a room prop's object instance that exposes its layer mask.
 * @behavior Reached through BgRoomProp.ob. bgTileSetCreateRoomProps writes the room's door seal mask here, and the
 * movement code reads the same halfword (as RoomDef.numfloors) to filter floors and walls by layer.
 */
typedef struct {
    /** Instance data this view does not access. */
    unsigned char pad0[292];
    /** Layer mask compared with the mask of each floor and wall; set from roomseals on map maker levels. */
    unsigned short flags;
} BgRoomOb;

/**
 * View of the prop that stands for one room, used while creating the room props.
 * @behavior bgCreateRoomProps and bgTileSetCreateRoomProps create one prop per room with propNew (ids from 513),
 * initialise it through this view and store it in roomprops. The prop is a Prop owned by the prop system.
 */
typedef struct {
    /** Prop fields before the room number. */
    unsigned char pad0[12];
    /** Room number, starting at 1. */
    int room;
    /** Prop fields not accessed through this view. */
    unsigned char pad10[16];
    /** The prop's object instance. */
    BgRoomOb *ob;
    /** Prop fields not accessed through this view. */
    unsigned char pad24[100];
    /** Offset of Prop.previousMode; cleared to 0 at creation. */
    int flags;
    /** Offset of Prop.mode; cleared to 0 at creation. */
    int unk8c;
} BgRoomProp;

/**
 * View of a glass pane as its damage value and its four crack decals.
 * @behavior bgRestart resets every pane it visits and bgTick advances broken panes and fades or removes their decals.
 * It overlays BgSmashPane and GlassPanel on the same 196-byte record in the level data.
 * @bug bgRestart visits room indices 0 to bgNumRooms - 1 although rooms are numbered from 1, so the panes of the last
 * room are not reset.
 */
typedef struct {
    /**
     * Damage state: 0 is intact, positive is damage taken, -60 is freshly broken. Negative values count up towards 0 in
     * bgTick at one unit per second.
     */
    float hp;
    /** Pane data accessed through BgSmashPane. */
    unsigned char pad4[172];
    /** Decal handles of the cracks on the pane, -1 for a free slot. */
    int marks[4];
} BgRoomGlassState;

/**
 * View of a player record that exposes the list of rooms that player can currently see.
 * @behavior The players array is allocated by the player module with 1820 bytes per player. bgGetRoomsTick rebuilds
 * count and rooms each tick: rooms with a visible screen rectangle ordered from deepest portal level to nearest,
 * followed by missing portal neighbours of the player's own room.
 * @invariant count never exceeds 212 when neighbours are appended.
 */
typedef struct {
    /** Player data this view does not access. */
    unsigned char pad0[384];
    /** The player's prop; word 3 is its room number, which is replaced by fallback when it is 0. */
    int *prop;
    /** Player data this view does not access. */
    unsigned char pad184[408];
    /** The player's own room number, used when the prop has none. */
    int fallback;
    /** Player data this view does not access. */
    unsigned char pad320[108];
    /** Number of entries in rooms. */
    int count;
    /** Visible room numbers for this player. */
    int rooms[212];
    /** Rest of the player record; keeps the array stride at 1820 bytes. */
    unsigned char pad6e0[60];
} RoomPlayer;

/**
 * Axis-aligned bounding box part of one portal's 48-byte record in portaldata.
 * @behavior bgPortalInitBB fills the boxes at level load (through a BgRoomBB cast) and bgPortalBBIntersection tests
 * against them. Records are indexed by portal number starting at 1; the buffer is allocated by the level loader.
 */
typedef struct {
    /** Minimum x, y, z of the portal vertices. */
    float min[3];
    /** Maximum x, y, z of the portal vertices. */
    float max[3];
    /** The screen rectangle and state words accessed through BgPortalClip. */
    int pad[6];
} BgPortalBounds;

/**
 * Per-frame screen rectangle and visibility state part of one portal's record in portaldata.
 * @behavior bgPortalCalcInit resets every record each visibility pass, bgPortalCalcPos stores the projected rectangle
 * and bgRoomCalcClip merges rectangles of nearer portals into a room rectangle. The state is overwritten for each
 * player in turn.
 */
typedef struct {
    /** The portal bounding box accessed through BgPortalBounds. */
    int pad[6];
    /** Left edge in screen pixels; reset to 640. */
    int left;
    /** Top edge in screen pixels; reset to 224, or 256 on the EU version. */
    int top;
    /** Right edge in screen pixels; reset to -1. */
    int right;
    /** Bottom edge in screen pixels; reset to -1. */
    int bottom;
    /**
     * Reset to 1; 0 once bgPortalCalcBackFace finds the portal enabled and facing the viewer, which allows the depth
     * walk to pass through it.
     */
    int needsClip;
    /**
     * Reset to 0; set to 1 when the portal is rejected (clipped away, off the room rectangle or leading no nearer),
     * which excludes it from room rectangles.
     */
    int traversed;
} BgPortalClip;

/**
 * View of a portal record in portaldata used by the back face walk.
 * @behavior bgPortalCalcBackFace clears needsClip for each enabled portal that faces the viewer. It overlays the
 * BgPortalClip record of the same portal.
 */
typedef struct {
    /** Bounding box and screen rectangle words of the record. */
    int pad[10];
    /** Cleared to 0 when the portal can be walked through; same word as BgPortalClip.needsClip. */
    int needsClip;
    /** Same word as BgPortalClip.traversed; not accessed through this type. */
    int unk2c;
} BgPortalBackFaceState;

typedef float BgPortalMatrix[4][4];

/**
 * View of the current player record with the camera room and matrices that the portal walk needs.
 * @behavior bgPortalTick casts currentplayer to this type, picks the start room and multiplies the two matrices to
 * project the portals. The matrices are not owned by this view.
 */
typedef struct {
    /** Player data not accessed through this view. */
    unsigned char pad00[896];
    /** Room the portal walk starts from; 0 selects fallbackRoom. */
    int viewRoom;
    /** Start room used when viewRoom is 0. */
    int fallbackRoom;
    /** Player data not accessed through this view. */
    unsigned char pad388[856];
    /** First operand of the matrix product used to project portal vertices. */
    BgPortalMatrix *viewMatrix;
    /** Second operand of that product. */
    BgPortalMatrix *projectionMatrix;
} BgPortalPlayer;

/**
 * View of a loaded texture record that exposes the DMA packet which selects the texture.
 * @behavior Reached through thistexbuf when bgGlassGfxRoom queues a pane. The 40-byte records are EmImage entries of
 * the current texture cache, filled by emLoadTexture.
 */
typedef struct {
    /** Image size, clamp and memory address words of EmImage. */
    int pad[8];
    /** Prebuilt command packet, referenced as 8 quadwords (EmImage.commands). */
    void *packet;
    /** EmImage flags, levels and padding bytes; not accessed through this type. */
    int flags;
} GlassTexture;

/**
 * One 40-byte corner of a glass pane, seen for its position only.
 * @behavior Used by the hit test, the break code and the shard particle call; the vertices live in the pane record in
 * level data.
 */
typedef struct {
    /** World position x, y, z. */
    float position[3];
    /** Texture coordinates and colour, accessed through GlassVertex. */
    unsigned char pad0c[28];
} BgSmashVertex;

/**
 * A breakable four-cornered glass pane as the collision and breaking code sees it.
 * @behavior Panes live in the level or tile file and are listed by the null-terminated glass array of their room.
 * bgSmashGlass breaks a pane, bgProcessGlasshits damages it, bgRestart restores it through BgRoomGlassState and bgTick
 * counts it back to 0.
 * @note Only panes with hp of 0 or more take part in hit tests.
 */
typedef struct {
    /** Damage state: 0 or more is solid, -60 is set when broken. */
    float hp;
    /** Index into leveltextures; rebased by the tile's texbase on map maker levels. */
    int texture;
    /** Passed to the shard particles; 0 or 1 selects the drawing program. */
    int material;
    /** Vertex count read through BgGlassList when a tile is transformed. */
    int pad0c;
    /** The four corners in order around the quad. */
    BgSmashVertex vertices[4];
    /** The four crack decal handles, accessed through GlassPaneD and BgRoomGlassState. */
    unsigned char padb0[16];
    /** Passed to the shard particles; bit 0x100 makes a line hit on the pane set glasshitreverse. */
    unsigned int flags;
} BgSmashPane;

/**
 * View of the prop making a melee swing, with the fields the glass swipe test uses.
 * @behavior bgGlassSwipeTestRoom receives a Prop through this type. It clears flag 0x20 around its line-of-sight test
 * so the prop does not block itself, then sets the flag again.
 * @note The flag is set again even if it was clear on entry.
 */
typedef struct {
    /** Prop extref and id. */
    unsigned char pad00[8];
    /** Prop type; 8 means a character, whose glass statistic is credited. */
    int type;
    /** Room the line-of-sight test starts in. */
    int room;
    /** Offset of Prop.flags10; bit 0x20 enables line hits on the prop. */
    unsigned int flags;
    /** Prop fields not accessed through this view. */
    unsigned char pad14[332];
    /** Character record of the prop; word 0 is the character number. Read only for type 8. */
    int *character;
} BgSwipeProp;

/**
 * View of a character model's per-part damage data used to pick a part hit by glass.
 * @behavior Reached from BgMoveChr.damage; bgGlassMoveTestRoom scans it for the first part with a zero entry.
 */
typedef struct {
    /** Data not accessed through this view. */
    unsigned char pad00[32];
    /** One word per model part; a part whose word is 0 is reported to chrSetLastHitPart. */
    int *hit;
} BgMoveDamage;

/**
 * View of a character's object instance with its part count and damage data.
 * @behavior Reached from BgMoveProp.chr when a moving character breaks glass. Nothing is written through it.
 */
typedef struct {
    /** Points to the model data; its first word is the number of parts. */
    int *parts;
    /** Instance data not accessed through this view. */
    unsigned char pad04[88];
    /** Per-part damage data of the instance. */
    BgMoveDamage *damage;
} BgMoveChr;

/**
 * View of a character's prop used to reach its object instance.
 * @behavior Reached from BgMoveChrInfo.prop by bgGlassMoveTestRoom, which also passes the pointer to propDamage.
 */
typedef struct {
    /** Prop fields before the object pointer. */
    unsigned char pad00[32];
    /** The prop's object instance (offset of Prop.ob). */
    BgMoveChr *chr;
} BgMoveProp;

/**
 * View of one 4624-byte character record that exposes the character's prop.
 * @behavior bg.c declares chrinfo with this type and indexes it by character number when a moving character runs into
 * glass. The records are owned by the character code.
 */
typedef struct {
    /** Character data not accessed through this view. */
    unsigned char pad0000[3020];
    /** The character's prop. */
    BgMoveProp *prop;
    /** Rest of the record; keeps the array stride at 4624 bytes. */
    unsigned char pad0bd0[1600];
} BgMoveChrInfo;

/**
 * View of a glass pane as its crack decal slots.
 * @behavior bgProcessGlasshits uses it to put a new crack decal into the first free slot. It overlays offset 176 of the
 * pane record.
 */
typedef struct {
    /** Pane header and vertices. */
    unsigned char pad0[176];
    /** Decal handles from decalNewGlassDecal, -1 for a free slot; a fifth crack is not drawn. */
    int decals[4];
} GlassPaneD;

/**
 * View of the current game settings with the two values that control whether broken glass comes back.
 * @behavior bg.c declares curgameparms with this type and only bgTick reads it. In game type 7, or with flag 0x40 set,
 * a broken pane stops counting up half a second after it broke and so stays broken.
 */
typedef struct {
    /** Game settings not accessed through this view. */
    unsigned char pad00[72];
    /** Game type number; 7 keeps glass broken. */
    int gametype;
    /** Settings word not accessed through this view. */
    int pad4c;
    /** Game option bits; bit 0x40 keeps glass broken. */
    unsigned int flags;
} BgGameParms;

/**
 * Common head of a glass pane record: damage value and texture index.
 * @behavior BgRoom.glass lists panes with this type. The loader relocates the pointers, bgTileSetTextureNums rebases
 * tex and bgAmountGlassLeft counts the solid panes. The full record is BgSmashPane.
 */
typedef struct {
    /** Damage state; 0 or more means the pane is still solid. */
    float hp;
    /** Index into leveltextures. */
    int tex;
} BgGlass;

/**
 * One room of a level: its geometry object, portal list, collision floors and walls, glass panes and bounds.
 * @behavior levelrooms is indexed by room number from 1. bgLoad points it into the background file; bgTileLoadLevel
 * allocates it and copies the tile rooms into it. The pointed-to data stays in the file or tile buffers, not owned per
 * room.
 * @invariant The record is 44 bytes, and a null ob ends the room table of a file or tile.
 */
typedef struct {
    /** Room geometry object. */
    struct BgLoadOb *ob;
    /** Counted list: word 0 is the number of portals, followed by that many portal numbers. */
    int *portals;
    /** Null-terminated array of floor polygons, or null. */
    struct BgFloorList **floors;
    /** Null-terminated array of walls, or null. */
    struct BgWall **walls;
    /** Null-terminated array of glass panes, or null. */
    BgGlass **glass;
    /** Minimum x, y, z of the room, used to find rooms overlapping a box. */
    float bbmin[3];
    /** Maximum x, y, z of the room; MUST follow bbmin, as bgRoombbTransform treats both as six floats. */
    float bbmax[3];
} BgRoom;

/**
 * One collision floor polygon of a room.
 * @behavior The record sits in the level or tile data and is listed by BgRoom.floors. The loader relocates the pointer
 * and transforms tile floors into level space; movement code reads the same record as Floor.
 * @note Only bgLoad sets the level-floor bit, and it judges by the first three vertices.
 */
typedef struct BgFloorList {
    /** Number of vertices. */
    int count;
    /** Layer mask (Floor.mask); 0 matches any room, otherwise it must share a bit with the room's layer mask. */
    unsigned short pad4;
    /** Bit 0x10 marks a horizontal floor whose height is that of the first vertex. */
    unsigned short flags;
    /** Vertex positions x, y, z; declared with three, count entries follow. */
    float verts[3][3];
} BgFloorList;

/**
 * One vertical collision wall between two end points with its own top heights.
 * @behavior The record sits in the level or tile data and is listed by BgRoom.walls. bgTileLoad transforms tile walls
 * into level space; movement code reads it as a float array.
 */
typedef struct BgWall {
    /**
     * Low halfword is the layer mask tested against the room's mask (0 always collides); the high halfword is not read
     * by the wall code here.
     */
    int flags;
    /** First end point x, y, z, with y the bottom of the wall. */
    float vert1[3];
    /** Top height (y) at the first end. */
    float h1;
    /** Second end point x, y, z. */
    float vert2[3];
    /** Top height (y) at the second end. */
    float h2;
} BgWall;

/**
 * A convex polygon opening that joins two rooms for visibility and movement.
 * @behavior levelportals holds pointers to portals, numbered from 1, inside the level or tile data. bgTileLoadLevel
 * joins open tile border portals that coincide with opposing normals and removes the unmatched ones from the room
 * lists.
 * @hazard bgPortalDisableFromRooms and bgPortalEnableFromRooms pass the -1 of a failed lookup on as an index, writing
 * through levelportals[-1]. Callers MUST name rooms that share a portal.
 */
typedef struct {
    /** First room number; negative while a tile border is still open. */
    int r1;
    /** Second room number; negative while a tile border is still open. */
    int r2;
    /** Plane normal; faces distinguish the two sides, with the test sense reversed for r1. */
    float normal[3];
    /** Number of polygon vertices. */
    short numverts;
    /** Bit 0 set means the portal is disabled and not walked for visibility. */
    unsigned short flags;
    /** Vertex positions; declared with one, numverts entries follow. */
    float verts[1][3];
} BgPortal;

/**
 * The room pair at the start of a portal, as tile room renumbering sees it.
 * @behavior bgTileSetRoomNums adds the tile's roombase to both numbers. The record is the head of a BgPortal.
 */
typedef struct {
    /** First room; left unchanged when negative (open border). */
    int r1;
    /** Second room; left unchanged when negative (open border). */
    int r2;
} BgTilePortal;

/**
 * Placement of one map maker tile: which tile, where, how rotated, which doors are sealed and how it is lit.
 * @behavior bgTileLoadLevel decodes it on the stack from each saved MapTile record and passes it to bgTileLoad and the
 * pad loader; it is not kept.
 * @note gridx and gridz come from the record's light effect and light phase bytes, not from grid coordinates.
 */
typedef struct {
    /** Tile type index 0 to 20 into the tile file name, pad and copy count tables. */
    int id;
    /**
     * x: World x offset, the saved grid byte times 5. y: World y offset, the saved level byte times 4. z: World z
     * offset, the saved grid byte times 5.
     */
    float x,y,z;
    /** Rotation 0 to 3 in steps of 90 degrees. */
    int rot;
    /** Door seal mask of the tile; also becomes the layer mask of its rooms. */
    unsigned short seal;
    /**
     * colour: Light colour; when nonzero the room objects are tinted with it. gridx: Light effect preset number. gridz:
     * Light effect phase step.
     */
    int colour, gridx, gridz;
} BgTransformTile;

/**
 * Per-player visibility of one room: portal depth and the screen rectangle it is visible through.
 * @behavior roomdata holds one array per player, indexed by room number, allocated at level load and rewritten every
 * bgPortalTick for the current player.
 * @invariant A room is visible when maxx is at least 0, minx is below 640 and minx is below maxx.
 */
typedef struct {
    /** Greatest portal depth found from the camera room (0); -1 when not reached. */
    int level;
    /** Left edge in screen pixels. */
    int minx;
    /** Top edge in screen pixels. */
    int minY;
    /** Right edge in screen pixels; -1 when the room is not visible. */
    int maxx;
    /** Bottom edge in screen pixels. */
    int maxY;
} RoomData;

/**
 * Working record of one loaded map maker tile before it is merged into the level tables.
 * @behavior bgTileLoadLevel allocates an array of these, bgTileLoad fills each with pointers into the tile data, the
 * three renumbering passes apply the bases, the tables are copied into the level arrays and the array is freed. The
 * tile data it points to stays allocated.
 */
typedef struct {
    /** Tile room table, numbered from 1 and ended by a null ob. */
    BgRoom *rooms;
    /** Tile portal pointer table, numbered from 1 and ended by null. */
    BgTilePortal **portals;
    /** Tile texture references, ended by a negative number. */
    int (*textures)[4];
    /** Tile trigger volumes, or null. */
    BgTileVolume *volumes;
    /** Number of rooms in the tile. */
    int numrooms;
    /** Number of portals in the tile. */
    int numportals;
    /** Number of texture references. */
    int numtextures;
    /** Number of volumes. */
    int numvolumes;
    /** Level room number offset added to the tile's local room numbers. */
    int roombase;
    /** Level portal number offset of the tile. */
    int portalbase;
    /** Level texture index offset of the tile. */
    int texbase;
    /**
     * x: Light effect preset of the tile (BgTransformTile.gridx). z: 11 minus the light phase step; divided by 12 to
     * give the starting phase.
     */
    int x,z;
    /** Door seal mask, stored in roomseals for each room of the tile. */
    unsigned short seal;
    /** Light colour of the tile. */
    int colour;
} BgTile;

/**
 * The room prop table: a slot 0 header followed by one prop pointer per room.
 * @behavior roomprops is allocated at level load with bgNumRooms + 1 words, filled by the room prop creators and
 * dropped by bgEnd unless the level is restarting. The props belong to the prop system.
 */
typedef struct {
    /** Slot 0 of the table; written as null and not used as a count. */
    int count;
    /** Prop of each room; props[i] is room i + 1. */
    BgRoomProp *props[1];
} BgRoomProps;

/**
 * Bounding boxes of one room's floor polygons and of its walls.
 * @behavior roombb is indexed by room number and filled once by bgRoomInitBB; the box queries read it. bgPortalInitBB
 * reuses the first two fields, with the same 48-byte stride, for portal boxes in portaldata.
 * @note An empty set leaves the minimum at the largest float and the maximum at its negative.
 * @bug bgFloorBBIntersection compares bbmax y with the query maximum y instead of the query minimum, so it rejects
 * rooms whose floors lie below the top of the box.
 */
typedef struct {
    /** Minimum x, y, z of the floor vertices. */
    float bbmin[3];
    /** Maximum x, y, z of the floor vertices. */
    float bbmax[3];
    /** Minimum x, y, z of the wall end points. */
    float wallbbmin[3];
    /** Maximum x and z of the wall end points; y is the highest wall top. */
    float wallbbmax[3];
} BgRoomBB;

/**
 * View of a tile placement with just the translation and quarter-turn needed to move a room box.
 * @behavior bgTileLoad casts its BgTransformTile to this type for bgRoombbTransform, which only reads it.
 */
typedef struct {
    /** The tile type id. */
    int pad;
    /** World x offset added to the rotated box. */
    float x;
    /** World y offset added to both heights. */
    float y;
    /** World z offset added to the rotated box. */
    float z;
    /** Quarter turns 0 to 3; other values leave the box unchanged. */
    int rotation;
} BgRoomTransform;

/**
 * Header of one tagged chunk in a saved map maker map.
 * @behavior bgPreload and bgTileLoadLevel walk the chunks in mmtempbuffer, starting 8 bytes in and stopping at the end
 * tag or at offset 8188.
 */
typedef struct {
    /** 0x1324627 map header, 0x1324628 tile list, 0x1324629 end of map. */
    int type;
    /** Payload bytes that follow this header. */
    int size;
} BgChunk;

/**
 * Starting light animation of one room on a map maker level.
 * @behavior bgTileLoadLevel allocates one per room into roomlightinitial (indexed by room number minus 1) from each
 * tile's light settings; the room light code reads it as RoomLightInitial. bgReset clears the pointer before loading,
 * so file levels have none.
 */
typedef struct {
    /** 0 steady, 1 sine pulse, 2 square blink, 3 random flicker. */
    int mode;
    /**
     * speed: Animation rate in cycles per second for modes 1 and 2. phase: Starting phase 0 to 1; the level for mode 0
     * and the on probability for mode 3.
     */
    float speed, phase;
    /**
     * mask: Written as 0xff101010; this is the col1 colour of RoomLightInitial. base: Written as 0xffffffff; this is
     * the col2 colour of RoomLightInitial. colour: The tile light colour; its RGB bytes are reported as the room
     * colour.
     */
    unsigned int mask, base, colour;
} BgInitialLight;

/**
 * A three-component point used while comparing two tile border portals.
 * @behavior bgTileLoadLevel accumulates portal centres and extents in stack copies; the constants bgMinStart and
 * bgMaxStart seed the maximum and minimum searches.
 */
typedef struct {
    /** x, y, z components. */
    float v[3];
} BgPoint;

/**
 * One entry of a level texture list: a texture number that becomes a cache slot, plus load options.
 * @behavior The list is in the background or tile data, ended by a negative number. Loading a texture overwrites number
 * with its texture cache slot, which is what drawing then uses.
 */
typedef struct {
    /** Texture file number before loading, texture cache slot afterwards; negative ends the list. */
    int number;
    /**
     * Load options: clamp S, clamp T and a word with flag bits (0x10000000 load from memory, 0x20000000 nearest
     * filtering) whose low byte is the surface type.
     */
    int data[3];
} BgTextureRef;

/**
 * A portal vertex in clip space with its outcode against the current room rectangle.
 * @behavior bgPortalCalcPos places them in the scratchpad through tpd; entries 0 upwards are the portal's own vertices
 * and new crossing points are taken from index 20. They are valid for one portal only.
 */
typedef struct {
    /** Clip space x. */
    float x;
    /** Clip space y. */
    float y;
    /** Clip space z. */
    float z;
    /** Clip space w; negative means behind the eye. */
    float w;
    /** Outside bits: 1 top, 2 bottom, 4 left, 8 right, 16 behind the eye. */
    int code;
} BgClipVertex;

/**
 * A polygon being clipped, as an ordered list of vertex pointers.
 * @behavior bgPortalCalcPos keeps two on the stack and bgPortalPlaneClip copies back and forth between them, one
 * frustum plane at a time.
 * @invariant vertices[count] repeats vertices[0] so each edge can be read as a pair.
 * @hazard There is room for 20 pointers including the repeated one and clipping does not check it.
 */
typedef struct {
    /** Pointers into the scratchpad vertex pool. */
    BgClipVertex *vertices[20];
    /** Number of distinct vertices. */
    int count;
} BgClipPolygon;

typedef unsigned int GWord;

/**
 * One drawable corner of a glass pane: position, texture coordinates and colour.
 * @behavior Part of the pane record in level data; bgGlassGfxRoom copies it into the vertex packet.
 */
typedef struct {
    /**
     * position: World position x, y, z. st: Texture coordinates, three floats sent to the vector unit. colour: RGBA
     * factors scaled by 127; used for vertex colours only on the US 1.1 version.
     */
    float position[3], st[3], colour[4];
} GlassVertex;

/**
 * A glass pane as the renderer sees it: damage value, texture, material and four vertices.
 * @behavior bgGlassGfxRoom walks the room's pane list through this type. Panes with hp below -2 are not drawn and those
 * from -2 to 0 fade back in.
 * @note A material other than 0 or 1 leaves the program selector at its earlier or uninitialised value.
 */
typedef struct {
    /** Damage state; negative while broken. */
    float hp;
    /**
     * texture: Index into leveltextures. material: 0 or 1, choosing between two drawing programs. pad: Vertex count
     * used when a tile is transformed; not read here.
     */
    int texture, material, pad;
    /** The four corners. */
    GlassVertex v[4];
} GlassPanel;

/**
 * A source chain DMA tag written into the draw list.
 * @behavior gfxtag points at the next free tag; drawing code fills it and advances it. bgGlassGfxRoom only emits
 * reference tags (id 48).
 */
typedef struct {
    /** Number of quadwords to transfer. */
    unsigned short qwc;
    /** pad: Not written. id: DMA tag id byte; 48 references data at another address. */
    unsigned char pad, id;
    /** Address of the referenced data. */
    void *next;
    /** Upper half of the quadword; not written here. */
    int reserved[2];
} GlassTag;

/**
 * View of the current texture cache that exposes its texture records.
 * @behavior thistexbuf is the TexCache selected by the texture module; bgGlassGfxRoom indexes its records by cache
 * slot.
 */
typedef struct {
    /** Command packet memory of the cache; not accessed through this type. */
    void *entries;
    /** Array of 40-byte texture records. */
    GlassTexture *texs;
} GlassTextureBuffer;

/**
 * A three-float vector used as the surface normal during a room line test.
 * @behavior bgLineTest starts from the constant bgLineUp (straight up) and overwrites it with the normal of the nearest
 * prop hit before normalising it for the caller.
 */
typedef struct {
    /** x: X component. y: Y component. z: Z component. */
    float x, y, z;
} BgLineVector;

/**
 * One glass pane crossed by the last line test.
 * @behavior bgLineTest collects up to 5 in the shared glasshits array and bgProcessGlasshits applies the damage
 * afterwards. The next line test overwrites them.
 */
typedef struct {
    /** Point where the line meets the pane. */
    float position[3];
    /** Direction vector of the tested line. */
    float delta[3];
    /** Unit normal of the pane. */
    float normal[3];
    /** Room that holds the pane. */
    int room;
    /** Position of the pane in that room's glass list. */
    int index;
} BgGlassHit;

#endif
