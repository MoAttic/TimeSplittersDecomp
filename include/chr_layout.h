#ifndef CHR_LAYOUT_H
#define CHR_LAYOUT_H

#include "types.h"
#include "prop_layout.h"
#include "anim_layout.h"

struct Bullet;
struct SpawnPoint;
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
 * A character's object instance: model, part matrices, lighting state, skeleton, animation slots and draw data.
 * @behavior Owned by the character's prop (Prop.ob) and laid out as ObInst, declaring the matrices as a plain array.
 * The bounds and hit test code reads the model and matrices, chrNew sets mask bits, and respawn resets the positions
 * and root movement of slot a.
 */
typedef struct {
    /** Model header. */
    FpModel *model;
    /** Array of 4 by 4 matrices indexed by part matrix index. */
    float (*mtx)[16];
    /** Per viewport matrix array pointers, placed in scratchpad memory by obInstNew. */
    float (*viewMtx[4])[16];
    /** Per matrix output holding the three light directions in part space. */
    float (*directions)[16];
    /** Two light colours, the bullet light colour and the ambient colour. */
    float *colours;
    /** Lights used by the last lighting update for the two slots, or null. */
    Light *previous[2];
    /** position: Smoothed position of each of the two lights. rgb: Smoothed colour of each of the two lights. */
    float position[2][3], rgb[2][3];
    /** Skeleton slot bound to the instance; idx 1 (female) offsets the death animation. */
    Skeleton *skel;
    /** Bone mapping of the model; boneMatrix[3] is the joint auto aim targets. */
    ObBones *joints;
    /** a: Current animation. b: Animation being blended in. */
    AnimSlot a, b;
    /** blend: Blend duration in seconds. fraction: Blend fraction. weight: Time elapsed in the blend. */
    float blend, fraction, weight;
    /** blendStarted: Set when setAnim starts a blend. blendDone: Set when calMatrices completes one. */
    int blendStarted, blendDone;
    /** Prop that owns the instance. */
    Prop *prop;
    /** Array of prop texture override entries, or null. */
    void *overridePtrs;
    /** dma: Per frame and geometry set, a table of per part DMA lists. data: The same for colour buffers. */
    int **dma[2][2], **data[2][2];
    /** active: Set once the double buffer tables exist. dmaFrame: First index into dma that is drawn from. */
    int active, dmaFrame;
    /** Instance part bits; bits 0xc000 are set for characters. */
    unsigned short mask;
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
 * One hand of an armed character: gun, loaded rounds, model prop, shot timer, muzzle and casing points.
 * @behavior Embedded twice in CnChr, left hand first. Kept up by gunChrUpdate, gunCreatePlayerGun and the reload code
 * and read when the hand fires. chrClearGuns drops the held prop and playerClearGuns empties the loaded ammunition.
 * npcThrowGrenade builds a partial one on the stack.
 * @hazard prop is null or stale when the hand holds no model, so it MUST be checked or known valid before the muzzle
 * flash is touched.
 */
typedef struct {
    /** Gun index into guns, or -1 for no gun. */
    int type;
    /** Rounds loaded, indexed by ammo type. */
    int clip[15];
    /** Owned hand held gun prop, or null. */
    Prop *prop;
    /** Frames since the hand last fired; reset to 0 by a shot. */
    int shotTimer;
    /** World position of the muzzle, set when the hand fires and used as the start of bullets and particles. */
    float muzzle[3];
    /**
     * caseA: World position where a casing appears. caseB: Second point giving the ejection direction. fireCartridges
     * writes them and addCartridge reads them for a remote shooter.
     */
    float caseA[3], caseB[3];
} GunHandState;

/** The hand record as the character code names it. */
typedef GunHandState ChrHand;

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
    /**
     * 0 human, 1 zombie, 2 TimeSplitter, 3 robot, chosen from the head number and game settings. It selects animation
     * and AI paths, and the gun code fires class 2 from a model bone and class 3 from its own model.
     */
    int mode;
    /**
     * Armour from 0 to 1: armour pickups add to it, propDamage drains it before health and propKill clears it. It is also
     * counted with the prop's health when judging how worn a character is; cleared by chrRespawn and at restart, which
     * also passes it to closestpad.
     */
    float toughness;
    /** Character name string. */
    char *name;
    /** Packed team or player colour, used for radar blips in team games and behind score boxes. */
    int colour;
    /** Team number: 5 or 1 under team play, otherwise chrnum plus 1. Characters of another team are enemies. */
    int team;
    /** Bit 0 is set while the invisible cheat is on; the word is cleared by chrRespawn and at restart. */
    int hiddenFlags;
    /** Kill count of this character against each character slot; zeroed by chrNew. */
    short kills[108];
    /** Score used by every game type except type 3, which counts kills; zeroed by chrNew. */
    int score;
    /** Cleared by chrRespawn in game mode 6 and read by no code. */
    int padfc;
    /** Prop credited with the death, or null. */
    Prop *killer;
    /** Selected entry of guncombos; 0 is the empty hand. */
    int combo;
    /**
     * Combo whose guns are currently in the hands. It catches up with combo once the old gun has been put away and is
     * zeroed by chrClearGuns.
     */
    int pendingCombo;
    /** Left hand then right hand. */
    ChrHand hands[2];
    /** Carried bag or flag prop, or null. It disables the left hand, and with game flag 0x800 the right hand too. */
    Prop *bagprop;
    /** Owned flag per gun combo number, 1 when the character carries it. */
    int combos[33];
    /** Reserve ammunition by ammo type, not counting the clips. */
    int slotAmmo[15];
    /**
     * curpad: Navigation pad the character is at, or -1. nextpad: Destination pad of the current route, or -1. With the
     * following arrays they form the NavRoute passed to findNextPad.
     */
    int curpad, nextpad;
    /** Room route link indices used as a stack. */
    int roomRoute[250];
    /** Number of entries left on the room route stack; setting it to 0 forces the route to be recomputed. */
    int padStepsLeft;
    /** Hall route link indices used as a stack. */
    int hallRoute[250];
    /** Number of entries left on the hall route stack. */
    int padRetries;
    /** Ambush or trigger pad. */
    int ambushPad;
    /** Dot-product limit of the view cone used by the in-front test. */
    float viewConeLimit;
    /**
     * AI state flags: 1 no progress made, 2 wants to fire, 4 start a new burst, 8 may play the taunt animation (bit 8
     * also marks a character out of an auto aim view), 0x10 created from spawn data, 0x20 reacts to nearby gunfire,
     * 0x40 going for a bag, 0x80 going to a drop point, 0x100 spawn option, 0x200 moved along pads without collision,
     * 0x400 no random crouch, 0x800 put to sleep by the overseer, 0x1000 triggered, 0x2000 killed by a fall, 0x4000
     * target visibility refreshed, 0x8000 spawn option that suppresses some attack choices. chrClearGuns clears mask 6.
     */
    unsigned int stateFlags;
    /**
     * Movement and animation bits: 1 move, 2 sidestep set, 4 crouch, 8 stand, 0x10 weapon raised, 0x20 dying or dead,
     * 0x40 slow down, 0x80 move backwards, 0x100 one-shot animation running, 0x200 restore previous flags when the
     * animation ends, 0x400 patrol, 0x800 move mode 2048, 0x1000 falling.
     */
    int animFlags;
    /** animFlags of the previous animation update, used to choose blend times and to restore after a one-shot. */
    int previousAnimFlags;
    /**
     * AI state, one bit each: 0 inactive, 2 attack, 4 defend, 8 track, 0x10 dying, 0x20 spawn, 0x40 find weapon, 0x80
     * select target, 0x100 find bearings, 0x200 find own pad, 0x400 robot, 0x800 follow, 0x2000 sleep, 0x4000 ambush
     * right, 0x8000 ambush left, 0x10000 patrol, 0x20000 waking, 0x80000 ambush crouch, 0x100000 snipe, 0x200000 ambush
     * wall right, 0x400000 ambush wall left, 0x1000000 window, 0x2000000 pillar alien, 0x4000000 no route. Records with
     * 0 or bits 0x2010 are not death camera candidates.
     */
    int behavior;
    /** State before the last change; a difference from behavior marks a new state for enemyTick. */
    int prevBehavior;
    /** State to enter after sleeping; for some states bit values come from the spawn data. */
    int queuedBehavior;
    /** Step within the current state, or a patrol path index for spawned characters. */
    int stateId;
    /**
     * Seconds limit of the current state, compared with stateSeconds by the attack and patrol states; the distance to
     * a point in one state. The pillar alien state resets it to 0.
     */
    float stateTime;
    /** Debug name of the current state, copied with a 30-byte limit. */
    char stateName[32];
    /**
     * Read before enemyTick respawns a character: -1 restores the saved ambush setup afterwards. chrRespawn and the
     * spawn code clear it; no store of -1 is found in the sources.
     */
    int restoreOnRespawn;
    /** targetVisible: Nonzero while the target is seen. watchedPlayer: Player with a clear view of this one, or -1. */
    int targetVisible, watchedPlayer;
    /** targetAngle: Angle to the target. moveAngle: Angle to the movement heading. */
    float targetAngle, moveAngle;
    /** target: Address of the prop being fought or sought, or 0. wantedPickup: Weapon pickup being sought. */
    int target, wantedPickup;
    /** Point being walked to. */
    float walkTarget[3];
    /**
     * Seeded with the position by chrRespawn. The gun code uses it as the muzzle position of a shooter that is not
     * visible and as the trace start of its bullets.
     */
    float origin[3];
    /** Point being tested for a move; one attack step parks a facing angle in a component. */
    float testPoint[3];
    /** Slowness factor set from the difficulty. */
    float slowness;
    /** Damage reduction for off screen hits: damage is multiplied by 1 minus this. chrRespawn sets 0.5. */
    float miss;
    /** Model scale copied from the character type, applied to sampled animation translations. */
    float scale;
    /** Not read or written by name or offset in the sources. */
    unsigned char padb1c[12];
    /** runSpeed: First movement speed. walkSpeed: Second movement speed, the threshold for death animation 580. */
    float runSpeed, walkSpeed;
    /** Vertical speed of a player, negative while falling. */
    float fallSpeed;
    /** Amount added to or taken from speed each step while it approaches the wanted value. */
    float acceleration;
    /** speedLimit: Highest speed. speed: Current speed. turnRate: Turn rate. */
    float speedLimit, speed, turnRate;
    /**
     * Squared distance within which a character hears of a fight without a line test; chrRespawn sets 36.
     */
    float informRadiusSq;
    /** chrRespawn stores 6.0 here and no code reads it. */
    float padb48;
    /** stateSeconds: Seconds in the current state. stuckTimer: Timer between stuck checks. */
    float stateSeconds, stuckTimer;
    /** Countdown in seconds that drives a pulsing highlight in chrPropTick. */
    float highlightTimer;
    /** Seconds spent outside the sleeping states, compared with the overseer's back sleep time. */
    float idleTimer;
    /** Seconds since a hit redirected the character; an attack step tests whether it is under 0.15. */
    float hitTimer;
    /**
     * Seconds since the last shot, zeroed by gunFire and advanced for players by gunTick. enemyTick advances it for
     * computer characters and also zeroes it above 1 while the target is lost.
     */
    float shotClock;
    /** Bullet type of the last shot. */
    int shotType;
    /** Shooter position at the last shot. */
    float shotPos[3];
    /** Position of the last type 10 to 13 or 17 to 19 bullet, stored by bulletTick; zeroed once shotClock passes 0.6. */
    float clearedAfterShot[3];
    /** Bullet type bulletTick stores with that position. */
    int bulletType;
    /** Seconds since the last taunt; above 25 the taunt animation may play again. */
    float tauntTimer;
    /** raiseTimer: Weapon raise timer. floorBeforeMove: Floor height before the move. */
    float raiseTimer, floorBeforeMove;
    /** Smoothed exertion from 0 to 1 that speeds up idle animations. */
    float weight;
    /** Extra spread added to the gun's own; chrRespawn sets 0.02. */
    float spread;
    /** aimPitch: Aim pitch in degrees. facing: Heading in degrees. */
    float aimPitch, facing;
    /** Direction of the shot; a player aims in the view direction offset by the crosshair. */
    float aimDir[3];
    /** Position at the last stuck check. */
    float stuckPos[3];
    /** stuckCount: Stuck checks in a row without progress. burstShots: Shots left in the burst. */
    int stuckCount, burstShots;
    /** Point shots and line tests start from. */
    float shotOrigin[3];
    /** Prop of this character. */
    Prop *prop;
    /** headProp: Head prop number, or -1. pathIndex: Index into the patrol path. */
    int headProp, pathIndex;
    /** Spawn point that created the character, or null. */
    struct SpawnPoint *group;
    /** min: Minimum corner of a cube around the model, relative to the prop. max: Maximum corner of the same cube. */
    float min[3], max[3];
    /** Hit shapes indexed by part number. */
    ChrHitShape parts[45];
    /**
     * Set to 1 by chrRespawn and afterwards by the movement code: 1 when the last updating move hit something, else 0.
     */
    int blocked;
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
    /**
     * For a dead player, nonzero once respawn was asked for and the spawn effect started; for a computer character, the
     * death effect step.
     */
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
#ifdef VERSION_US_1_1
    /** Short name string; not read through this type. */
    const char *shortText;
    /** Character name string, copied into the record. */
    const char *text;
#else
    /** Short name text id as read by the front end; not read through this type. */
    short bodyId;
    /** Text id of the character name, copied into the record. */
    short name;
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
    /** Texture coordinates, 16 bytes per vertex; read by the object code. */
    int (*st)[4];
    /** Vertex colours, one word per vertex; read by the object code. */
    int *rgba;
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
    /** Normals of the first geometry set, 12 bytes per vertex, or null. */
    float (*normals)[3];
    /** Vertex data of the second geometry set. */
    ObGeometry secondSet;
    /** Mask of the instance part bits that enable this part in line tests; 0 means always enabled. */
    unsigned int visibilityMask;
    /** Extra points transformed with the second geometry set, numpoints of them. */
    float (*points)[3];
    /** Heap array of collision records, one per chunk, set by obCalcPartBounds; null without chunks. */
    struct ObChunkBounds *bounds;
} ModelPart;

#endif
