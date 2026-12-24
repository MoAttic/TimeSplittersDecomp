#ifndef ENEMY_GLOBALS_H
#define ENEMY_GLOBALS_H

#include "enemy.h"

/* The program globals enemy.c reads, with the types it reads them through. */
extern EnemySpawn bagspawn[];
extern EnemyChr *chrinfo;
extern int curgameparms[];
extern LinePlayer *currentplayer;
extern void *escort[];
extern LineTag *gfxtag;
#ifdef VERSION_US_1_1
extern int guncombos[][4];
#else
extern short guncombos[][4];
#endif
extern DieGun guns[];
extern char **languages[];
extern EnemyPad *levelpads;
extern EnemyPlayer *players;

#endif
