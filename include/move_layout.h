#ifndef MOVE_LAYOUT_H
#define MOVE_LAYOUT_H

#include "prop_layout.h"
#include "dmatag.h"

struct Bullet;

/**
 * A room prop's object instance, whose flags word is the room's layer mask: floor and wall tests skip polygons whose own
 * mask shares no bit with it.
 */
typedef ObInstance RoomDef;

/** A room prop of the roomprops array, indexed by room number, whose ob is its RoomDef. */
typedef Prop RoomRef;

/**
 * Movement code's view of a character record, holding the cached floor and collision results of its last move.
 * @behavior The chrinfo array is indexed by character number with this 4624 byte stride. moveTest and moveTestDoSlide
 * read and update these members; the array is owned by the character code.
 * @note The member room does not hold a room number: moveTest stores the value returned by the floor search, which is
 * the pointer to the floor polygon found.
 */
typedef struct {
    int pad[1125];
    /**
     * Set to 1 when the last updating move hit something, else 0; a blocked character is treated as moving even when the
     * target equals the start.
     */
    int blocked;
    /** Floor height found by the last updating move. */
    float floor;
    /** Floor polygon under the character, stored as an int; 0 when none. */
    int room;
    /** Prop carrying that floor, or null. */
    void *prop;
    /** spawnfx: Spawn effect handle. effect: Second effect handle. */
    void *spawnfx, *effect;
    /** Suppresses the next spawn effect. */
    int skipSpawnfx;
    int pad2[2];
    /**
     * hit: 1 when the last move struck a prop part, else 0. part: Value returned by propMoveTestRoom for the part that
     * was struck; valid when hit is set.
     */
    int hit, part;
    /** Remote mine bullets placed by the character, or 0 for a free slot. */
    struct Bullet *mines[20];
} SlideChr;

/** The DMA tag moveCylGfx fills at gfxtag, with id 48, to send a packet from memdbAlloc. */
typedef DmaTagPtr MoveTag;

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
