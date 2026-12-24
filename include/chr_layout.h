#ifndef CHR_LAYOUT_H
#define CHR_LAYOUT_H

#include "types.h"
#include "prop_layout.h"
#include "anim_layout.h"

struct Bullet;
typedef struct CnChr CnChr;

/**
 * Level pad: a spawn or navigation position with its facing and hall.
 * @behavior Elements of the level pad array loaded with the level; the character and player code only read it.
 */
typedef struct {
    /** External reference of the pad. */
    int extref;
    /** Bit 1 (value 2) selects the death animations starting at id 570. */
    int flags;
    /** hall: Hall number. room: Room number containing the pad. */
    short hall, room;
    /** World position. */
    float pos[3];
    /** Facing angle in degrees. */
    float angle;
} LevelPad;

/** Level pad as chrNew spawns a character on it. */
typedef LevelPad CnPad;

/**
 * Model header view giving the part count used to locate the part table.
 * @behavior The part table lies numparts * 80 bytes before the header; the character code only reads it.
 */
typedef struct {
    /** Number of parts. */
    int numparts;
} FpModel;

/**
 * A character's object instance: model, part matrices, skeleton, positions and velocity.
 * @behavior Owned by the character's prop (Prop.ob). The bounds and hit test code reads the model and matrices, chrNew
 * sets flag bits, and respawn resets the positions and velocity.
 */
typedef struct {
    /** Model header. */
    FpModel *model;
    /** Array of 4 by 4 matrices indexed by part matrix index. */
    float (*mtx)[16];
    /** Instance data between the matrices and the skeleton. */
    unsigned char pad8[80];
    /** Skeleton slot bound to the instance; idx 1 (female) offsets the death animation. */
    Skeleton *skel;
    /** Joint numbers of the model; matrix is the joint auto aim targets. */
    ChrAfterSkeleton *joints;
    /** Animation words between the joint numbers and the positions. */
    unsigned char pad60[8];
    /** pos1: First stored position. pos2: Second stored position. vel: Velocity, zeroed on respawn. */
    float pos1[3], pos2[3], vel[3];
    /** Instance data between the velocity and the blend word. */
    unsigned char pad8c[12];
    /** Nonzero while an animation blend is running. */
    int blending;
    /** Instance data between the blend word and the flags. */
    unsigned char pad9c[136];
    /** Instance flags; bits 0xc000 are set for characters. */
    unsigned short flags;
} ChrInstance;

/** Object instance as the model bounds code takes it. */
typedef ChrInstance FpOb;

/**
 * Hit volume of one model part, a sphere or a cylinder stored in the space of one bone.
 * @behavior initialiseChrBoundingBoxData writes one per part into the character record; chrLineTestChr and
 * chrSwipeTestChr transform it by the bone matrix and test it.
 * @note bone, radiusSq and the points are filled only for parts that have geometry.
 */
typedef struct {
    /**
     * bone: Matrix index the points are relative to, chosen as the one most vertices use. kind: 1 for a sphere, 2 for a
     * cylinder.
     */
    signed char bone, kind;
    /** radiusSq: Squared radius. a: Sphere centre or first cylinder end. b: Second cylinder end; unused for spheres. */
    float radiusSq, a[3], b[3];
} ChrHitShape;

/**
 * Data of one gun hand of a character.
 * @behavior Embedded twice in CnChr, left hand first. chrClearGuns drops the held prop and playerClearGuns empties the
 * loaded ammunition.
 */
typedef struct {
    /** Weapon number held, -1 for none. */
    int type;
    /** Loaded ammunition words. */
    int clip[15];
    /** Prop held in the hand, or null. */
    Prop *prop;
    /** Rest of the hand data. */
    unsigned char pad44[40];
} ChrHand;

/**
 * The 4624-byte character record shared by players and computer characters.
 * @behavior chrReset allocates the chrinfo array (4 records in level 102, otherwise 108) and chrRestart zeroes it.
 * chrNew fills a slot and links it to its prop; chrRespawn resets its transient state. The player module reaches it
 * through the player's prop.
 */
struct CnChr {
    /** Slot number in chrinfo, which is the player number for players. */
    int chrnum;
    /** Character type, an index into chrs. */
    short type;
    /** Head number. */
    short head;
    /** 0 normal; 1, 2 and 3 are special families chosen from the head number and game settings. */
    int mode;
    /** Minimum distance passed to closestpad; cleared by chrRespawn and at restart. */
    float padMinDist;
    /** Character name string. */
    char *name;
    /** Team or player colour. */
    int colour;
    /** Team number: 5 or 1 under team play, otherwise chrnum plus 1. */
    int team;
    /** Bit 0 is set while the invisible cheat is on; the word is cleared by chrRespawn and at restart. */
    int hiddenFlags;
    /** Kill count of this character against each character slot; zeroed by chrNew. */
    short kills[108];
    /** Score used by every game type except type 3, which counts kills; zeroed by chrNew. */
    int score;
    /** Word cleared by chrRespawn in game mode 6; its meaning is not identified. */
    int padfc;
    /** Prop credited with the death, or null. */
    Prop *killer;
    /** Selected gun combo number; 0 means none. */
    int combo;
    /** Zeroed by chrClearGuns. */
    int clearTimer;
    /** Left hand then right hand. */
    ChrHand hands[2];
    /** Carried bag or flag prop, or null. */
    Prop *bagprop;
    /** Owned flag per gun combo number, 1 when the character carries it. */
    int combos[33];
    /** Ammunition by ammo type. */
    int slotAmmo[15];
    /** curpad: Navigation pad the character is at, or -1. nextpad: Destination pad of the current route, or -1. */
    int curpad, nextpad;
    /** Room route link indices used as a stack. */
    int roomRoute[250];
    /** Number of entries left on the room route stack. */
    int padStepsLeft;
    /** Hall route link indices used as a stack. */
    int hallRoute[250];
    /** Number of entries left on the hall route stack. */
    int padRetries;
    /** Ambush or trigger pad. */
    int ambushPad;
    /** Dot-product limit of the view cone. */
    float viewConeLimit;
    /** AI state bits; chrClearGuns clears mask 6 and bit 8 marks a character out of an auto aim view. */
    unsigned int stateFlags;
    /** Movement and animation bits; 1 move, 0x20 dying or dead. */
    int animFlags;
    /** animFlags of the previous animation update. */
    int previousAnimFlags;
    /**
     * behavior: AI state bits; 0 or bits 0x2010 are not death camera candidates. prevBehavior: State before the last
     * change. queuedBehavior: State to enter after sleeping. stateId: Step within the state. stateTime: State counter.
     */
    int behavior, prevBehavior, queuedBehavior, stateId, stateTime;
    /** Debug name of the current state. */
    char stateName[32];
    /** Word cleared by chrRespawn; its meaning is not identified. */
    int padad0;
    /** targetVisible: Nonzero while the target is seen. watchedPlayer: Player with a clear view of this one, or -1. */
    int targetVisible, watchedPlayer;
    /** targetAngle: Angle to the target. moveAngle: Angle to the movement heading. */
    float targetAngle, moveAngle;
    /** target: Address of the prop being fought or sought, or 0. wantedPickup: Weapon pickup being sought. */
    int target, wantedPickup;
    /** Point being walked to. */
    float walkTarget[3];
    /** Words between the walk point and the slowness factor, seeded with the position by chrRespawn. */
    unsigned char padaf8[24];
    /** Slowness factor set from the difficulty. */
    float slowness;
    /** Movement value set to 0.5 by chrRespawn; its meaning is not identified. */
    float padb14;
    /** Model scale copied from the character type. */
    float scale;
    /** Movement values between the model scale and the speeds. */
    unsigned char padb1c[12];
    /** runSpeed: First movement speed. walkSpeed: Second movement speed, the threshold for death animation 580. */
    float runSpeed, walkSpeed;
    /** Vertical speed of a player, negative while falling. */
    float fallSpeed;
    /** Word between the fall speed and the speed limit. */
    unsigned char padb34[4];
    /** speedLimit: Highest speed. speed: Current speed. turnRate: Turn rate. */
    float speedLimit, speed, turnRate;
    /** Words between the turn rate and the state timer. */
    unsigned char padb44[8];
    /** stateSeconds: Seconds in the current state. stuckTimer: Timer between stuck checks. */
    float stateSeconds, stuckTimer;
    /** Countdown in seconds that drives a pulsing highlight in chrPropTick. */
    float highlightTimer;
    /** Words between the highlight timer and the redirect timer. */
    unsigned char padb58[4];
    /** hitTimer: Seconds since a hit redirected the character. visibleTimer: Target visible timer. */
    float hitTimer, visibleTimer;
    /** Timers and words cleared by chrRespawn. */
    unsigned char padb64[36];
    /** raiseTimer: Weapon raise timer. floorBeforeMove: Floor height before the move. */
    float raiseTimer, floorBeforeMove;
    /** Smoothed exertion from 0 to 1 that speeds up idle animations. */
    float weight;
    /** Word set to 0.02 by chrRespawn; its meaning is not identified. */
    float padb94;
    /** aimPitch: Aim pitch in degrees. facing: Heading in degrees. */
    float aimPitch, facing;
    /** Direction a player aims in: the view direction offset by the crosshair. */
    float aimDir[3];
    /** Position at the last stuck check. */
    float stuckPos[3];
    /** stuckCount: Times found stuck. burstShots: Shots left in the burst. */
    int stuckCount, burstShots;
    /** Point shots and line tests start from. */
    float shotOrigin[3];
    /** Prop of this character. */
    Prop *prop;
    /** headProp: Head prop number, or -1. pathIndex: Index into the patrol path. */
    int headProp, pathIndex;
    /** Spawn point that created the character, or null. */
    void *group;
    /** min: Minimum corner of a cube around the model, relative to the prop. max: Maximum corner of the same cube. */
    float min[3], max[3];
    /** Hit shapes indexed by part number. */
    ChrHitShape parts[45];
    /** Word set to 1 by chrRespawn; its meaning is not identified. */
    int pad1194;
    /** Floor height under the character. */
    float floorHeight;
    /** Last seen floor counter value; 0 disables the floor segment method. */
    int stamp;
    /** Floor prop under the character, or null. */
    Prop *floor;
    /** spawnfx: Spawn effect handle, or null. effect: Second effect, freed on death; null when none. */
    void *spawnfx, *effect;
    /** Nonzero suppresses the next spawn effect. */
    int skipSpawnfx;
    /** Nonzero once a dead player has asked to respawn and the spawn effect has started. */
    int spawnPending;
    /** Turret prop the player is walking to or operating. */
    Prop *remote;
    /** hitMarker: Hit marker. attacker: Attacker index, -1 for none. */
    int hitMarker, attacker;
    /** Up to 20 placed mines of this character; null when unused. */
    struct Bullet *mines[20];
};

/** Character record names used by the functions of the character and player modules. */
typedef CnChr ChrLossEntry, ChrGunClear, ChrBounds, ChrSelect;

/** Prop names used by the functions of the character module. */
typedef Prop ChrTeamProp, ChrFlagProp, ChrHitProp, CnProp, SdProp;

typedef char ChrSizeCheck[sizeof(CnChr) == 4624 ? 1 : -1];

/**
 * One entry of the chrs table describing a character type: name, sounds, models, body sizes and scale.
 * @behavior Static data indexed by character type. chrNew, chrPreload and chrGetScale read it, and playerRestart copies
 * the body sizes to the player. The front end views the same entries as FrontMpgChrDef.
 */
typedef struct {
    /**
     * Short name text id as read by the front end; not read through this type. In US 1.1 it and name form the short
     * name pointer.
     */
    short bodyId;
    /** Text id of the character name, copied into the record outside US 1.1. */
    short name;
#ifdef VERSION_US_1_1
    /** Character name string (US 1.1 only). */
    char *text;
#endif
    /** Address of the sound list: 18 shorts then 6 shorts, each list ended early by 0. */
    int sounds;
    /** Prop number of the model. */
    int model;
    /** Prop number of the alternate model, used when chrNew is given alt. */
    int model2;
    /** Gender word read by the front end. */
    int gender;
    /**
     * height: Standing height. minimum: Lowest body height. eye: Eye drop below the top of the body. radius: Collision
     * radius. speed: Movement speed.
     */
    float height, minimum, eye, radius, speed;
    /** Model scale. */
    float scale;
} ChrDef;

/**
 * View of a flag prop's data giving the team the flag belongs to.
 * @behavior Reached through the flag prop's type data and only read by updateTeamFlags.
 */
typedef struct {
    /** Start of the flag data. */
    unsigned char pad0[16];
    /** Team number that owns the flag. */
    int homeTeam;
} ChrFlag;

/**
 * Current and previous line segment of a moving floor, used to carry characters along it.
 * @behavior Reached through the floor prop's type data; chrAddFloorMoveToPos reads it for floor prop id 310.
 */
typedef struct {
    /** Data before the two pointers. */
    u8 pad0[16];
    /** Two xyz end points of the segment as they are now; x and z are used. */
    float *now;
    /** The same end points at the previous position. */
    float *prev;
} FloorMotion;

/**
 * Vertex data of one geometry set of a model part, as used by the bone fitting, bounds and hit test code.
 * @behavior Embedded in ModelPart; the arrays belong to the loaded model and are read only.
 */
typedef struct {
    /**
     * Strip descriptors of 4 words each; word 0 holds the vertex count (low 15 bits), last-strip flag (bit 15) and
     * winding (bit 16).
     */
    int *strips;
    /** Vertex positions, 3 floats each. */
    float *verts;
    /** Two words between the positions and the vertex bytes, reached through other views of the part. */
    int pad8[2];
    /** 4 bytes per vertex; the first selects the matrix: 0 parent part, 1 child part, 2 this part. */
    unsigned char *flags;
} ModelVerts;

/**
 * 80-byte model part record with its geometry, as read by the bounds code and the character hit tests.
 * @behavior The records precede the model header in loaded model data and are read only. ob.c views the same record as
 * ObPart.
 */
typedef struct {
    /**
     * 0 means all vertices use this part's matrix and bounds it from its own bone to the next type 0 part; 1 to 3 join
     * the parent and child bones and pick a matrix per vertex.
     */
    signed char type;
    /** Matrix index of the part. */
    signed char mtxidx;
    /** Parent part index, or negative. */
    signed char parent;
    /** Child part index, or negative. */
    signed char child;
    /** Next sibling part index, or negative. */
    signed char next;
    /** Not accessed. */
    unsigned char pad5;
    /** Number of records in lights. */
    signed char numlights;
    /** Number of extra points transformed with the second geometry set. */
    unsigned char numpoints;
    /** List of vertex ranges ended by a negative end value, or null. */
    void *geom;
    /** Vertex range list of the second geometry set, or null. */
    void *geom2;
    /** Array of light records. */
    void *lights;
    /** Vertex data of the part. */
    ModelVerts sub;
    /** Remainder of the 80 bytes. */
    unsigned char pad28[40];
} ModelPart;

#endif
