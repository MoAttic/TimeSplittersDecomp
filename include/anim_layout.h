#ifndef ANIM_LAYOUT_H
#define ANIM_LAYOUT_H

#include "enemy_layout.h"
#include "ob_layout.h"
#include "prop_layout.h"

/**
 * One entry of the skeletons table: working buffers and the file name of a character skeleton.
 * @behavior loadSkeleton fills slot 0 (male) and 1 (female) from animMake, allocating both buffers with memAlloc pool
 * 2. The object code binds instances to an entry and loads arg as animation slot 2 to pose them.
 */
typedef struct {
    /** Buffer of 1152 bytes used as a matrix array, the second input of fillet blending. */
    float (*matrices)[16];
    /** Buffer of 512 bytes holding one pose of 7 floats per track, filled by relocateParts. */
    float *pose;
    /** Set to 1 when the slot is loaded. */
    int flag;
    /** Slot number; 1 marks the female skeleton. relocateParts zeroes it while sampling and then restores it. */
    int idx;
    /** Address of the skeleton file name string, stored as an integer. */
    int arg;
} Skeleton;

/**
 * Model header giving the part and matrix counts that the animation code needs.
 * @behavior The table of numparts records of 80 bytes (ObPart) lies immediately before this header in the loaded model.
 * animUpdate and the part tree walkers only read it.
 * @invariant The part table starts exactly numparts * 80 bytes below the header.
 */
typedef struct {
    /** Number of 80-byte part records that precede the header. */
    int numparts;
    /** Number of matrices of the model; 0 makes animUpdate return, otherwise it bounds the identity reset loop. */
    int numMatrices;
} CalModel;

/**
 * Playback state of one of the two animations of a character: id, time, sampled root motion, speed and turn progress.
 * @behavior AnimObject holds slot a (current) and slot b (blending in). setAnim resets a slot when starting an
 * animation, calMatrices advances it and copies b over a when the blend ends.
 */
typedef struct {
    /** Index into pAnimations; 0 in slot b means no blend. setAnim ignores requests while slot a holds 1. */
    int anim;
    /**
     * frame: Playback time in seconds. pos: Root position sampled from the animation. prev: Root position of the
     * previous update. x: X component of the root movement since the previous update. y: Y component of the root
     * movement; setAnim sets it to the height difference and subtracts it from the prop's height. z: Z component of the
     * root movement. speed: Playback speed multiplier. pad: Not read or written by the animation code through this
     * slot. time: Turn angle in degrees already applied to the prop heading by a turning animation; setAnim resets it
     * to 0.
     */
    float frame, pos[3], prev[3], x, y, z, speed, pad, time;
    /**
     * done: Non-zero once the animation has reached its end or wrapped. side: Turn direction of a turn-on-the-spot
     * animation: 0 left, 1 right, -1 none.
     */
    int done, side;
} AnimSlot;

/**
 * Animation-related part of a prop's model instance: matrices, skeleton, current and incoming animation slots, blend
 * timing and owner.
 * @behavior setAnim starts animations here, calMatrices advances and blends them each update, extractAnimData samples
 * with the skeleton, calPropMatrices plays slot a and writes the first matrix, and the fillet functions write fillet
 * matrices. The prop's instance owns it.
 * @invariant b.anim is non-zero only while a blend from a to b is pending.
 * @hazard mtx is not null-checked by the identity loop of animUpdate, nor skeleton by the fillet and root motion code.
 */
typedef struct {
    /** Model header; a null pointer makes animUpdate return. */
    CalModel *model;
    /**
     * The matrix array of the instance, one 4 by 4 matrix per model matrix.
     * @behavior Both members are the same pointer: rows writes the rotation and translation of the first matrix, mtx
     * indexes by matrix number.
     */
    union {
        /** Matrices indexed by matrix number. */
        float (*mtx)[16];
        /** Rows of the first matrix; row 3 receives the translation. */
        float (*rows)[4];
    } u;
    /** Per viewport matrix pointers and lighting words, not accessed through this type. */
    unsigned char pad8[80];
    /** Skeleton of the instance, or null. */
    Skeleton *skeleton;
    /** Bone table of the instance. */
    ObBones *bones;
    /** a: Current animation. b: Animation being blended in. */
    AnimSlot a, b;
    /**
     * blend: Blend duration in seconds; 0 for an immediate switch. fraction: Blend fraction, elapsed time divided by
     * blend, written and used by calMatrices. weight: Time elapsed in the current blend, in seconds.
     */
    float blend, fraction, weight;
    /** Set to 1 when setAnim starts a blend and when calMatrices completes one. No read of it was found. */
    int flag;
    /** Word between flag and the owner, not accessed through this type. */
    int pad240;
    /** Prop that owns the instance. */
    Prop *prop;
} AnimObject;

/**
 * The model instance as the current-animation queries read it.
 * @behavior curAnim and its variants compare a.anim and b.anim with a mapped animation id, curAnimComplete picks a done
 * flag and curAnimSpeed writes a.speed.
 */
typedef AnimObject CurAnim;

/**
 * The model instance passed to animUpdate.
 * @behavior animUpdate either hands it to calMatrices or sets every matrix to identity, overwriting the matrix array on
 * each update. a.anim equal to 1 leaves the matrices unchanged when calMatrices is not used.
 */
typedef AnimObject AnimUpdateOb;

/**
 * A prop model instance with one animation, the input of calPropMatrices.
 * @behavior calPropMatrices advances slot a, writes the sampled rotation and translation into the first matrix and then
 * composes the part hierarchy.
 * @note Every track of the animation is written into the first matrix, so the last track wins.
 */
typedef AnimObject PropOb;

/**
 * A skeletal model instance whose fillet matrices are being built.
 * @behavior calDoubleFillets and calDoubleFilletTrans walk the parts and write fillet matrices into mtx, using the
 * first buffer of the skeleton as the second set of matrices.
 * @note calInbetweenMatrix only copies the child's current matrix into the fillet matrix.
 */
typedef AnimObject CalDoubleOb;

/**
 * A model instance as calGlobalMatrices takes it, which needs only the model header.
 * @behavior calPropMatrices and the object code cast their instances to it. The matrix array is passed to the function
 * separately.
 */
typedef AnimObject CalOb;

/**
 * One 80-byte node of a model's part tree, as the matrix walkers use it.
 * @behavior Walked recursively from index 0: kind 0 parts compose their matrix with the parent's, kind 2 parts are
 * fillets between a part and its child, kind 3 parts stop the descent into children.
 */
typedef ObPart CalPart;

/**
 * An animated character prop as read by the current-animation queries.
 * @behavior Wraps the Prop so that anim.h and its callers have a struct tag to name. prop.ob is the model instance,
 * prop.timer the stance variant index (multiplied by 11 and added to locomotion animation ids) and prop.door the
 * character record. A character record with species 0 takes the stance variant offset on animation ids 3 to 13 and 113
 * to 123.
 * @hazard curAnimSlot1 and curAnimSlot2 dereference the character record without the null test that curAnim and
 * curAnimBases make.
 */
typedef struct AnimChr {
    /** The wrapped prop. */
    Prop prop;
} AnimChr;

/**
 * An animated character prop, the subject of setAnim.
 * @behavior setAnim reads its model instance (ob), position, heading (yawMin), stance variant (timer) and character
 * record (door), and lowers pos[1] by the vertical root offset.
 * @hazard Values of the character species above 2 make setAnim use animation id -1, which then indexes pAnimations out
 * of range.
 */
typedef Prop AnimProp;

/**
 * A character prop passed to the root motion functions.
 * @behavior extractAnimRoot and extractAnimRootData read its model instance and character record; enemy and player
 * code use the results to set playback speed.
 */
typedef Prop EarOb;

/**
 * View of a character prop holding the hit reaction timer and the rotations it produces.
 * @behavior animHitReact only sets the timer. calMatrices runs animHitReactUpdate while it is positive, which counts it
 * down and writes the two rotation matrices and bone indices that calMatrices then multiplies into the pose.
 * @note The -1 written to bone0 and bone1 when the timer expires is overwritten later in the same call.
 */
typedef struct {
    /** Prop header fields, not accessed through this type. */
    unsigned char pad0[32];
    /** Model instance of the prop. */
    AnimObject *cur;
    /** Prop fields up to the timer, not accessed through this type. */
    unsigned char pad24[164];
    /** Remaining hit reaction time in seconds; set to 0.3 on a hit. */
    float time;
    /** Word before the matrices, not accessed through this type. */
    unsigned char padcc[4];
    /** Z rotation for bone0, up to 0.349 radians, fading linearly over 0.3 seconds. */
    float mtx0[4][4];
    /** Z rotation for bone1, a swing during the first 0.12 seconds and a fading counter-rotation afterwards. */
    float mtx1[4][4];
    /** Matrix index to which mtx0 applies. */
    int bone0;
    /** Matrix index to which mtx1 applies. */
    int bone1;
} AhuOb;

/**
 * A character prop that has just been damaged.
 * @behavior animHitReact writes only its time.
 */
typedef AhuOb AnimHitReact;

/**
 * One bone or part track of a loaded animation file, giving its sample encoding and sample data.
 * @behavior Records follow the file header at a 16-byte boundary. loadAnimation sets data and x16 in place;
 * extractAnimData reads type and data. Each sample is 3 translation floats and 4 quaternion floats.
 */
typedef struct {
    /** Not read by the loader or sampler. */
    int tag;
    /**
     * Encoding: 0 one constant sample; 2 constant translation with a rotation per key; 4 first full sample then
     * translation only per key; 8 full sample per key.
     */
    int type;
    /** Not read by the loader or sampler. */
    int kind;
    /** Number of keys, used to size the data block for types 2, 4 and 8. */
    int n;
    /** Set by loadAnimation to the address of the animation's key time array. */
    int x16;
    /** Track samples inside the loaded file, placed at a 16-byte boundary by loadAnimation. */
    float *data;
    /** Fills the record to 32 bytes; not accessed. */
    int pad18[2];
} EadTrack;

/**
 * Header view of a loaded animation file as stored in the pAnimations table.
 * @behavior loadAnimation registers the aligned file data in pAnimations and the memory stays with the file loader.
 * setAnimProp then overwrites the fourth word with property flags.
 * @note The fourth word holds the right foot tag in the file; loadAnimation saves it to animRightTag before the flags
 * replace it.
 */
typedef struct {
    /** Length of the animation in 60 Hz frames (not accessed through this type). */
    int tag;
    /** Number of keyframes. */
    int frameCount;
    /** Number of tracks sampled per keyframe. */
    int kind;
    /**
     * Property flags: 1 loops, 2 has root motion, 8 cannot be interrupted until done, 16 is left without a blend, 32
     * may interrupt, 64 and 128 are tested by enemy firing code.
     */
    int prop;
} AnimEntry;

#endif
