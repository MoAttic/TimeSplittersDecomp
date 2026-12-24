#ifndef CHALLENGE_LAYOUT_H
#define CHALLENGE_LAYOUT_H

#include "game_layout.h"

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
    /** External reference of the player start pad, or -1 for a random spawn. */
    int startPad;
    /** Gun combo number the player starts with, also preloaded and given a HUD icon; 0 for none. */
    int startGun;
    /** String id of the challenge description (a text pointer in the US 1.1 build). */
    int description;
} ChallengeDef;

#endif
