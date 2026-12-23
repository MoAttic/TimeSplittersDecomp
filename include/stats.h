#ifndef STATS_H
#define STATS_H

#include "stats_layout.h"

typedef struct {
    float vals[69];
    float gunstats[33][5];
    float charstats[14][6];
    int streak;
    float times[20];
    int cursor;
    int chain;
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
