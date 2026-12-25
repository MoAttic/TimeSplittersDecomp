#ifndef CHALLENGE_LAYOUT_H
#define CHALLENGE_LAYOUT_H

#include "types.h"
#include "prop_layout.h"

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

/** The current game parameters, of which challenge.c reads challenge and gametype and writes flags and timeWarned. */
typedef GameGameParms GameParms;

/** A saved challenge result: wins counts the passes and score is the best one. */
typedef ChallengeStats ChallengeRecord;

/** A player's statistics block, whose challenges table holds the saved challenge records. */
typedef StatusStats ChallengePlayerScores;

/**
 * A character prop as challenge failure checks use it: door points to its character record and scale is its health,
 * zero or less meaning dead.
 */
typedef Prop ChallengeProp;

/**
 * One 16 byte entry of the character list of a challenge.
 * @behavior chrset lists them up to a negative character number. challenge.c and game.c only read chr; prop code reads
 * the two damage factors.
 */
typedef struct {
    /** Character number; a negative value ends the list. */
    int chr;
    /** Factor applied to damage this character takes. */
    float victim;
    /** Factor applied to damage this character deals. */
    float attacker;
    /** Team number of the character. */
    int team;
} ChallengeChr;

/**
 * The argument of a challenge rule, read as a number or as a function according to the rule's quantity type.
 * @behavior ChallengeCondition::operand. challengeTick calls function for type 8 and reads value for types 1 to 7;
 * type 0 reads neither.
 * @hazard Only the quantity type says which member holds; calling function on a number jumps to that address.
 */
typedef union {
	/**
	 * Character index for types 1 to 6. For type 7, statistic number in the low half and player in the high half. Table
	 * entries initialise this member when they give a bare number.
	 */
	int value;
	/** For type 8, the test to call; its return value is the quantity. */
	int (*function)(void);
} ChallengeOperand;

/**
 * One rule of a challenge: a game quantity, a comparison with a constant and what the outcome means.
 * @behavior ChallengeDef.conditions points to a static array of these. challengeTick evaluates every entry each frame;
 * a quantity type outside 0 to 8 or a comparison outside 0 to 4 makes the entry ignored.
 */
typedef struct {
	/**
	 * Bit 0 (1): a true comparison fails the challenge at once, and with type 0 also enables the time warning. Bit 1 (2):
	 * the comparison must hold for success. Bit 2 (4): the comparison decides the result. Bit 3 (8): the quantity is the
	 * challenge score.
	 */
	unsigned short flags;
	/**
	 * Format of the score, read from the score condition: 1 time, 2 kills, 3 16.16 fraction shown as percent, 4 16.16
	 * value shown as an integer, otherwise a plain number.
	 */
	unsigned short scoreType;
	/**
	 * Quantity tested: 0 elapsed frames, 1 character rank, 2 team rank, 3 character health (16.16), 4 kills, 5 losses, 6
	 * team score, 7 player statistic (16.16), 8 result of a function call.
	 */
	int type;
	/** Which character or statistic is tested, or the function that computes the quantity. */
	ChallengeOperand operand;
	/**
	 * Test of quantity against time: 0 less, 1 less or equal, 2 equal, 3 greater, 4 greater or equal. The values 0 and 1
	 * also make a lower score the better one, 3 and 4 a higher one.
	 */
	int compare;
	/** Constant the quantity is compared with. Frames when type is 0; otherwise in the unit of the quantity. */
	int time;
} ChallengeCondition;

/**
 * Static description of one of the 27 challenges: its texts, level, mode, win conditions, weapons, characters and start
 * point.
 * @behavior The challengedefs table holds the entries, returned by challengeGetSetup and challengeGetSetupNum. It is
 * read by the challenge, menu, level setup, player and HUD code and never freed.
 */
typedef struct {
    /** String id of the challenge title (a text pointer in the US 1.1 build). */
    int name;
    /** Level number the challenge is played on. */
    int level;
    /** Game mode copied into the game setup. The menu sets the actual difficulty to 1. */
    int mode;
    /**
     * Game flags copied into the setup with bit 0x20 (challenge) added. Bit 0 makes the menu collect the character teams.
     */
    int gameFlags;
    /** Static array of ChallengeCondition entries. */
    void *conditions;
    /** Number of entries in conditions. */
    int numconditions;
    /** Gun preset index, or -1 to use the five gun combo numbers in guns. */
    int gunPreset;
    /** Custom gun combo numbers used when gunPreset is negative. */
    int guns[5];
    /** Static array of ChallengeChr entries, ended by a negative character number. */
    void *chrset;
    /** External reference of the player start pad, or -1 for a random spawn. It is not an unlock flag. */
    int unlockFlag;
    /**
     * Gun combo number the player starts with, also preloaded and given a HUD icon; 0 for none. It is not an unlock mask.
     */
    int unlockMask;
    /** String id of the challenge description (a text pointer in the US 1.1 build). */
    int description;
} ChallengeDef;

#endif
