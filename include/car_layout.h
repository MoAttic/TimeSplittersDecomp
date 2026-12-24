#ifndef CAR_LAYOUT_H
#define CAR_LAYOUT_H

#include "types.h"

#include "prop_layout.h"

/**
 * One 44-byte node of a vehicle path: a leg, a wait or a control command, with parameters that depend on the type.
 * @behavior Level setup data that the car only reads, walked as an array. The path followers consume the leg and wait
 * nodes; updateData consumes the control nodes and computes the arc centre for arc nodes.
 * @hazard pathPosUpdateAbs handles only types 0 to 3 and loops forever on any other type while distance remains. An
 * absolute path MUST NOT let it reach another type.
 */
typedef struct {
    /**
     * 0 straight to pos, 1 arc with increasing heading, 2 arc with decreasing heading, 3 stop, 4 wait, 5 restart from
     * the first node, 6 set pose, 7 jump to node, 8 event (plays sound 3 for id 313, then skips).
     */
    int type;
    /**
     * Absolute paths: end point of a leg. Relative paths: end offset of a straight leg from the leg's start. Type 6:
     * position taken.
     */
    float pos[3];
    /** Path heading in degrees at the end of an arc. Type 6: heading taken. */
    float angle;
    /** Arc radius in world units. */
    float radius;
    /**
     * Arcs: offset in degrees, subtracted from 360 and added to the path heading to give the bearing from the car to the
     * arc centre (type 1 adds 180 more).
     */
    float arcBearing;
    /** Legs: target speed. Type 4: distance to wait out. Type 6: speed taken. */
    float speed;
    /**
     * Legs: target of the third body angle (bodyAngles[0]) and of the first (bodyAngles[1]), in degrees. Type 6: the
     * first and then the third body angle taken.
     */
    float bodyAngles[2];
    /** Legs: target body yaw offset from the path heading in degrees. Type 6: offset taken. Type 7: node index. */
    float yawOffset;
} CarNode;


/**
 * Two points trailing behind the articulated vehicle (id 310), used to pull its trailer.
 * @behavior The vehicle holds two of these, supplied by its setup arguments. Each tick copies the first into the second
 * as the previous positions, then drags the first's points after the vehicle at distances taken from the model's part
 * pivots.
 * @hazard The tick divides by the distance from each point to its leader without testing for zero.
 */
typedef struct {
    /** Point following the vehicle position; the trailer matrix is placed here. */
    float p0[3];
    /** Point following p0; the direction from it to p0 gives the trailer heading. */
    float p1[3];
} CarPair;

/**
 * Per-vehicle driving state of a car prop, as seen by the path followers, the car tick and the hit handler.
 * @behavior One 112-byte slot of levelcars, which propNew hands to each type 256 prop through its type data pointer. The
 * slots are allocated at level load and zeroed on restart; the prop does not free its slot. carPropNew fills it and the
 * car tick updates it. The nodes are level setup data and the trail pairs are not owned by the slot.
 * @hazard propNew takes the next slot without a bounds check and levelcars holds 5 slots, so a level MUST NOT create
 * more than 5 vehicles.
 * @bug In the decreasing-heading arc of pathPosUpdateRel, the negative wrap tests and adjusts the body yaw instead of
 * the path heading, which was just decreased; the yaw is then recomputed.
 */
typedef struct {
    /**
     * 0 selects absolute path nodes, nonzero selects nodes relative to the point where the current leg began. Set from
     * the second argument of carPropNew.
     */
    int pathMode;
    /** First node of the path, the target of restart and jump nodes. */
    CarNode *first;
    /** Holds the fourth argument of carPropNew. Not read back by the car code. */
    int pathDir;
    /** Current node. */
    CarNode *node;
    /** Live trail of the articulated vehicle (id 310), from carPropNew. */
    CarPair *trail;
    /** Receives the previous tick's copy of trail. */
    CarPair *previousTrail;
    /** Holds the last argument of carPropNew. Not read back by the car code. */
    int lastTick;
    /** Centre of the current arc, computed on entering an arc node; used by relative paths. */
    float target[3];
    /** Vehicle position when the current node was entered; origin of relative legs. */
    float last[3];
    /**
     * Body angles in degrees. Index 1 is the yaw, which absolute arc legs advance and relative paths rebuild from the
     * yaw offset and heading; vehicleDamage and the tick build the body matrix from all three.
     */
    float rotation[3];
    /** Distance still to be consumed by a wait node. */
    float waitDistance;
    /** Speed; the tick travels 0.015 units per speed unit per 60 Hz frame and treats 0 as 1. */
    float speed;
    /** Heading of travel along the path in degrees. */
    float heading;
    /** Body yaw offset from the path heading in degrees. */
    float yawOffset;
    /**
     * Height added to the path position, removed before and restored after each path step; carPropNew zeroes it. The
     * taxi (id 311) oscillates it while slow.
     */
    float height;
    /** Frames since the last set-pose node; drives the taxi height oscillation. */
    int frames;
    /** Zeroed by carPropNew and not otherwise accessed. */
    float f58;
    /** Zeroed by carPropNew and not otherwise accessed. */
    float f5c;
    /** Extra Z rotation in degrees caused by hits, added to rotation[2] and multiplied by 0.97 every tick. */
    float turn;
    /** Nearest pad number; each tick picks the closest of it and its linked pads. */
    int curpad;
    /** Helicopter rotor angle in degrees, advanced by 31 per frame. */
    float rotor;
    /** Loop sound handle of the helicopter, repositioned every tick. */
    int sound;
} CarData;

/**
 * A vehicle prop as the car code handles it.
 * @behavior Created by propNew from carPropNew and ticked by carPropTick. Its type data pointer holds the CarData slot.
 */
typedef Prop CarObject;

typedef float (*CarMtxPtr)[4];

/**
 * Three-component float vector for the vehicle hit response.
 * @behavior vehicleDamage copies the constant vehicleForward into one, rotates it by the body matrix and compares it
 * with the hit direction.
 */
typedef struct {
    /** x: X component. y: Y component. z: Z component. */
    float x, y, z;
} VehicleVector;

#endif
