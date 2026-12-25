#include "../../include/challenge.h" /* TimeSplitters (USA) v2.00, game/challenge.c. */
#include "../../include/challenge_globals.h"
#include "../../include/boss.h"
#include "../../include/game.h"
#include "../../include/misc.h"
#include "../../include/sound.h"

/**
 * Gets the definition of a challenge by number.
 *
 * @behavior Indexes challengedefs. No side effects.
 * @param idx Challenge number, 0 through 26. It is not checked.
 * @return Its definition.
 */
ChallengeDef *challengeGetSetupNum(int idx) {
	return &challengedefs[idx];
}

/**
 * Gets the definition of the challenge selected in the game parameters.
 *
 * @behavior Indexes challengedefs with curgameparms.challenge. No side effects.
 * @return The definition of that challenge.
 */
ChallengeDef *challengeGetSetup(void) {
	return &challengedefs[curgameparms.challenge];
}

/**
 * Gets the score of the current challenge run.
 *
 * @behavior Reads challengescore. No side effects.
 * @return The raw score.
 */
int challengeGetScore(void) {
	return challengescore;
}

int bgAllGlassBroken(void);
int propAllBallelsBlownUp(void);

#ifdef VERSION_EU
/** Frames in a number of seconds; the PAL build runs 50 frames a second. */
#define CHALLENGE_SECONDS(seconds) ((seconds) * 50)
#else
/** Frames in a number of seconds; the NTSC builds run 60 frames a second. */
#define CHALLENGE_SECONDS(seconds) ((seconds) * 60)
#endif
#ifdef VERSION_US_1_1
/** A challenge text: US 1.1 stores the English string itself, later builds its string table id. */
#define CHALLENGE_TEXT(id, english) ((int)(english))
#else
/** A challenge text: US 1.1 stores the English string itself, later builds its string table id. */
#define CHALLENGE_TEXT(id, english) (id)
#endif

/** Win conditions of challenge 1-A. */
ChallengeCondition c1a_conditions[3] = {
    { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(120) }, { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(120) },
    { 2, 0, 7, 23, 4, 3276800 }
};
/** Win conditions of challenge 1-B. */
ChallengeCondition c1b_conditions[3] = {
    { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(60) }, { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(60) }, { 2, 0, 7, 23, 4, 1966080 }
};
/** Win conditions of challenge 1-C. */
ChallengeCondition c1c_conditions[2] = {
    { 4, 0, 5, 0, 4, 1 }, { 10, 0, 6, 0, 4, 10000 }
};
/** Win conditions of challenge 2-A. */
ChallengeCondition c2a_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(300) }, { 2, 0, 2, 0, 2, 0 }, { 10, 2, 6, 0, 4, 100 }
};
/** Win conditions of challenge 2-B. */
ChallengeCondition c2b_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(420) }, { 2, 0, 2, 0, 2, 0 }, { 10, 2, 6, 0, 4, 100 }
};
/** Win conditions of challenges 2-C, 6-B and 9-B. */
ChallengeCondition c2c_conditions[3] = {
    { 1, 0, 5, 1, 4, 1 }, { 4, 0, 8, { .function = gmEscorteeReachedDest }, 2, 1 }, { 10, 3, 3, 1, 4, 0 }
};
/** Win conditions of challenge 3-A. */
ChallengeCondition c3a_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(300) }, { 2, 0, 2, 0, 2, 0 }, { 10, 1, 6, 0, 4, CHALLENGE_SECONDS(60) }
};
/** Win conditions of challenge 3-B. */
ChallengeCondition c3b_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(330) }, { 2, 0, 2, 0, 2, 0 }, { 10, 0, 6, 0, 4, 15 }
};
/** Win conditions of challenge 3-C. */
ChallengeCondition c3c_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(300) }, { 2, 0, 2, 0, 2, 0 }, { 10, 4, 7, 23, 4, 2621440 }
};
/** Win conditions of challenge 4-A. */
ChallengeCondition c4a_conditions[3] = {
    { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(70) }, { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(70) },
    { 2, 0, 8, { .function = bgAllGlassBroken }, 2, 1 }
};
/** Win conditions of challenge 4-B. */
ChallengeCondition c4b_conditions[3] = {
    { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(180) }, { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(180) },
    { 2, 0, 8, { .function = bgAllGlassBroken }, 2, 1 }
};
/** Win conditions of challenge 4-C. */
ChallengeCondition c4c_conditions[3] = {
    { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(270) }, { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(270) },
    { 2, 0, 8, { .function = bgAllGlassBroken }, 2, 1 }
};
/** Win conditions of challenge 5-A. */
ChallengeCondition c5a_conditions[5] = {
    { 1, 0, 5, 1, 4, 1 }, { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(60) }, { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(60) },
    { 2, 0, 2, 0, 2, 0 }, { 2, 0, 6, 0, 4, 10 }
};
/** Win conditions of challenge 5-B. */
ChallengeCondition c5b_conditions[5] = {
    { 1, 0, 5, 1, 4, 1 }, { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(75) }, { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(75) },
    { 2, 0, 2, 0, 2, 0 }, { 2, 0, 6, 0, 4, 25 }
};
/** Win conditions of challenge 5-C. */
ChallengeCondition c5c_conditions[5] = {
    { 1, 0, 5, 1, 4, 1 }, { 1, 0, 4, 0, 4, 4 }, { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(75) },
    { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(75) }, { 2, 0, 6, 1, 4, 25 }
};
/** Win conditions of challenge 6-A. */
ChallengeCondition c6a_conditions[3] = {
    { 1, 0, 0, 0, 3, CHALLENGE_SECONDS(360) }, { 10, 1, 0, 0, 1, CHALLENGE_SECONDS(360) },
    { 2, 0, 8, { .function = propAllBallelsBlownUp }, 2, 1 }
};
/** Win conditions of challenge 6-C. */
ChallengeCondition c6c_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(300) }, { 1, 0, 6, 1, 3, 5 }, { 10, 0, 6, 1, 0, 5 }
};
/** Win conditions of challenge 7-A. */
ChallengeCondition c7a_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(180) }, { 2, 0, 2, 0, 2, 0 }, { 10, 0, 6, 0, 4, 15 }
};
/** Win conditions of challenge 7-B. */
ChallengeCondition c7b_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(180) }, { 2, 0, 2, 0, 2, 0 }, { 10, 0, 6, 0, 4, 5 }
};
/** Win conditions of challenge 7-C. */
ChallengeCondition c7c_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(180) }, { 2, 0, 2, 0, 2, 0 }, { 10, 2, 6, 0, 4, 45 }
};
/** Win conditions of challenge 8-A. */
ChallengeCondition c8a_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(300) }, { 2, 0, 2, 0, 2, 0 }, { 10, 2, 6, 0, 4, 80 }
};
/** Win conditions of challenge 8-B. */
ChallengeCondition c8b_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(300) }, { 2, 0, 2, 0, 2, 0 }, { 10, 0, 6, 0, 4, 5 }
};
/** Win conditions of challenge 8-C. */
ChallengeCondition c8c_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(300) }, { 2, 0, 2, 0, 2, 0 }, { 10, 1, 6, 0, 4, CHALLENGE_SECONDS(180) }
};
/** Win conditions of challenge 9-A. */
ChallengeCondition c9a_conditions[3] = {
    { 4, 0, 0, 0, 3, CHALLENGE_SECONDS(300) }, { 2, 0, 2, 0, 2, 0 }, { 10, 2, 6, 0, 4, 60 }
};
/** Win conditions of challenge 9-C. */
ChallengeCondition c9c_conditions[2] = {
    { 4, 0, 8, { .function = gmLastStandAllBasesDestroyed }, 2, 1 }, { 10, 0, 6, 0, 4, 25000 }
};
/** Characters of challenges 1-A and 1-B, ended by a negative character number. */
ChallengeChr chrset1a[7] = {
    { 0, 5.0f, 1.0f, 1 }, { 40, 1.0f, 1.0f, 4 }, { 41, 1.0f, 1.0f, 4 }, { 42, 1.0f, 1.0f, 4 }, { 43, 1.0f, 1.0f, 4 },
    { 64, 1.0f, 1.0f, 4 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 1-C, ended by a negative character number. */
ChallengeChr chrset1c[2] = {
    { 0, 1.0f, 1.0f, 0 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 2-A, ended by a negative character number. */
ChallengeChr chrset2a[8] = {
    { 29, 1.0f, 1.0f, 1 }, { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 },
    { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 2-B, ended by a negative character number. */
ChallengeChr chrset2b[11] = {
    { 29, 1.0f, 1.0f, 1 }, { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 },
    { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 }, { 20, 3.0f, 0.005f, 4 },
    { 33, 1.3f, 0.5f, 2 }, { 34, 1.3f, 0.5f, 2 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 2-C, ended by a negative character number. */
ChallengeChr chrset2c[5] = {
    { 29, 1.0f, 1.0f, 1 }, { 20, 0.75f, 1.0f, 1 }, { 63, 1.0f, 0.75f, 2 }, { 28, 1.0f, 0.75f, 2 },
    { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 3-A, ended by a negative character number. */
ChallengeChr chrset3a[12] = {
    { 24, 0.75f, 1.0f, 0 }, { 8, 1.0f, 1.0f, 0 }, { 9, 1.0f, 1.0f, 0 }, { 8, 1.0f, 1.0f, 0 }, { 9, 1.0f, 1.0f, 0 },
    { 8, 1.0f, 1.0f, 0 }, { 9, 1.0f, 1.0f, 0 }, { 8, 1.0f, 1.0f, 0 }, { 9, 1.0f, 1.0f, 0 }, { 8, 1.0f, 1.0f, 0 },
    { 9, 1.0f, 1.0f, 0 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 3-B, ended by a negative character number. */
ChallengeChr chrset3b[6] = {
    { 24, 0.5f, 1.0f, 1 }, { 46, 1.0f, 1.0f, 3 }, { 46, 1.0f, 1.0f, 3 }, { 63, 2.0f, 1.0f, 4 }, { 63, 2.0f, 1.0f, 4 },
    { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 3-C, ended by a negative character number. */
ChallengeChr chrset3c[6] = {
    { 24, 0.5f, 1.0f, 1 }, { 45, 1.0f, 1.0f, 2 }, { 47, 1.0f, 1.0f, 2 }, { 48, 1.0f, 1.0f, 2 }, { 49, 1.0f, 1.0f, 2 },
    { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 4-A, ended by a negative character number. */
ChallengeChr chrset4a[2] = {
    { 2, 1.0f, 1.0f, 0 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 4-B, ended by a negative character number. */
ChallengeChr chrset4b[2] = {
    { 28, 1.0f, 1.0f, 0 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 4-C, ended by a negative character number. */
ChallengeChr chrset4c[2] = {
    { 63, 1.0f, 1.0f, 0 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 5-A, ended by a negative character number. */
ChallengeChr chrset5a[6] = {
    { 11, 0.85f, 1.0f, 1 }, { 21, 0.15f, 1.0f, 1 }, { 62, 1.1f, 1.0f, 2 }, { 62, 1.1f, 1.0f, 2 },
    { 62, 1.1f, 1.0f, 2 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 5-B, ended by a negative character number. */
ChallengeChr chrset5b[6] = {
    { 11, 1.0f, 1.0f, 1 }, { 21, 0.05f, 1.0f, 1 }, { 26, 1.1f, 1.0f, 2 }, { 19, 1.1f, 1.0f, 2 },
    { 19, 1.1f, 1.0f, 2 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 5-C, ended by a negative character number. */
ChallengeChr chrset5c[6] = {
    { 11, 0.1f, 5.0f, 1 }, { 21, 0.05f, 1.25f, 1 }, { 26, 1.1f, 1.0f, 2 }, { 19, 1.1f, 1.0f, 2 },
    { 19, 1.1f, 1.0f, 2 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 6-A, ended by a negative character number. */
ChallengeChr chrset6a[2] = {
    { 50, 1.0f, 1.0f, 0 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 6-B, ended by a negative character number. */
ChallengeChr chrset6b[11] = {
    { 51, 1.0f, 1.5f, 1 }, { 1, 0.4f, 1.0f, 1 }, { 16, 1.0f, 1.0f, 2 }, { 17, 1.0f, 1.0f, 2 }, { 27, 1.0f, 1.0f, 2 },
    { 2, 1.0f, 1.0f, 2 }, { 3, 1.0f, 1.0f, 2 }, { 29, 1.0f, 1.0f, 2 }, { 62, 1.0f, 1.0f, 2 }, { 63, 1.0f, 1.0f, 2 },
    { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 6-C, ended by a negative character number. */
ChallengeChr chrset6c[10] = {
    { 52, 0.4f, 1.0f, 3 }, { 2, 1.0f, 1.0f, 1 }, { 3, 1.0f, 1.0f, 1 }, { 16, 1.0f, 1.0f, 1 }, { 17, 1.0f, 1.0f, 1 },
    { 63, 1.0f, 1.0f, 1 }, { 28, 1.0f, 1.0f, 1 }, { 18, 1.0f, 1.0f, 1 }, { 27, 1.0f, 1.0f, 1 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 7-A, ended by a negative character number. */
ChallengeChr chrset7a[10] = {
    { 22, 1.0f, 1.0f, 1 }, { 11, 1.0f, 1.0f, 1 }, { 10, 1.0f, 1.0f, 1 }, { 35, 1.0f, 1.0f, 2 }, { 37, 1.0f, 1.0f, 2 },
    { 38, 1.0f, 1.0f, 2 }, { 49, 1.0f, 1.0f, 3 }, { 46, 1.0f, 1.0f, 3 }, { 45, 1.0f, 1.0f, 3 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 7-B, ended by a negative character number. */
ChallengeChr chrset7b[10] = {
    { 22, 1.0f, 1.0f, 1 }, { 15, 1.0f, 1.0f, 1 }, { 14, 1.0f, 1.0f, 1 }, { 35, 1.0f, 1.0f, 2 }, { 36, 1.0f, 1.0f, 2 },
    { 38, 1.0f, 1.0f, 2 }, { 49, 1.0f, 1.0f, 3 }, { 46, 1.0f, 1.0f, 3 }, { 47, 1.0f, 1.0f, 3 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 7-C, ended by a negative character number. */
ChallengeChr chrset7c[10] = {
    { 22, 1.0f, 1.0f, 1 }, { 54, 1.0f, 1.0f, 1 }, { 27, 1.0f, 1.0f, 1 }, { 35, 1.0f, 1.0f, 2 }, { 37, 1.0f, 1.0f, 2 },
    { 36, 1.0f, 1.0f, 2 }, { 45, 1.0f, 1.0f, 3 }, { 48, 1.0f, 1.0f, 3 }, { 47, 1.0f, 1.0f, 3 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 8-A, ended by a negative character number. */
ChallengeChr chrset8a[11] = {
    { 23, 1.0f, 1.0f, 1 }, { 35, 1.0f, 1.0f, 1 }, { 9, 1.0f, 1.0f, 1 }, { 5, 1.0f, 1.0f, 1 }, { 7, 1.0f, 1.0f, 1 },
    { 36, 1.0f, 1.0f, 2 }, { 8, 1.0f, 1.0f, 2 }, { 4, 1.0f, 1.0f, 2 }, { 6, 1.0f, 1.0f, 2 }, { 37, 1.0f, 1.0f, 2 },
    { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 8-B, ended by a negative character number. */
ChallengeChr chrset8b[11] = {
    { 23, 1.0f, 1.0f, 1 }, { 1, 1.0f, 1.0f, 1 }, { 53, 1.0f, 1.0f, 1 }, { 58, 1.0f, 1.0f, 1 }, { 17, 1.0f, 1.0f, 1 },
    { 0, 1.0f, 1.0f, 2 }, { 12, 1.0f, 1.0f, 2 }, { 50, 1.0f, 1.0f, 2 }, { 16, 1.0f, 1.0f, 2 }, { 55, 1.0f, 1.0f, 2 },
    { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 8-C, ended by a negative character number. */
ChallengeChr chrset8c[11] = {
    { 23, 1.0f, 1.0f, 1 }, { 15, 1.0f, 1.0f, 1 }, { 13, 1.0f, 1.0f, 1 }, { 11, 1.0f, 1.0f, 1 }, { 26, 1.0f, 1.0f, 1 },
    { 14, 1.0f, 1.0f, 2 }, { 12, 1.0f, 1.0f, 2 }, { 10, 1.0f, 1.0f, 2 }, { 19, 1.0f, 1.0f, 2 }, { 49, 1.0f, 1.0f, 2 },
    { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 9-A, ended by a negative character number. */
ChallengeChr chrset9a[12] = {
    { 6, 1.0f, 1.0f, 1 }, { 69, 1.0f, 1.0f, 2 }, { 70, 1.0f, 1.0f, 2 }, { 71, 1.0f, 1.0f, 2 }, { 72, 1.0f, 1.0f, 2 },
    { 69, 1.0f, 1.0f, 2 }, { 70, 1.0f, 1.0f, 2 }, { 71, 1.0f, 1.0f, 2 }, { 72, 1.0f, 1.0f, 2 }, { 70, 1.0f, 1.0f, 2 },
    { 71, 1.0f, 1.0f, 2 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 9-B, ended by a negative character number. */
ChallengeChr chrset9b[9] = {
    { 9, 1.0f, 1.0f, 1 }, { 54, 0.5f, 1.0f, 1 }, { 69, 1.0f, 1.0f, 2 }, { 70, 1.0f, 1.0f, 2 }, { 71, 1.0f, 1.0f, 2 },
    { 72, 1.0f, 1.0f, 2 }, { 70, 1.0f, 1.0f, 2 }, { 71, 1.0f, 1.0f, 2 }, { -1, 0.0f, 0.0f, 0 }
};
/** Characters of challenge 9-C, ended by a negative character number. */
ChallengeChr chrset9c[2] = {
    { 8, 1.0f, 1.0f, 0 }, { -1, 0.0f, 0.0f, 0 }
};

/**
 * The 27 challenges, three medal variants (A to C) for each of nine groups, in menu order.
 *
 * @behavior Indexed by challenge number through challengeGetSetupNum.
 * @note US 1.1 emits the texts into this unit's read only data, last entry first.
 */
ChallengeDef challengedefs[27] = {
    { CHALLENGE_TEXT(0x25d, "1-A Behead the Undead"),
      8, 3, 0x103, c1a_conditions, 3, -1, 30, 30, 0, 0, 0, chrset1a, 0x58f, 30,
      CHALLENGE_TEXT(0x25e,
          "The old mansion on gallows hill is infested with\nundead spawn - just the thing for target "
          "practice!\nShoot the heads off 50 zombies in two minutes to\nwin a prize.") },
    { CHALLENGE_TEXT(0x25f, "1-B Putrid Punchout"),
      8, 3, 0x103, c1b_conditions, 3, -1, 0, 0, 0, 0, 0, chrset1a, 0x58f, 0,
      CHALLENGE_TEXT(0x260,
          "Shooting these zombies is just too easy!\nLet's see if you can knock 30 heads off in "
          "one\nminute with only your bare knuckles") },
    { CHALLENGE_TEXT(0x261, "1-C Dusk of the Dead"),
      8, 6, 2, c1c_conditions, 2, -1, 0, 0, 0, 0, 0, chrset1c, -1, 0,
      CHALLENGE_TEXT(0x262,
          "As the sun goes down, the ghouls come out.\nMake your last stand in the mansion front "
          "hall.\nWho knows, if you score 10000 points, you may\nsurvive to see the dawn.") },
    { CHALLENGE_TEXT(0x263, "2-A Flock Around the Dock"),
      24, 3, 0x20003, c2a_conditions, 3, 11, 0, 0, 0, 0, 0, chrset2a, -1, 0,
      CHALLENGE_TEXT(0x264,
          "Hurray! Duck hunting season opens today.\nSeems there's plenty of action going on down\nby the "
          "waterfront.\nSee if you can bag 100 in 5 minutes.\n") },
    { CHALLENGE_TEXT(0x265, "2-B Dock Duck Shoot"),
      24, 3, 0x20003, c2b_conditions, 3, -1, 1, 25, 24, 30, 16, chrset2b, -1, 0,
      CHALLENGE_TEXT(0x266,
          "Well, this is it, the big Pro Am Duck Shoot.\nYou're up against a pretty tough team from "
          "out\nof town. To get the trophy you must win the\nmatch with a score of at least 100 in 7 "
          "minutes.") },
    { CHALLENGE_TEXT(0x267, "2-C Crispy Duck"),
      24, 4, 3, c2c_conditions, 3, 3, 0, 0, 0, 0, 0, chrset2c, -1, 0,
      CHALLENGE_TEXT(0x268,
          "Duck season's over and Duckman Drake is heading\noff on vacation. But the restaurant staff "
          "want\nto serve him up with pancakes and hoisin sauce.\nDon't let them. You must keep that duck "
          "alive!\n") },
    { CHALLENGE_TEXT(0x269, "3-A Tin Man Trial"),
      11, 1, 2, c3a_conditions, 3, -1, 7, 8, 9, 10, 11, chrset3a, -1, 0,
      CHALLENGE_TEXT(0x26a,
          "If I only had a brain... Trouble is, every other tin\nman out on the streets is thinking "
          "exactly the same.\nCan you grab the brain in a box and keep hold\nof it for 1 minute?\n") },
    { CHALLENGE_TEXT(0x26b, "3-B Lobster Run"),
      2, 5, 3, c3b_conditions, 3, -1, 2, 5, 14, 4, 30, chrset3b, -1, 0,
      CHALLENGE_TEXT(0x26c,
          "The villagers have gone crustacean crazy. Chefs\nare boiling lobsters in the basement and "
          "fishwives\nare serving them up cold at the inn.\n  You must help your shell-fishy friends!\n    "
          "  Try to save at least 15 in 5 minutes 30 seconds..\n") },
    { CHALLENGE_TEXT(0x26d, "3-C Bowl them Over"),
      22, 3, 0x20003, c3c_conditions, 3, -1, 1, 28, 24, 26, 4, chrset3c, -1, 0,
      CHALLENGE_TEXT(0x26e,
          "The mutants think that your fishbowl head is\nweak - so they've challenged you to a "
          "fight.\nShow them that you're made of tougher stuff.\nWin by knocking off at least 40 of their "
          "heads\nin 5 minutes.") },
    { CHALLENGE_TEXT(0x26f, "4-A Shame if Something got Broken"),
      13, 3, 192, c4a_conditions, 3, -1, 0, 0, 0, 0, 0, chrset4a, 0x52d, 15,
      CHALLENGE_TEXT(0x270,
          "Well, well. Looks like somebody forgot to pay\nthe protection money down at the site. Shoot "
          "all\nwindows and marble cladding to help their memory.\nQuickly though! The watchman will be "
          "back in\njust over a minute.") },
    { CHALLENGE_TEXT(0x271, "4-B Don't Wait Around"),
      21, 3, 192, c4b_conditions, 3, -1, 0, 0, 0, 0, 0, chrset4b, 0x3f4, 4,
      CHALLENGE_TEXT(0x272,
          "The Restaurant is closed for refurbishment,\nbut the glaziers need all of the glass "
          "panes\nremoved. Shoot them all out - might as well\nsmash all the plates too while you're at "
          "it!\nYou have 3 minutes.") },
    { CHALLENGE_TEXT(0x273, "4-C Brick Flung High"),
      21, 3, 192, c4c_conditions, 3, -1, 0, 0, 0, 0, 0, chrset4c, 0x3f4, 32,
      CHALLENGE_TEXT(0x274,
          "That was far too easy! Bet you can't do it\nagain using only bricks.\nSmash all the windows and "
          "plates.\nYou have 4 minutes 30 seconds.") },
    { CHALLENGE_TEXT(0x275, "5-A First Impressions"),
      10, 3, 3, c5a_conditions, 5, 13, 0, 0, 0, 0, 0, chrset5a, -1, 0,
      CHALLENGE_TEXT(0x276,
          "Help the King to achieve 1st place with at least\n10 kills. He's a little shook up so "
          "you'll\nneed to help him out with some covering fire.\nYou have 1 minute.") },
    { CHALLENGE_TEXT(0x277, "5-B Lasting Impressions"),
      26, 3, 3, c5b_conditions, 5, -1, 29, 2, 13, 23, 23, chrset5b, -1, 0,
      CHALLENGE_TEXT(0x278,
          "Help the King to achieve 1st place with at least\n25 kills. Remember: you must not let the King "
          "die!\nYou have 1 min 15 secs.") },
    { CHALLENGE_TEXT(0x279, "5-C Who's he Trying to Impress?"),
      26, 3, 3, c5c_conditions, 5, -1, 29, 2, 13, 23, 23, chrset5c, -1, 0,
      CHALLENGE_TEXT(0x27a,
          "Now the King wants to show off! Your team must\nwin with 25 kills and the King must not "
          "die.\nDo not personally score more than 3 or else the\nKing's feelings will be hurt. You have 1 "
          "min 15 secs.") },
    { CHALLENGE_TEXT(0x27b, "6-A Barrel Blast"),
      5, 3, 128, c6a_conditions, 3, -1, 0, 0, 0, 0, 0, chrset6a, 0x56f, 24,
      CHALLENGE_TEXT(0x27c,
          "Special forces must be able to use weapons quickly\nand efficiently. Demonstrate your skills "
          "by\ndestroying all the barrels in under 6 minutes.\n") },
    { CHALLENGE_TEXT(0x27d, "6-B Bodyguard"),
      5, 4, 3, c2c_conditions, 3, -1, 1, 25, 3, 0, 26, chrset6b, -1, 0,
      CHALLENGE_TEXT(0x27e,
          "Lt Christine Malone has volunteered to walk\nthrough the plant and draw out some "
          "dangerous\ncriminals. She's counting on you to keep her\ncovered. Don't let her down.\n") },
    { CHALLENGE_TEXT(0x27f, "6-C Heist"),
      15, 5, 3, c6c_conditions, 3, -1, 1, 2, 28, 25, 26, chrset6c, -1, 25,
      CHALLENGE_TEXT(0x280,
          "Fingers and his gang are knocking off the city bank\nand the police response team are 5 minutes "
          "away.\nMaintain a tactical position on the ledge. But don't\nlet the gang get away with more "
          "than 5 bags.\n") },
    { CHALLENGE_TEXT(0x281, "7-A Shop 'til you Drop"),
      18, 5, 3, c7a_conditions, 3, 11, 0, 0, 0, 0, 0, chrset7a, -1, 0,
      CHALLENGE_TEXT(0x282,
          "Help Peekaboo and Mary-Beth with the weekly\ngrocery run. Be careful though, as the "
          "Mutants\nand Cyborgs are doing their shopping too!\nCheckout 15 items in 3 minutes.") },
    { CHALLENGE_TEXT(0x283, "7-B Sorry, Was That Your Bag?"),
      18, 2, 3, c7b_conditions, 3, -1, 1, 25, 3, 14, 11, chrset7b, -1, 0,
      CHALLENGE_TEXT(0x284,
          "Doctors Graven and Nadir are having a little\ntrouble down at the mall. Seems to be "
          "some\nconfusion over who's shopping is in which\nbag. Sort it out by helping them win with "
          "a\nscore of at least 5 in 3 minutes.\n") },
    { CHALLENGE_TEXT(0x285, "7-C Everyone Must Go!"),
      18, 3, 0x20003, c7c_conditions, 3, 15, 0, 0, 0, 0, 0, chrset7c, -1, 0,
      CHALLENGE_TEXT(0x286,
          "Proximity mines are on sale at a knock down\nprice at the mall. Impatient people are\nsetting "
          "them off before they leave the store!\nTry to win with a score of at least 45.\nYou have 3 "
          "minutes.") },
    { CHALLENGE_TEXT(0x287, "8-A Girls 'n' Boys"),
      14, 3, 0x2000b, c8a_conditions, 3, 6, 0, 0, 0, 0, 0, chrset8a, -1, 0,
      CHALLENGE_TEXT(0x288,
          "Who's the best? - The girls of course!\nFarrah Funbunny's here to help them win\nwith a score "
          "of at least 80 in just 5 minutes.\n") },
    { CHALLENGE_TEXT(0x289, "8-B Dinner Dates"),
      21, 2, 11, c8b_conditions, 3, 3, 0, 0, 0, 0, 0, chrset8b, -1, 0,
      CHALLENGE_TEXT(0x28a,
          "It was supposed to be a romantic candlelit\ndinner for ten, but things got out of hand "
          "when\nthere weren't enough doggy bags to go round.\nHelp the girls win with a score of at least "
          "5.\n") },
    { CHALLENGE_TEXT(0x28b, "8-C Bone Grab"),
      16, 1, 0x2020b, c8c_conditions, 3, -1, 1, 22, 25, 3, 11, chrset8c, -1, 1,
      CHALLENGE_TEXT(0x28c,
          "The boys and girls are playing dares in the\ngraveyard. Who's brave enough to hold the\nbones "
          "for at least 3 minutes?\n          Hmm.. everyone, it seems.\n") },
    { CHALLENGE_TEXT(0x28d, "9-A I Can't Hear Anyone Screaming"),
      17, 3, 0x20403, c9a_conditions, 3, -1, 9, 9, 9, 9, 9, chrset9a, -1, 0,
      CHALLENGE_TEXT(0x28e,
          "TimeSplitters have overrun your spacecraft\nand slaughtered the entire crew.\nTeach them a "
          "lesson by blasting at least 60\nof the uncharitable critters in 5 minutes.\n") },
    { CHALLENGE_TEXT(0x28f, "9-B Flight Delay"),
      27, 4, 0x403, c2c_conditions, 3, 8, 0, 0, 0, 0, 0, chrset9b, -1, 0,
      CHALLENGE_TEXT(0x290,
          "The TimeSplitters flight is delayed and they're\ngetting bored and restless in the departure "
          "lounge.\nConsequently, the Spaceways Stewardess needs an\narmed escort to the departure gate.\n") },
    { CHALLENGE_TEXT(0x291, "9-C Space Vandals"),
      9, 6, 2, c9c_conditions, 2, -1, 0, 0, 0, 0, 0, chrset9c, -1, 0,
      CHALLENGE_TEXT(0x292,
          "Those pesky TimeSplitters don't know when to stop.\nNow they're trying to destroy the crystal "
          "formations\non Planet-X. Make a stand and try to stop them.\nYou must score at least 25000 "
          "points.") },
};

ChallengePlayerScores *statsGetPlayer(int player);

/**
 * Tells whether this run beats the first player's saved record for the challenge.
 *
 * @behavior Only a completed run can count. A challenge never played counts as beaten, and else
 *   the compare type of the score condition decides whether lower, equal or higher wins.
 * @return 1 for a new best, else 0.
 */
int challengeIsBestScore(void) {
    ChallengePlayerScores *player = statsGetPlayer(0);
    ChallengeRecord *record = &player->challenges[curgameparms.challenge];

    if (curgameparms.flags & 0x10000000) {
        int score = challengeGetScore();
        int previous;
        ChallengeCondition *condition;
        if (!record->wins) {
            return 1;
        }
        previous = record->score;
        condition = challengeGetScoreCondition(curgameparms.challenge);
        switch (condition->compare) {
        case 0:
        case 1:
            if (score < previous) {
                return 1;
            }
            break;
        case 2:
            if (score != previous) {
                break;
            }
            return 1;
        case 3:
        case 4:
            if (previous < score) {
                return 1;
            }
            break;
        }
    }
    return 0;
}

/**
 * Formats a raw challenge score as text for display.
 *
 * @behavior The score type of the challenge picks a time, a kill count, a health percentage from
 *   a 16.16 value, a whole number from a 16.16 value, or a plain number.
 * @param idx Challenge number, 0 through 26.
 * @param score Raw score in the units of that challenge.
 * @return Text in a shared format buffer, valid until the next formatting call.
 * @hazard The challenge MUST have a score condition, or a null pointer is read.
 */
char *challengeFormatScore(int idx, int score) {
	char *s;
	switch (challengeGetScoreCondition(idx)->scoreType) {
	case 1:
		s = gameFormatTime(score);
		break;
	case 2:
#ifdef VERSION_US_1_1
		s = vafmt((char *)challengeKillsFormat, score);
#else
		s = vafmt(challengeKillsFormat, score, languages[cur_language][659]);
#endif
		break;
	case 3:
#ifdef VERSION_US_1_1
		s = vafmt((char *)challengeHealthFormat, score * (1.0f / 65536.0f) * 100.0f);
#else
		s = vafmt((char *)challengeHealthFormat, languages[cur_language][660], score * (1.0f / 65536.0f) * 100.0f);
#endif
		break;
	case 4:
		s = vafmt(scoreCountFormat, (int)(score * (1.0f / 65536.0f)));
		break;
	default:
		s = vafmt(scoreCountFormat, score);
		break;
	}
	return s;
}

/**
 * Finds the condition of a challenge whose value is its score.
 *
 * @behavior Returns the first condition with flag bit 8 set. No side effects.
 * @param idx Challenge number, 0 through 26.
 * @return The condition, or null when none is flagged.
 */
ChallengeCondition *challengeGetScoreCondition(int idx) {
    ChallengeDef *d = challengeGetSetupNum(idx);
    int i;
    for (i = 0; i < d->numconditions; i++) {
        if (((ChallengeCondition *)d->conditions)[i].flags & 8) {
            return &((ChallengeCondition *)d->conditions)[i];
        }
    }
    return 0;
}

/**
 * Clears the challenge score at the start of a run.
 *
 * @behavior Zeroes challengescore.
 */
void challengeRestart(void) {
	challengescore = 0;
}

/**
 * Gets the frames left before the time condition of the current challenge.
 *
 * @behavior Uses the first condition of type 0 and subtracts gameframe from its time. No side
 *   effects.
 * @return The frames left, negative once past the limit, or 0 when the challenge has no time
 *   condition.
 */
int getChallengeTimeLeft(void) {
    ChallengeDef *d = challengeGetSetup();
    int i;
    for (i = 0; i < d->numconditions; i++) {
        ChallengeCondition *c = &((ChallengeCondition *)d->conditions)[i];
        if (c->type == 0) {
            return c->time - gameframe;
        }
    }
    return 0;
}

#ifdef VERSION_US_1_1
/** Format of a kill count. */
const char challengeKillsFormat[16] = "%d Kills";
/** Format of the health left, as a percentage. */
const char challengeHealthFormat[24] = "Health Remaining %.1f%%";
/** Label of the glass left to break. */
const char glassLeftLabel[16] = "GLASS LEFT";
/** Label of the barrels left to blow up. */
const char barrelsLeftLabel[16] = "BARRELS LEFT";
/** Label of the bags the team has lost. */
const char teamScoreLabel[16] = "BAGS LOST";
#else
/** Format of the health left: the translated label and a percentage. */
const char challengeHealthFormat[] = "%s %.1f%%";
#endif

float statsGetStat(int stat, int player);
int bgAmountGlassLeft(void);
int propNumBallelsNotBlownUp(void);
int teamGetScore(int team);

#ifdef VERSION_US_1_1
/* Defined at the end of the unit; its size stays unknown here, so the label is not reached through $gp. */
static const char headsLabel[];
#endif

/**
 * Picks the progress label and value text of the current challenge.
 *
 * @behavior Always writes label. Challenges 0, 1 and 8 show stat 23 of player 0 against the stat
 *   target, 9 through 11 the glass left, 15 the barrels left and 17 the team score of character 1.
 * @param label Receives the label, or null for any other challenge.
 * @param value Receives text in a shared buffer. It is left as it was when there is nothing to
 *   show.
 */
void challengeGetDisplayScore(const char **label, char **value) {
    *label = 0;
    switch (curgameparms.challenge) {
    case 0:
    case 1:
    case 8: {
        ChallengeDef *challenge = challengeGetSetupNum(curgameparms.challenge);
        int i;
#ifdef VERSION_US_1_1
        *label = headsLabel;
#else
        *label = languages[cur_language][661];
#endif
        for (i = 0; i < challenge->numconditions; i++) {
            ChallengeCondition *condition = &((ChallengeCondition *)challenge->conditions)[i];
            if (condition->type == 7) {
                *value = vafmt(scoreAccuracyFormat, (int)statsGetStat(23, 0), (int)(condition->time * (1.0f / 65536.0f)));
                break;
            }
        }
        break;
    }
    case 9:
    case 10:
    case 11:
#ifdef VERSION_US_1_1
        *label = glassLeftLabel;
#else
        *label = languages[cur_language][662];
#endif
        *value = vafmt(scoreCountFormat, bgAmountGlassLeft());
        break;
    case 15:
#ifdef VERSION_US_1_1
        *label = barrelsLeftLabel;
#else
        *label = languages[cur_language][663];
#endif
        *value = vafmt(scoreCountFormat, propNumBallelsNotBlownUp());
        break;
    case 17:
#ifdef VERSION_US_1_1
        *label = teamScoreLabel;
#else
        *label = languages[cur_language][664];
#endif
        *value = vafmt(scoreCountFormat, teamGetScore(*(int *)(chrinfo + 4648)));
        break;
    }
}

int chrCountKills(void *chr);

#ifdef VERSION_US_1_1
static const char diedFormat[16] = "%s died!";
static const char kingDead[16] = "The King died!";
static const char kingKills[32] = "Do not compete with the King!";
static const char scoreLabel[16] = "Your Score:";
#else
#define scoreLabel languages[cur_language][463]
#endif

/**
 * Picks the text shown when the current challenge is failed.
 *
 * @behavior Clears all three outputs. In an escort game it only reports a dead escort. Else it
 *   gives a king death or rule message for challenges 12 through 14, or a score label and value.
 * @param outLabel Receives the value label, or null.
 * @param value Receives the value text in a shared buffer, or null.
 * @param message Receives the failure message, or null.
 */
void challengeGetDisplayFailed(const char **outLabel, char **value, const char **message) {
    const char **label = outLabel;
    int mode;
    *(void **)label = 0;
    *(void **)value = 0;
    *(void **)message = 0;
    mode = curgameparms.gametype;
    if (mode == 4) {
        if (escort[0]->scale <= 0.0f) {
#ifdef VERSION_US_1_1
            *message = vafmt((char *)diedFormat, ((CnChr *)escort[0]->door)->name);
#else
            *message = vafmt(diedFormat, ((CnChr *)escort[0]->door)->name, languages[cur_language][665]);
#endif
        }
        return;
    }
    switch (curgameparms.challenge) {
    case 0:
    case 1:
    case 8:
    case 9:
    case 10:
    case 11:
    case 15:
    case 17:
        challengeGetDisplayScore(label, value);
        break;
    case 12:
    case 13:
    case 14:
        if ((*(ChallengeProp **)(chrinfo + 7644))->scale <= 0.0f) {
#ifdef VERSION_US_1_1
            *message = kingDead;
#else
            *message = languages[cur_language][666];
#endif
        } else if (curgameparms.challenge == 14 && chrCountKills(chrinfo) >= 4) {
#ifdef VERSION_US_1_1
            *message = kingKills;
#else
            *message = languages[cur_language][667];
#endif
        } else {
            *label = scoreLabel;
#ifdef VERSION_US_1_1
            *value = vafmt((char *)challengeKillsFormat, teamGetScore(*(int *)(chrinfo + 24)));
#else
            *value = vafmt(challengeKillsFormat, teamGetScore(*(int *)(chrinfo + 24)), languages[cur_language][668]);
#endif
        }
        break;
    }
    if (!*message && !*label && !*value) {
        *label = scoreLabel;
        *value = challengeFormatScore(curgameparms.challenge, challengeGetScore());
    }
}
#ifndef VERSION_US_1_1
#undef scoreLabel
#endif

/**
 * Holds the remains of a challenge debug display.
 *
 * @behavior Reads the current challenge, its time left and for challenges 12 through 14 its
 *   character list, and changes nothing.
 */
void displayChallengeDebug(void) {
    ChallengeDef *challenge = challengeGetSetup();
    ChallengeChr *character;

    getChallengeTimeLeft();
    /* Keep the original jump table for all 27 challenge slots. */
    switch (curgameparms.challenge) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10: case 11:
    case 15: case 16: case 17: case 18: case 19: case 20:
    case 21: case 22: case 23: case 24: case 25: case 26:
        break;
    case 12: case 13: case 14:
        character = challenge->chrset;
        while (character->chr >= 0) {
            character++;
        }
        break;
    }
}

void hudMessage(int player, const char *message);

/**
 * Warns the first player once when a losing time limit is near.
 *
 * @behavior When a type 0 condition with flag bit 1 has under 600 frames left, 500 in eu, shows
 *   the hurry message, plays sound 200 and sets bit 2 of curgameparms.timeWarned.
 */
void challengeMessagesTick(void) {
#ifdef VERSION_EU
    const int warningFrames = 500;
#else
    const int warningFrames = 600;
#endif
    ChallengeDef *challenge = challengeGetSetup();
    int i;

    for (i = 0; i < challenge->numconditions; i++) {
        ChallengeCondition *condition = &((ChallengeCondition *)challenge->conditions)[i];
        if (condition->type == 0 && (condition->flags & 1) &&
            condition->time - gameframe < warningFrames &&
            !(curgameparms.timeWarned & 2)) {
#ifdef VERSION_US_1_1
            hudMessage(0, challengeHurryMessage);
#else
            hudMessage(0, languages[cur_language][466]);
#endif
            soundStart(200, 0);
            curgameparms.timeWarned |= 2;
        }
    }
}

#ifdef VERSION_US_1_1
/** Message shown when a losing time limit is near. */
const char challengeHurryMessage[16] = "Hurry up!";
#endif

int chrCountLosses(void *chr);

/**
 * Judges the conditions of the current challenge and ends the level on a win or a loss.
 *
 * @behavior Compares each condition value with its target, records the flagged one as the score,
 *   sets completed bit 0x10000000 or failed bit 0x20000000 and calls gameLevelCompleted, then runs
 *   challengeMessagesTick.
 * @note A met condition with flag bit 1 fails the run at once. Flag bit 2 marks a condition a win
 *   requires, and bit 4 one that ends the run.
 */
void challengeTick(void) {
	int ok = 1;
	int res = 0;
	int done = 0;
	int i;
	ChallengeDef *challenge = challengeGetSetup();
	displayChallengeDebug();
	for (i = 0; i < challenge->numconditions; i++) {
		ChallengeCondition *c = &((ChallengeCondition *)challenge->conditions)[i];
		int v;
		int cond;
		int x;
		switch (c->type) {
		case 0:
			v = gameframe;
			break;
		case 1:
			v = gameGetRankChr(*(int *)(chrinfo + c->operand.value * 4624));
			break;
		case 2:
			v = gameGetRankTeam(*(int *)(chrinfo + c->operand.value * 4624 + 24));
			break;
		case 4:
			v = chrCountKills(chrinfo + c->operand.value * 4624);
			break;
		case 5:
			v = chrCountLosses(chrinfo + c->operand.value * 4624);
			break;
		case 3:
			v = (*(float **)(chrinfo + c->operand.value * 4624 + 3020))[130] * 65536.0f;
			break;
		case 6:
			v = teamGetScore(*(int *)(chrinfo + c->operand.value * 4624 + 24));
			break;
		case 7:
			v = statsGetStat(c->operand.value & 0xffff, (unsigned int)c->operand.value >> 16) * 65536.0f;
			break;
		case 8:
			v = c->operand.function();
			break;
		default:
			continue;
		}
		switch (c->compare) {
		case 0:
			cond = v < c->time;
			break;
		case 1:
			cond = !(c->time < v);
			break;
		case 2:
			cond = v == c->time;
			break;
		case 3:
			cond = c->time < v;
			break;
		case 4:
			cond = !(v < c->time);
			break;
		default:
			continue;
		}
#ifdef VERSION_EU
		x = v / 50;
#else
		x = v / 60;
#endif
		x = cond ? ok : 0;
		if (c->flags & 2) {
			ok = x;
		}
		if (c->flags & 8) {
			challengescore = v;
		}
		if ((c->flags & 1) && cond) {
			res = 1;
			ok = 0;
			break;
		}
		if (c->flags & 4) {
			res = cond;
			done = 1;
		}
	}
	if (ok && (!done || res)) {
		curgameparms.flags |= 0x10000000;
		gameLevelCompleted();
	}
	if (!ok && res) {
		curgameparms.flags |= 0x20000000;
		gameLevelCompleted();
	}
	challengeMessagesTick();
}
#ifndef VERSION_US_1_1
/** Format of a kill or point count with its unit. */
char challengeKillsFormat[] __attribute__((section(".sdata"))) = "%d %s";
#endif
/** Format of a plain count. */
char scoreCountFormat[] __attribute__((section(".sdata"))) = "%d";
#ifdef VERSION_US_1_1
/** Label of the head shots made against the target. */
static const char headsLabel[] __attribute__((section(".sdata"))) = "HEADS";
#endif
/** Format of a count out of a target. */
char scoreAccuracyFormat[] __attribute__((section(".sdata"))) = "%d/%d";
#ifndef VERSION_US_1_1
/** Format of the message that names who died. */
char diedFormat[] __attribute__((section(".sdata"))) = "%s %s";
#endif
/** Best score of the challenge being played. */
int challengescore __attribute__((section(".sbss"))) = 0;
