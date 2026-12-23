#ifndef STATS_H
#define STATS_H

#include "stats_layout.h"

void StatsReset(void);
void StatsRestart(void);
int StatsTick(void);
void StatsKillMade(int *from, int *to);
void StatsBodyPartHit(int *chr_from, int *chr_to, int part);
int StatsGetMax(int stat, int count);
int StatsGetMin(int stat, int count);
float StatsGetAverage(int stat, int count);
void StatsCalc(void);
void StatsCalcMedals(void);
void StatsSet(int stat, int chr, float val);
void StatsAdd(int stat, int chr, float val);
float StatsGet(int stat, int chr);
float StatsGetGun(int stat, int chr, int gun);
float StatsGetChar(int stat, int chr, int other);
void StatsSetGun(int stat, int chr, int gun, float val);
void StatsAddGun(int stat, int chr, int gun, float val);
void StatsSetChar(int stat, int chr, int chr2, float val);
void StatsAddChar(int stat, int chr, int chr2, float val);
void StatsLifeReset(StatsLifeStats *stats);
void StatsAddToLife(StatsLifeStats *life, int player);
void StatsGetOverallLifestats(StatsLifeStats *out, StatsLifeStats *lifeA, StatsLifeStats *lifeB, StatsLifeStats *lifeC);
int StatsGetAward(int player, int slot);
int StatsGetNumAwards(int player);

extern int awards[4][3];
extern int medals[4][3];
extern char noAward[];
extern const float statsFloatLimits[];

#endif
