#ifndef STATS_H
#define STATS_H

#include "stats_layout.h"

/**
 * Statistics of one character for the current match: numbered totals, per weapon and per opponent tables, and kill
 * streak tracking.
 * @behavior matchstats holds 14, one per character; statsReset clears them at the start of a match, game code adds to
 * them through statsAdd and its relatives, and statsCalc and statsCalcMedals derive ratios and awards at the end.
 * Accessors ignore character numbers past the participants of the game type.
 * @bug statsCalcMedals averages stat 46 by adding every value to the already computed average before dividing by the
 * participant count, so that average is too high for the scores that use it.
 */
typedef struct {
    /**
     * Stats by number, including 0 kills, 1 deaths, 2 suicides, 5 best streak, 8 shots, 9 hits, 10 accuracy, 46
     * distance, 65 current life seconds, 66 shortest and 67 longest life.
     */
    float vals[69];
    /** Per weapon rows of 0 shots, 1 kills, 2 hits, 3 seconds held and 4 pickups, indexed gun then stat. */
    float gunstats[33][5];
    /**
     * Per opponent rows, indexed other character then stat: 0 kills, 1 deaths, 2 hits dealt, 3 hits taken; 5 is derived
     * from 4, which no C caller writes.
     */
    float charstats[14][6];
    /** Kills since the last death. */
    int streak;
    /** Ring of the match times in seconds of recent kills. */
    float times[20];
    /** Index of the newest entry in times. */
    int cursor;
    /** Length of the current run of kills less than 2 seconds apart; 0 after death. */
    int chain;
    /** Match time of the latest kill in seconds; -100 before the first. */
    float last;
} PlayerStats;

void statsReset(void);
void statsRestart(void);
int statsTick(void);
void statsKillMade(int *from, int *to);
void statsBodyPartHit(int *chr_from, int *chr_to, int part);
int statsGetMax(int stat, int count);
int statsGetMin(int stat, int count);
float statsGetAverage(int stat, int count);
void statsCalc(void);
void statsCalcMedals(void);
void statsSet(int stat, int chr, float val);
void statsAdd(int stat, int chr, float val);
float statsGetStat(int stat, int chr);
float statsGetGun(int stat, int chr, int gun);
float statsGetChar(int stat, int chr, int other);
void statsSetGun(int stat, int chr, int gun, float val);
void statsAddGun(int stat, int chr, int gun, float val);
void statsSetChar(int stat, int chr, int chr2, float val);
void statsAddChar(int stat, int chr, int chr2, float val);
void statsLifeReset(StatsLifeStats *stats);
void statsAddToLife(StatsLifeStats *life, int player);
void statsGetOverallLifestats(StatsLifeStats *out, StatsLifeStats *lifeA, StatsLifeStats *lifeB, StatsLifeStats *lifeC);
int statsGetAward(int player, int slot);
int statsGetNumAwards(int player);

extern int awards[4][3];
extern int medals[4][3];
extern char noAward[];
extern const float statsFloatLimits[];

extern StatsGameParms curgameparms;
#if defined(VERSION_US_1_1)
extern int guncombos[33][4];
#endif
#if !(defined(VERSION_US_1_1))
extern short guncombos[33][4];
#endif
#if defined(VERSION_US_1_1)
extern int medaltext[];
#endif
#if !(defined(VERSION_US_1_1))
extern short medaltext[];
#endif

extern PlayerStats matchstats[14];

#endif
