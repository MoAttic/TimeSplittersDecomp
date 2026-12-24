#ifndef PROP_LAYOUT_H
#define PROP_LAYOUT_H

#include "texbuf.h"

#include "dmatag.h"

#include "types.h"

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

typedef float AnimMtx[4][4];

/**
 * A 1820 byte player record with the members prop aiming, use, turret and lighting code reads.
 * @behavior The entries of players and the currentplayer record; the player code owns them.
 */
typedef struct {
    /** Controller number. */
    int joynum;
    /** Not accessed by prop code. */
    unsigned char pad4[20];
    /** Profile control settings, a PscConfig. */
    void *prefs;
    /** Not accessed by prop code. */
    unsigned char pad1c[8];
    /** Button mask that activates usable props and enters or leaves turrets. */
    int actionButton;
    /** Not accessed by prop code. */
    unsigned char pad28[100];
    /** Player position, used for the use range test. */
    float position[3];
    /** Eye position, the start of the aim ray. */
    float origin[3];
    /** Not accessed by prop code. */
    unsigned char padA4[112];
    /** View angles in degrees: 0 is the heading and 2 the pitch. */
    float turn[4];
    /** Not accessed by prop code. */
    unsigned char pad124[4];
    /** Player mode: 0 normal, 6 moving into position at a turret, 7 operating it. */
    int mode;
    /** Not accessed by prop code. */
    unsigned char pad12c[84];
    /** The player's character prop. */
    struct Prop *prop;
    /** Not accessed by prop code. */
    unsigned char pad184[1376];
    /** View matrix of the player; lighting updates only when it is not null. */
    AnimMtx *viewMatrix;
    /** Not accessed by prop code; completes the record. */
    unsigned char pad6e8[52];
} PropPlayer;

/** A player record as the use and message code receives it. */
typedef PropPlayer AimPlayer;

/**
 * A 4624 byte character record with the members prop code reads and writes.
 * @behavior The entries of chrinfo, and the type data of a character prop. The character code owns them.
 */
typedef struct {
    /** Character index; below lvnumplayers means a local player. */
    int number;
    /** Character definition number, indexing the headrelocated flags so each head model is transformed once. */
    short type;
    /**
     * Character kind: 2 and 3 never collect pickups and 2 runs the muzzle effect; weapon ownership is granted to kind 0,
     * and to kind 1 for some weapons.
     */
    int kind;
    /** Armour value from 0 to 1; propKill clears it so armour cannot absorb the kill. */
    float health;
    /** Character name string. */
    char *name;
    /** Team or player colour. */
    int colour;
    /** Team number. */
    int team;
    /** Not accessed by prop code. */
    unsigned char pad1c[220];
    /** Bags scored by this character. */
    int bagScore;
    /** Not accessed by prop code. */
    unsigned char padfc[8];
    /** Current weapon number; set to 0 on entering a turret. */
    int gun;
    /** Weapon to restore on leaving a turret, when nonzero. */
    int pendingGun;
    /** Not accessed by prop code. */
    unsigned char pad10c[216];
    /** Bag prop being carried, or null; nonzero prevents taking another. */
    struct Prop *bag;
    /** Per weapon number ownership flags. */
    int hasGun[33];
    /** Ammunition per type. */
    int ammo[15];
    /** Pad the character is at; landing pads are searched among its links. */
    int curpad;
    /** Not accessed by prop code. */
    unsigned char pad2ac[2024];
    /**
     * Action flags: 0x20 excludes the character from some line tests and turrets, 32 alone stops collection and 0x1020
     * bits block picking up a bag.
     */
    int flags;
    /** Not accessed by prop code. */
    unsigned char padA98[4];
    /** Life state bits; 0 or any of 0x2010 means the character cannot collect or be a target. */
    int state;
    /** Not accessed by prop code. */
    unsigned char padAa0[120];
    /** Model scale, copied to a corpse. */
    float scale;
    /** Not accessed by prop code. */
    unsigned char padB1c[124];
    /** Aim pitch in degrees, copied to an operated turret. */
    float aimPitch;
    /** Aim heading in degrees, copied to an operated turret. */
    float aimYaw;
    /** Direction of the aim ray. */
    float aim[3];
    /** Not accessed by prop code. */
    unsigned char padBac[32];
    /** The character's prop. */
    struct Prop *prop;
    /** Prop id of the detachable head, or -1 when the character has none. */
    int headId;
    /** Not accessed by prop code. */
    unsigned char padBd4[1492];
    /** Active special effect whose first word is its type, or null. */
    int *fx;
    /** Not accessed by prop code. */
    unsigned char pad11ac[8];
    /** Turret prop being operated, or null. */
    struct Prop *remote;
    /** Not accessed by prop code; completes the record. */
    unsigned char pad11b8[88];
} PropCharacter;

/**
 * A 4 by 4 float matrix wrapped so it can be copied by assignment.
 * @behavior A corpse copies two of these from the object instance of the dead character.
 */
typedef struct {
    /** Matrix elements. */
    float m[4][4];
} CorpseMtx;

/**
 * A skeleton block of a character model: the matrices used for attachments and effects, and the body part types.
 * @behavior Model owned data reached from a character's object instance.
 */
typedef struct {
    /** Not accessed by prop code. */
    unsigned char pad0[20];
    /** Matrix number whose height places the overhead marker, and which a lost head follows. */
    int matrix;
    /** Matrix number giving the start of the special effect. */
    int muzzle;
    /** Matrix number giving the end of the special effect. */
    int flash;
    /** Body part type per model part; values 8 to 14 select how propNew marks character parts. */
    int *partTypes;
    /** Matrix data used to move a detached head model into its own space. */
    void *matrices;
} PropSkeleton;

/** The skeleton block as the character instance and the player code name it. */
typedef PropSkeleton ChrAfterSkeleton;

/** The skeleton block as the room code reads its body part types. */
typedef PropSkeleton PropPartTypes;

/**
 * The animation words of an object instance as prop code reads them.
 * @behavior Written by the animation system; prop code only reads them.
 */
typedef struct {
    /** Number of the playing animation; the muzzle effect belongs to animation 553. */
    int number;
    /** Frame number that times the special effect. */
    float frame;
    /** Blend state words, not accessed by prop code. */
    int blend[9];
    /** Current frame passed on when chrPropTick restarts an animation. */
    float animFrame;
} PropAnimState;

/**
 * A prop's own instance of a model: matrices, lighting, animation and per instance overrides.
 * @behavior Created by obInstNew from propNew and released by propDelete through obInstDelete. Matrix and light buffers
 * are reallocated from display memory every frame by propTickBefore.
 * @hazard mtx, view and light point into per frame memory and MUST NOT be kept across frames.
 */
typedef struct {
    /** Shared model header. */
    PropObModel *model;
    /** World pose matrices for this frame, or null. */
    AnimMtx *mtx;
    /** Matrix array of each of the four viewports for this frame. */
    AnimMtx *view[4];
    /** The two lighting buffers of this frame; zeroed when lighting is not updated. */
    void *light[2];
    /** Objects for the two detached limbs. */
    void *limbOb[2];
    /** Position triple per limb. */
    float limbPos[2][3];
    /** Direction triple per limb. */
    float limbDir[2][3];
    /** Animation block; when its word 3 is 1, chrPropTick adds 20 to the chosen animation index. */
    int *animBlock;
    /** Skeleton block of a character model. */
    PropSkeleton *skeleton;
    /** The words from offset 96, seen as the animation state or as the two matrices a corpse copies. */
    union {
        /** Animation state. */
        PropAnimState anim;
        /** Two matrices copied from a dead character to its corpse. */
        CorpseMtx pose[2];
    } state;
    /** Centre point, copied to a corpse. */
    float centre[3];
    /** Flag word per limb. */
    int limbFlags[2];
    /** The Prop that owns this instance. */
    struct Prop *definition;
    /** Array of PropOverride entries, two per part, or null. */
    void *overridePtrs;
    /** Not accessed by prop code; places flags at byte offset 292. */
    unsigned char padfc[40];
    /**
     * Model state bits and part visibility mask. Destructible props step through 2, 4, 8, 0x10, 0x20 as damage mounts,
     * room props hold their seal mask here and vehicles blink parts with bits 2, 4 and 8.
     */
    unsigned short flags;
} ObInstance;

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
    /** Not accessed by prop code. */
    unsigned char padc8[8];
    /**
     * First words of a 4 by 4 matrix slot that runs through matrixATail. propNew sets it to identity and it is copied to
     * a corpse.
     */
    float matrixA[9];
    /**
     * Word 9 of that slot. The holder passed to propSetAttached is an ObInstance typed as Prop, and for it this word is
     * ObInstance.definition, the Prop that owns it.
     */
    void *instanceOwner;
    /** Last words of the first matrix slot. */
    float matrixATail[6];
    /** Second matrix, set to identity by propNew and copied to a corpse; not otherwise read by prop code. */
    float matrixB[4][4];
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
    struct Prop *gunData;
    /** Set to all ones by propNew. */
    unsigned int colour;
    /** partIndex: Set to -1 by propNew. textureIndex: Set to -1 by propNew. */
    short partIndex, textureIndex;
#ifndef VERSION_US_1_1
    /** Builds other than US 1.1: set to all ones by propNew. */
    unsigned int previousColour;
    /** Builds other than US 1.1: three words that propNewCorpse copies by offset. */
    unsigned char pad228[12];
#endif
    /**
     * Saved position of a held item: propAttachUpdate stores the held bone's translation, or the world position when the
     * holder is hidden, and propDrop adds it to the holder's position.
     */
    float heldPos[3];
    /** Set to -1 by propNew. */
    int poolIndex;
    /** Not accessed; completes the record. */
    unsigned char poolPadding[12];
} Prop;

/** The second prop of an auto gun or deer gun, as the player code stores it in Prop.gunData. */
typedef Prop GunData;

/**
 * One vertical collision wall of a prop: a segment with bottom and top heights.
 * @behavior Template walls are built once per prop id from the model bounds; each prop owns transformed copies in wall
 * memory, rewritten by propCalculateWalls.
 */
typedef struct {
    /** Wall layer mask copied from the template; 0 for generated walls. */
    unsigned short type;
    /** Two corners as x0, bottom, z0, top, x1, bottom, z1, top. */
    float v[8];
} PropWallData;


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
    /** Room number of the volume. */
    int room;
    /** Door position. */
    float pos[3];
    /** Direction vector; not read by prop code. */
    float dir[3];
    /** Pitch in radians. */
    float pitch;
    /** Heading in radians. */
    float yaw;
} DoorVolume;

/**
 * View of a 400 byte weapon definition: its ammunition type and flags.
 * @behavior Entries of the guns table, indexed by weapon number. Prop code only reads them.
 */
typedef struct {
    /** Not accessed by prop code. */
    unsigned char pad0[16];
    /** Ammunition type index. */
    int ammoType;
    /** Not accessed by prop code. */
    unsigned char pad14[8];
    /**
     * Weapon flags. Bit 2 lets character kind 1 take ownership on pickup and selects the alternative animation set; with
     * bit 4 the crouched variant is forced.
     */
    int flags;
    /** Not accessed; completes the record stride. */
    unsigned char pad20[368];
} PropGun;

/** A weapon definition as the pickup code reads it. */
typedef PropGun PickupGun;

/**
 * A weapon combination entry: its strength rank, the gun in each hand and its display name.
 * @behavior Entries of guncombos, read when building the pickup message. The field widths differ by build.
 */
typedef struct {
#ifdef VERSION_US_1_1
    /** Strength rank. */
    int rank;
    /** Gun number of the left hand. */
    int left;
    /** Gun number of the right hand. */
    int right;
    /** US 1.1: weapon name string. */
    const char *name;
#else
    /** Strength rank. */
    short rank;
    /** Gun number of the left hand. */
    short left;
    /** Gun number of the right hand. */
    short right;
    /** Other builds: language string index of the weapon name. */
    short text;
#endif
} PickupCombo;

/**
 * Escort objective entry naming the prop being escorted.
 * @behavior Read by pickupPropTick so the escorted character collects nothing in that mode.
 */
typedef struct {
    /** The escorted character's prop. */
    Prop *prop;
} PickupEscort;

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

/** A weapon definition as the character tick reads it. */
typedef PropGun ChrTickGun;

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

/** A character record as propDrop receives it. */
typedef PropCharacter PdChr;

/** A weapon definition as propDrop reads it. */
typedef PropGun PdGun;

/**
 * Per character damage modifiers of a challenge.
 * @behavior An entry of the challenge setup table, indexed by character number and read by propDamage.
 */
typedef struct {
    /** Character number of the entry; a negative value ends the list. */
    int chr;
    /** Factor applied to damage this character receives. */
    float victim;
    /** Factor applied to damage this character deals. */
    float attacker;
    /** Not read by prop code. */
    int unkc;
} PdChallengeMod;

/** A challenge definition as propDamage reads it: chrset is the damage modifier table. */
#define PdChallengeSetup ChallengeDef

/** A character definition as propDamage reads it for the voice sounds. */
#define PdChrDef ChrDef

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

/** One storage slot of levelremotes; propNew points link at the matching record of levelchrremotes. */
typedef RTRemote PropRemoteSlot;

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
 * The 112 byte state of a flying head.
 * @behavior levelheads holds 15 slots tracked by headused. getfreehead hands one to a head prop and freehead returns it
 * on deletion. headPropNew initialises the slot and headPropTick runs it; the head is deleted when it reaches state 4.
 * @hazard getfreehead returns null when all slots are busy, and headPropNew writes through the result unchecked.
 * @bug On a bounce the speed is computed as sqrtf(x squared) plus y squared plus z squared, with the square root around
 * only the first term.
 */
typedef struct {
    /** Model matrix captured while the head was still attached. */
    float mtx[16];
    /** 0 attach to the neck, 1 capture the pose, 2 launch, 3 fly, 4 delete. */
    int state;
    /** Seconds left, 4 at creation; the head fades during the last second. */
    float timer;
    /** Spin rates in degrees per frame. */
    float rot[3];
    /** Accumulated spin angles, 0 to 360. */
    float ang[3];
    /** Character prop the head came from. */
    Prop *owner;
    /** Initial velocity from the hit direction. */
    float vel[3];
} HeadTickData;

/** One storage slot of levelheads. */
typedef HeadTickData PropHead;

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
#endif
    /** Team colour; not read by prop code. */
    int colour;
} PdTeam;

/**
 * A 28 byte level pad record.
 * @behavior levelpads holds the pads. Prop code reads their positions and marks them while a pickup occupies them.
 */
typedef struct {
    /** Pad reference number. */
    int extref;
    /** Pad flags; 0x10000 means a pickup occupies the pad. */
    unsigned int flags;
    /** Room group number of the pad. */
    int roomGroup;
    /** World position. */
    float pos[3];
    /** Heading in degrees. */
    int heading;
} PropLevelPad;

/** A level pad as pickup creation reads it. */
typedef PropLevelPad PickupPad;

/**
 * The 120 byte record of a pickup prop, kept in the prop's type data pointer.
 * @behavior propNewPickup fills a record from levelpickups (120 entries) or, for temporary drops, from the 20 entry
 * tmpPickupData pool, which recycles the oldest. The pickup, lobster, bag and drop code read and update it.
 */
typedef struct {
    /** 1 team bag, 2 weapon, 4 health, 8 armour, 16 bag delivery point, 32 ammunition. */
    int type;
    /** Cleared at creation. */
    int variant;
    /** Health or armour added, set from the creation height argument. */
    float amount;
    /** Weapon number for weapons; round count for ammunition. */
    int quantity;
    /** Bag team; ammunition type for ammunition pickups. */
    int team;
    /** Vertical offset applied at creation and above a destination pad. */
    float yOffset;
    /** Spawn position including offsets. */
    float pos[3];
    /** Current pad number, or -1. A forced drop or a landing sets it to the destination pad. */
    int lastPadnum;
    /** Home pad number, or -1; a current pad differing from it marks the item away from home. */
    int anchorPadnum;
    /** Ammunition type given with a weapon. */
    int ammoType;
    /** Ammunition count given with a weapon. */
    int ammoCount;
    /** Landing position of a dropped item. */
    float target[3];
    /** Pad whose occupied bit is cleared on collection, or the destination of a drop; -1 for none. */
    int padnum;
    /** 1 at rest or home, 2 in flight, 4 carried (bags). */
    int state;
    /** Character index of the dropper. */
    int dropper;
    /** Frames of drop flight left; 20 when thrown and 10 otherwise. */
    int flightFrames;
    /** Displacement per frame of the flight times 50, also the rotation rate added to the three angles. */
    float spin[3];
    /** Temporary pickup pool slot, or -1 for a level pickup. */
    int slot;
    /** Position marker index, or -1 when none. */
    int posIndex;
    /** Model scale. */
    float scale;
    /** Random value in 0 to 1 that phases the bobbing motion. */
    float bobPhase;
    /** Lobster claw angle in degrees. */
    float claw;
    /** Lobster left leg angle in degrees. */
    float leftLeg;
    /** Lobster right leg angle in degrees. */
    float rightLeg;
} NewPickupData;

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
    /** Model scale of the character. */
    float scale;
} CorpseData;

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

#endif
