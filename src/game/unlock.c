#include "../../include/unlock.h" /* TimeSplitters (USA) v2.00, game/unlock.c. */
#include "../../include/joy.h"











#include "../../include/unlock_layout.h"







#include "../../include/signon.h"


/**
 * Tells whether a character can be picked by a player.
 *
 * @behavior Tests its unlock definition. Unlock override pcarray[1] opens every unlockable
 *   character. No side effects.
 * @param chr Character number, 0 through 79.
 * @return 1 when playable, else 0.
 */
int chrPlayable(int chr) {
	if (unlock_playable_chrs[chr].type && pcarray[1]) {
		return 1;
	}
	return unlockedEx(&unlock_playable_chrs[chr], 0);
}

/**
 * Tells whether a character may appear in character lists.
 *
 * @behavior Characters 20 through 24 follow their own unlocks. Others count when an open bot set
 *   holds them or a player may pick them. Override pcarray[2] opens every unlockable one.
 * @param chr Character number, 0 through 79.
 * @return 1 when available, else 0.
 */
int chrAvail(int chr) {
	int b;
	int i;
	if (unlock_playable_chrs[chr].type && pcarray[2]) {
		return 1;
	}
	switch (chr) {
		case 20:
			return unlockedEx(&unlock_botsetup_duckman, 0);
		case 24:
			return unlockedEx(&unlock_botsetup_robofish, 0);
		case 21:
			return unlockedEx(&unlock_botsetup_impersonator, 0);
		case 22:
			return unlockedEx(&unlock_botsetup_gingerbread, 0);
		case 23:
			return unlockedEx(&unlock_botsetup_funbunny, 0);
	}
	for (b = 0; b < 8; b++) {
		if (botsetAvail(b)) {
			int *bots = ((int (*)[11])(chrpresets + 99))[b];
			for (i = 0; i < 10; i++) {
				if (bots[i] == chr) {
					return 1;
				}
			}
		}
	}
	return chrPlayable(chr);
}

/**
 * Tells whether a story level may be started.
 *
 * @behavior Levels 2, 5 and 9 need the first story group cleared, and 8, 24 and 27 the second.
 *   All others are open, as is everything under override pcarray[0].
 * @param lvl Level number.
 * @param mode 0 to test the solo records, nonzero the co-op ones.
 * @return 1 when available, else 0.
 */
int levelAvailSTORY(int lvl, int mode) {
	if (pcarray[0]) {
		return 1;
	}
	switch (lvl) {
		case 2:
		case 5:
		case 9:
			return unlockedEx(&unlock_story123, mode);
		case 8:
		case 24:
		case 27:
			return unlockedEx(&unlock_story456, mode);
	}
	return 1;
}

/**
 * Tells whether a level is unlocked for play.
 *
 * @behavior Story levels follow levelAvailSTORY on the solo records, others their own unlock
 *   definition, and 26, 100 and 103 are always open. No side effects.
 * @param lvl Level number.
 * @return 1 when available, else 0, including for unknown levels.
 */
int levelAvail(int lvl) {
	switch (lvl) {
		case 2:
		case 5:
		case 8:
		case 9:
		case 14:
		case 21:
		case 23:
		case 24:
		case 27:
			return levelAvailSTORY(lvl, 0);
		case 26:
		case 100:
		case 103:
			return 1;
		case 105:
			return unlockedEx(&unlock_story789, 0);
		case 16:
			return unlockedEx(&unlock_graveyard, 0);
		case 13:
			return unlockedEx(&unlock_site, 0);
		case 11:
			return unlockedEx(&unlock_streets, 0);
		case 22:
			return unlockedEx(&unlock_lab, 0);
		case 15:
			return unlockedEx(&unlock_bank, 0);
		case 17:
			return unlockedEx(&unlock_spaceship, 0);
		case 18:
			return unlockedEx(&unlock_mall, 0);
		case 10:
			return unlockedEx(&unlock_compound, 0);
		case 12:
			return unlockedEx(&unlock_future, 0);
	}
	return 0;
}

/**
 * Tells whether a bot set is unlocked.
 *
 * @behavior Set 0 is always open and sets 1 through 7 follow their unlock definitions.
 * @param idx Bot set index.
 * @return 1 when unlocked, else 0.
 */
int botsetAvail(int idx) {
	switch (idx) {
		case 0:
			return 1;
		case 1:
			return unlockedEx(&unlock_botset1, 0);
		case 2:
			return unlockedEx(&unlock_botset2, 0);
		case 3:
			return unlockedEx(&unlock_botset3, 0);
		case 4:
			return unlockedEx(&unlock_botset4, 0);
		case 5:
			return unlockedEx(&unlock_botset5, 0);
		case 6:
			return unlockedEx(&unlock_botset6, 0);
		case 7:
			return unlockedEx(&unlock_botset7, 0);
	}
	return 0;
}

/**
 * Tells whether challenge mode is unlocked.
 *
 * @behavior Tests its unlock definition. No side effects.
 * @return 1 when unlocked, else 0.
 */
int challengeModeAvail(void) {
	return unlockedEx(&unlock_challengemode, 0);
}

/**
 * Tells whether a challenge is unlocked.
 *
 * @behavior The first of each set of three is open for sets 0 to 2, and later needs set - 2
 *   earlier sets finished. The second and third need a score on the one before.
 * @param chal Challenge number, 0 through 26.
 * @return 1 when unlocked, else 0.
 */
int challengeAvail(int chal) {
	int set = chal / 3;
	int sub = chal % 3;
	switch ('A' + sub) {
		case 'A':
			{
				int cleared = 0;
				int i;
				if (set < 3) {
					return 1;
				}
				for (i = 0; i < set; i++) {
					SaveData *st = (SaveData *)statsGet();
					if (st->challenges[i * 3 + 2].score != 0) {
						cleared++;
					}
				}
				return cleared >= set - 2;
			}
		case 'B':
		case 'C':
			{
				SaveData *st = (SaveData *)statsGet();
				return st->challenges[chal - 1].score != 0;
			}
	}
	return 0;
}

/**
 * Tells whether every definition of an unlock set is met.
 *
 * @behavior Tests each with unlockedEx on the solo records. No side effects.
 * @param set Set of definitions.
 * @return 1 when all are met or the set is empty, else 0.
 */
int unlockedset(UnlockSet *set) {
	int i;
	for (i = 0; i < set->numdefs; i++) {
		if (!unlockedEx(&set->defs[i], 0)) {
			return 0;
		}
	}
	return 1;
}

/* The early disc indexes the story table directly. Later discs step through the level fields. */
#ifdef VERSION_US_1_1
#define STORY_LEVEL storydata[level].lvl
#define STORY_LOOP(first, end) for (level = first; level < end; level++)
#else
#define STORY_LEVEL (*(StoryLevel *)(off + (unsigned)base))
#define STORY_LOOP(first, end) \
	UnlockStoryEntry *base = storydata; \
	int off; \
	for (off = sizeof(StoryLevel) + (first) * sizeof(UnlockStoryEntry), level = first; \
	     level < end; level++, off += sizeof(UnlockStoryEntry))
#endif

#define STORY_GROUP(first, end) \
	{ \
		int level; \
		STORY_LOOP(first, end) { \
			if (mode) { \
				times = ((SaveData *)statsGet())->levels[STORY_LEVEL].coop; \
			} else { \
				times = (int *)(sizeof(((SaveData *)0)->levels[0]) * STORY_LEVEL + \
				                (unsigned int)statsGet()); \
				times += sizeof(((SaveData *)0)->header) / sizeof(int); \
			} \
			if (!times[0] && !times[1] && !times[2]) \
				break; \
		} \
		return level == end; \
	}

/**
 * Tells whether the current save records meet one unlock definition.
 *
 * @behavior Tests a level time, a challenge score or a whole story group by the type of the
 *   definition. Override val1 meets every definition of nonzero type. No side effects.
 * @param def Definition to test.
 * @param mode 0 to read the solo level times, nonzero the co-op ones.
 * @return 1 when met, else 0.
 */
int unlockedEx(UnlockDef *def, int mode) {
	int i, level, score;
	int *times;
	if (def->type && val1)
		return 1;
	switch (def->type) {
	case 3:
		STORY_GROUP(0, 3)
	case 4:
		STORY_GROUP(3, 6)
	case 5:
		STORY_GROUP(6, 9)
	case 2:
		level = def->param0 >> 16;
		i = def->param0 & 0xffff;
		if (mode)
			times = ((SaveData *)statsGet())->levels[level].coop;
		else {
			times = (int *)(sizeof(((SaveData *)0)->levels[0]) * (level) + (unsigned int)statsGet());
			times += sizeof(((SaveData *)0)->header) / sizeof(int);
		}
		if (def->param1 == 2) {
			for (; i < 3; i++)
				if (times[i])
					return 1;
		} else {
			int score = times[i];
			if (score && def->param1 == 0 && score <= def->param2)
				return 1;
			if (score && def->param1 == 1 && score >= def->param2)
				return 1;
		}
		break;
	case 0:
		break;
	case 1:
		return 1;
	case 6: {
		int i = def->param0;
		score = ((SaveData *)statsGet())->challenges[i].score;
		if (score && def->param1 == 2)
			return 1;
		if (score && def->param1 == 0 && score <= def->param2)
			return 1;
		if (score && def->param1 == 1 && score >= def->param2)
			return 1;
		break;
	}
	}
	return 0;
}
#undef STORY_GROUP
#undef STORY_LOOP
#undef STORY_LEVEL

__asm__(".pushsection .rodata\n.balign 16\n.popsection");

#ifdef VERSION_EU
#define UNLOCK_TIME(n) ((n) * 5 / 6)
#else
#define UNLOCK_TIME(n) (n)
#endif

UnlockDef unlock_playable_chrs[80] = {
	{ 1, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 1, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 3, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 4, 0, 0, 0 },
	{ 2, 0x00050002, 0, UNLOCK_TIME(0x4d58) },
	{ 2, 0x00170000, 2, 0 },
	{ 6, 5, 2, 0 },
	{ 6, 14, 2, 0 },
	{ 6, 20, 2, 0 },
	{ 6, 23, 2, 0 },
	{ 6, 8, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 2, 0x00170001, 0, UNLOCK_TIME(0x3f48) },
	{ 2, 0x00050002, 2, 0 },
	{ 2, 0x00150000, 0, UNLOCK_TIME(0x1194) },
	{ 2, 0x00150002, 0, UNLOCK_TIME(0x5910) },
	{ 2, 0x001b0001, 0, UNLOCK_TIME(0x12c0) },
	{ 2, 0x00090002, 2, 0 },
	{ 2, 0x00090001, 0, UNLOCK_TIME(0x3cf0) },
	{ 2, 0x001b0000, 0, UNLOCK_TIME(0x0f3c) },
	{ 2, 0x00090000, 0, UNLOCK_TIME(0x0e10) },
	{ 2, 0x000e0002, 2, 0 },
	{ 2, 0x000e0000, 0, UNLOCK_TIME(0x0bb8) },
	{ 2, 0x000e0001, 0, UNLOCK_TIME(0x3f48) },
	{ 2, 0x000e0000, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 6, 2, 2, 0 },
	{ 2, 0x00080002, 0, UNLOCK_TIME(0xd2f0) },
	{ 6, 2, 2, 0 },
	{ 6, 1, 2, 0 },
	{ 6, 1, 2, 0 },
	{ 2, 0x00020001, 0, UNLOCK_TIME(0x2a30) },
	{ 2, 0x00020002, 2, 0 },
	{ 2, 0x00020002, 0, UNLOCK_TIME(0x42cc) },
	{ 2, 0x00080001, 0, UNLOCK_TIME(0x4d58) },
	{ 2, 0x00080002, 2, 0 },
	{ 2, 0x00050000, 0, UNLOCK_TIME(0x0708) },
	{ 6, 16, 2, 0 },
	{ 6, 17, 2, 0 },
	{ 2, 0x00050000, 0, UNLOCK_TIME(0x0708) },
	{ 2, 0x001b0002, 2, 0 },
	{ 2, 0x00180000, 0, UNLOCK_TIME(0x1194) },
	{ 2, 0x00180002, 2, 0 },
	{ 2, 0x00180002, 0, UNLOCK_TIME(0x6270) },
	{ 2, 0x00180000, 0, UNLOCK_TIME(0x1194) },
	{ 0, 0, 0, 0 },
	{ 2, 0x00170002, 0, UNLOCK_TIME(0x7080) },
	{ 2, 0x00170002, 2, 0 },
	{ 2, 0x00150002, 2, 0 },
	{ 2, 0x00150000, 2, 0 },
	{ 6, 2, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 6, 26, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 6, 25, 2, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
};

UnlockDef unlock_botsetup_duckman = { 6, 3, 2, 0 };
UnlockDef unlock_botsetup_robofish = { 6, 6, 2, 0 };
UnlockDef unlock_botsetup_impersonator = { 6, 12, 2, 0 };
UnlockDef unlock_botsetup_gingerbread = { 6, 18, 2, 0 };
UnlockDef unlock_botsetup_funbunny = { 6, 21, 2, 0 };
UnlockDef unlock_story123 = { 3, 0, 0, 0 };
UnlockDef unlock_story456 = { 4, 0, 0, 0 };
UnlockDef unlock_story789 = { 5, 0, 0, 0 };
UnlockDef unlock_graveyard = { 2, 0x00170001, 2, 0 };
UnlockDef unlock_site = { 2, 0x00150001, 2, 0 };
UnlockDef unlock_streets = { 2, 0x000e0001, 2, 0 };
UnlockDef unlock_lab = { 2, 0x00020001, 2, 0 };
UnlockDef unlock_bank = { 2, 0x00050001, 2, 0 };
UnlockDef unlock_spaceship = { 2, 0x00090001, 2, 0 };
UnlockDef unlock_mall = { 2, 0x00080001, 2, 0 };
UnlockDef unlock_compound = { 2, 0x00180001, 2, 0 };
UnlockDef unlock_future = { 2, 0x001b0001, 2, 0 };
UnlockDef unlock_botset1 = { 2, 0x00020000, 2, 0 };
UnlockDef unlock_botset2 = { 2, 0x00050000, 2, 0 };
UnlockDef unlock_botset3 = { 2, 0x00090000, 2, 0 };
UnlockDef unlock_botset4 = { 2, 0x00080000, 2, 0 };
UnlockDef unlock_botset5 = { 2, 0x00180000, 2, 0 };
UnlockDef unlock_botset6 = { 6, 0, 2, 0 };
UnlockDef unlock_botset7 = { 6, 24, 2, 0 };
UnlockDef unlock_challengemode = { 2, 0x001b0000, 2, 0 };
