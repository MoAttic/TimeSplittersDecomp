#ifndef ENEMY_H
#define ENEMY_H

#include "enemy_layout.h"

void enemyRestart(void);
void enemyReset(void);
void enemyPreload(void);
void enemySetup(void);
void aiTickBefore(void);
void enemyTick(Enemy *e);
void enemyEnd(void);
void enemyGunUpdate(Enemy *e);
int checkInFront(Enemy *e, float *pos, float dot);
void enemyDie(Enemy *e, Enemy *killer, int param2, int param3, int param4, int param5, int param6);
void enemyInformHit(Enemy *e, Enemy *o);
void drawLine(float *a, float *b, unsigned int input, float unused);
void enemyAddToWeaponList(void *prop, int pad);
void enemyAddToBagList(void *prop, int pad);
void enemyAddToHealthList(void *prop, int pad);
void enemyAddToDropList(void *prop, int pad);
void enemyAddToPropList(void *prop);
int enemyGetNumBases(void);
/**
 * Return the prop of a base.
 * @behavior Reads the base table without a range check.
 * @param idx base index from 0 to enemyGetNumBases() - 1
 * @return the base prop; its health reaching 1.0 means the base is destroyed
 */
Prop *enemyGetBase(int idx);
void enemyAddToEscortList(void *p);
void aiEndTick(void);
void enemyAddToExplosionList(void);
void enemyRemoveFromExplosionList(void);
EnemySpawn *enemyGetPadProp(int pad);

extern float aiexplosiondata[20][4];
extern float attackchrdelay;
extern int attackchrnum;
extern int attackloopnum;
extern EnemyBase bases[];
extern char bonusFmt[];
extern float bulletSoundRadius[];
extern int checksleepframe;
extern int checksleepplayer;
extern EnemyVec crouchDirection;
extern int curattack;
extern int curphase;
extern int curphasehud;
extern int currAIEventHandler;
extern int currentbase;
extern int deathSound[];
extern float deathSoundTime[];
extern EnemySpawn dropspawn[];
extern EnemyVec enemyFwdVec;
extern EnemyVec enemySideVec;
extern float enemyTargetMaxDist[];
extern AttackRange firerange[];
extern int framecheck;
/** Waves of the last-stand game on the future level. */
extern StandPhase futurephase[6];
/** Sniper settings of the last-stand game on the future level. */
extern StandSnipers futuresnipergrp;
extern float gpos1[];
extern float gpos2[];
extern EnemySpawn healthspawn[];
/** Waves of the last-stand game on the industrial level. */
extern StandPhase industrialphase[6];
/** Sniper settings of the last-stand game on the industrial level. */
extern StandSnipers industrialsnipergrp;
/** Waves of the last-stand game on the mansion level. */
extern StandPhase mansionphase[5];
/** Sniper settings of the last-stand game on the mansion level. */
extern StandSnipers mansionsnipergrp;
extern int maxchrs;
extern int numBases;
extern int numEscorts;
extern int numExplosions;
extern int numPickupBags;
extern int numPickupDrops;
extern int numPickupHealth;
extern int numPickupWeapons;
extern int numactivechars;
extern int numphases;
extern int numtriggerpads;
extern char pathFmt[];
extern char phaseFmt[];
extern float phasedelay;
extern float phasetimer;
/** Waves of the last-stand game on the planet level. */
extern StandPhase planetphase[7];
/** Sniper settings of the last-stand game on the planet level. */
extern StandSnipers planetsnipergrp;
extern char positionFmt[];
extern SpawnSetup *setup;
extern int snipergrp;
extern float sniperinterval;
extern int snipertarget;
extern char stateFmt[];
extern int totactivespawnedchars;
extern int totalmaxactive;
extern int triggerpads[];
extern int updatechr;
extern int updatedistindex;
extern int updateplayer;
extern EnemySpawn weaponspawn[];

extern int story_state1;
extern char enemyStateNames[][8];
extern char enemyLongStateNames[][16];

extern Enemy *chr[];
extern NLink *levellinks;
extern PadExtra *levelpadsextra;

extern const float routeMax[];
extern int teamflag[];
extern int phase;
extern int *pAnimations[];
extern float spawnFloor[];
extern float enemyMaxScore[];
extern float enemyMinScore[];
extern float lasthallroutecost;

#endif
