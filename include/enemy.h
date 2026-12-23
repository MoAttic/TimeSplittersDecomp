#ifndef ENEMY_H
#define ENEMY_H

#include "enemy_layout.h"

void enemyRestart(void);
void enemyReset(void);
void enemyPreload(void);
void enemySetup(void);
void aiTickBefore(void);
void enemyTick(Enemy *e);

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
extern char futurephase[];
extern char futuresnipergrp[];
extern float gpos1[];
extern float gpos2[];
extern EnemySpawn healthspawn[];
extern char industrialphase[];
extern char industrialsnipergrp[];
extern char mansionphase[];
extern char mansionsnipergrp[];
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
extern char planetphase[];
extern char planetsnipergrp[];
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
extern char enemyStateNames[][8] __asm__("totactivespawnedchars+72");
extern char enemyLongStateNames[][16] __asm__("enemyFwdVec-304");

extern Enemy *chr[];
extern NLink *levellinks;
extern PadExtra *levelpadsextra;

#ifdef VERSION_US_1_1
extern int enemyGuncombos[][4] __asm__("guncombos");
#else
extern short enemyGuncombos[][4] __asm__("guncombos");
#endif
#ifdef VERSION_US_1_1
extern const float routeMax[] __asm__("enemyTargetMaxDist+4");
#else
extern const float routeMax[] __asm__("enemyTargetMaxDist+12");
#endif
extern void *enemyEscort[] __asm__("escort");
extern EnemyChr *enemyChrinfo __asm__("chrinfo");
extern EnemyPlayer *enemyPlayers __asm__("players");
extern EnemyPad *enemyLevelpads __asm__("levelpads");
extern int enemyCurgameparms[] __asm__("curgameparms");
extern EnemySpawn enemyBagspawn[] __asm__("bagspawn");
extern int enemyTeamflag[] __asm__("teamflag");
extern int phase;
extern LinePlayer *enemyCurrentplayer __asm__("currentplayer");
extern DieGun enemyGuns[] __asm__("guns");
extern int *pAnimations[];
extern float spawnFloor[] __asm__("enemyTargetMaxDist-12");
extern float enemyMaxScore[] __asm__("enemyTargetMaxDist-8");
extern float enemyMinScore[] __asm__("enemyTargetMaxDist-4");
extern LineTag *enemyGfxtag __asm__("gfxtag");
#if !(defined(VERSION_US_1_1))
extern char **enemyLanguages[] __asm__("languages");
#endif
extern float lasthallroutecost;

#endif
