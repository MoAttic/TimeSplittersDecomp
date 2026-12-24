#ifndef CHEATS_LAYOUT_H
#define CHEATS_LAYOUT_H

/**
 * View of the global match setup (curgameparms) exposing the game mode and match flags that decide which cheats a level
 * allows.
 * @behavior Not allocated through this type: it overlays the statically allocated curgameparms that other modules fill
 * in during game setup. cheatsReset reads it when a level starts and writes nothing to it.
 */
typedef struct {
	/** Match setup words ahead of the mode; not read or written through this type. */
	int pad[18];
	/** Game type. 7 is story mode, which allows the story cheats; any other value allows the arcade cheats. */
	int mode;
	/** Difficulty word of the match setup; not read or written through this type. */
	int pad2;
	/** Match flag bits. cheatsReset disallows every cheat when bit 0x20 (challenge) or bit 0x2000 is set. */
	int flags;
} CheatsGameParms;

/**
 * Unlock requirement of one cheat, laid out as an unlock set holding exactly one save data condition.
 * @behavior One static instance per cheat in cheats.c, referenced by the cheatdefs table and passed to unlockedset,
 * which reads it as an UnlockSet (a count followed by four word definitions). Never modified or freed.
 * @invariant cheatId is 1 in every instance, so only one definition follows it.
 * @note The field names do not match what unlockedset does with the words; the F descriptions give the real meaning.
 */
typedef struct {
	/** Number of unlock definitions that follow; all of them must be met. */
	int cheatId;
	/** Definition type. 2 tests a story level best time, 6 tests a challenge score. */
	int nameStr;
	/**
	 * Definition argument. For type 2 the level number in the high halfword and the difficulty index (0 to 2) in the low
	 * halfword; for type 6 the challenge number.
	 */
	int descStr;
	/**
	 * Comparison. 0 requires a nonzero record at or below the threshold, 1 at or above it, 2 any nonzero record (for type
	 * 2, at the given difficulty or a higher one).
	 */
	int unk0c;
	/** Threshold for comparisons 0 and 1; for level times it is in frames and scaled by 5/6 on the EU build. */
	int sortKey;
} cheatsUnlockDef;

#endif
