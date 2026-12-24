#ifndef GAME_LAYOUT_H
#define GAME_LAYOUT_H

#include "types.h"
#include "challenge_layout.h"
#include "chr_layout.h"
#include "lvsetup_layout.h"
#include "front_layout.h"

/**
 * One 8 byte row of a ranking table: a score and whom it belongs to.
 * @behavior gameLevelTick writes the rows of ranktableteam and ranktablechr, then bubbleSort orders the pointers in
 * gameranksteam and gamerankschr from the highest score down; gameGetRankTeam and gameGetRankChr search them.
 */
typedef struct {
    /** Sort key: the team score or the character score. */
    int score;
    /** Team number in ranktableteam and character index in ranktablechr. */
    int id;
} RankEntry;

/**
 * The play area of one Last Stand level.
 * @behavior Five static lsdesc records found by getLastStandInfo. A player whose horizontal distance from the centre
 * exceeds radius starts a countdown in gmLastStandTick and is killed when it ends.
 */
typedef struct {
    /** Level number that getLastStandInfo matches. */
    int id;
    /** World X of the centre of the area. */
    float x;
    /** Centre on the depth axis, compared with the negated difference of the player position. */
    float z;
    /** Allowed horizontal distance from the centre, in world units. */
    float radius;
    /** Seconds a player may stay outside; 50 frames each in eu and 60 elsewhere. */
    float time;
} LastStandInfo;

/** The game modes' name of a 4624 byte character record; score is at byte 248 and bagprop holds the carried bag. */
typedef CnChr ChrInfo;

/** The escorted character's record; curpad is compared with the escort destination and score is set on arrival. */
typedef CnChr EscortData;

/** The escorted character's prop, whose type is 8 and whose door member points to its EscortData. */
typedef Prop EscortObject;

/** One pickup record of a level setup; type 1 is a knockout bag position and 16 the escort destination. */
typedef LvPreB LvSetupProp;

/** The level setup table, whose b array holds the numb pickup records that mode setup scans. */
typedef LvPreSetup LvSetup;

/**
 * Level pad record giving its reference and position.
 * @behavior Entries of levelpads, indexed by pad number; owned by the pad module, which declares them as Pad.
 */
typedef struct {
    /** External pad reference used when creating a bag. */
    int extref;
    /** Bit 0 marks a slot in use; the other bits mark doorway sides and editor settings. */
    int flags;
    /** Hall the pad belongs to. */
    short hall;
    /** Room at the pad position. */
    short room;
    /** World position of the pad. */
    float pos[3];
    /** Facing direction in degrees. */
    float heading;
} BagPad;

/**
 * A bag's pickup data: curSlot is the pad it was placed on, padnum the pad occupied when state is 2, and yoff its
 * height above the pad.
 */
typedef PickupData BagData;

/** A bag pickup prop; flags10 bit 0 is set while the bag is out and its door member points to its BagData. */
typedef Prop BagProp;

/**
 * The start of a character record as Last Stand reads it, up to the out of area deadline.
 * @behavior Reached through a player's prop; gmLastStandTick writes only deadline. The leading members are those of
 * CnChr.
 */
typedef struct {
    /** Slot number in chrinfo. */
    int chrnum;
    /** type: Character type. head: Head number. */
    short type, head;
    /** Special family of the character. */
    int mode;
    /** Distance limit for picking a pad. */
    float padMinDist;
    /** Character name string. */
    char *name;
    /** colour: Team or player colour. team: Team number. */
    int colour, team;
    int pad;
    /** Kill counts per victim. */
    short kills[108];
    /** Score. */
    int score;
    /** Game frame at which a player outside the area dies; 0 while inside. */
    int deadline;
} LsData;

/** A player's prop as Last Stand tests it against the area; its door member points to its LsData. */
typedef Prop LsProp;

/**
 * A 1820 byte player record as the game modes read it: the movement state and the player's prop.
 * @behavior Element type of the players array, owned by the player module.
 */
typedef struct {
    u8 pad0[296];
    /** Movement state; 4 is dead. */
    int moveState;
    u8 pad12c[84];
    /** The player's prop. */
    LsProp *prop;
    u8 pad184[1432];
} LsPlayer;

/** The front end state of one player; gameTick clears flags and numpages to close the menus. */
typedef FrontDef GameTickFront;

#endif
