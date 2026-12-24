#ifndef ENEMY_LAYOUT_H
#define ENEMY_LAYOUT_H

#include "types.h"

/**
 * Game record of a bag drop-off prop, exposing the team that owns it.
 * @behavior Reached through EnemyDropProp. The enemy code compares team to find its own drop point and reads other
 * words of the record by raw offset (36 is its pad).
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad0[16];
    /** Team number that scores at this drop point. */
    int team;
} EnemyDropData;

/**
 * View of a drop-off or bag prop that exposes its game record.
 * @behavior Cast from the prop pointers in dropspawn and bagspawn and from a character's held bag. The prop system owns
 * the prop and its record.
 */
typedef struct {
    /** Not accessed through this type; raw offset 16 (flags) is read for bag props. */
    unsigned char pad0[352];
    /** Game record attached to the prop. */
    EnemyDropData *data;
} EnemyDropProp;

/**
 * View of a prop's flag word as the enemy code updates it.
 * @behavior Points at props owned by the prop system: a character's body and the items in its hands.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad0[16];
    /**
     * Prop flags. Bits 0x1000000 shifted by player number mark the prop visible to that player and are rebuilt every
     * frame; bit 0x20 is restored after line tests and cleared on death.
     */
    unsigned int flags;
} EnemyProp;

/**
 * View of the spawn point that created a character, exposing its live count.
 * @behavior The spawn handler stores the SpawnPoint in the character's group pointer. enemyDeleteNPC decrements the
 * count and clears the pointer.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad0[44];
    /** Number of characters from this spawn point still alive; the alive word of SpawnPoint. */
    int count;
} EnemyGroup;

/**
 * Per-character AI and combat record, 4624 bytes, for both players and computer characters.
 * @behavior chrinfo is an array of these indexed by character number, players first. Character creation and respawn
 * fill it, and enemyTick drives the state machine from behavior. The enemy code reads many words inside the padding
 * arrays by raw offset. Prop pointers in it are owned by the prop system.
 * @note enemyTick passes this record to enemyCheckSpawnfx cast as an Enemy, so the spawnfx access there lands at offset
 * 4516 of this record.
 * @hazard target is an int that holds a prop address. Only the first 30 bytes of stateName are a string; later words of
 * its 52 bytes are separate fields used by raw offset.
 */
typedef struct {
    /** Character number, the index into chrinfo. */
    int idx;
    /** Character type number. */
    short type;
    /** Head number of the character. */
    short head;
    /** 0 human, 1 zombie, 2 TimeSplitter, 3 robot; selects animation and AI paths. */
    int species;
    /** Offset 12 is a toughness bonus applied to health when deciding to seek health. */
    unsigned char padc[8];
    /** Packed character colour, used for radar blips in team games and behind score boxes. */
    u32 colour;
    /** Team number; characters of another team are enemies. */
    int team;
    /** Not accessed by field name. */
    unsigned char pad1c[248 - 28];
    /** Score shown in the last stand box; the enemy code reads it at raw offset 248. */
    int score;
    /** Raw offsets: 260 gun to give, 268 gun type of the left hand. */
    unsigned char padfc[332 - 252];
    /** Prop held in the left hand, or null. */
    EnemyProp *left;
    /** Raw offsets: 336 left-hand fire timer in frames, 376 gun type of the right hand. */
    unsigned char gap150[440 - 336];
    /** Prop held in the right hand, or null when unarmed. */
    EnemyProp *right;
    /** Offset 444 is the right-hand fire timer in frames. */
    unsigned char gap1bc[484 - 444];
    /** Bag prop being carried, or 0. */
    int dropTarget;
    /** Words from offset 488 are the loaded ammunition counts, cleared at level restart. */
    unsigned char pad1e8[620 - 488];
    /** Ammunition by ammo type; on death a random amount of the current gun's type is written here. */
    int slotAmmo[15];
    /**
     * Navigation pad the character is at, or -1. With nextpad and the following arrays it forms the NavRoute passed to
     * findNextPad.
     */
    int curpad;
    /** Destination pad of the current route, or -1. */
    int nextpad;
    /** Room route: 250 link indices used as a stack (NavRoute route). */
    unsigned char pad2b0[1000];
    /** Number of entries left on the room route stack; setting it to 0 forces the route to be recomputed. */
    int padStepsLeft;
    /** Hall route: 250 link indices used as a stack (NavRoute hallroute). */
    unsigned char pad69c[1000];
    /** Number of entries left on the hall route stack. */
    int padRetries;
    /** Offset 2696 is the ambush or trigger pad; 2700 is the dot-product limit of the view cone. */
    unsigned char pada88[8];
    /**
     * Bits: 1 no progress made, 2 wants to fire, 4 start a new burst, 8 may play the taunt animation, 0x10 created from
     * spawn data, 0x20 reacts to nearby gunfire, 0x40 going for a bag, 0x80 going to a drop point, 0x100 spawn option,
     * 0x200 moved along pads without collision, 0x400 no random crouch, 0x800 put to sleep by the overseer, 0x1000
     * triggered, 0x2000 killed by a fall, 0x4000 target visibility refreshed, 0x8000 spawn option that suppresses some
     * attack choices.
     */
    unsigned int stateFlags;
    /**
     * Movement and animation bits: 1 move, 2 sidestep set, 4 crouch, 8 stand, 0x10 weapon raised, 0x20 dying, 0x40 slow
     * down, 0x80 move backwards, 0x100 one-shot animation running, 0x200 restore previous flags when the animation
     * ends, 0x400 patrol, 0x800 move mode 2048, 0x1000 falling.
     */
    int animFlags;
    /** animFlags of the previous animation update, used to choose blend times and to restore after a one-shot. */
    int previousAnimFlags;
    /**
     * AI state, one bit each: 0 inactive, 2 attack, 4 defend, 8 track, 0x10 dying, 0x20 spawn, 0x40 find weapon, 0x80
     * select target, 0x100 find bearings, 0x200 find own pad, 0x400 robot, 0x800 follow, 0x2000 sleep, 0x4000 ambush
     * right, 0x8000 ambush left, 0x10000 patrol, 0x20000 waking, 0x80000 ambush crouch, 0x100000 snipe, 0x200000 ambush
     * wall right, 0x400000 ambush wall left, 0x1000000 window, 0x2000000 pillar alien, 0x4000000 no route.
     */
    int behavior;
    /** State before the last change; a difference from behavior marks a new state for enemyTick. */
    int prevBehavior;
    /** State to enter after sleeping; for some states bit values come from the spawn data. */
    int queuedBehavior;
    /**
     * stateId is the step within the current state (or a patrol path index for spawned characters); stateTime is a
     * counter reset by the pillar alien state.
     */
    int stateId, stateTime;
    /**
     * Debug name of the current state, copied with a 30-byte limit. Raw offsets 2768 to 2784 lie inside it: 2772 target
     * visible, 2776 watched player index, 2780 angle to target, 2784 angle to move heading.
     */
    char stateName[52];
    /** Address of the prop being fought or sought, or 0. */
    int target;
    /**
     * Raw offsets: 2792 wanted weapon pickup, 2796 to 2804 point being walked to, 2832 slowness factor set from
     * difficulty.
     */
    unsigned char padaec[48];
    /** Model scale of the character, applied to sampled animation translations. */
    float scale;
    /** Raw offsets: 2856 and 2860 movement speeds, 2872 speed limit, 2876 current speed, 2880 turn rate. */
    unsigned char padb1c[48];
    /** Seconds in the current state; advanced by enemyTick (as a float) and zeroed on state changes. */
    int unkb4c;
    /** Offset 2896 is the timer between stuck checks. */
    unsigned char padb50[12];
    /**
     * Float timer advanced by enemyTick and zeroed when a hit redirects the character; an attack step tests whether it
     * is under 0.15 s.
     */
    int unkb5c;
    /** Raw offsets: 2912 target visible timer, 2952 weapon raise timer, 2956 floor height before the move. */
    unsigned char padb60[56];
    /** Aim pitch in degrees; setAnim clears it when a death animation starts. */
    float aimPitch;
    /** Copy of the prop's facing angle in degrees, written after rotation and used for aiming-at tests. */
    float facing;
    /**
     * Raw offsets: 2988 to 2996 position at the last stuck check, 3000 stuck count, 3004 shots left in the burst, 3008
     * to 3016 point shots and line tests start from.
     */
    unsigned char padb9c[44];
    /** The character's own prop. */
    EnemyProp *prop;
    /** Offset 3028 is the index into the patrol path. */
    unsigned char padbd0[8];
    /** Spawn point that created the character, or null. */
    EnemyGroup *group;
    /**
     * Raw offsets: 4504 floor height, 4516 spawn effect, 4520 second effect handle, 4524 suppress the next spawn
     * effect, 4536 and 4540 hit marker and attacker index.
     */
    unsigned char padbdc[4544 - 3036];
    /**
     * Remote mines planted by this character, null when free. gun.c owns the placement; enemyDetonateMines only
     * triggers them.
     */
    char *mines[20];
} EnemyChr;

/**
 * View of a model instance that exposes its animation rig.
 * @behavior Reached from the prop word at offset 32 in one attack step, to pick between two animations. The instance is
 * owned by the object system.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad0[88];
    /** Rig data; the word at its offset 12 selects which of animations 609 and 612 is started. */
    void *rig;
} EnemyInstance;

/**
 * Player record as used by the AI: position, prop, camping state and visible rooms.
 * @behavior players points at the game's player array. The AI reads it every frame and updates only the camping
 * position and timer.
 * @bug camptimer is only ever set to 0 (playerCampingDetection and player respawn) and nothing adds time to it, so
 * every test for a timer above 4 fails and camping is never detected.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad0[140];
    /** World position of the player. */
    float pos[3];
    /** Offset 296 is compared with 4 before showing last-stand messages. */
    unsigned char pad98[384 - 152];
    /** Address of the player's prop. */
    int prop;
    /** Raw offset 612 is tested before retargeting onto this player. */
    unsigned char pad184[868 - 388];
    /** Pad position recorded when the player last moved more than 6 units from it. */
    float camp[3];
    /** Seconds spent camping, meant to make bots avoid the player above 4. */
    float camptimer;
    /** Not accessed through this type. */
    unsigned char pad374[24];
    /** Number of valid entries in rooms. */
    int numrooms;
    /** Room numbers visible to this player, used to set prop visibility bits. */
    int rooms[227];
} EnemyPlayer;

/**
 * Navigation pad record of the loaded level as the AI reads it.
 * @behavior levelpads is allocated and filled by the pad module; the enemy code only reads it. The record is 28 bytes.
 * @note The member named hall is at offset 10, which the pad module calls room. The hall number at offset 8 is what
 * NPad exposes.
 */
typedef struct {
    /**
     * Extern reference and flags, read elsewhere by raw offset (offset 4 bit 2 changes how a character attacks from the
     * pad), and the hall number.
     */
    unsigned char pad0[10];
    /** Room number containing the pad, compared against player room lists and copied to a prop's room. */
    short hall;
    /** World position of the pad. */
    float pos[3];
    /** Facing angle of the pad in degrees. */
    float heading;
} EnemyPad;

/**
 * View of a prop as the AI handles it, both for character bodies and for the objects they target.
 * @behavior chr holds the computer characters' props. Props are created and freed by the prop and character code. Much
 * of the padding is read by raw offset.
 * @hazard The word at chr points to a character record only for class 8 props; other classes attach their own record
 * there.
 */
typedef struct {
    /** Not accessed through this type. */
    int reserved0;
    /** Prop type number; 201 and 202 are last-stand bases. */
    int type;
    /** Offset 8 is the prop class (8 character; 1, 64 and 256 are other target classes); offset 12 is its room. */
    unsigned char pad8[8];
    /**
     * Prop flags. Bits 0x1000000 shifted by player number mean visible to that player; bit 0x20 is cleared around the
     * character's own line test; bit 1 marks an available pickup.
     */
    unsigned int flags10;
    /** Offset 32 is the model instance. */
    unsigned char pad14[28];
    /** World position. */
    float pos[3];
    /** Offset 76 is the body yaw in degrees. */
    unsigned char pad3c[20];
    /** Facing yaw in degrees used by the in-front and side tests (the raw offset 80 elsewhere). */
    float yawMin;
    /** Raw offsets include 84 the turn-target yaw and 188 an attached object. */
    unsigned char pad54[352 - 84];
    /** Attached record; the character record for a character prop. */
    EnemyChr *chr;
    /** Raw offsets include 508 to 516 an aim offset and 520 health, 1.0 when full. */
    unsigned char pad164[4516 - 356];
    /**
     * Active spawn effect or null. It is only accessed through a character record cast to Enemy, so it is offset 4516
     * of EnemyChr.
     */
    int *spawnfx;
} Enemy;

/**
 * Script-driven spawner entry of a level setup, with its limits and run-time counters.
 * @behavior Part of the level setup data. enemyRestart clears the run-time counters and the started bit, and the
 * default spawn handler creates characters from it.
 * @bug enemyCreateNPC returns -1 when no character slot is free, but the handler tests only for non-zero, so it then
 * writes chrinfo[-1].group and counts a character that does not exist.
 */
typedef struct {
    /**
     * create holds the creation flags tested with lvCheckCreateFlags; id the setup character index; combo the gun combo
     * index or -1; flags the start behaviour; trigger the trigger pad extern reference; paddata the spawn pad selector;
     * limits the concurrent limit in the low half and a start mode in the high half; total the total to spawn in the
     * low half and a pad reference in the high half.
     */
    int create, id, combo, flags, trigger, paddata, limits, total;
    /** Seconds between spawns. */
    float delay;
    /**
     * active holds bit 1 started, bit 2 wait for a player at the trigger pad, bit 4 wait for a bag carrier; count is
     * the number spawned so far; alive the number still alive.
     */
    int active, count, alive;
    /** Seconds until the next spawn. */
    float timer;
} SpawnPoint;

/**
 * Level setup record of one scripted patrol-mode character.
 * @behavior Element of SpawnSetup chars, read at level setup and when such a character respawns. Level data owns it.
 */
typedef struct {
    /**
     * info[0] start pad extern reference, [1] ambush or trigger pad extern reference, [2] creation flags with the setup
     * character index in the low 4 bits, [3] start behaviour (bit 0x40000 enters it without sleeping), [4] gun combo
     * index or -1. path is the patrol path index; respawn also tests its bits 1, 2, 4 and 8 as AI options.
     */
    int info[5], path;
} PatrolInfo;

/**
 * One patrol route: a list of pads walked in order.
 * @behavior Element of SpawnSetup paths, part of the level data. The character's position in the list is kept in its
 * own record.
 */
typedef struct {
    /** Pad extern references; an entry of -1 restarts the path from the first one. */
    int *pads;
    /** Not read by the enemy code, which relies on the sentinel entry. */
    int padCount;
} PatrolPath;

/**
 * AI portion of a level setup: scripted characters, patrol paths, event handlers and spawn points.
 * @behavior Returned by lvGetLevelSetup and held in setup. The level data owns it and all its arrays.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad[10];
    /** Scripted character records, one per patrol-mode character. */
    PatrolInfo *chars;
    /** Number of entries in chars. */
    int charCount;
    /** Patrol paths. */
    PatrolPath *paths;
    /** Not accessed through this type. */
    int pad34;
    /** AI event handler functions; one is called per tick in rotation. */
    void (**handlers)(void);
    /** Number of handlers. */
    int handlerCount;
    /** Spawn points. */
    SpawnPoint *points;
    /** Number of spawn points. */
    int count;
} SpawnSetup;

/**
 * A last-stand base that enemies attack: its nearest pad and its prop.
 * @behavior bases holds up to 10, appended by enemyAddToPropList as type 201 and 202 props are registered.
 * @bug enemyAddToPropList stores before checking the limit, so an eleventh base is written past the end of the array.
 */
typedef struct {
    /** Pad closest to the base. */
    int navPad;
    /** Address of the base prop; its float at offset 532 reaching 1.0 means it is destroyed. */
    int prop;
} EnemyBase;

/* Type name unconfirmed. Each entry holds a pad number and the prop placed on it (see lvLevelSetup). */
/**
 * A registered level pickup or drop point: its pad and its prop.
 * @behavior The bagspawn, dropspawn, healthspawn and weaponspawn arrays are filled by the enemyAddTo*List functions
 * while the level places props, with capacities 6, 20, 25 and 35.
 * @bug The add functions store before checking the limit, so one entry beyond capacity is written past the end of the
 * array.
 */
typedef struct {
    /** Pad the prop was placed on. */
    int navPad;
    /** The placed prop, owned by the prop system. */
    void *prop;
} EnemySpawn;

/**
 * View of the last reset word of a character record.
 * @behavior enemyRestart casts each chrinfo entry to set the word, which spawn-effect code later reads and clears.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad[4524];
    /**
     * Set to 1 at level restart; while set, the next respawn skips its spawn effect in one of the game modes' paths,
     * then the word is cleared.
     */
    int enabled;
} ResetChr;

/**
 * View of the game parameters exposing the bot count, character choices and game type.
 * @behavior Cast from curgameparms during preload and setup; read only.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad0[2];
    /** Number of computer characters to preload. */
    int numchars;
    /** Not accessed through this type. */
    unsigned char pad0c[9];
    /**
     * Character type per slot, indexed by character number (players first). The bytes overlap the teams array of
     * GameGameParms.
     */
    unsigned char chrs[51];
    /** Not read through this type; the code reads word 18 of curgameparms instead. */
    int gametype;
} EpGameParms;

/**
 * Three-component float vector used for directions and movement steps.
 * @behavior Used for animation movement deltas and as the rotated forward and side vectors of facing tests. Value type.
 */
typedef struct {
    /** The x, y and z components. */
    float x, y, z;
} EnemyVec;

/**
 * View of the current player that exposes its view matrix for debug line drawing.
 * @behavior Reached through currentplayer by drawLine; nothing is drawn when the pointer is null. Raw offset 132 of the
 * same record supplies the movement radius.
 */
typedef struct {
    /** Not accessed through this type. */
    char pad[1764];
    /** View matrix of the player, owned by the camera code. */
    float *matrix;
} LinePlayer;

/**
 * View of one 400-byte gun definition with the fields the AI needs.
 * @behavior guns is indexed by gun type. The gun module owns the table; the AI only reads it.
 */
typedef struct {
    /** Not accessed through this type. */
    int pad0[4];
    /** Ammunition type, index into a character's slotAmmo. */
    int slot;
    /** Not accessed through this type. */
    int pad14;
    /** Ammunition capacity; a dead character leaves a random share of 30 percent of it, plus 5. */
    int maxammo;
    /**
     * Bit 1 allows the attack step used with an empty left hand, bit 2 selects the alternative animation set, bit 8
     * permits attack step 6.
     */
    int flags;
    /** Not accessed through this type. */
    unsigned char pad20[28];
    /** Frames between shots. */
    int interval;
    /** Not accessed through this type; fixes the 400-byte stride. */
    unsigned char pad40[336];
} DieGun;

/**
 * Route request and result for pad-to-pad navigation, as a pair of link stacks.
 * @behavior enemyPreCalcEnemyRoutes builds one on the stack; findNextPad is also given the address of a character's
 * curpad, which has this layout. The route is computed only when both counts are 0.
 */
typedef struct {
    /** Current pad, or -1. */
    int from;
    /** Destination pad; negative or equal to from means no route is needed. */
    int to;
    /** Link indices of the route within the current hall; the last valid entry is the next step. */
    int route[250];
    /** Number of entries in route. */
    int numroute;
    /** Link indices that cross between halls. */
    int hallroute[250];
    /** Number of entries in hallroute. */
    int numhall;
} NavRoute;

/**
 * A 20-byte link between two navigation pads.
 * @behavior levellinks is allocated and built by the pad module; findNextPad only reads the endpoints.
 */
typedef struct {
    /** Link flags; not read by the enemy code. */
    int flags;
    /** One end pad. */
    int from;
    /** Other end pad. */
    int to;
    /** Not read through this type; unused word of the pad module's link record. */
    int a;
    /** Not read through this type; holds the float link cost of the pad module's record. */
    int b;
} NLink;

/* A pad seen with the short at 8, the hall that the route code compares. */
/**
 * View of a navigation pad that exposes its hall number.
 * @behavior findNextPad casts levelpads to it to decide whether a route must cross halls. 28 bytes, matching the pad
 * record.
 */
typedef struct {
    /** Extern reference and flags; not accessed through this type. */
    unsigned char p0[8];
    /** Hall number of the pad. */
    short hall;
    /** Room, position and heading; not accessed through this type. */
    unsigned char pa[18];
} NPad;

/**
 * View of the game parameters that exposes the difficulty of each character.
 * @behavior Cast from curgameparms and indexed by character number to choose reaction delays and burst length; read
 * only.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad[49];
    /**
     * Difficulty 0 (slowest) to 4 per character; 0 also halves the burst length. Overlaps the values array of
     * GameGameParms.
     */
    unsigned char difficulty[21];
} ReactParms;

/**
 * Engagement distances and burst length of one gun type.
 * @behavior firerange is a static table of 30 entries indexed by gun type and only read.
 */
typedef struct {
    /** nearDist is the distance under which the attacker backs off; farDist the distance beyond which it closes in. */
    float nearDist, farDist;
    /** Shots per burst. */
    int rate;
} AttackRange;

/**
 * View of a targeted prop: its class and attached record.
 * @behavior Cast from a character's target to decide which pad to walk to and when to drop the target. The prop system
 * owns it.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad0[8];
    /** Prop class: 8 character, 64 pickup or bag item, 1 base or object, 256 another target class. */
    int type;
    /** Not accessed through this type. */
    unsigned char padc[340];
    /**
     * Attached record. It is a character record only for class 8; for other classes it is read as words (9 or 25 give
     * its pad, offset 68 its state).
     */
    EnemyChr *data;
} EnemyTarget;

/**
 * Per-pad list of the preferred weapon pickups for bots standing there.
 * @behavior levelpadsextra is allocated by the pad module; enemyPreCalcEnemyRoutes fills one 28-byte record per pad and
 * selectWeaponPad reads it.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad0[8];
    /** Up to five weapon pickup props ordered from least to most preferred by rank and route cost; null when unused. */
    Enemy *slot[5];
} PadExtra;

/**
 * DMA source-chain tag written by the debug line renderer.
 * @behavior drawLine writes at gfxtag and advances it. The referenced packet comes from memdbAlloc.
 */
typedef struct {
    /** Quadword count of the packet. */
    unsigned short qwc;
    /** Not written. */
    unsigned char pad, id;
    /** Address of the packet. */
    void *addr;
    /** Not written; completes the 16-byte tag. */
    int spare[2];
} LineTag;

/**
 * One batch of attackers inside a last-stand phase.
 * @behavior Static level tables read by the last-stand handler; never written.
 */
typedef struct {
    /**
     * count is the number of characters to create; group the spawn group to pick them from; base the index of the base
     * they attack on levels with bases.
     */
    int count, group, base;
    /** spacing is the delay in seconds between characters of the batch; delay the delay after the batch. */
    float spacing, delay;
} StandAttack;

/**
 * One wave of a last-stand level: its opening delay, batches, repeat count and par time.
 * @behavior The phase tables are static data chosen per level at setup and indexed by curphase.
 */
typedef struct {
    /** Seconds before the phase starts. */
    float delay;
    /** Number of times the batches are repeated. */
    int loops;
    /** Batches in order. */
    StandAttack attacks[10];
    /** Number of valid batches. */
    int count;
    /** Par time in seconds for the completion bonus when the level has no bases. */
    float time;
} StandPhase;

/**
 * Sniper spawning settings of a last-stand level.
 * @behavior Static per-level record pointed to by snipergrp; the handler creates one sniper at random intervals.
 */
typedef struct {
    /** Spawn group of the snipers; negative disables them. */
    int group;
    /** min and max bound the random interval in seconds between snipers. */
    float min, max;
} StandSnipers;

/**
 * Level setup entry describing one character that the last-stand handler may spawn.
 * @behavior lvGetRandomLastStandNPC returns one from the level data for a spawn group. The handler only reads it.
 * @hazard The sniper path indexes the gun combo list with item without the -1 check that the wave path makes.
 */
typedef struct {
    /**
     * padnum is the spawn pad extern reference; unused is not accessed; type the setup character index; flags the start
     * behaviour (0x40000 is added); item the gun combo index, -1 for none.
     */
    int padnum, unused, type, flags, item;
} StandNPC;

#endif
