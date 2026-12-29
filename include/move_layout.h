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
