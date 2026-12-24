#ifndef CAR_LAYOUT_H
#define CAR_LAYOUT_H

#include "types.h"

/**
 * Per-vehicle driving state of a car prop, as seen by the path followers and the hit handler.
 * @behavior One 112-byte slot of levelcars, which propNew hands to each type 256 prop through its door pointer. The
 * slots are allocated at level load and zeroed on restart; the prop does not free its slot. carPropNew fills it and the
 * car tick updates it. CarPathData and CarTickData are other views of the same bytes.
 * @hazard propNew takes the next slot without a bounds check and levelcars holds 5 slots, so a level MUST NOT create
 * more than 5 vehicles.
 */
typedef struct {
    /**
     * 0 selects absolute path nodes, nonzero selects nodes relative to the point where the current leg began. Set from
     * the second argument of carPropNew.
     */
    int pathMode;
    /** Address of the first path node, stored by carPropNew; read through CarPathData.first. */
    int pathSeg;
    /** Holds the fourth argument of carPropNew. Not read back by the car code. */
    int pathDir;
    /** Address of the current path node. */
    int node;
    /** Address of the first CarPair trail of vehicle id 310, from carPropNew; read through CarTickData.a. */
    int nodeFlags;
    /** Address of the second CarPair trail of vehicle id 310, from carPropNew; read through CarTickData.b. */
    int nodeIndex;
    /** Holds the last argument of carPropNew. Not read back by the car code. */
    int lastTick;
    /** Covered by CarPathData.target and CarPathData.last. */
    u8 pad1c[0x34 - 0x1c];
    /**
     * Body angles in degrees. Index 1 is the yaw, which absolute arc legs advance; vehicleDamage and the tick build the
     * body matrix from all three.
     */
    float rotation[3];
    /**
     * Holds the wait distance (0x40), speed (0x44), path heading (0x48) and yaw offset (0x4c), accessed through
     * CarPathData.
     */
    u8 pad40[0x50 - 0x40];
    /**
     * Height added to the path position, removed before and restored after each path step; carPropNew zeroes it. The
     * taxi (id 311) oscillates it while slow.
     */
    float f50;
    /** Frame counter of the current pose, accessed as an integer through CarTickData.frames and CarPathData.elapsed. */
    float f54;
    /** Zeroed by carPropNew and not otherwise accessed. */
    float f58;
    /** Zeroed by carPropNew and not otherwise accessed. */
    float f5c;
    /** Extra Z rotation in degrees caused by hits, added to rotation[2] and multiplied by 0.97 every tick. */
    float turn;
    /** Despite the name, the pad number nearest the vehicle; accessed as CarTickData.curpad. */
    int heading;
    /** Helicopter rotor angle in degrees, accessed as CarTickData.rotor; carPropNew zeroes it. */
    float f68;
    /** Handle of the helicopter loop sound, accessed as CarTickData.sound. */
    int reserved6C;
} CarData;

/**
 * Header of a vehicle's loaded model, giving the sizes of its part table and matrix array.
 * @behavior Belongs to the object model loaded for the prop; car code only reads it. An array of n CarPart records lies
 * immediately before this header in memory.
 */
typedef struct {
    /** Number of CarPart records preceding the header. */
    int n;
    /** Number of matrices in the instance; the tick rebuilds this many for ids 312 and 313. */
    int count;
} CarModel;

/**
 * Car code's view of a vehicle's object instance: its model, per-part matrices and part visibility mask.
 * @behavior Created by obInstNew through propNew. The car tick rewrites the matrices every frame to pose the body,
 * wheels, trailer and rotors.
 */
typedef struct {
    /** Model header of the instance. */
    CarModel *model;
    /** Array of 4x4 matrices, one for each of model->count, owned by the instance. */
    float (*mtx)[4][4];
    /** Not accessed by the car code; keeps flags at offset 292. */
    u8 pad8[292 - 8];
    /**
     * Part visibility mask: a model part with a nonzero mask is drawn only if the two share a bit. carPropNew clears it
     * for ids 312 and 313; the tick sets bits 0x2, 0x4 and 0x8 from three sine waves to blink them.
     */
    u16 flags;
} CarObInst;

/**
 * Car code's overlay of a vehicle Prop.
 * @behavior Created by propNew from carPropNew and ticked by carPropTick. Several member names do not match the Prop
 * member at the same offset; the field lines give the real meaning.
 */
typedef struct {
    /** Prop extref; not accessed through this type. */
    int pad0;
    /**
     * Prop id. The car code special-cases 310 (articulated vehicle with trailer), 311 (taxi), 312 (helicopter) and 313.
     */
    int id;
    /** Prop type; not accessed through this type. */
    int pad8;
    /**
     * Despite the name, this offset is Prop.room. carPropNew sets the room to 212 for id 313 and, with fewer than 3
     * players, for id 312 (0 otherwise).
     */
    int health;
    /** Prop.flags10. carPropNew adds 0x10 for the taxi, 0x40000010 for the helicopter and 0x40000000 for id 313. */
    int flags;
    /** Prop previousFlags, extraFlags and flags; not accessed through this type. */
    int rotAxis[3];
    /** Object instance of the vehicle (Prop.ob). */
    CarObInst *obinst;
    /** Prop.basePos; not accessed through this type. */
    int rotDelta[3];
    /** World position, advanced along the path. */
    float pos[3];
    /**
     * Spans Prop members from 0x3c up to the door pointer. Only index 4 (Prop.yaw) is written, set to 0 each tick for
     * id 310.
     */
    int unk3c[73];
    /** The vehicle's levelcars slot (Prop.door); not owned by the prop. */
    CarData *cardata;
    /** Prop handlerFlags and the start of the handler table; not accessed through this type. */
    int wheelState[11];
    /**
     * Damage callback (Prop.handlers[3].damage). carPropNew installs taxiDamage or copterDamage; propDamage calls it.
     */
    void (*damage_fn)(void *, ...);
    /** Rest of the handler table and following Prop members; not accessed through this type. */
    int suspension[26];
    /** X of the prop's bounds centre (despite the name); used to pick the starting pad. */
    float bb_min_x;
    /** Y of the prop's bounds centre (despite the name); not accessed through this type. */
    float steerAngle;
    /** Z of the prop's bounds centre (despite the name); used to pick the starting pad. */
    float bb_min_z;
} CarObject;

/**
 * One 44-byte node of an absolute vehicle path: a straight leg, a left or right arc, or a stop.
 * @behavior Level setup data that the car only reads, walked as an array by pathPosUpdateAbs. updateData reads the same
 * records as CarNode.
 * @hazard pathPosUpdateAbs handles only types 0 to 3 and loops forever on any other type while distance remains. An
 * absolute path MUST NOT let it reach another type.
 */
typedef struct {
    /** 0 straight to pos, 1 arc with increasing heading, 2 arc with decreasing heading, 3 stop. */
    int type;
    /** End point of the leg in world units. */
    float pos[3];
    /** Heading in degrees at the end of an arc. */
    float angle;
    /** Arc radius in world units. */
    float radius;
    /** The remaining CarNode parameters (0x18 to 0x2c), read by updateData. */
    unsigned char pad18[20];
} PathNode;

/**
 * One 44-byte node of a relative vehicle path, giving a leg and the speed and attitude to blend towards along it.
 * @behavior Level setup data that the car only reads, walked as an array by pathPosUpdateRel. Positions are relative to
 * CarPathData.last, the point saved when the node was entered. updateData reads the same records as CarNode.
 */
typedef struct {
    /**
     * 0 straight to pos, 1 arc with increasing heading, 2 arc with decreasing heading, 3 stop, 4 wait. updateData
     * handles types 5 and above.
     */
    int type;
    /** End offset of a straight leg from the leg's start. */
    float pos[3];
    /** Path heading in degrees at the end of an arc. */
    float angle;
    /** Arc radius in world units. */
    float radius;
    /** CarNode.param18, the arc bearing offset read by updateData. */
    unsigned char pad18[4];
    /** Despite the name, the target speed; CarPathData.f44 is blended towards it. */
    float pitch;
    /** Target in degrees for the third body angle (rotation[2]). */
    float yaw;
    /** Target in degrees for the first body angle (rotation[0]). */
    float roll;
    /** Target in degrees for the body yaw offset from the path heading. */
    float turn;
} PathRelNode;

/**
 * Generic view of a 44-byte path node as read by updateData, where the meaning of each parameter depends on the type.
 * @behavior Aliases the PathNode and PathRelNode records in level setup data; read only. updateData consumes the
 * control nodes and computes the arc centre for arc nodes.
 */
typedef struct {
    /**
     * 1 and 2 arcs, 4 wait, 5 restart from the first node, 6 set pose, 7 jump to node, 8 event (plays sound 3 for id
     * 313, then skips). Other values leave the node current.
     */
    int type;
    /** World position taken by a set-pose node (type 6). */
    float pos[3];
    /** Type 6: heading in degrees. */
    float param10;
    /** Types 1 and 2: arc radius. */
    float param14;
    /**
     * Types 1 and 2: offset in degrees, subtracted from 360 and added to the path heading to give the bearing from the
     * car to the arc centre (type 1 adds 180 more).
     */
    float param18;
    /** Type 4: distance to wait out, at the current speed. Type 6: speed. */
    float param1c;
    /** Type 6: first body angle (rotation[0]) in degrees. */
    float param20;
    /** Type 6: third body angle (rotation[2]) in degrees. */
    float param24;
    /** Type 6: body yaw offset in degrees. Type 7: index of the node to jump to. */
    float param28;
} CarNode;

/**
 * Path-following view of a vehicle's levelcars slot.
 * @behavior updateData casts CarObject.cardata to this each time it enters a node. It overlays CarData and CarTickData;
 * the node pointers refer to level setup data that is not owned here.
 * @bug In the decreasing-heading arc of pathPosUpdateRel, the negative wrap tests and adjusts the body yaw (0x38)
 * instead of the path heading f48, which was just decreased; the yaw is then recomputed.
 */
typedef struct {
    /** 0 for an absolute path, nonzero for a relative one. */
    int relative;
    /** First node of the path, the target of restart and jump nodes. */
    CarNode *first;
    /** Value of the fourth carPropNew argument; not read through this type. */
    int segment;
    /** Current node. */
    CarNode *node;
    /** CarTickData.a, CarTickData.b and the last carPropNew argument. */
    u8 pad10[0x1c - 0x10];
    /** Centre of the current arc, computed on entering an arc node; used by relative paths. */
    float target[3];
    /** Vehicle position when the current node was entered; origin of relative legs. */
    float last[3];
    /** First body angle in degrees (rotation[0]). */
    float f34;
    /** Body yaw in degrees (rotation[1]); on relative paths it is f4c plus f48. */
    float f38;
    /** Third body angle in degrees (rotation[2]). */
    float f3c;
    /** Distance still to be consumed by a wait node. */
    float f40;
    /** Speed; the tick travels 0.015 units per speed unit per 60 Hz frame and treats 0 as 1. */
    float f44;
    /** Heading of travel along the path in degrees. */
    float f48;
    /** Body yaw offset from the path heading in degrees. */
    float f4c;
    /** Height added on top of the path position. */
    float f50;
    /** Frames since the last set-pose node; drives the taxi height oscillation. */
    int elapsed;
} CarPathData;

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
 * Per-frame animation view of a vehicle's levelcars slot, used by carPropTick.
 * @behavior Overlays CarData and CarPathData on CarObject.cardata. The pointed-to CarPair records are not owned by the
 * slot.
 */
typedef struct {
    /** Selects pathPosUpdateRel when nonzero, else pathPosUpdateAbs. */
    int relative;
    /** First path node address; not read through this type. */
    int rate;
    /** Fourth carPropNew argument; not read through this type. */
    int limit;
    /** Current node address; not read through this type. */
    int unkc;
    /** Live trail of the articulated vehicle (id 310). */
    CarPair *a;
    /** Receives the previous tick's copy of a. */
    CarPair *b;
    /** Last carPropNew argument, arc centre and leg origin. */
    u8 pad18[0x34 - 0x18];
    /** Body angles in degrees. */
    float rot[3];
    /** Wait distance (CarPathData.f40). */
    u8 pad40[0x44 - 0x40];
    /** Current speed; 0 is treated as 1. */
    float speed;
    /** Path heading and body yaw offset (CarPathData.f48 and f4c). */
    u8 pad48[0x50 - 0x48];
    /** Height above the path, subtracted before the path step and added back after it. */
    float height;
    /** Accumulates updateframesi. */
    int frames;
    /** Two words zeroed by carPropNew and not read. */
    u8 pad58[0x60 - 0x58];
    /** Hit-induced Z rotation in degrees, decayed by 0.97 per tick. */
    float turn;
    /** Nearest pad number; each tick picks the closest of it and its linked pads. */
    int curpad;
    /** Helicopter rotor angle in degrees, advanced by 31 per frame. */
    float rotor;
    /** Loop sound handle of the helicopter, repositioned every tick. */
    int sound;
} CarTickData;

/**
 * One 80-byte record of the part table stored just before a vehicle model header.
 * @behavior Part of the loaded model; the car tick reads only the pivot data, to rotate wheels and rotors about their
 * own centres.
 */
typedef struct {
    /**
     * Not accessed by the car code. It includes the part's visibility mask at offset 68, tested when the model is
     * drawn.
     */
    u8 pad0[72];
    /**
     * Pointer to x, y, z pivot triples owned by the model. The helicopter reads two triples from part 0; the
     * articulated vehicle reads one from each of parts 1 to 8.
     */
    float *pos;
    /** Not accessed; completes the 80-byte stride. */
    u8 pad4c[80 - 76];
} CarPart;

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
