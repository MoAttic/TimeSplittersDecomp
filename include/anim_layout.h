#ifndef ANIM_LAYOUT_H
#define ANIM_LAYOUT_H

/**
 * View of the loaded skeleton record that an animation object points to at offset 0x58, used to read the skeleton slot
 * number.
 * @behavior Overlays a Skeleton entry, which loadSkeleton fills at animMake time. curAnim, curAnimSlot1, curAnimSlot2,
 * curAnimBases and setAnim read only mode. The record is owned by the skeletons table.
 */
typedef struct {
    /** Three words at the offsets of Skeleton p0, p4 and flag. Not read or written through this type. */
    int kind[3];
    /**
     * Skeleton slot number (Skeleton idx). 1 is the female skeleton and makes animation ids 443 to 474 map to their
     * counterparts 38 higher.
     */
    int mode;
} AnimCurUnk58;

/**
 * View of a prop's animation object that exposes the playing and incoming animation ids, their completion flags and the
 * current playback speed.
 * @behavior Same memory as AnimObject, reached through AnimChr cur. curAnim and its variants compare slot1 and flag
 * with a mapped animation id, curAnimComplete picks a completion flag and curAnimSpeed writes speed.
 */
typedef struct {
    /** Leading 88 bytes, not accessed through this type. */
    unsigned char pad0[88];
    /** Skeleton of the object (AnimObject model); only its slot number is read. */
    AnimCurUnk58 *info;
    /** Word at the offset of the bone table pointer (AnimObject pad92). Not accessed through this type. */
    int pad5c;
    /** Animation table id of the current animation (slot a anim). */
    int slot1;
    /** Frame, position and delta data of slot a, not accessed through this type. */
    unsigned char pad64[40];
    /** Playback speed multiplier of slot a; curAnimSpeed stores it. */
    float speed;
    /** Padding and turn time of slot a, not accessed through this type. */
    unsigned char pad90[8];
    /** Completion flag of slot a, returned by curAnimComplete while no blend is running. */
    int complete0;
    /** Turn side of slot a (AnimSlot side). Not accessed through this type. */
    int unk9c;
    /** Animation id of slot b, the animation being blended in, or 0 when no blend is pending. */
    int flag;
    /** Remainder of slot b before its completion flag. */
    unsigned char padA4[52];
    /** Completion flag of slot b, returned by curAnimComplete while flag is non-zero. */
    int complete1;
} CurAnim;

/**
 * View of a character record that exposes the character mode, which decides whether stance variant offsets apply.
 * @behavior Reached through AnimChr sub, which is the prop's character record at offset 0x160. The character code owns
 * it; the curAnim functions only read it.
 */
typedef struct {
    /** First two words of the character record, not accessed through this type. */
    int pad0[2];
    /**
     * Character mode. 0 lets the curAnim functions add the stance variant offset to animation ids 3 to 13 and 113 to
     * 123; any other value leaves the id unchanged.
     */
    int locked;
} AnimChrSub;

/**
 * View of an animated character prop as read by the current-animation queries.
 * @behavior Overlays a Prop. curAnim, curAnimBases, curAnimSlot1 and curAnimSlot2 map a base animation id through the
 * stance bank and skeleton before comparing it. The prop system owns it.
 * @hazard curAnimSlot1 and curAnimSlot2 dereference sub without the null test that curAnim and curAnimBases make.
 */
typedef struct AnimChr {
    /** Prop header fields, not accessed through this type. */
    unsigned char pad0[32];
    /** Animation object of the prop. */
    CurAnim *cur;
    /** Prop fields between the object pointer and the stance bank, not accessed through this type. */
    unsigned char pad24[308];
    /** Stance variant index; multiplied by 11 and added to locomotion animation ids. */
    int slotBank;
    /** Word before the character pointer. Not read or written through this type. */
    int unk15c;
    /** Character record of the prop; may be null for curAnim and curAnimBases. */
    AnimChrSub *sub;
} AnimChr;

/**
 * View of a character record used by animUpdate to test the character mode.
 * @behavior Reached through AnimUpdateProp chr and only read. A character prop whose mode is not 3 gets full skeletal
 * matrices from calMatrices.
 */
typedef struct {
    /** First two words of the character record, not accessed through this type. */
    unsigned char pad0[8];
    /** Character mode; 3 excludes the character from skeletal matrix calculation in animUpdate. */
    int kind;
} AnimUpdateChr;

/**
 * View of the prop that owns a model instance, used by animUpdate to choose between posing the skeleton and resetting
 * matrices.
 * @behavior Reached through AnimUpdateOb prop and only read by animUpdate. The prop system owns it.
 * @note The pointer at offset 0x160 refers to different data per prop type: calMatrices reads it as corpse data for
 * type 4096 and as a character record otherwise.
 */
typedef struct {
    /** First word of the prop. Not read through this type. */
    int kind;
    /** Prop id; props of type 16 or 4096 are posed only when it is below 80. */
    int id;
    /** Prop type. 8 (character), 16 and 4096 (corpse) are the values that lead to calMatrices. */
    int type;
    /** Prop fields up to offset 0x160, not accessed through this type. */
    unsigned char padc[340];
    /** Type-specific data pointer; animUpdate dereferences it only for type 8. */
    AnimUpdateChr *chr;
} AnimUpdateProp;

/**
 * Model header view giving the number of matrices that animUpdate resets.
 * @behavior Overlays the loaded ObModel header reached through AnimUpdateOb model. It is read-only here.
 * @note The member named numparts sits at the offset of ObModel numMatrices; the part count is the first word, named
 * kind here.
 */
typedef struct {
    /** Number of parts in the model (ObModel numparts). Not read through this type. */
    int kind;
    /** Number of matrices of the model; 0 makes animUpdate return, otherwise it bounds the identity reset loop. */
    int numparts;
} AnimUpdateModel;

/**
 * View of a model instance passed to animUpdate, holding its model, matrix array, current animation id and owning prop.
 * @behavior Callers pass a prop's object instance. animUpdate either hands it to calMatrices or sets every matrix to
 * identity. The matrix array belongs to the instance and is overwritten each update.
 * @hazard mtx is not null-checked before the identity loop.
 */
typedef struct {
    /** Model header; a null pointer makes animUpdate return. */
    AnimUpdateModel *model;
    /** Array of 4 by 4 matrices, one per model matrix. */
    float (*mtx)[16];
    /** Instance fields between the matrix pointer and the first animation slot, not accessed through this type. */
    unsigned char pad8[88];
    /**
     * Animation id of slot a. The value 1 makes animUpdate leave the matrices unchanged when calMatrices is not used.
     */
    int state;
    /** Rest of the animation slots and blend state, used by calMatrices but not through this type. */
    unsigned char pad64[144];
    /** Prop that owns the instance. */
    AnimUpdateProp *prop;
} AnimUpdateOb;

/**
 * Model header as used by the part tree walkers, which find the part table from the part count.
 * @behavior The table of numparts records of 80 bytes (CalPart) lies immediately before this header in the loaded
 * model. The header is read-only for the walkers.
 * @invariant The part table starts exactly numparts * 80 bytes below the header.
 */
typedef struct {
    /** Number of 80-byte part records that precede the header. */
    int numparts;
} CalModel;

/**
 * Playback state of a single animation on a model instance, as sampled by calPropMatrices: animation id, time, root
 * motion and completion.
 * @behavior Embedded in PropOb at the position of animation slot a, with the same layout as AnimSlot. calPropMatrices
 * advances frame and updates delta, prev and complete.
 */
typedef struct {
    /** Index into pAnimations. */
    int anim;
    /** Playback time in seconds, wrapped for looping animations and clamped at the end otherwise. */
    float frame;
    /**
     * pos: Root position sample. calPropMatrices reads it for root motion but does not write it. prev: Root position of
     * the previous update; shifted by the loop distance when a looping animation wraps. delta: Root movement since the
     * previous update, or zero when the animation has no root motion flag. speed: Playback speed multiplier.
     */
    float pos[3], prev[3], delta[3], speed;
    /**
     * pad: Two words (padding and turn time in AnimSlot), not accessed through this type. complete: Set to 1 when the
     * last advance wrapped or reached the end; cleared before each advance of an animation with a positive end time.
     */
    int pad[2], complete;
} PropState;

/**
 * View of a prop model instance with one animation, the input of calPropMatrices.
 * @behavior The front end passes a stage prop's object instance. calPropMatrices advances state, writes the sampled
 * rotation and translation into the first matrix and then composes the part hierarchy.
 * @note Every track of the animation is written into the first matrix, so the last track wins.
 */
typedef struct {
    /** Model header, read by calGlobalMatrices to walk the parts. */
    void *model;
    /** Matrix array of the instance in two element types. */
    /**
     * The matrix array pointer of a prop instance, typed either as matrix rows or as flat 16-float matrices.
     * @behavior Both members are the same pointer: mtx is used to write rotation and translation of the first matrix,
     * parts is passed to calGlobalMatrices.
     */
    union {
        /** Rows of the first matrix; row 3 receives the translation. */
        float (*mtx)[4];
        /** The same array indexed by matrix number. */
        float (*parts)[16];
    } u;
    /** Instance fields up to offset 0x60, not accessed through this type. */
    unsigned char pad8[88];
    /** Animation playback state (animation slot a). */
    PropState state;
    /** Remaining instance fields up to the prop pointer, not accessed through this type. */
    unsigned char pad9c[88];
    /** Owning prop; only its flags word at offset 0x10 is read. */
    /**
     * Flags view of the prop that owns an animated prop instance.
     * @behavior calPropMatrices reads flags to skip matrix building outside US 1.1: bit 0x100 set, or none of the bits
     * 0xf000000 set, returns after advancing time.
     */
    struct {
        /** First four words of the prop, not accessed through this type. */
        int pad[4];
        /** Prop flags word (Prop flags10). */
        unsigned int flags;
    } *prop;
} PropOb;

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
 * One 80-byte node of a model's part tree, giving its role, matrix and links to child and sibling.
 * @behavior The records are stored just before the model header and are walked recursively from index 0 by
 * calGlobalMatrices, calDoubleFillets and calDoubleFilletTrans. Read-only there.
 */
typedef struct {
    /**
     * 0 part whose matrix is composed with its parent; 2 fillet between a part and its child; 3 stops descent into
     * children.
     */
    signed char type;
    /** Index of the part's matrix in the instance matrix array. */
    signed char mtxidx;
    /** Byte not accessed through this type. */
    signed char pad2;
    /** Index of the first child part, or negative for none. */
    signed char child;
    /** Index of the next sibling part, or negative for none. */
    signed char next;
    /** Remaining part data up to 80 bytes, not accessed through this type. */
    signed char pad5[75];
} CalPart;

/**
 * View of a skeleton record giving its matrix buffer as the second input of fillet blending.
 * @behavior Reached through CalDoubleOb alt, the instance's skeleton pointer. The buffer is the 1152-byte block
 * allocated by loadSkeleton.
 */
typedef struct {
    /** Array of 4 by 4 matrices indexed by part matrix number. */
    float (*mtx)[16];
} CalDoubleAlt;

/**
 * View of a skeletal model instance used to build its fillet matrices.
 * @behavior calDoubleFillets and calDoubleFilletTrans walk the parts and write fillet matrices into u.mtx. The instance
 * owns that array.
 * @note calDoubleFillets passes alt, child and weight to calInbetweenMatrix, which only copies the child's current
 * matrix into the fillet matrix.
 */
typedef struct {
    /** Model header, which also locates the part table. */
    CalModel *model;
    /** Matrix array of the instance. */
    /**
     * The instance matrix array of a fillet blend, typed as matrices or as raw floats.
     * @behavior Both members alias one pointer; the tree walkers use mtx only.
     */
    union {
        /** Matrices indexed by part matrix number, 16 floats each. */
        float (*mtx)[16];
        /** Flat float view. Not used in the source. */
        float *f;
    } u;
    /** Instance fields up to offset 0x58, not accessed through this type. */
    unsigned char pad8[80];
    /** Skeleton record of the instance, holding the second set of matrices. */
    CalDoubleAlt *alt;
} CalDoubleOb;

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
 * Animation-related part of a character's model instance: skeleton, current and incoming animation slots and blend
 * timing.
 * @behavior Reached through AnimProp ob. setAnim starts animations here, calMatrices advances and blends them each
 * update and extractAnimData samples with its skeleton. The prop's instance owns it.
 * @invariant b.anim is non-zero only while a blend from a to b is pending.
 */
typedef struct {
    /** Instance fields before offset 0x58, not accessed through this type. */
    unsigned char pad[88];
    /** Skeleton of the instance; only its slot number is read. */
    AnimCurUnk58 *model;
    /** Word holding the instance's bone table pointer; not read through this type. */
    int pad92;
    /** a: Current animation. b: Animation being blended in. */
    AnimSlot a, b;
    /**
     * blend: Blend duration in seconds; 0 for an immediate switch. reserved228: Blend fraction, elapsed time divided by
     * blend, written and used by calMatrices. weight: Time elapsed in the current blend, in seconds.
     */
    float blend, reserved228, weight;
    /** Set to 1 when setAnim starts a blend and when calMatrices completes one. No read of it was found. */
    int flag;
} AnimObject;

/**
 * View of a character record with the fields setAnim needs: type, skeletal mode, scale and aim angles.
 * @behavior Reached through AnimProp actor. The character code owns it; setAnim reads it and clears the aim angles when
 * a death animation starts.
 */
typedef struct {
    /** Character number. Not read through this type. */
    int id;
    /** type: Character type; indexes flinchsfx for flinch sounds. head: Head number. Not read through this type. */
    short type, head;
    /**
     * Animation family: 0 applies stance variants, 1 and 2 use their own turn animations, any other value makes setAnim
     * select id -1.
     */
    int mode;
    /** Character fields up to offset 0xb18, not accessed through this type. */
    unsigned char pad[2828];
    /** Scale applied to sampled translations. */
    float scale;
    /** Character fields between scale and the aim angles, not accessed through this type. */
    unsigned char pad2[124];
    /** Aim pitch; set to 0 for animation ids 566 to 606. */
    float turn;
    /** Aim yaw; set to the prop heading for animation ids 566 to 606. */
    float angle;
} AnimActor;

/**
 * View of an animated character prop, the subject of setAnim.
 * @behavior Overlays a Prop. setAnim reads its animation object, position, heading, stance variant and character
 * record, and lowers pos[1] by the vertical root offset.
 * @hazard Values of the actor mode above 2 make setAnim use animation id -1, which then indexes pAnimations out of
 * range.
 */
typedef struct {
    /** First eight words of the prop, not accessed through this type. */
    int pad[8];
    /** Animation object of the prop. */
    AnimObject *ob;
    /** Prop words between the object and position, not accessed through this type. */
    int pad2[3];
    /**
     * pos: World position of the prop. pad3: Prop fields between position and heading, not accessed through this type.
     * angle: Heading of the prop in degrees.
     */
    float pos[3], pad3[5], angle;
    /**
     * pad4: Prop fields up to the stance variant, not accessed through this type. variant: Stance variant index; each
     * step adds 11 to locomotion animation ids. pad5: Word before the character pointer, not accessed through this
     * type.
     */
    int pad4[65], variant, pad5;
    /** Character record of the prop. */
    AnimActor *actor;
} AnimProp;

/**
 * View of a skeleton record giving its rest pose and slot number to the track sampler.
 * @behavior Overlays a Skeleton entry reached through EadModel skel. extractAnimData reads it to apply the female
 * skeleton's scale and, in US 1.1, its rest translations.
 */
typedef struct {
    /** Matrix buffer pointer of the skeleton, not accessed through this type. */
    int pad0;
    /** Rest pose array, 7 floats per track (translation then quaternion). */
    float *bones;
    /** In-use word of the skeleton, not accessed through this type. */
    int pad8;
    /** Skeleton slot number; 1 (female) scales translations by 1.03999. */
    int mode;
} EadSkel;

/**
 * View of a model instance giving extractAnimData its skeleton and current animation id.
 * @behavior extractAnimData casts its object argument to this type. It is read-only.
 */
typedef struct {
    /** Instance fields before the skeleton pointer. */
    unsigned char pad0[88];
    /** Skeleton of the instance, or null to skip the skeleton adjustment. */
    EadSkel *skel;
    /** Bone table pointer word, not accessed through this type. */
    unsigned char pad5c[4];
    /** Animation id of slot a; ids from 566 up are treated as death animations. */
    int anim;
} EadModel;

/**
 * Track record of an animation file as read for root motion offsets; same layout as EadTrack.
 * @behavior extractAnimRoot and extractAnimRootData read only the first track of an animation, using type and data.
 */
typedef struct {
    /** Not read through this type. */
    int tag;
    /** Sample encoding (0, 2, 4 or 8), which decides where the last sample lies in data. */
    int type;
    /** Not read through this type. */
    int kind;
    /** Not read through this type. */
    int n;
    /** Not read through this type. */
    int x16;
    /** Samples of the track. */
    float *data;
    /** Fills the record to 32 bytes; not accessed. */
    int pad18[2];
} EarTrack;

/**
 * View of a skeleton record used by the root motion functions to detect the female skeleton.
 * @behavior Overlays a Skeleton entry reached through EarModel skel and is only read.
 */
typedef struct {
    /** Skeleton buffers and in-use word, not accessed through this type. */
    unsigned char pad0[12];
    /** Skeleton slot number; 1 scales root offsets by 1.03999. */
    int mode;
} EarSkel;

/**
 * View of a character's animation object giving its skeleton and current animation id for root motion.
 * @behavior Reached through EarOb model. extractAnimRoot reads anim to pick the animation; both root functions read
 * skel.
 */
typedef struct {
    /** Instance fields before the skeleton pointer. */
    unsigned char pad0[88];
    /** Skeleton of the instance; dereferenced without a null test. */
    EarSkel *skel;
    /** Bone table pointer word, not accessed through this type. */
    unsigned char pad5c[4];
    /** Animation id of slot a. */
    int anim;
} EarModel;

/**
 * View of a character record exposing the model scale used on root motion offsets.
 * @behavior Reached through EarOb chr; only read.
 */
typedef struct {
    /** Character fields before the scale. */
    unsigned char pad0[2840];
    /** Scale applied to the extracted root offsets. */
    float scale;
} EarChr;

/**
 * View of a character prop passed to the root motion functions.
 * @behavior Overlays a Prop. extractAnimRoot and extractAnimRootData read the animation object and the character
 * record; enemy and player code use the results to set playback speed.
 */
typedef struct {
    /** Prop header fields, not accessed through this type. */
    unsigned char pad0[32];
    /** Animation object of the prop. */
    EarModel *model;
    /** Prop fields up to the character pointer, not accessed through this type. */
    unsigned char pad24[352 - 36];
    /** Character record of the prop. */
    EarChr *chr;
} EarOb;

/**
 * View of a character prop exposing the hit reaction timer.
 * @behavior animHitReact is called on a damaged prop and only sets the timer; calMatrices runs animHitReactUpdate while
 * it is positive.
 */
typedef struct {
    /** Prop fields before the timer. */
    unsigned char pad[200];
    /** Remaining hit reaction time in seconds; set to 0.3 on a hit. */
    float hitReactTime;
} AnimHitReact;

/**
 * View of a model instance's bone table giving the two matrices twisted by a hit reaction.
 * @behavior Overlays ObBones reached through AhuCur sub and is read by animHitReactUpdate.
 */
typedef struct {
    /** Start of the bone table, not accessed through this type. */
    unsigned char pad0[16];
    /** Matrix index of the first bone rotated (ObBones boneMatrix entry 2). */
    int boneA;
    /** Matrix index of the second bone rotated (ObBones boneMatrix entry 3). */
    int boneB;
} AhuSub;

/**
 * View of a character's animation object that exposes its bone table.
 * @behavior Reached through AhuOb cur and only read during a hit reaction.
 */
typedef struct {
    /** Instance fields before the bone table pointer. */
    unsigned char pad0[92];
    /** Bone table of the instance. */
    AhuSub *sub;
} AhuCur;

/**
 * View of a character prop holding the hit reaction timer and the rotations it produces.
 * @behavior animHitReactUpdate counts time down and writes the two rotation matrices and bone indices; calMatrices then
 * multiplies them into the pose while the timer is running.
 * @note The -1 written to bone0 and bone1 when the timer expires is overwritten later in the same call.
 */
typedef struct {
    /** Prop header fields, not accessed through this type. */
    unsigned char pad0[32];
    /** Animation object of the prop. */
    AhuCur *cur;
    /** Prop fields up to the timer, not accessed through this type. */
    unsigned char pad24[164];
    /** Remaining hit reaction time in seconds. */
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

/**
 * Minimal view of a model instance for calGlobalMatrices, which needs only the model header.
 * @behavior calPropMatrices and the object code cast their instances to it. The matrix array is passed to the function
 * separately.
 */
typedef struct {
    /** Model header, preceded by the part table. */
    CalModel *model;
} CalOb;

/**
 * One entry of the skeletons table: working buffers and the file name of a character skeleton.
 * @behavior loadSkeleton fills slot 0 (male) and 1 (female) from animMake, allocating both buffers with memAlloc pool
 * 2. The object code binds instances to an entry and loads arg as animation slot 2 to pose them.
 */
typedef struct {
    /** Buffer of 1152 bytes used as a matrix array, the second input of fillet blending. */
    void *p0;
    /** Buffer of 512 bytes holding one pose of 7 floats per track, filled by relocateParts. */
    void *p4;
    /** Set to 1 when the slot is loaded. */
    int flag;
    /** Slot number; 1 marks the female skeleton. relocateParts zeroes it while sampling and then restores it. */
    int idx;
    /** Address of the skeleton file name string, stored as an integer. */
    int arg;
} Skeleton;

#endif
