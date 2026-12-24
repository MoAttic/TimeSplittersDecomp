#ifndef CHALLENGE_LAYOUT_H
#define CHALLENGE_LAYOUT_H

/**
 * Challenge code's view of the current game setup block: challenge number, game type, result flags and warning state.
 * @behavior Declared for the curgameparms global in challenge_globals.h. The block is set up by the menus and game
 * code; challenge.c reads the selection and writes the result and warning bits.
 * @note Other modules view the same block through their own structs. The word at challengeflags is the one game.c calls
 * timeWarned and clears on restart.
 */
typedef struct {
	/** Not accessed through this view; keeps challengenum at byte 68. */
	int head[17];
	/** Index of the selected challenge (0 to 26) into challengedefs and the saved challenge records. */
	int challengenum;
	/**
	 * Words at byte 72. [0] is the game type, [1] is not used here, and [2] holds game flags, where challengeTick sets
	 * 0x10000000 for passed and 0x20000000 for failed.
	 */
	int fields48[3];
	/** Bit 1 (value 2) records that the time running out message was shown. */
	unsigned int challengeflags;
} GameParms;

/**
 * Saved result of one challenge in a player's stats: completion count and best score.
 * @behavior Part of the player stats block returned by statsGetPlayer; game.c updates it when a challenge is passed and
 * challengeIsBestScore reads it.
 */
typedef struct {
    /** Number of times the challenge was passed. Zero means score holds no best value yet. */
    int played;
    /**
     * Best score, in the unit given by the score condition of the challenge (frames, kills, 16.16 fixed values or a
     * plain count).
     */
    int score;
} ChallengeRecord;

/**
 * View of a player's stats block that reaches the table of saved challenge records.
 * @behavior statsGetPlayer returns a pointer to stats storage owned by the sign on system; this type is only read
 * through it.
 */
typedef struct {
    /** Not accessed through this view; the character and level statistics that precede the records. */
    unsigned char pad00[1400];
    /** One record per challenge, indexed by challenge number. */
    ChallengeRecord scores[27];
} ChallengePlayerScores;

/**
 * View of a character prop as challenge failure checks use it: its character data and health.
 * @behavior Borrowed from the escort array and from the second character's entry in chrinfo. The challenge code does
 * not create or free it.
 */
typedef struct {
    /** Not accessed through this view. */
    unsigned char pad0[352];
    /** Character data of the prop; the pointer at byte 16 of it is the name shown in the died message. */
    unsigned char *data;
    /** Not accessed through this view; keeps health at byte 0x208. */
    unsigned char pad164[164];
    /** Remaining health. Zero or less means the character is dead. */
    float health;
} ChallengeProp;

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
	/**
	 * Character index for types 1 to 6. For type 7, statistic number in the low half and player in the high half. For type
	 * 8, the address of an int function with no arguments.
	 */
	int operand;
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
 * @note Several field names do not match use. Other modules read this record through their own views: difficulty is the
 * game mode, unk0c the game flags, bronze to unk2c the weapon setup, unlockFlag the start pad, unlockMask the start
 * weapon and unk3c a description text.
 */
typedef struct {
	/** String id of the challenge title (a text pointer in the US 1.1 build). */
	int name;
	/** Level number the challenge is played on. */
	int level;
	/** Game mode copied into the game setup. The menu sets the actual difficulty to 1. */
	int difficulty;
	/**
	 * Game flags copied into the setup with bit 0x20 (challenge) added. Bit 0 makes the menu collect the character teams.
	 */
	int unk0c;
	/** Static array of ChallengeCondition entries. */
	void *conditions;
	/** Number of entries in conditions. */
	int numconditions;
	/** Gun preset index, or -1 to use the five gun combo numbers stored in the following words. */
	int bronze;
	/** First of the five gun combo numbers used when bronze is negative. */
	int unk1c;
	/** Second custom gun combo number. */
	int silver;
	/** Third custom gun combo number. */
	int gold;
	/** Fourth custom gun combo number. */
	int par;
	/** Fifth custom gun combo number. */
	int unk2c;
	/**
	 * Static character list of four words per entry (character number, two floats used as damage multipliers, team), ended
	 * by a negative character number.
	 */
	void *chrset;
	/** External reference of the player start pad, or -1 for a random spawn. It is not an unlock flag. */
	int unlockFlag;
	/**
	 * Gun combo number the player starts with, also preloaded and given a HUD icon; 0 for none. It is not an unlock mask.
	 */
	int unlockMask;
	/** String id of the challenge description (a text pointer in the US 1.1 build). */
	int unk3c;
} ChallengeDef;

#endif
