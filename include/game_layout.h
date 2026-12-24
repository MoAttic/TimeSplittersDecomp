#ifndef GAME_LAYOUT_H
#define GAME_LAYOUT_H

#include "types.h"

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
    /** active: One flag per team 1 to 5, set by gameRestart. pad69: Alignment before total. */
    u8 active[5], pad69[3];
    /** Sum of values over the bots. */
    int total;
} GameGameParms;

/**
 * Sorted ranking entry read for its team or character id.
 * @behavior gameranksteam and gamerankschr point to entries that bubbleSort orders each tick; gameGetRankTeam and
 * gameGetRankChr search them.
 * @hazard The ranktable arrays are filled with 8-byte score and id pairs, not with this 16-byte type; code MUST NOT
 * index them through it.
 */
typedef struct {
    /** Score of the team or character, written through GlRank. */
    int pad0;
    /** Team number or character index. */
    int id;
    /** Not accessed. */
    u8 pad8[8];
} RankEntry;

/**
 * Description of the area of one Last Stand level.
 * @behavior Five static lsdesc records found by getLastStandInfo; gmLastStandTick views the rest as floats.
 */
typedef struct {
    /** Level number. */
    int id;
    /** Area centre x and z, radius and the seconds allowed outside (LsInfo floats). */
    u8 pad4[16];
} LastStandInfo;

/**
 * Game mode view of one 4624-byte character record.
 * @behavior chrinfo holds the humans and then the bots of the match; the records belong to the chr module.
 */
typedef struct {
    /** Not accessed through this type. */
    u8 pad0[16];
    /** Character name used in announcements. */
    char *name;
    /** Not accessed by name; the team number at offset 24 is read by raw offset. */
    u8 pad14[228];
    /**
     * Despite the name, the score word: bag tag adds hold time to it, and story mode completes when any is positive.
     */
    int alive;
    /** Not accessed through this type. */
    u8 padfc[232];
    /** Prop of the carried bag (dropTarget); nonzero for the holder. */
    int hasBag;
    /** Not accessed through this type. */
    u8 pad1e8[4136];
} ChrInfo;

/**
 * Data block of the escorted character as the escort mode reads it.
 * @behavior Reached through EscortObject.data; owned by the chr system.
 */
typedef struct {
    /** Not accessed. */
    u8 pad0[248];
    /** The character's score word; set to 1 on arrival so that its team scores. */
    int state;
    /** Not accessed. */
    u8 padfc[680 - 252];
    /** Pad compared with the level's escort destination. */
    int destpad;
} EscortData;

/**
 * Escort mode view of the escorted character's prop.
 * @behavior escort[0] points to the prop; read only by the game module.
 */
typedef struct {
    /** Not accessed. */
    u8 pad0[8];
    /** Prop type; 8 is a character. */
    int mode;
    /** Not accessed. */
    u8 padc[340];
    /** Character data block. */
    EscortData *data;
} EscortObject;

/**
 * One prop record of a level setup, with the fields that mode setup reads.
 * @behavior Level data returned by lvGetLevelSetup; knockoutSetup and gmEscortSetup scan it and use records passing
 * lvCheckCreateFlags.
 */
typedef struct {
    /** Creation flags tested by lvCheckCreateFlags. */
    int flags;
    /** Prop number; the first knockout record gives the bag prop. */
    int propnum;
    /** Record type: 1 knockout bag position, 16 escort destination. */
    int type;
    /** Not accessed through this type. */
    u8 padc[12];
    /** External pad reference of the escort destination. */
    int extref;
    /** Not accessed through this type. */
    u8 pad1c[16];
    /** Pad index of a knockout bag position. */
    int kobagPos;
} LvSetupProp;

/**
 * Level setup header giving the prop record list.
 * @behavior Level data owned by the lv module; read only here.
 */
typedef struct {
    /** Not accessed through this type. */
    u8 pad0[16];
    /** Array of numprops records. */
    LvSetupProp *props;
    /** Number of records. */
    int numprops;
} LvSetup;

/**
 * One 16-byte character entry of a challenge definition.
 * @behavior Static data reached through RankChallenge.characters.
 */
typedef struct {
    /** Character number; negative ends the list. */
    int id;
    /** Not read through this type. */
    unsigned char pad04[12];
} RankChallengeChr;

/**
 * View of a challenge definition giving its character list.
 * @behavior Static entry returned by challengeGetSetup; gameModeDisplayRank checks whether a second entry exists.
 */
typedef struct {
    /** Not accessed through this type. */
    unsigned char pad00[48];
    /** Character list of the challenge. */
    RankChallengeChr *characters;
} RankChallenge;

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
    /** First 85 words of the story lifetime record; word 0 counts matches. */
    int story[85];
    /** Word 85 of that record (its wins field), counting completed story levels. */
    int completed;
    /** Rest of the story lifetime record. */
    int pad[13];
    /** Arcade lifetime record of 99 words; word 0 counts matches. */
    int arcade[99];
    /** Challenge lifetime record of 99 words; word 0 counts matches. */
    int challenge[99];
} StatusStats;

/**
 * Character data view giving the character number.
 * @behavior Reached from a player's prop; read when counting character use.
 */
typedef struct {
    /** Not accessed. */
    int pad;
    /** Character number; counted only below 80. */
    short id;
} StatusChar;

/**
 * Prop view giving the character data pointer.
 * @behavior A player's prop, owned by the prop system.
 */
typedef struct {
    /** Not accessed. */
    u8 pad[352];
    /** Character data block (Prop.door). */
    StatusChar *chr;
} StatusProp;

/**
 * Player record view used when recording results.
 * @behavior Overlays the players array; one 1820-byte element per player.
 */
typedef struct {
    /** Not accessed. */
    u8 pad[296];
    /** Player state; 4 is dead and earns no best time. */
    int state;
    /** Not accessed. */
    u8 gap[84];
    /** The player's prop. */
    StatusProp *prop;
    /** Not accessed; completes the stride. */
    u8 tail[1432];
} StatusPlayer;

/**
 * Level pad record view giving its reference and position.
 * @behavior Entries of levelpads, indexed by pad number; owned by the pad module.
 */
typedef struct {
    /** External pad reference used when creating a bag. */
    int extref;
    /** Not accessed. */
    int pad4[2];
    /** World position of the pad. */
    float pos[3];
    /** Not accessed. */
    int pad18;
} BagPad;

/**
 * Data block of a bag prop.
 * @behavior Reached through BagProp.data; owned by the prop system and read by the knockout tick to avoid occupied
 * pads.
 */
typedef struct {
    /** Not accessed through this type. */
    u8 pad0[20];
    /** Offset added to the pad height when the bag is placed. */
    float height;
    /** Not accessed through this type. */
    u8 pad18[12];
    /** Pad the bag was placed on. */
    int padnum;
    /** Not accessed through this type. */
    u8 pad28[24];
    /** Pad occupied when state is 2. */
    int dest;
    /** 1 means padnum is occupied, 2 means dest is. */
    int state;
} BagData;

/**
 * Game mode view of a bag pickup prop.
 * @behavior Created by propNewPickupOnPadExtref, or reused from bagspawn once collected.
 */
typedef struct {
    /** Not accessed. */
    u8 pad0[16];
    /** Prop.flags10; bit 0 set while the bag is out, and set again on respawn. */
    int flags;
    /** Not accessed. */
    u8 pad14[28];
    /** World position. */
    float pos[3];
    /** Not accessed. */
    u8 pad3c[292];
    /** Bag data block. */
    BagData *data;
} BagProp;

/**
 * Character data view holding the Last Stand out of area deadline.
 * @behavior Reached through a player's prop; written by gmLastStandTick.
 */
typedef struct {
    /** Not accessed. */
    u8 pad0[252];
    /** Game frame at which a player outside the area dies; 0 while inside. */
    int deadline;
} LsData;

/**
 * Prop view used to test a player against the Last Stand area.
 * @behavior A player's prop; passed to propKill when the deadline passes.
 */
typedef struct {
    /** Not accessed. */
    u8 pad0[48];
    /** World position; x and z are tested. */
    float pos[3];
    /** Not accessed. */
    u8 pad3c[292];
    /** Character data block. */
    LsData *data;
} LsProp;

/**
 * Player record view used by Last Stand.
 * @behavior Element type of the players array in the game module, 1820 bytes each.
 */
typedef struct {
    /** Not accessed. */
    u8 pad0[296];
    /** Player state; 4 is dead. */
    int state;
    /** Not accessed. */
    u8 pad12c[84];
    /** The player's prop. */
    LsProp *prop;
    /** Not accessed; completes the stride. */
    u8 pad184[1432];
} LsPlayer;

/**
 * Front end state view used to close the menus when a level ends.
 * @behavior gameTick selects each player with frontSet and clears two fields through the front pointer.
 */
typedef struct {
    /** Not accessed. */
    unsigned char pad00[12];
    /** Front end input flags, cleared. */
    unsigned int flags;
    /** Not accessed through this type. */
    int repeatTimer;
    /** Open menu page count, set to 0 to close all. */
    int numPages;
} GameTickFront;

/**
 * Opaque player record used to pass a player to playerMessage.
 * @behavior The players array is cast to it for its 1820-byte stride; the game module reads nothing inside.
 */
typedef struct {
    /** Player record storage. */
    unsigned char bytes[1820];
} BagTagPlayer;

#endif
