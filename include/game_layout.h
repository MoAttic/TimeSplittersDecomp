#ifndef GAME_LAYOUT_H
#define GAME_LAYOUT_H

#include "types.h"
#include "gun_layout.h"
#include "lvsetup_layout.h"
#include "front_layout.h"

/**
 * The 112-byte parameters and running counters of a match.
 * @behavior Front ends build one and pass it to gameDeferedReset, which copies it to deferedgameparms; gameReset copies
 * that, or a demo header, to curgameparms.
 * @note gameRestart clears flag bits 20 and above at each run; they record events of the run.
 * @bug New best story times are flagged with 0x40000000 shifted by the player index, so players 2 and 3 (counted from
 * 0) set no bit.
 */
typedef struct {
    /**
     * players: Number of human players. local: Number of local players. bots: Number of bots. numteams: Number of
     * entries used in teams.
     */
    int players, local, bots, numteams;
    /**
     * teams: Team numbers from 1; bytes past the list overlay the front end participant arrays. values: Per participant
     * bot skill, indexed from players onwards.
     */
    u8 teams[33], values[15];
    /** Level number. */
    int levelnum;
    /** Challenge number. */
    int challenge;
    /** 0 none, 1 bag tag, 2 capture the flag, 3 deathmatch, 4 escort, 5 knockout, 6 last stand, 7 story. */
    int gametype;
    /** Difficulty, indexes the best time arrays. */
    int difficulty;
    /**
     * 1 teams, 0x20 challenge, 0x2000 demo, 0x4000 timed, 0x8000 kill limit, 0x10000000 succeeded, 0x20000000 match
     * over, higher bits announcements and records.
     */
    int flags;
    /** Time warnings given: bit 0 one minute, bits 1 to 10 the last ten seconds. */
    int timeWarned;
    /** Game ticks remaining; counted down during play. */
    int timeLimit;
    /** Kill score that ends a deathmatch. */
    int teamScoreLimit;
    /** Team score that ends capture the flag and knockout; 0 for none. */
    int scorelimit;
    /** One flag per team 1 to 5, set by gameRestart. */
    u8 active[5];
    /** Sum of values over the bots. */
    int total;
} GameGameParms;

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

/** The game modes' name of a 4624 byte character record; score is at byte 248 and flags holds the carried bag. */
typedef GunChr ChrInfo;

/** The escorted character's record; curPad is compared with the escort destination and score is set on arrival. */
typedef GunChr EscortData;

/** The escorted character's prop, whose type is 8 and whose door member points to its EscortData. */
typedef Prop EscortObject;

/** One pickup record of a level setup; type 1 is a knockout bag position and 16 the escort destination. */
typedef LvPreB LvSetupProp;

/** The level setup table, whose b array holds the numb pickup records that mode setup scans. */
typedef LvPreSetup LvSetup;

/**
 * Saved statistics of one level for a profile.
 * @behavior Part of StatusStats; updated by gameStatusUpdated when a match ends without cheats.
 */
typedef struct {
    /** Story runs of the level. */
    int plays;
    /** Total story frames spent on it. */
    unsigned time;
    /**
     * solo: Best single player completion frames per difficulty; 0 for none. coop: Best multi player completion frames
     * per difficulty; 0 for none.
     */
    unsigned solo[3], coop[3];
    /** Matches on the level outside story and challenge. */
    int arcadePlays;
} LevelStats;

/**
 * Saved result of one challenge for a profile.
 * @behavior Part of StatusStats; updated for player 0 after a successful challenge.
 */
typedef struct {
    /** wins: Number of successes. score: Best result from challengeGetScore. */
    int wins, score;
} ChallengeStats;

/**
 * Lifetime statistics of one play category as the game module counts into them.
 * @behavior The 396 byte record that stats.c declares as StatsLifeStats. gameStatusUpdated counts the match and the
 * completed story levels, then passes it to statsAddToLife.
 */
typedef struct {
    /** Match totals; entry 0 counts matches. */
    int totals[16];
    /** Shots per weapon; entry 33 counts the extra weapon. */
    int gunUses[34];
    /** Seconds held per weapon; entry 33 is the extra weapon. */
    float gunTimes[34];
    /** Total of match stat 64. */
    int splitters;
    /** Completed story levels, counted by gameStatusUpdated. */
    int wins;
    /** Total distance travelled. */
    int distance;
    /** One byte per medal, 1 once earned. */
    u8 earned[48];
} GameLifeStats;

/**
 * Statistics block of a player profile as updated at match end.
 * @behavior Returned by statsGetPlayer for each local player; stored in the profile and saved with it.
 */
typedef struct {
    /** Matches finished with each of the 80 characters. */
    int chars[80];
    /** Per level records. */
    LevelStats levels[30];
    /** Per challenge records. */
    ChallengeStats challenges[27];
    /** Story lifetime record. */
    GameLifeStats story;
    /** Arcade lifetime record. */
    GameLifeStats arcade;
    /** Challenge lifetime record. */
    GameLifeStats challenge;
} StatusStats;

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
 * GunChr.
 */
typedef struct {
    /** Character index. */
    int index;
    /** type: Character type. head: Head number. */
    short type, head;
    /** Shooter class. */
    int kind;
    /** Passed to closestpad on respawn. */
    int closestPad;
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

/** A 1820 byte player record; moveState 4 is dead and prop is the player's prop. */
typedef GunPlayer LsPlayer;

/** The front end state of one player; gameTick clears flags and numpages to close the menus. */
typedef FrontDef GameTickFront;

#endif
