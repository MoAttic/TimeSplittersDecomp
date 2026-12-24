#ifndef UNLOCK_LAYOUT_H
#define UNLOCK_LAYOUT_H

#include "challenge_layout.h"

/**
 * The saved stats block of a profile, giving story best times per level and the challenge scores.
 * @behavior The pointer returned by statsGet cast to this type by the unlock tests; only read. A challenge score of 0
 * means not completed, as does a level time of 0.
 */
typedef StatusStats SaveData;

/**
 * One unlock rule: what kind of progress is tested and with which values.
 * @behavior Static data in unlock.c, evaluated by unlockedEx. A nonzero type is also satisfied by the unlock all cheat.
 */
typedef struct {
	/**
	 * 0 never met, 1 always met, 2 level time, 3 to 5 story levels 0 to 2, 3 to 5 or 6 to 8 all completed, 6 challenge
	 * score.
	 */
	int type;
	/** Type 2: level number in the high half and difficulty in the low half. Type 6: challenge number. */
	int param0;
	/**
	 * Comparison for types 2 and 6: 0 score at most param2, 1 at least param2, 2 any completion (type 2: at that
	 * difficulty or higher).
	 */
	int param1;
	/** Time or score limit. */
	int param2;
} UnlockDef;

/**
 * A counted list of unlock rules that must all be met.
 * @behavior Tested by unlockedset.
 */
typedef struct {
	/** Number of rules. */
	int numdefs;
	/** The rules; declared with one element and followed by the others. */
	UnlockDef defs[1];
} UnlockSet;

#ifdef VERSION_US_1_1
typedef int StoryLevel;
#endif
#if !(defined(VERSION_US_1_1))
typedef short StoryLevel;
#endif
#ifdef VERSION_US_1_1
/**
 * One story mission as the unlock test reads the story table, mainly for its level number.
 * @behavior Elements of the static storydata table, which the front end reads as StoryEntry. The member set differs
 * between the US 1.1 build and the others.
 */
typedef struct {
	/** US 1.1 only: title of the mission; not read by the unlock code. */
	char *name;
	/** Level number of the mission. */
	StoryLevel lvl;
	/** US 1.1 only: not read by the unlock code; the front end reads these bytes as two character numbers. */
	int score;
} UnlockStoryEntry;
#endif
#if !(defined(VERSION_US_1_1))
/**
 * One story mission as the unlock test reads the story table, mainly for its level number.
 * @behavior Elements of the static storydata table, which the front end reads as StoryEntry. The member set differs
 * between the US 1.1 build and the others.
 */
typedef struct {
	/** Other builds: title string id; not read by the unlock code. */
	short name_id;
	/** Level number of the mission. */
	StoryLevel lvl;
	/** Other builds: not read by the unlock code; the front end reads these bytes as two character numbers. */
	int attempts;
} UnlockStoryEntry;
#endif

#endif
