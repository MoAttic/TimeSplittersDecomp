#ifndef MOVE_LAYOUT_H
#define MOVE_LAYOUT_H

/**
 * Movement code's view of a room prop's object instance, used for the room's floor and wall layer mask.
 * @behavior Reached through roomprops[room]->def. The memory belongs to the room prop created by the background code;
 * movement only reads it.
 * @note The member name is misleading: the value is the instance's flags word, which tile levels load from the room
 * seals.
 */
typedef struct {
    /** Unaccessed bytes that place numfloors at byte offset 292. */
    unsigned char pad0[292];
    /**
     * Layer mask of the room, passed to the floor and wall tests to skip polygons whose own mask shares no bit with it.
     */
    unsigned short numfloors;
} RoomDef;

/**
 * Movement code's view of a room prop, used to reach its object instance.
 * @behavior roomprops is an array of pointers to these, indexed by room number. The background code creates and owns
 * the props.
 */
typedef struct {
    /** Unaccessed bytes that place def at byte offset 32. */
    unsigned char pad0[32];
    /** The room prop's object instance. */
    RoomDef *def;
} RoomRef;

/**
 * Movement code's view of a character record, holding the cached floor and collision results of its last move.
 * @behavior The chrinfo array is indexed by character number with this 4624 byte stride. moveTest and moveTestDoSlide
 * read and update these members; the array is owned by the character code.
 * @note The member room does not hold a room number: moveTest stores the value returned by the floor search, which is
 * the pointer to the floor polygon found.
 */
typedef struct {
    /**
     * pad: Unaccessed leading bytes belonging to the character record. blocked: Set to 1 when the last updating move
     * hit something, else 0; a blocked character is treated as moving even when the target equals the start.
     */
    int pad[1125], blocked;
    /** Floor height found by the last updating move. */
    float floor;
    /** Floor polygon under the character, stored as an int; 0 when none. */
    int room;
    /** Prop carrying that floor, or null. */
    void *prop;
    /**
     * pad2: Unaccessed bytes between prop and hit. hit: 1 when the last move struck a prop part, else 0. part: Value
     * returned by propMoveTestRoom for the part that was struck; valid when hit is set.
     */
    int pad2[5], hit, part;
    /** Unaccessed bytes that complete the record stride. */
    int pad3[20];
} SlideChr;

/**
 * One 16 byte DMA tag written into the graphics tag list for the debug cylinder.
 * @behavior moveCylGfx fills the tag at gfxtag to point at a packet from memdbAlloc and then advances gfxtag. The tag
 * list and packet belong to the display list system.
 */
typedef struct {
    /** Number of quadwords to transfer. */
    unsigned short qwc;
    /** pad2: Unwritten byte between the count and the tag id. id: DMA tag id byte; moveCylGfx writes 48 (0x30). */
    unsigned char pad2, id;
    /** Address of the packet to transfer. */
    unsigned int *next;
    /** Upper half of the tag; not written. */
    unsigned int pad[2];
} MoveTag;

/**
 * One corner of a floor polygon in world space.
 * @behavior Stored inline at the end of a Floor. The floor tests read x and z for the point in polygon test and y for
 * the height.
 */
typedef struct {
    /** x: World x coordinate. y: World height. z: World z coordinate. */
    float x, y, z;
} FloorVert;

/**
 * A walkable floor polygon with a layer mask and a variable number of corners.
 * @behavior Floors come as null terminated pointer lists from a room (bgGetFloors) or a prop; movement code only reads
 * them.
 * @invariant A sloped floor needs at least three vertices, because the height is taken from the plane of the first
 * three.
 * @hazard verts is declared with one element but holds nverts; sizeof(Floor) MUST NOT be used to size or step over one.
 */
typedef struct {
    /** Number of vertices in the polygon. */
    unsigned int nverts;
    /** Layer bits; 0 matches every query, otherwise it MUST share a bit with the query mask. */
    unsigned short mask;
    /**
     * Bit 0x10 marks a flat floor whose height is that of the first vertex and which is ignored unless it lies below
     * the position.
     */
    unsigned short flags;
    /** Polygon corners, in order. */
    FloorVert verts[1];
} Floor;

#endif
