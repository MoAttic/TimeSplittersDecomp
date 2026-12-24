#ifndef PROP_LAYOUT_H
#define PROP_LAYOUT_H

#include "texbuf.h"

#include "dmatag.h"

#include "types.h"

#include "ob_layout.h"

/**
 * One callback slot of a prop: a generic callback, a damage callback and a data argument.
 * @behavior Each Prop holds ten. Slot 2 is activation, slot 3 damage and slot 5 a per frame tick. propSetHandler sets
 * fn and data; initDamagedProps sets the damage members.
 * @hazard propSetHandler does not clear damage, so a reused prop slot keeps the previous prop's damage callback until
 * the level restarts.
 */
typedef struct {
    /** Callback taking the prop and data; null when unused. */
    void *fn;
    /** Damage callback; propDamage calls it on slot 3 with the prop, source, hit position, damage and hit details. */
    void (*damage)(void);
    /** Argument passed to fn. */
    void *data;
} PropHandler;

/**
 * Static description of one prop id: its kind, model and behaviour flags.
 * @behavior The entries of proptable (713), indexed by prop id. propNew loads the model on first use and caches it in
 * ob; propReset clears the cached pointers for a new level.
 */
typedef struct {
    /** Prop kind bit copied into Prop.type. */
    int type;
    /** Loaded model, shared by all props of this id; null until first use. */
    void *ob;
    /** Name string used by the prop editor's save files and returned by propGetName. */
    char *name;
    /** Object file number passed to obLoad and the preloader. */
    int obnum;
    /**
     * Word 0: 1 makes new props start with timer 20, and headPropNew sets 2 once a head is transformed. Word 1 is
     * cleared when the model loads.
     */
    int relocState[2];
    /**
     * 1 compute bounds, 2 or 4 build walls and floors, 8 pushable collision list, 0x10 fixed collision list, 0x20 sets
     * prop flag 0x800.
     */
    int flags;
} PropDef;

/**
 * Run time state of one door prop: how it moves and how far it is open.
 * @behavior propNew hands door props consecutive records of the leveldoors allocation and doorNew initialises them;
 * doorPropTick animates them. They live until the level ends.
 * @hazard leveldoors is 608 bytes (room for 15 records) and numdoors is not bounds checked.
 */
typedef struct {
    /** Door number in the doors table, or negative when not registered. */
    int index;
    /** 0 slides along negative x, 1 along positive x, 2 parts two leaves, 3 rises. */
    int movement;
    /** Spawn position of the door. */
    float origin[3];
    /** Nonzero stops activation from toggling and stops the auto close counter. */
    int locked;
    /** 1 while the door is meant to be open, 0 while closing. */
    int open;
    /** Despite the name, frames spent fully open; above 180 the door is closed again. */
    int direction;
    /** Opening fraction from 0 to 1. */
    float progress;
    /** Distance moved when fully open. */
    float travel;
} DoorData;

/**
 * View of a character record used by propKill to reach its armour word.
 * @behavior propKill casts the type specific data of a character prop to this, clears the word and then applies a very
 * large damage. It owns nothing.
 */
typedef struct {
    /** Unaccessed bytes that place damageState at byte offset 12. */
    unsigned char pad[12];
    /** Despite the name, the character's armour value in that record; zeroed so armour cannot absorb the kill. */
    int damageState;
} DestructibleData;

/**
 * View of the gun prop linked to an auto gun or deer gun, used to change its flags.
 * @behavior initDamagedProps creates the second prop with propNew and stores it in Prop.gunData; the destroy handlers
 * then set bits through this view. The memory is an ordinary Prop.
 */
typedef struct {
    /** Unaccessed bytes that place flags at byte offset 16. */
    unsigned char pad[16];
    /** The linked prop's flags10 word; the destroy handlers set 0x21 (visible and collidable). */
    unsigned int flags;
} GunData;

/**
 * One record of a model part's vertex run list, as used to size override buffers.
 * @behavior Model data; lists end at the first record with a negative marker. The last valid record's count plus start
 * gives the part's vertex total.
 * @note CentreRecord views the same words with start and count in the opposite order; only their sum is used through
 * this type.
 */
typedef struct {
    /** Unaccessed leading bytes of the record. */
    unsigned char pad0[12];
    /** Word at byte offset 12, added to start to give the vertex total. */
    int count;
    /** Word at byte offset 16, added to count to give the vertex total. */
    int start;
    /** Negative on the terminating record. */
    int marker;
} PropGeometryRecord;

/**
 * One 80 byte part record of a prop model: its vertex lists, part flags and pivot data.
 * @behavior An array of numparts records sits immediately before the model header (PropObModel). Model data; prop code
 * only alters partFlags.
 */
typedef struct {
    /** Leading bytes; doorPropTick reads matrix numbers from byte offsets 3 and 4 of part records. */
    unsigned char pad0[7];
    /** Signed pivot kind; for remote turrets 1 means yaw only and a value above 0 means the barrel can be aimed. */
    signed char kind;
    /** Position vertex run list, or null. */
    const PropGeometryRecord *positions;
    /** Second vertex run list, or null. */
    const PropGeometryRecord *attributes;
    /** Not accessed; places partFlags at byte offset 68. */
    unsigned char pad10[52];
    /** propNew sets 0x8000 or 0x4000 on character parts according to their body part type. */
    unsigned short partFlags;
    /** Not accessed; aligns offset. */
    unsigned char pad46[2];
    /** Address of the part's pivot points, consecutive float triples. */
    int offset;
    /** Not accessed; completes the 80 byte record. */
    unsigned char pad4c[4];
} PropPart;

/**
 * One 80 byte part record of a loaded model: hierarchy links, chunk lists, lights, geometry and pivot points.
 * @behavior The numparts records sit immediately before the model header. Model data that prop code only reads, apart
 * from the visibility mask that propNew sets on character parts. ObPart and ObVifPart view the same bytes.
 */
typedef struct {
    /** Part kind: 0 rigid, 1 to 3 skinned. */
    signed char type;
    /** Index of the part's matrix in the instance matrix array. */
    signed char matrix;
    /** Index of the parent part. */
    signed char parent;
    /** Index of the first child part, or negative for none. */
    signed char child;
    /** Index of the next sibling part, or negative for none. */
    signed char next;
    /** Not accessed. */
    unsigned char pad5;
    /** Number of light records; laserPropTick bounds an empty loop with it. */
    signed char numLights;
    /** Number of pivot points; for remote turrets 1 means yaw only and above 0 means the barrel can be aimed. */
    signed char numPoints;
    /** Chunk descriptor arrays of the two geometry sets, or null. */
    ObVifChunk *chunks[2];
    /** Array of light records. */
    ObBgLight *lights;
    /** Vertex arrays of the two geometry sets. */
    ObDmaGeometry geometry[2];
    /** A model part is drawn only if it shares a bit with the instance mask, or when this is zero. */
    unsigned short visibilityMask;
    /** Array of pivot points, consecutive float triples. */
    float *points;
    /** Collision records of the part's chunks, built when the model loads. */
    ObChunkBounds *chunkBounds;
} PropModelPart;

/**
 * Header of a loaded prop model: how many parts, matrices and lights it has.
 * @behavior Shared model data referenced by every object instance of the model. The part records precede it in memory.
 * @note propSetMtxRoll writes 1 into mtxCount, which affects every instance sharing the model.
 */
typedef struct {
    /** Number of 80 byte part records before the header. */
    int numparts;
    /** Number of matrices each instance needs. */
    int mtxCount;
    /** Nonzero when instances need lighting buffers. */
    int lightCount;
    /** Points to the texture number the model draws with; waterPropTick overwrites it to animate water. */
    int *texture;
} PropObModel;

/**
 * View of the prop that owns an object instance, used to read its flags for lighting.
 * @behavior ObInstance.definition points at the owning Prop; the lighting update reads it through this type. It owns
 * nothing.
 */
typedef struct {
    /** Unaccessed bytes that place flags at byte offset 16. */
    unsigned char pad0[16];
    /** The owner's flags10 word; lighting is refreshed only for some bits and never when 0x100 is set. */
    unsigned int flags;
} PropObDefinition;

/**
 * A prop's own instance of a model: matrices, lighting and per instance overrides.
 * @behavior Created by obInstNew from propNew and released by propDelete through obInstDelete. Matrix and light buffers
 * are reallocated from display memory every frame by propTickBefore.
 * @hazard mtx and lightData point into per frame memory and MUST NOT be kept across frames.
 */
typedef struct {
    /** Shared model header. */
    PropObModel *model;
    /** Array of 4 by 4 model matrices for this frame. */
    float (*mtx)[4][4];
    /** Per viewport matrix array pointers (see PropTickOb and AnimOb). */
    unsigned char pad8[16];
    /** The two lighting buffer words; zeroed when lighting is not updated. */
    float lightData[2];
    /**
     * Other instance data; character code reads the skeleton, animation and frame words inside it through PropObAnim
     * and ChrAfterOb.
     */
    unsigned char pad20[212];
    /** Despite the name, the Prop that owns this instance. */
    PropObDefinition *definition;
    /** Array of PropOverride entries, two per part, or null. */
    void *overridePtrs;
    /** Not accessed through this type; places flags at byte offset 292. */
    unsigned char padf8[40];
    /**
     * Model state bits and part visibility mask. Destructible props step through 2, 4, 8, 0x10, 0x20 as damage mounts,
     * room props hold their seal mask here and vehicles blink parts with bits 2, 4 and 8.
     */
    unsigned short flags;
} ObInstance;

/**
 * Two field view used to read a character's number, or an owning prop's room.
 * @behavior propUpdate applies it to a character record; propSetAttached reads Prop.chr, which for an object instance
 * cast to Prop is the owning prop. It owns nothing.
 */
typedef struct {
    /** Character index, used to credit distance statistics. */
    int number;
    /** Unaccessed bytes that place room at byte offset 12. */
    unsigned char pad4[8];
    /** Room number of the owning prop. */
    int room;
} PropChr;

/**
 * One object in the level: door, character, pickup, vehicle, turret, projectile head, corpse or scenery.
 * @behavior propNew takes a free or new slot of the levelprops array (max_props entries), creates its ObInstance and
 * type data, and files it in a collision list. propDelete releases the instance and marks the slot free for reuse; the
 * array lives for the level.
 * @invariant flags10 bit 0x80000000 marks a free slot; such a slot MUST be skipped.
 * @hazard propNew does not check num_props against max_props. A reused slot is not cleared, so members propNew does not
 * set keep old values.
 */
typedef struct Prop {
    /** Setup file reference number; -1 for props created at run time or deleted. */
    int extref;
    /** Index into proptable. */
    int id;
    /**
     * Kind: 2 room, 4 door, 8 character, 16 and 32 held items, 64 pickup, 128 special, 256 car, 512 remote turret, 1024
     * water, 2048 head, 4096 corpse.
     */
    int type;
    /** Current room number. */
    int room;
    /**
     * State bits: 1 visible, 4 usable, 0x10 damageable, 0x20 collidable, 0x80 hidden, 0x100 not animated, 0x0f000000
     * per viewport, 0x40000000 keep rooms, 0x80000000 free.
     */
    unsigned int flags10;
    /** flags10 as of the last propUpdate. */
    unsigned int previousFlags;
    /** Cleared by propNew; prop.c does not otherwise read it. */
    int extraFlags;
    /** Per frame event bits: 1 activated, 4 asks to be detached; cleared after an unattached prop ticks. */
    unsigned int flags;
    /** Object instance owned by the prop; null after deletion. */
    ObInstance *ob;
    /** Position given to propNew. */
    float basePos[3];
    /** Current world position. */
    float pos[3];
    /** Velocity of heads and dropped pickups; propSetMtxRoll stores a position here. */
    float fpos[3];
    /** Pitch in degrees. */
    float pitch;
    /** Heading in degrees. */
    float yaw;
    /**
     * yawMin: Set to the spawn heading; chrPropTickAfter rotates the overhead marker offset by it. yawMax: Set to the
     * spawn heading by propNew.
     */
    float yawMin, yawMax;
    /** Third rotation angle in degrees, used with pitch and yaw. */
    float rollOffset;
    /** Angle passed to matrixroll in matrix mode 4. */
    float rollAngle;
    /** Value stored by propSetMtxRoll. */
    float roll;
    /** Axis passed to matrixroll in matrix mode 4. */
    float rollAxis[3];
    /** Position at the last propUpdate; a change triggers room recalculation. */
    float previousPos[3];
    /** Pitch at the last propUpdate. */
    float previousPitch;
    /** Heading at the last propUpdate. */
    float previousYaw;
    /** rollOffset at the last propUpdate. */
    float previousRollOffset;
    /**
     * Despite the name, when 1 animMtxTick applies the player view matrix, otherwise it copies the model matrix.
     * propNew sets 1.
     */
    int previousMode;
    /** Matrix build mode: 0 identity, 1 position and yaw, 2 position and three angles, 3 attached, 4 rolled. */
    int mode;
    /** Rooms the prop's bounds touch. */
    int rooms[10];
    /** Number of valid entries in rooms. */
    int numRooms;
    /** Object instance of the holder when attached, typed as Prop; null otherwise. Not owned. */
    struct Prop *attached;
    /** Matrix number of the holder that this prop follows; -1 when free. */
    int attachUnk1;
    /** Attachment grip bits (1 or 2 pick the offset side); 0 when free. */
    int attachUnk2;
    /** Holds a 4 by 4 matrix starting at byte offset 208, set to identity by propNew. */
    unsigned char padc8[44];
    /** Word at byte offset 244; meaningful when an ObInstance is viewed as a Prop, where it is the owning prop. */
    PropChr *chr;
    /** Holds a second 4 by 4 matrix starting at byte offset 272, set to identity by propNew. */
    unsigned char padf8[88];
    /**
     * parentIndex: Initialised to -1; carried over to corpses. childIndex: Initialised to -1; carried over to corpses.
     * timer: For characters the chosen animation index; otherwise 20 or 0 at creation. previousTimer: Value of timer
     * before the latest character tick.
     */
    int parentIndex, childIndex, timer, previousTimer;
    /**
     * Type specific data whose layout follows type (door, car, turret, head, pickup, corpse or character record). Not
     * freed by propDelete except head storage.
     */
    DoorData *door;
    /**
     * For character props the player record pointer (0 for computer characters); propSwipeTest reads it as a swipe
     * source pointer.
     */
    int handlerFlags;
    /** Callback slots, indexed by event. */
    PropHandler handlers[10];
    /** Address of the null terminated floor pointer list, or 0. */
    int floorList;
    /** Null terminated wall pointer list in world space, or null. */
    int *wallList;
    /** Nonzero while fading out before deletion. */
    int fading;
    /** Frames left of the fade. */
    int fadeFrames;
    /** Not accessed by prop.c. */
    unsigned char pad1f0[12];
    /** Model bounds centre relative to pos, rotated by yaw. */
    float boundsCenter[3];
    /** For character props this is health from 0 to 1; propNew sets 1. */
    float scale;
    /** Half height of the model bounds. */
    float boundsHalfHeight;
    /** Larger horizontal half extent of the bounds. */
    float boundsHalfWidth;
    /** For objects, accumulated damage that the damage handlers compare with thresholds. */
    float health;
    /** Second prop linked to this one (mounted gun or overhead marker), or null. */
    GunData *gunData;
    /** Set to all ones by propNew. */
    unsigned int colour;
    /** partIndex: Set to -1 by propNew. textureIndex: Set to -1 by propNew. */
    short partIndex, textureIndex;
#ifndef VERSION_US_1_1
    /** Builds other than US 1.1: set to all ones by propNew. */
    unsigned int previousColour;
    /** Builds other than US 1.1: holds the held prop offset read through AttachProp. */
    unsigned char pad228[24];
#else
    /** US 1.1: holds the held prop offset read through AttachProp. */
    unsigned char pad224[12];
#endif
    /** Set to -1 by propNew. */
    int poolIndex;
    /** Not accessed; completes the record. */
    unsigned char poolPadding[12];
} Prop;

/**
 * Raw 112 byte storage slot for a flying head's state.
 * @behavior levelheads holds 15 slots tracked by headused. getfreehead hands one to a head prop and freehead returns it
 * on deletion; the contents are used through HeadData and HeadTickData.
 * @hazard getfreehead returns null when all slots are busy, and headPropNew writes through the result unchecked.
 */
typedef struct {
    /** Slot contents. */
    unsigned char pad[112];
} PropHead;

/**
 * View of a bag pickup's data used to decide who may carry it.
 * @behavior Overlays the pickup record of the bag prop (see NewPickupData); it owns nothing.
 */
typedef struct {
    /** Unaccessed bytes that place team at byte offset 16. */
    unsigned char pad0[16];
    /** Team the bag belongs to. */
    int team;
    /** Unaccessed bytes that place state at byte offset 68. */
    unsigned char pad14[48];
    /** 1 at its base, 4 while carried. */
    int state;
} BagState;

/**
 * View of a bag prop that exposes its pickup data pointer.
 * @behavior pickupPropTick casts the bag Prop to this for propChrCanPickupBag.
 */
typedef struct {
    /** Unaccessed bytes that place data at byte offset 352 (Prop.door). */
    unsigned char pad0[352];
    /** The bag's pickup record. */
    BagState *data;
} BagHolder;

/**
 * View of a character record with the members that matter for bag pickup and messages.
 * @behavior Overlays an entry of the character array or the record a character prop points to; it owns nothing.
 */
typedef struct {
    /** Character index; below lvnumplayers means a local player. */
    int number;
    /** Unaccessed bytes that place team at byte offset 24. */
    unsigned char pad4[20];
    /** Team number. */
    int team;
    /** Unaccessed bytes that place dropTarget at byte offset 484. */
    unsigned char pad1c[484 - 28];
    /** Bag prop being carried (PickupChr.bag); nonzero prevents taking another. */
    int dropTarget;
    /** Unaccessed bytes that place flags at byte offset 2708. */
    unsigned char pad1e8[2708 - 488];
    /** Character action flags; 0x1020 bits block picking up a bag. */
    int flags;
} BagChr;

/**
 * View of a preloaded texture record that yields its texture number.
 * @behavior Returned by preloadGetTexName for the pickup position marker; owned by the preloader.
 */
typedef struct {
    /** Unaccessed bytes that place texnum at byte offset 20. */
    unsigned char pad[20];
    /** Texture number used to draw the markers. */
    int texnum;
} PickupPreloadTexture;

/**
 * View of a 1820 byte player record with the members prop aiming, use and lighting code reads.
 * @behavior Overlays entries of players and the currentplayer record; the player code owns them.
 */
typedef struct {
    /** Controller number. */
    int joynum;
    /** Unaccessed bytes before actionButton. */
    unsigned char pad4[32];
    /** Button mask that activates usable props. */
    int actionButton;
    /** Unaccessed bytes before position. */
    unsigned char pad28[100];
    /** Player position, used for the use range test. */
    float position[3];
    /** Start of the aim ray. */
    float origin[3];
    /** Unaccessed bytes before prop. */
    unsigned char pada4[220];
    /** The player's character prop. */
    Prop *prop;
    /** Unaccessed bytes before updateLights. */
    unsigned char pad184[1376];
    /**
     * Word at byte offset 1764: the view matrix pointer read through PlayerMtxHolder; lighting updates only when it is
     * nonzero.
     */
    int updateLights;
    /** Unaccessed bytes that complete the record. */
    unsigned char pad6e8[52];
} AimPlayer;

/**
 * One vertical collision wall of a prop: a segment with bottom and top heights.
 * @behavior Template walls are built once per prop id from the model bounds; each prop owns transformed copies in wall
 * memory, rewritten by propCalculateWalls.
 */
typedef struct {
    /** Wall layer mask copied from the template; 0 for generated walls. */
    unsigned short type;
    /** Not accessed; aligns v. */
    unsigned char pad2[2];
    /** Two corners as x0, bottom, z0, top, x1, bottom, z1, top. */
    float v[8];
} PropWallData;

/**
 * View of a character's object instance with its animation members.
 * @behavior Overlays ObInstance; the animation system owns the data.
 */
typedef struct {
    /** Unaccessed bytes that place anims at byte offset 88. */
    unsigned char pad0[88];
    /** Animation block; when its word 3 is 1, chrPropTick adds 20 to the chosen animation index. */
    int *anims;
    /** Skeleton block read through PropPartTypes. */
    void *partTypes;
    /** Number of the playing animation. */
    int animNumber;
    /** Unaccessed bytes before animFrame. */
    unsigned char pad64[40];
    /** Current frame of the playing animation. */
    float animFrame;
} PropObAnim;

/**
 * View of a character record with the state and effect members prop code reads.
 * @behavior Overlays the record a character prop points to; the character code owns it. fx holds the effect created by
 * chrPropTickAfter and freed there.
 */
typedef struct {
    /** Unaccessed leading bytes. */
    unsigned char pad0[8];
    /** Character kind word; the muzzle effect runs when it is 2. */
    int state;
    /** Unaccessed bytes before flags2708. */
    unsigned char padc[2696];
    /** Action flags; bit 0x20 excludes the character from some line tests. */
    int flags2708;
    /** Not accessed; aligns flags2716. */
    unsigned char pad2712[4];
    /** Life state bits; 0 or any of 0x2010 means the character is not an explosion or proximity target. */
    int flags2716;
    /** Unaccessed bytes before aim. */
    unsigned char pad2720[256];
    /** Not accessed through this type; AimDirectionRef reads the same bytes. */
    float aim[3];
    /** Unaccessed bytes before fx. */
    unsigned char pad2988[1532];
    /** Active special effect whose first word is its type, or null. */
    int *fx;
} ChrData;

/**
 * One vertex run of a model part as used to compute model bounds.
 * @behavior Model data, read until a negative marker.
 */
typedef struct {
    /** Unaccessed leading bytes of the record. */
    unsigned char pad0[12];
    /** First vertex of the run in the part's vertex array. */
    int start;
    /** Number of vertices in the run. */
    int count;
    /** Negative on the terminating record. */
    int marker;
} CentreRecord;

/**
 * Vertex array header of one stream of a model part.
 * @behavior Embedded twice in CentrePart; the vertex memory belongs to the model.
 */
typedef struct {
    /** Number of vertices; not read by the bounds code. */
    int vertCount;
    /** Array of xyz vertex positions. */
    float (*verts)[3];
    /** Not accessed; completes the 24 byte header. */
    unsigned char pad8[16];
} CentreVerts;

/**
 * Bounds code's view of an 80 byte model part record.
 * @behavior The same records as PropPart, stored just before the model header; read to find the model's extent.
 */
typedef struct {
    /** Unaccessed leading bytes. */
    unsigned char pad0[8];
    /** Run list for the first vertex stream, or null. */
    CentreRecord *positions;
    /** Run list for the second vertex stream, or null. */
    CentreRecord *attributes;
    /** Not accessed. */
    unsigned char pad10[4];
    /** Vertex array the positions runs index. */
    CentreVerts first;
    /** Vertex array the attributes runs index. */
    CentreVerts second;
    /** Not accessed; completes the record. */
    unsigned char pad44[12];
} CentrePart;

/**
 * 140 byte storage slot for one remote turret's state.
 * @behavior propNew takes slots from levelremotes in order and points link at the matching 108 byte record of
 * levelchrremotes; the turret state is used through RTRemote, which overlays the slot.
 * @hazard Each allocation holds 25 records and numremotes is not bounds checked.
 */
typedef struct {
    /** Start of the turret state. */
    unsigned char pad[100];
    /** The slot's RTLink record. */
    void *link;
    /** Rest of the turret state. */
    unsigned char tail[36];
} PropRemoteSlot;

/**
 * View of a skeleton block that maps model parts to body part types.
 * @behavior Reached through an instance's skeleton pointer; model owned data.
 */
typedef struct {
    /** Unaccessed bytes that place partTypes at byte offset 32. */
    unsigned char pad[32];
    /** Body part type per part; values 8 to 14 select how propNew marks character parts. */
    int *partTypes;
} PropPartTypes;

/**
 * Companion record of a remote turret identifying who fires through it.
 * @behavior One 108 byte record of levelchrremotes per turret; remotePropNew sets it up and the gun code uses it to
 * fire.
 */
typedef struct {
    /** Owner number given to remotePropNew, used for the operator's zoom. */
    int owner;
    /** Not accessed by prop.c. */
    unsigned char pad4[60];
    /** Cleared by remotePropNew; prop.c does not read it. */
    int active;
    /** Frames the turret has been running. */
    int timer;
} RTLink;

/**
 * Level volume record giving the placement of a door.
 * @behavior Returned by bgGetVolume and read by doorNewInVolume; owned by the background data.
 */
typedef struct {
    /** Volume id. */
    int id;
    /** Not accessed. */
    unsigned char pad4[4];
    /** Door position. */
    float pos[3];
    /** Direction vector; not read by prop code. */
    float dir[3];
    /** Pitch in radians. */
    float pitch;
    /** Heading in radians. */
    float yaw;
    /** Not accessed; completes the record. */
    unsigned char pad28[4];
} DoorVolume;

/**
 * Animation angles of the lobster pickup, stored in the tail of its pickup record.
 * @behavior lobsterPropTick overlays it on the NewPickupData of prop id 325 and rewrites the angles each frame.
 */
typedef struct {
    /** Unaccessed bytes of the pickup record before phase. */
    unsigned char pad0[104];
    /** Random phase of the pickup (NewPickupData.random). */
    float phase;
    /** Claw angle in degrees. */
    float claw;
    /** Left leg angle in degrees. */
    float leftLeg;
    /** Right leg angle in degrees. */
    float rightLeg;
} LobsterData;

/**
 * Lobster code's view of the first model part, exposing its pivot points.
 * @behavior The same record as PropPart; model data.
 */
typedef struct {
    /** Unaccessed bytes that place pivots at byte offset 72. */
    unsigned char pad0[72];
    /** Pivot triples; lobsterPropTick uses those at float offsets 0, 12 and 15. */
    float *pivots;
} LobsterPart;

/**
 * Tick code's view of a pickup's data: what it gives, where it belongs and how it behaves.
 * @behavior Overlays NewPickupData, whose member names differ; pickupPropTick reads and updates it.
 */
typedef struct {
    /** 1 team bag, 2 weapon, 4 health, 8 armour, 16 bag delivery point, 32 ammunition. */
    int type;
    /** Not accessed through this view. */
    int pad4;
    /** Health or armour added. */
    float amount;
    /** Weapon number for weapons; round count for ammunition. */
    int gun;
    /** Bag team; ammunition type for ammunition pickups. */
    int team;
    /** Vertical offset applied at creation. */
    float yoff;
    /** Spawn position. */
    float home[3];
    /** Current pad number of the bag (NewPickupData.lastPadnum). */
    int curSlot;
    /** Home pad number of the bag (NewPickupData.anchorPadnum). */
    int homeSlot;
    /** Ammunition type given with a weapon. */
    int ammoA;
    /** Ammunition count given with a weapon. */
    int ammoB;
    /** Not accessed through this view. */
    unsigned char pad34[12];
    /** Pad whose occupied bit is cleared on collection, or -1. */
    int padnum;
    /** 1 at rest or home, 4 carried (bags). */
    int state;
    /** Not accessed through this view. */
    unsigned char pad48[20];
    /** Temporary pickup pool slot, or -1 for a level pickup. */
    int carrierSlot;
    /** Position marker index, or -1 when none. */
    int hoverSlot;
    /** Model scale. */
    float scale;
    /** Random phase of the bobbing motion, 0 to 1. */
    float phase;
} PickupData;

/**
 * Pickup code's view of a 4624 byte character record: inventory, team and position prop.
 * @behavior Overlays chrinfo entries; pickupPropTick gives items by writing to them.
 */
typedef struct {
    /** Character index. */
    int number;
    /** Not accessed. */
    int pad4;
    /** Character kind: 2 and 3 never collect; weapon ownership is granted to kind 0, and to kind 1 for some weapons. */
    int type;
    /** Despite the name, the armour value from 0 to 1. */
    float health;
    /** Not accessed. */
    int pad10[2];
    /** Team number. */
    int team;
    /** Not accessed. */
    unsigned char pad1c[232];
    /** Current weapon number. */
    int gun;
    /** Not accessed. */
    unsigned char pad108[220];
    /** Bag prop being carried, or null. */
    Prop *bag;
    /** Per weapon number ownership flags. */
    int hasGun[33];
    /** Ammunition per type. */
    int ammo[30];
    /** Not accessed. */
    unsigned char pad2e4[1968];
    /** Action flags word; the value 32 stops collection. */
    int aiMode;
    /** Not accessed. */
    int pad2712;
    /** Life state; 0 or bit 0x10 means the character cannot collect. */
    int state;
    /** Not accessed. */
    unsigned char pad2720[300];
    /** The character's prop. */
    Prop *prop;
    /** Completes the record stride. */
    unsigned char pad3024[1600];
} PickupChr;

/**
 * View of a level pad used to release its occupied mark.
 * @behavior Overlays 28 byte entries of levelpads.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[4];
    /** Pad flags; 0x10000 means a pickup occupies the pad. */
    unsigned int flags;
    /** Not accessed; completes the record. */
    unsigned char pad8[20];
} PickupTickPad;

/**
 * View of a 400 byte weapon definition used to test its flags on pickup.
 * @behavior Entries of the static weapon table, read by pickupPropTick.
 */
typedef struct {
    /** Unaccessed bytes before flags. */
    unsigned char pad0[28];
    /** Weapon flags; bit 2 lets character kind 1 take ownership of the weapon. */
    int flags;
    /** Completes the record stride. */
    unsigned char pad20[368];
} PickupGun;

#ifdef VERSION_US_1_1
/**
 * View of a weapon combination entry that yields its display name.
 * @behavior Entries of guncombos, read when building the pickup message. The layout differs by build: a string pointer
 * in US 1.1, a language string index otherwise.
 */
typedef struct {
    /** Unaccessed leading bytes. */
    unsigned char pad0[12];
    /** US 1.1: weapon name string. */
    const char *name;
} PickupCombo;
#else
/**
 * View of a weapon combination entry that yields its display name.
 * @behavior Entries of guncombos, read when building the pickup message. The layout differs by build: a string pointer
 * in US 1.1, a language string index otherwise.
 */
typedef struct {
    /** Unaccessed leading bytes. */
    unsigned char pad0[6];
    /** Other builds: language string index of the weapon name. */
    short text;
} PickupCombo;
#endif

/**
 * Opaque 1820 byte player record used only as the players array stride.
 * @behavior pickupPropTick indexes players with it to send the bag stolen message.
 */
typedef struct {
    /** Record contents, not accessed through this type. */
    unsigned char pad0[1820];
} PickupPlayer;

/**
 * Escort objective entry naming the prop being escorted.
 * @behavior Read by pickupPropTick so the escorted character collects nothing in that mode.
 */
typedef struct {
    /** The escorted character's prop. */
    Prop *prop;
    /** Not accessed by prop.c. */
    int pad4[4];
} PickupEscort;

/**
 * Character record view used to score a delivered or returned bag.
 * @behavior Overlays chrinfo entries; propDropBagOnDrop reads the team and raises the score.
 */
typedef struct {
    /** Character index. */
    int number;
    /** Not accessed. */
    unsigned char pad4[20];
    /** Team number. */
    int team;
    /** Not accessed. */
    unsigned char pad1c[220];
    /** Bags scored by this character. */
    int bagScore;
    /** Not accessed. */
    unsigned char padfc[2768];
    /** The character's prop. */
    Prop *prop;
    /** Completes the record stride. */
    unsigned char padbd0[1600];
} DropChr;

/**
 * View of a bag pickup record with its team and home placement.
 * @behavior Overlays NewPickupData; propDropBagOnDrop uses it to judge and reset the bag.
 */
typedef struct {
    /** Unaccessed bytes before team. */
    unsigned char pad0[16];
    /** Team the bag or delivery point belongs to. */
    int team;
    /** Not accessed. */
    unsigned char pad14[4];
    /** Spawn position of the bag. */
    float home[3];
    /** Despite the name, the current pad number (NewPickupData.lastPadnum). */
    int room;
    /** Despite the name, the home pad number (NewPickupData.anchorPadnum). */
    int homeRoom;
} DropBag;

/**
 * View of a character record with what is needed to knock its head off.
 * @behavior Overlays the record of the character being hit; headPropNew reads it.
 */
typedef struct {
    /** Unaccessed leading bytes. */
    unsigned char pad0[4];
    /** Character definition number, indexing the headrelocated flags so each head model is transformed once. */
    short head;
    /** Not accessed. */
    unsigned char pad6[3018];
    /** Prop id of the detachable head, or -1 when the character has none. */
    int headId;
} HeadSourceData;

/**
 * View of a skeleton block that yields its matrix data.
 * @behavior Model owned; passed to transformHead by headPropNew.
 */
typedef struct {
    /** Unaccessed bytes that place matrices at byte offset 36. */
    unsigned char pad0[36];
    /** Matrix data used to move the head model into its own space. */
    void *matrices;
} HeadSkeleton;

/**
 * View of the object instance of the character losing its head.
 * @behavior Overlays ObInstance and reaches the skeleton.
 */
typedef struct {
    /** Model header. */
    PropObModel *model;
    /** Unaccessed bytes before skeleton. */
    unsigned char pad4[88];
    /** Skeleton block of the instance. */
    HeadSkeleton *skeleton;
} HeadSourceOb;

/**
 * Creation side view of a flying head's state.
 * @behavior headPropNew initialises it in the PropHead slot; headPropTick then reads the same bytes as HeadTickData.
 * @hazard The slot pointer can be null when all 15 slots are in use, and headPropNew does not check it.
 */
typedef struct {
    /** Matrix saved later by headPropTick. */
    unsigned char pad0[64];
    /** State number, set to 0 (HeadTickData.state). */
    int bounces;
    /** Seconds left, 4 at creation. */
    float lifetime;
    /** Spin rate about x in degrees per frame. */
    float rotVelX;
    /** Spin rate about y. */
    float rotVelY;
    /** Spin rate about z. */
    float rotVelZ;
    /** Accumulated x angle in degrees. */
    float rotX;
    /** Accumulated y angle. */
    float rotY;
    /** Accumulated z angle. */
    float rotZ;
    /** Character prop the head came from. */
    Prop *owner;
    /** Initial velocity from the hit direction. */
    float velocity[3];
} HeadData;

/**
 * Player record view used when a player takes over a remote turret.
 * @behavior Reached through a character prop's handlerFlags word; remotePropTick reads input and sets mode.
 */
typedef struct {
    /** Controller number. */
    int joy;
    /** Not accessed. */
    unsigned char pad4[32];
    /** Button mask that enters or leaves the turret. */
    int useMask;
    /** Not accessed. */
    unsigned char pad28[100];
    /** Player position. */
    float pos[3];
    /** Not accessed. */
    unsigned char pad98[124];
    /** Player heading in degrees. */
    float yaw;
    /** Not accessed. */
    unsigned char pad118[4];
    /** Player pitch in degrees. */
    float pitch;
    /** Not accessed. */
    unsigned char pad120[8];
    /** Player mode: 0 normal, 6 moving into position at a turret, 7 operating it. */
    int mode;
} RTPlayer;

/**
 * Character record view with the weapon, aim and turret members used by remote turrets.
 * @behavior Overlays chrinfo entries; remotePropTick swaps the weapon away while a player operates a turret.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[24];
    /** Team number, compared with the turret's. */
    int team;
    /** Not accessed. */
    unsigned char pad1c[232];
    /** Current weapon number; set to 0 on entering a turret. */
    int combo;
    /** Weapon to restore on leaving, when nonzero. */
    int pendingCombo;
    /** Not accessed. */
    unsigned char pad10c[2440];
    /** Action flags; bit 0x20 makes the turret ignore or release the character. */
    int flags;
    /** Not accessed. */
    unsigned char padab8[256];
    /** Aim pitch in degrees, copied to the operated turret. */
    float aimPitch;
    /** Aim heading in degrees, copied to the operated turret. */
    float aimYaw;
    /** Not accessed. */
    unsigned char padba0[44];
    /** The character's prop. */
    Prop *prop;
    /** Not accessed. */
    unsigned char padbd0[1508];
    /** Turret prop being operated, or null. */
    Prop *remote;
} RTChr;

/**
 * View of a player's preferences used to test whether turret recoil may rumble.
 * @behavior Reached through RTPlayerSlot; it is the preference record the player code owns.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[2];
    /** Control option bits; rumble needs both 0x10 and 0x40. */
    unsigned short flags;
} RTPad;

/**
 * View of a player record with its preferences and character prop.
 * @behavior Overlays 1820 byte entries of players; read by remotePropTick.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[24];
    /** The player's preference record. */
    RTPad *padstate;
    /** Not accessed. */
    unsigned char pad1c[356];
    /** The player's character prop. */
    Prop *prop;
    /** Completes the record stride. */
    unsigned char pad184[1432];
} RTPlayerSlot;

/**
 * View of the front end state that exposes the pause flag.
 * @behavior Read through the front global so turret input is ignored while paused.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[20];
    /** Nonzero while the game is paused. */
    int paused;
} RTFront;

/**
 * View of a 400 byte weapon definition used to pick character animations.
 * @behavior Entries of the chrTickGuns table, indexed by weapon number.
 */
typedef struct {
    /** Unaccessed bytes before flags. */
    unsigned char pad0[28];
    /** Bit 2 selects the alternative animation set; with bit 4 the crouched variant is forced. */
    int flags;
    /** Completes the record stride. */
    unsigned char pad20[368];
} ChrTickGun;

/**
 * View of the record a character points to for its glow team.
 * @behavior chrPropTick reads it from character record offset 4516 to colour the pulse; when the pointer is null the
 * instance's own colour is used.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[28];
    /** Glow colour index: 0 red, 1 yellow, 2 blue, 3 cyan. */
    int team;
} ChrTickTeam;

/**
 * Skeleton block view listing the matrices used for attachments and effects.
 * @behavior Model owned data reached from a character's object instance.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[20];
    /** Matrix number whose height places the overhead marker. */
    int matrix;
    /** Matrix number giving the start of the special effect. */
    int muzzle;
    /** Matrix number giving the end of the special effect. */
    int flash;
} ChrAfterSkeleton;

/**
 * View of a character's object instance with matrices, skeleton and animation state.
 * @behavior Overlays ObInstance during chrPropTickAfter.
 */
typedef struct {
    /** Model pointer, not accessed. */
    unsigned char pad0[4];
    /** Model matrix array for this frame. */
    float (*matrices)[4][4];
    /** Not accessed. */
    unsigned char pad8[84];
    /** Skeleton block. */
    ChrAfterSkeleton *skeleton;
    /** Playing animation number; the effect belongs to animation 553. */
    int anim;
    /** Current animation frame. */
    float frame;
} ChrAfterOb;

/**
 * View of a pickup record while it flies to a pad after being dropped.
 * @behavior Overlays NewPickupData after propDrop; droppingPickupPropTick counts it down and settles the pickup.
 */
typedef struct {
    /** Pickup type: 1 bag, 2 weapon. */
    int mode;
    /** Not accessed. */
    unsigned char pad4[32];
    /** Set to padIndex on landing. */
    int prevPadIndex;
    /** Not accessed. */
    unsigned char pad28[12];
    /** Landing position. */
    float restPos[3];
    /** Destination pad, or -1. */
    int padIndex;
    /** 2 while flying, 1 once landed. */
    int state;
    /** Character index of the dropper. */
    int chrIndex;
    /** Frames of flight left. */
    int timer;
    /** Rotation rate added to pitch, yaw and rollOffset each frame. */
    float spin[3];
} PickupDropData;

/**
 * View of a level pad used to release it when a dropped bag is delivered.
 * @behavior Overlays 28 byte entries of levelpads.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[4];
    /** Pad flags; 0x10000 means occupied. */
    unsigned int flags;
    /** Not accessed; completes the record. */
    unsigned char pad8[20];
} DropPad;

/**
 * Character record view with the inventory and pad members used when dropping a carried item.
 * @behavior Passed to propDrop by character code, which owns it.
 */
typedef struct {
    /** Character index. */
    int number;
    /** Not accessed. */
    unsigned char pad4[256];
    /** Current weapon number. */
    int gun;
    /** Not accessed. */
    unsigned char pad108[356];
    /** Ammunition per type. */
    int ammo[15];
    /** Pad the character is at; landing pads are searched among its links. */
    int curpad;
    /** Not accessed. */
    unsigned char pad2ac[2336];
    /** Character prop, used for the facing test. */
    void *prop;
} PdChr;

/**
 * View of a 400 byte weapon definition that yields its ammunition type.
 * @behavior Read from the guns table when a dropped weapon becomes a pickup.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[16];
    /** Ammunition type index. */
    int ammoType;
    /** Completes the record stride. */
    unsigned char pad14[380];
} PdGun;

/**
 * View of a level pad with its occupied flag and position.
 * @behavior Overlays 28 byte entries of levelpads; propDrop chooses one and marks it.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[4];
    /** Pad flags; 0x10000 means occupied. */
    unsigned int flags;
    /** Not accessed. */
    unsigned char pad8[4];
    /** Pad position. */
    float pos[3];
    /** Not accessed; completes the record. */
    unsigned char pad18[4];
} PdPad;

/**
 * View of a pickup record as propDrop sets up its flight.
 * @behavior Overlays NewPickupData; later read as PickupDropData.
 */
typedef struct {
    /** Unaccessed leading words of the record. */
    unsigned char pad0[20];
    /** Height added above the destination pad. */
    float yOffset;
    /** Not accessed. */
    unsigned char pad18[12];
    /** Current pad; set to the destination for a forced drop. */
    int lastPadnum;
    /** Home pad; differing from the destination marks the item away from home. */
    int anchorPadnum;
    /** Not accessed. */
    unsigned char pad2c[8];
    /** Landing position. */
    float target[3];
    /** Destination pad. */
    int padnum;
    /** Set to 2 (in flight). */
    int phase;
    /** Character index of the dropper. */
    int number;
    /** Flight length, 20 when thrown and 10 otherwise. */
    int frames;
    /** Per frame displacement multiplied by 50. */
    float step[3];
} PdData;

/**
 * View of an object instance used to allocate its per frame buffers.
 * @behavior propTickBefore fills the pointers with memdbAlloc results each frame.
 * @hazard The buffers belong to the display frame and MUST NOT be freed or retained.
 */
typedef struct {
    /** Model header. */
    PropObModel *model;
    /** World matrix array followed by one array per viewport; all null when the model has no matrices. */
    void *mtx[5];
    /** The two lighting buffers. */
    void *light[2];
    /** Not accessed. */
    unsigned char pad20[216];
    /** Override table; its pointers are cleared each frame. */
    void *overridePtrs;
} PropTickOb;

/**
 * View of the first model part of an attached item, exposing its pivot.
 * @behavior The same record as PropPart; model data used to spin the second bone.
 */
typedef struct {
    /** Unaccessed bytes that place pivot at byte offset 72. */
    unsigned char pad0[72];
    /** Pivot point of the spinning bone. */
    float *pivot;
} AttachPart;

/**
 * View of a prop that exposes the saved position of a held item.
 * @behavior propAttachUpdate stores the held bone's translation (or the world position when the holder is hidden) here
 * each tick, and propDrop adds it to the holder's position. The offset differs by build.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Unaccessed bytes of the prop before pos (548 in US 1.1, 564 otherwise). */
    unsigned char pad0[548];
#else
    /** Unaccessed bytes of the prop before pos (548 in US 1.1, 564 otherwise). */
    unsigned char pad0[564];
#endif
    /** Saved position of the held item. */
    float pos[3];
} AttachProp;

/**
 * Per character damage modifiers of a challenge.
 * @behavior An entry of the challenge setup table, indexed by character number and read by propDamage.
 */
typedef struct {
    /** Not read by prop code. */
    int kind;
    /** Factor applied to damage this character receives. */
    float victim;
    /** Factor applied to damage this character deals. */
    float attacker;
    /** Not read by prop code. */
    int unkc;
} PdChallengeMod;

/**
 * View of a challenge definition that reaches its damage modifier table.
 * @behavior Returned by challengeGetSetup; owned by the challenge data.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[48];
    /** Modifier entries indexed by character number. */
    PdChallengeMod *mods;
} PdChallengeSetup;

/**
 * Character definition view used for its voice sounds.
 * @behavior Entries of chrs, indexed by the character's definition number.
 */
typedef struct {
    /** Name reference; not read by prop code. */
    int name;
#ifdef VERSION_US_1_1
    /** US 1.1: second name reference; not read by prop code. */
    int longName;
#endif
    /**
     * Sound numbers: up to 18 pain sounds from index 0 and up to 6 death sounds from index 18, each list zero
     * terminated.
     */
    short *sounds;
    /** Not accessed. */
    unsigned char pad8[36];
} PdChrDef;

/**
 * View of a 352 byte HUD record that receives the damage flash.
 * @behavior Entries of hudparms, indexed by player number.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[268];
    /** Damage flash strength, raised in proportion to damage and capped at 600 (500 in the EU build). */
    int flash;
    /** Completes the record stride. */
    unsigned char pad110[80];
} PdHud;

/**
 * Table entry of replacement vertex buffers for one stream of one model part.
 * @behavior Two entries per part, carved from levelgfxpointers by allocateOverridePointers. The buffers come from per
 * frame memory and propTickBefore nulls them every frame.
 * @hazard levelgfxpointers holds 200 entries and numgfxpointers is not bounds checked.
 */
typedef struct {
    /** Buffer pointers: index 1 is 12 bytes per vertex, 2 is 16 and 3 is 4; 0, 4 and 5 are only cleared. */
    void *chunks[6];
} PropOverride;

/**
 * Header of one block of the prop wall and floor bump allocator.
 * @behavior The first block is the static s_PropWallMem; further 4112 byte blocks come from memAlloc as needed.
 * propRestartWallMem zeroes the fill counts, so allocations are never freed singly. 4096 data bytes follow the header.
 * @hazard propAllocWallMem returns null for requests over 4096 bytes.
 */
typedef struct WallMem {
    /** Next block, or null. */
    struct WallMem *next;
    /** Bytes used in this block. */
    int used;
} WallMem;

typedef struct PropWall PropWall;

typedef struct PropFloor PropFloor;

/**
 * Model space collision template of one prop id: its walls and floors and the model matrix each follows.
 * @behavior PropWallsFloors holds one per id. propCalculateWallsFloorsOriginal allocates the data in one block when the
 * model loads; props copy and transform it into their own lists.
 * @bug For type 4 (door) props only the first four wallParts entries and the first floorParts entry are written, once
 * per part, although there are four walls and one floor per part.
 */
typedef struct {
    /** Null terminated list of template walls. */
    PropWall **walls;
    /** Model matrix number for each wall, used when animating. */
    int *wallParts;
    /** Null terminated list of template floors. */
    PropFloor **floors;
    /** Model matrix number for each floor. */
    int *floorParts;
} PropOrigBounds;

/**
 * One walkable polygon carried by a prop, with a variable number of corners.
 * @behavior Template floors are built from model bounds; each prop owns a copy in wall memory that propCalculateFloors
 * transforms. It has the layout movement code reads as Floor.
 * @hazard vertices is a zero length array; sizeof covers only the header.
 */
struct PropFloor {
    /** Number of corners. */
    unsigned int count;
    /** type: Layer mask; 0 for generated floors. flags: 16 marks a flat floor. */
    unsigned short type, flags;
    /** Corner positions. */
    float vertices[0][3];
};

typedef void PropDamageHandler(Prop *, float, Prop *, const float *, int, const float *, const float *);

/**
 * State of a remote turret: aiming limits, target, operator and recoil.
 * @behavior Overlays the turret's PropRemoteSlot; remotePropNew initialises it and remotePropTick runs it. Angles are
 * in degrees.
 * @bug While sweeping, the height used to place the aim point adds the pivot's x offset to the turret height where the
 * y offset would be expected.
 */
typedef struct {
    /** Creation flags; bit 32 makes a turret a player operates. */
    int flags;
    /** 0 inactive, 1 sweeping, 2 tracking, 3 returning, 4 awaiting an operator, 5 operator moving in, 6 operated. */
    int state;
    /** Owning team; 0 targets every player. */
    int team;
    /** Current pitch. */
    float pitch;
    /** Pitch to return to after losing a target. */
    float pitchTarget;
    /** Current heading relative to the prop. */
    float yaw;
    /** Heading to return to. */
    float yawTarget;
    /** Current roll. */
    float roll;
    /** Lower pitch limit. */
    float pitchMin;
    /** Upper pitch limit. */
    float pitchMax;
    /** Lower heading limit. */
    float yawMin;
    /** Upper heading limit. */
    float yawMax;
    /** Lower roll limit. */
    float rollMin;
    /** Upper roll limit. */
    float rollMax;
    /** Pitch sweep rate per frame. */
    float pitchVel;
    /** Heading sweep rate per frame. */
    float yawVel;
    /** Roll rate per frame. */
    float rollVel;
    /** Point the sweep is aimed around; its height is that of the aim point. */
    float origin[3];
    /** Current point watched while sweeping. */
    float aim[3];
    /** Detection radius around aim. */
    float range;
    /** Prop being tracked, or the operator's prop. */
    Prop *target;
    /** Companion RTLink record. */
    RTLink *link;
    /** Cleared by remotePropNew; prop.c does not read it. */
    int zoomFlag;
    /** Heading the operator must face to take over. */
    float useYaw;
    /** Pitch for the operator, clamped to -10 to 30. */
    float usePitch;
    /** Frames spent tracking, driving the firing bursts and line of sight rechecks. */
    int timer;
    /** Room of the pivot, used for line tests. */
    int room;
    /** Barrel recoil amounts that decay each frame. */
    float recoil[4];
} RTRemote;

#ifdef VERSION_US_1_1
/**
 * US 1.1 table of the four team name strings used in bag messages.
 * @behavior propDropBagOnDrop copies it from constant data onto the stack.
 */
typedef struct {
    /** Name per team, indexed by team number minus 1. */
    const char *names[4];
} DropTeamNames;
#else
/**
 * Table of the four team name string indices used in bag messages outside US 1.1.
 * @behavior propDropBagOnDrop copies it from constant data onto the stack.
 */
typedef struct {
    /** Language string index per team, indexed by team number minus 1. */
    short text[4];
} DropTeamText;
#endif

/**
 * A 16 word matrix slot viewed as floats, integers or pointers.
 * @behavior headPropTick casts the head's model matrix to it to read and write the translation.
 */
typedef union {
    /** Matrix elements; 12 to 14 are the translation. */
    float f[16];
    /** Pointer view; not used. */
    void *v;
    /** Object instance view; not used. */
    ObInstance *o;
    /** Integer view; not used. */
    int i[16];
} HeadMtx;

/**
 * Per frame state of a flying head.
 * @behavior Lives in the PropHead slot that HeadData initialised. The head is deleted when it reaches state 4.
 * @bug On a bounce the speed is computed as sqrtf(x squared) plus y squared plus z squared, with the square root around
 * only the first term.
 */
typedef struct {
    /** Model matrix captured while the head was still attached. */
    float mtx[16];
    /** 0 attach to the neck, 1 capture the pose, 2 launch, 3 fly, 4 delete. */
    int state;
    /** Seconds left; the head fades during the last second. */
    float timer;
    /** Spin rates in degrees per frame. */
    float rot[3];
    /** Accumulated spin angles, 0 to 360. */
    float ang[3];
    /** Character prop the head came from. */
    Prop *owner;
    /** Hit direction used to launch the head. */
    float vel[3];
} HeadTickData;

/**
 * Pairing of a pad number with the delivery prop found there.
 * @behavior Returned by enemyGetPadProp; read when a dropped bag lands.
 */
typedef struct {
    /** Pad number; not read by prop code. */
    int padnum;
    /** Prop at that pad, passed to propDropBagOnDrop. */
    void *padptr;
} DropPadProp;

/**
 * Screen rectangle layout declared for prop code.
 * @behavior Not used in src; prop.c clips through the global window type from another header.
 */
typedef struct {
    /** Left edge; not accessed. */
    int x0;
    /** Right edge; not accessed. */
    int x1;
    /** Horizontal centre; not accessed. */
    int xCenter;
    /** Width; not accessed. */
    int width;
    /** Half width; not accessed. */
    int halfWidth;
    /** Top edge; not accessed. */
    int y0;
    /** Bottom edge; not accessed. */
    int y1;
} PropWindow;

/**
 * Team table entry giving a team's name and colour.
 * @behavior Entries of propDamageTeams, read for the last kill warning. The first word differs by build.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** US 1.1: team name string. */
    const char *name;
#else
    /** Other builds: language string index of the team name. */
    short text;
    /** Upper half of the first word in those builds; not accessed. */
    short pad2;
#endif
    /** Team colour; not read by prop code. */
    int colour;
} PdTeam;

/**
 * View of a level pad that yields its position for spawning a pickup.
 * @behavior Overlays 28 byte entries of levelpads.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[12];
    /** Pad position. */
    float position[3];
    /** Not accessed; completes the record. */
    unsigned char pad18[4];
} PickupPad;

/**
 * Full 120 byte pickup record created for every pickup prop.
 * @behavior propNewPickup fills a record from levelpickups (120 entries) or, for temporary drops, from the 20 entry
 * tmpPickupData pool, which recycles the oldest. Tick, bag and drop code view it through other structs.
 */
typedef struct {
    /** 1 bag, 2 weapon, 4 health, 8 armour, 16 delivery point, 32 ammunition. */
    int type;
    /** Cleared at creation. */
    int variant;
    /** Creation height argument; read as the health or armour amount. */
    float height;
    /** Weapon number or ammunition count. */
    int quantity;
    /** Team or ammunition type, by pickup type. */
    int flags;
    /** Height added at creation. */
    float yOffset;
    /** Spawn position including offsets. */
    float pos[3];
    /** Current pad number, or -1. */
    int lastPadnum;
    /** Home pad number, or -1. */
    int anchorPadnum;
    /** Ammunition type granted with a weapon. */
    int argA;
    /** Ammunition count granted with a weapon. */
    int argB;
    /** Holds the landing target during a drop. */
    unsigned char pad34[12];
    /** Occupied pad to release on collection, or -1. */
    int homeSlot;
    /** 1 at rest, 2 in flight, 4 carried. */
    int phase;
    /** Holds the dropper number, flight frames and spin during a drop. */
    unsigned char pad48[20];
    /** Temporary pool slot, or -1. */
    int slot;
    /** Position marker index, or -1. */
    int posIndex;
    /** Model scale. */
    float scale;
    /** Random value in 0 to 1 used to phase the bobbing. */
    float random;
    /** Holds the lobster leg angles (see LobsterData). */
    unsigned char pad6c[12];
} NewPickupData;

/**
 * A 4 by 4 float matrix wrapped so it can be copied by assignment.
 * @behavior Used inside CorpseOb when a corpse copies its source's matrices.
 */
typedef struct {
    /** Matrix elements. */
    float m[4][4];
} CorpseMtx;

/**
 * View of an object instance with the pose and limb state a corpse inherits.
 * @behavior propNewCorpse copies these members from the dead character's instance to the new one; ownership of the
 * pointed to limb objects is not transferred by any code here.
 */
typedef struct {
    /** Not copied through this view. */
    unsigned char pad0[32];
    /** Objects for the two detached limbs. */
    void *limbOb[2];
    /** Position triple per limb. */
    float limbPos[2][3];
    /** Direction triple per limb. */
    float limbDir[2][3];
    /** Not copied. */
    unsigned char pad88[8];
    /** Matrix at byte offset 96. */
    CorpseMtx mtx96;
    /** Matrix at byte offset 160. */
    CorpseMtx mtx160;
    /** Centre point. */
    float centre[3];
    /** Flag word per limb. */
    int limbFlags[2];
    /** Not copied. */
    unsigned char pad244[48];
    /** The instance flags word at byte offset 292. */
    unsigned short deathFlags;
} CorpseOb;

/**
 * Type data of a corpse prop: its pool slot and the aim pose at death.
 * @behavior propNewCorpse takes one of 30 slots of corpseData and propDeleteCorpse returns it; no corpse is made when
 * all are used.
 */
typedef struct {
    /** Slot number in the pool. */
    int index;
    /** Aim pitch of the character at death. */
    float aimPitch;
    /** Aim heading of the character at death. */
    float aimYaw;
    /** Copy of the float at character record offset 2840. */
    float unkc;
} CorpseData;

/**
 * View of a pickup record used to make a collected pickup reappear.
 * @behavior Overlays NewPickupData in propMakeVisible.
 */
typedef struct {
    /** Pickup type. */
    int kind;
    /** Not accessed. */
    unsigned char pad4[20];
    /** Spawn position, where the reappear effect is shown. */
    float pos[3];
    /** Not accessed. */
    unsigned char pad24[56];
    /** Temporary pool slot; the effect is shown only when -1. */
    int unk5c;
} PropPickupData;

typedef float AnimMtx[4][4];

/**
 * View of an object instance with its world and per viewport matrix arrays.
 * @behavior animMtxTick reads the world matrices and writes the view space ones; all arrays are per frame memory.
 */
typedef struct {
    /** Model header. */
    PropObModel *model;
    /** World pose matrices, or null. */
    AnimMtx *mtx;
    /** Output matrix array for each of the four viewports. */
    AnimMtx *view[4];
} AnimOb;

/**
 * View of a player record that yields its view matrix.
 * @behavior Overlays 1820 byte entries of players in animMtxTick.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[1764];
    /** View matrix of the player. */
    AnimMtx *mtx;
    /** Completes the record stride. */
    unsigned char pad6e8[52];
} PlayerMtxHolder;

/**
 * View of a character record that yields its aim direction.
 * @behavior propGetAimProp applies it to the current player's character data.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad0[2976];
    /** Direction of the aim ray. */
    float direction[3];
} AimDirectionRef;

#endif
