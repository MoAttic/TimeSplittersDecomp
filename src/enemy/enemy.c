/* TimeSplitters (USA) v2.00, enemy/enemy.c. */
#include "../../include/chr_layout.h"
#include "../../include/bullet_layout.h"
#include "../../include/car_layout.h"
#include "../../include/specialfx_layout.h"
#include "../../include/player_layout.h"
#include "../../include/gun_layout.h"
#include "../../include/boss.h"
#include "../../include/anim.h"
#include "../../include/enemy_layout.h"
#include "../../include/game_layout.h"
#include "../../include/debugmenu.h"
#include "../../include/enemy.h"
#include "../../include/enemy_globals.h"
#include "../../include/lv.h"
#include "../../include/pad.h"
#include "../../include/timer.h"





void doorOpen(int door);
void doorUnlock(int door);
void bgPortalEnableFromRooms(int r1, int r2);
int padGetLinkNum(int p1, int p2);
void linkEnable(int link);
void soundStart(int sound, int *pos);
void soundDelayStartEx(int sfx, float *pos, int delay, int);
void specialfxFreeSpawn(int *p);
void chrClearGuns(EnemyChr *chr);
void enemySetMoveMode(Enemy *e, int mode);
void enemyFromSleepToAwake(Enemy *e);
int closestpad(float *pos, float f);
int findpadslinked2pad(int pad, int *out, int max);
int closestpadinlist(float *pos, int n, int *pads);
int padNumFromExtref(int extref);











void *lvGetLevelSetup(int level);

/* Character record of a character prop. */
#define CHR(prop) ((EnemyChr *)(prop)->door)
/* Object instance of a character prop. */
#define INST(prop) ((ChrInstance *)(prop)->ob)
/* stateTime is declared int in CnChr, but the attack and patrol states keep seconds in it as a float. */
#define STATE_LIMIT(c) (*(float *)&(c)->stateTime)






void *clearDist(void *, int, unsigned int) __asm__("memset");

/* Engagement distances and burst length by gun type. */
AttackRange firerange[30] = {
    {8.0f, 18.0f, 2},
    {8.0f, 25.0f, 6},
    {10.0f, 25.0f, 6},
    {12.0f, 40.0f, 1},
    {8.0f, 25.0f, 6},
    {12.0f, 25.0f, 6},
    {8.0f, 25.0f, 15},
    {8.0f, 25.0f, 6},
    {12.0f, 40.0f, 1},
    {8.0f, 18.0f, 3},
    {8.0f, 25.0f, 15},
    {8.0f, 25.0f, 1},
    {12.0f, 25.0f, 1},
    {12.0f, 25.0f, 1},
#ifdef VERSION_US_1_1
    {10.0f, 22.0f, 1},
    {10.0f, 22.0f, 1},
    {10.0f, 22.0f, 1},
#else
    {6.0f, 12.0f, 1},
    {6.0f, 12.0f, 1},
    {6.0f, 12.0f, 1},
#endif
    {10.0f, 22.0f, 1},
    {10.0f, 22.0f, 1},
    {8.0f, 25.0f, 6},
    {12.0f, 35.0f, 2},
    {8.0f, 25.0f, 10},
    {8.0f, 18.0f, 1},
    {8.0f, 18.0f, 2},
    {12.0f, 25.0f, 2},
    {8.0f, 18.0f, 1},
    {8.0f, 18.0f, 1},
    {8.0f, 18.0f, 1},
    {8.0f, 18.0f, 1},
    {8.0f, 18.0f, 1},
};
/* Length in seconds of each death sound. */
float deathSoundTime[20] = {
    0.675f, 1.404f, 1.834f, 0.603f, 0.696f, 1.01f, 1.207f, 0.493f, 1.102f, 0.166f,
    2.02f, 0.65f, 2.159f, 2.229f, 1.503f, 1.172f, 2.02f, 2.02f, 2.02f, 2.02f,
};
/* Sound numbers of the death cries. */
int deathSound[20] = {
    94, 89, 92, 89, 90, 91, 93, 95, 96, 90,
    97, 91, 88, 92, 95, 94, 94, 94, 94, 94,
};
/* Waves of the last-stand game on the planet level. */
StandPhase planetphase[7] = {
    {3.0f,
     2,
     {
         {2, 2, 2, 2.7f, 5.0f},
         {2, 4, 0, 2.7f, 3.0f},
     },
     2,
     -1.0f},
    {4.0f,
     2,
     {
         {3, 3, 1, 2.7f, 5.0f},
         {3, 1, 3, 2.7f, 3.0f},
     },
     2,
     0.0f},
    {4.0f,
     1,
     {
         {1, 5, 0, 0.0f, 0.0f},
         {1, 5, 1, 0.0f, 0.0f},
         {1, 5, 2, 0.0f, 0.0f},
         {1, 5, 3, 0.0f, 0.0f},
     },
     4,
     -1.0f},
    {4.0f,
     2,
     {
         {4, 4, 2, 2.6f, 6.0f},
         {4, 2, 0, 2.6f, 7.0f},
         {4, 3, 1, 2.6f, 7.0f},
         {4, 1, 3, 2.6f, 7.0f},
     },
     4,
     -1.0f},
    {4.0f,
     2,
     {
         {1, 5, 0, 0.0f, 0.0f},
         {1, 5, 1, 0.0f, 0.0f},
         {1, 5, 2, 0.0f, 0.0f},
         {1, 5, 3, 0.0f, 10.0f},
     },
     4,
     -1.0f},
    {4.0f,
     5,
     {
         {1, 3, 1, 0.0f, 1.0f},
         {1, 1, 3, 0.0f, 1.0f},
         {1, 4, 2, 0.0f, 1.0f},
         {1, 2, 0, 0.0f, 6.0f},
     },
     4,
     -1.0f},
    {4.0f,
     5,
     {
         {1, 1, 3, 0.0f, 0.0f},
         {1, 3, 1, 0.0f, 0.0f},
         {1, 2, 0, 0.0f, 0.0f},
         {1, 4, 2, 0.0f, 8.0f},
     },
     4,
     -1.0f},
};
/* Sniper settings of the last-stand game on the planet level. */
StandSnipers planetsnipergrp = {0, 20.0f, 40.0f};
/* Waves of the last-stand game on the industrial level. */
StandPhase industrialphase[6] = {
    {2.0f,
     1,
     {
         {8, 0, 0, 6.0f, 0.0f},
     },
     1,
     -1.0f},
    {2.5f,
     8,
     {
         {2, 0, 0, 0.0f, 6.0f},
     },
     1,
     -1.0f},
    {2.5f,
     8,
     {
         {3, 0, 0, 0.0f, 6.0f},
     },
     1,
     -1.0f},
    {2.5f,
     8,
     {
         {4, 0, 0, 0.0f, 6.0f},
     },
     1,
     -1.0f},
    {2.5f,
     8,
     {
         {5, 0, 0, 0.0f, 6.0f},
     },
     1,
     -1.0f},
    {2.5f,
     8,
     {
         {6, 0, 0, 0.0f, 6.0f},
     },
     1,
     -1.0f},
};
/* Sniper settings of the last-stand game on the industrial level. */
StandSnipers industrialsnipergrp = {-1, 0.0f, 0.0f};
/* Waves of the last-stand game on the mansion level. */
StandPhase mansionphase[5] = {
    {3.0f,
     1,
     {
         {2, 3, 0, 1.0f, 5.0f},
         {2, 6, 0, 1.0f, 5.0f},
         {2, 4, 0, 1.0f, 5.0f},
         {2, 5, 0, 1.0f, 5.0f},
         {2, 2, 0, 1.0f, 5.0f},
         {2, 1, 0, 1.0f, 6.0f},
     },
     6,
     43.0f},
    {3.0f,
     3,
     {
         {1, 1, 0, 1.0f, 0.0f},
         {1, 2, 0, 1.0f, 0.0f},
         {1, 3, 0, 1.0f, 0.0f},
         {1, 4, 0, 1.0f, 0.0f},
         {1, 5, 0, 1.0f, 0.0f},
         {1, 6, 0, 1.0f, 8.0f},
     },
     6,
     50.0f},
    {3.0f,
     1,
     {
         {3, 1, 0, 1.5f, 5.0f},
         {3, 2, 0, 1.5f, 5.0f},
         {3, 5, 0, 1.5f, 5.0f},
         {3, 4, 0, 1.5f, 5.0f},
         {3, 6, 0, 1.5f, 5.0f},
         {3, 3, 0, 1.5f, 5.0f},
     },
     6,
     66.0f},
    {3.0f,
     3,
     {
         {1, 3, 0, 1.0f, 1.0f},
         {1, 6, 0, 1.0f, 1.0f},
         {1, 4, 0, 1.0f, 1.0f},
         {1, 5, 0, 1.0f, 1.0f},
         {1, 2, 0, 1.0f, 1.0f},
         {1, 1, 0, 1.0f, 1.0f},
     },
     6,
     69.0f},
    {3.0f,
     5,
     {
         {1, 1, 0, 1.0f, 0.0f},
         {1, 2, 0, 1.0f, 0.0f},
         {1, 3, 0, 1.0f, 0.0f},
         {1, 4, 0, 1.0f, 0.0f},
         {1, 5, 0, 1.0f, 0.0f},
         {1, 6, 0, 1.0f, 4.0f},
     },
     6,
     86.0f},
};
/* Sniper settings of the last-stand game on the mansion level. */
StandSnipers mansionsnipergrp = {-1, 0.0f, 0.0f};
/* Waves of the last-stand game on the future level. */
StandPhase futurephase[6] = {
    {2.5f,
     2,
     {
         {2, 3, 0, 1.7f, 4.0f},
         {2, 1, 1, 1.7f, 4.0f},
         {2, 2, 2, 1.0f, 4.0f},
     },
     3,
     -1.0f},
    {3.0f,
     2,
     {
         {3, 1, 2, 1.7f, 4.5f},
         {3, 3, 0, 1.7f, 4.5f},
         {3, 2, 1, 1.7f, 4.5f},
     },
     3,
     -1.0f},
    {3.0f,
     5,
     {
         {1, 3, 0, 0.0f, 0.0f},
         {1, 1, 1, 0.0f, 0.0f},
         {1, 2, 2, 0.0f, 7.0f},
     },
     3,
     -1.0f},
    {3.0f,
     1,
     {
         {5, 1, 2, 1.7f, 5.0f},
         {5, 3, 0, 1.7f, 5.0f},
         {5, 2, 1, 1.7f, 5.0f},
     },
     3,
     -1.0f},
    {3.0f,
     1,
     {
         {1, 2, 1, 0.0f, 0.5f},
         {1, 2, 2, 0.0f, 0.5f},
         {1, 2, 0, 0.0f, 0.7f},
         {1, 1, 1, 0.0f, 0.5f},
         {1, 1, 0, 0.0f, 0.5f},
         {1, 1, 2, 0.0f, 0.7f},
         {1, 3, 0, 0.0f, 0.5f},
         {1, 3, 1, 0.0f, 0.5f},
         {1, 3, 2, 0.0f, 0.7f},
     },
     9,
     -1.0f},
    {3.0f,
     5,
     {
         {1, 3, 0, 0.0f, 0.0f},
         {1, 1, 1, 0.0f, 0.0f},
         {1, 2, 2, 0.0f, 5.0f},
     },
     3,
     -1.0f},
};
/* Sniper settings of the last-stand game on the future level. */
StandSnipers futuresnipergrp = {0, 15.0f, 35.0f};
/* Distance squared within which a shot of each gun type is heard. */
float bulletSoundRadius[20] = {
    0.0f, 9.0f, 9.0f, 9.0f, 9.0f, 9.0f, 9.0f, 36.0f, 36.0f, 36.0f,
    36.0f, 36.0f, 36.0f, 36.0f, 36.0f, 36.0f, 36.0f, 0.0f, 0.0f, 0.0f,
};
/* Per-team flag bits, the protected characters and the registered pickup and drop points. */
int teamflag[5] = {0};
Prop *escort[5] = {0};
EnemySpawn bagspawn[6] = {{0}};
/* Character record of every character slot. */
Enemy *chr[108] = {0};
EnemySpawn weaponspawn[35] = {{0}};
EnemySpawn healthspawn[25] = {{0}};
EnemySpawn dropspawn[20] = {{0}};
EnemyBase bases[10] = {{0}};
/* Recorded explosions that characters react to. */
float aiexplosiondata[20][4] = {{0}};
/* Scratch points of the line tests. */
float gpos1[4] = {0};
float gpos2[4] = {0};
/* Names of the AI states, as the state debug print shows them. */
char enemyLongStateNames[][16] __attribute__((section(".rodata"))) = {
    "track target", "select target", "find bearings", "find my pad", "robot ai",  "ambush l",
    "ambush r",     "ambush c",      "pillar a",      "ambush wl",   "ambush wr",
};

__asm__(".include \"asm/data/enemy/enemy.c.0/sdata.s\"");


/**
 * Reset all enemy bookkeeping for a level restart.
 *
 * @behavior MUST clear the trigger pads, pickup tables, bases, escorts, explosion data and team
 *     flags, reset each character AI field and spawn point, and set the phase and attack timers to
 *     idle.
 * @note Quirk: the active character count is 0 on levels 6 and 101 to 104 and comes from the game
 *     parameters otherwise.
 */
void enemyRestart(void) {
    int i, j;
    totactivespawnedchars = 0;
    if (lvlevelnum == 6 || lvlevelnum == 101 || lvlevelnum == 102 || lvlevelnum == 103 || lvlevelnum == 104)
        numactivechars = 0;
    else
        numactivechars = curgameparms[2];
    clearDist(triggerpads, 0, 800);
    numtriggerpads = 0;
    updateplayer = 0;
    checksleepplayer = 0;
    checksleepframe = 4;
    updatedistindex = 0;
    currAIEventHandler = 0;
    clearDist(weaponspawn, 0, 280);
    numPickupWeapons = 0;
    clearDist(bagspawn, 0, 48);
    numPickupBags = 0;
    clearDist(healthspawn, 0, 200);
    numPickupHealth = 0;
    clearDist(dropspawn, 0, 160);
    numPickupDrops = 0;
    clearDist(bases, 0, 80);
    numBases = 0;
    clearDist(escort, 0, 20);
    numEscorts = 0;
    setup = 0;
    currentbase = 0;
    framecheck = 0;
    updatechr = 0;
    clearDist(aiexplosiondata, 0, 320);
    numExplosions = 0;
    totactivespawnedchars = 0;
    totalmaxactive = 0;
    for (i = 4; i >= 0; i--) teamflag[i] = 0;
    for (i = 0; i < numactivechars + lvnumplayers; i++) {
        chrinfo[i].hands[1].prop = 0;
        chrinfo[i].hands[0].prop = 0;
        chrinfo[i].bagprop = 0;
#ifndef VERSION_US_1_1
        chrinfo[i].pendingCombo = 0;
#endif
        chrinfo[i].combo = 0;
        for (j = 0; j < 33; j++) chrinfo[i].combos[j] = 0;
        chrinfo[i].stateFlags &= ~2;
        chrinfo[i].spawnfx = 0;
        chrinfo[i].effect = 0;
        chrinfo[i].skipSpawnfx = 1;
    }
    setup = lvGetLevelSetup(lvlevelnum);
    if (setup) {
        for (i = 0; i < setup->count; i++) {
            SpawnPoint *p = (SpawnPoint *)(sizeof(SpawnPoint) * i + (int)setup->points);
            p->active &= ~1;
            p->count = 0;
            p->alive = 0;
            p->timer = 0.0f;
        }
    }
    phase = 0;
    numphases = 0;
    snipergrp = 0;
    curattack = 0;
    attackloopnum = 0;
    attackchrnum = 0;
    phasedelay = -666.0f;
    phasetimer = 0.0f;
    attackchrdelay = 0.0f;
    sniperinterval = -666.0f;
    snipertarget = 0;
    curphase = 0;
    curphasehud = 1;
    maxchrs = 15;
}

/**
 * Reset the enemy module.
 *
 * @behavior MUST do the same work as enemyRestart.
 */
void enemyReset(void) {
    enemyRestart();
}


void lvGetChrTypeNumFromSetup(int i, int *a, int *b);
void chrPreload(int a, int b);

/**
 * Preload the character models that the level will spawn.
 *
 * @behavior MUST load the eleven setup characters in modes 6 and 7. Otherwise MUST load each
 *     character of the game parameters, and level 25 MUST load model 79.
 */
void enemyPreload(void) {
    int a, b;
    int i;
    if ((unsigned int)(curgameparms[18] - 6) < 2) {
        for (i = 0; i < 11; i++) {
            lvGetChrTypeNumFromSetup(i, &a, &b);
            chrPreload(a, b);
        }
    } else if (numactivechars > 0) {
        for (i = 0; ((EpGameParms *)curgameparms)->numchars > i; i++) {
            if (lvlevelnum == 25) {
                chrPreload(79, 79);
            } else {
                int t = ((EpGameParms *)curgameparms)->chrs[i + lvnumplayers];
                chrPreload(t, t);
            }
        }
    }
}

/* The EE passes coordinates in floating point registers independently of the integer arguments. */
Enemy *chrNew(int type, int head, int alt, int idx, float x, float y, float z, float angle,
                int pad, int bbox);
void chrSelectTeam(EnemyChr *c);
void obInstSetAnim(ChrInstance *model, int anim, float speed);
Prop *propNew(int type, float x, float y, float z, float angle);
void enemyPreCalcEnemyRoutes(void);
void lvInitStoryState(void);
void doorClose(int), doorLock(int), linkDisable(int);
void bgPortalDisable(int), bgPortalDisableFromRooms(int, int);
void exit(int);



/**
 * Spawn the level characters and run the per level setup.
 *
 * @behavior MUST build the characters from the setup list in mode 7 and from the game parameters
 *     in other modes, then set up teams, escorts, doors, routes and phases for the mode and level.
 * @note Quirk: the game exits with status 1 for mode 6 on a level without phase data.
 */
void enemySetup(void) {
    int i, type, head;
    setup = lvGetLevelSetup(lvlevelnum);
    if (curgameparms[18] == 4) {
        teamflag[1] |= 16;
        teamflag[2] |= 32;
    }
    if (curgameparms[18] == 7) {
        numactivechars = setup->charCount;
        for (i = 0; i < setup->charCount; ++i) {
            PatrolInfo *info = &setup->chars[i];
            lvGetChrTypeNumFromSetup(info->info[2] & 15, &type, &head);
            chr[i] = chrNew(type, head, 0, i + lvnumplayers, -8.0f, 1.0f, -10.9f, 0.0f,
                              padNumFromExtref(info->info[0]), 1);
            chrSelectTeam(CHR(chr[i]));
            if (head == 31 && (info->info[3] & 0x2000000))
                obInstSetAnim(INST(chr[i]), 476, 0.0f);
            else
                obInstSetAnim(INST(chr[i]), 3, 1.0f);
        }
    } else if (numactivechars > 0 && curgameparms[18] != 6) {
        for (i = 0; i < numactivechars; ++i) {
            if (lvlevelnum == 25) {
                chr[i] = chrNew(79, 79, 0, i + lvnumplayers, 0, 0, 0, 0, 10, 1);
                chrSelectTeam(CHR(chr[i]));
                obInstSetAnim(INST(chr[i]), 1, 0.0f);
            } else {
                int t = ((EpGameParms *)curgameparms)->chrs[i + lvnumplayers];
                chr[i] = chrNew(t, t, 0, i + lvnumplayers, 0, 0, 0, 0, 10, 1);
                chrSelectTeam(CHR(chr[i]));
                obInstSetAnim(INST(chr[i]), 3, 1.0f);
                if (curgameparms[20] & 1) {
                    int id = -1;
                    Prop *p;
                    switch (CHR(chr[i])->team) {
                    case 1: id = 427; break;
                    case 2: id = 429; break;
                    case 3: id = 428; break;
                    case 4: id = 430; break;
                    }
                    p = propNew(id, chr[i]->pos[0], chr[i]->pos[1] + 1.8f, chr[i]->pos[2], 0.0f);
                    p->flags10 |= 0x40000000;
                    chr[i]->gunData = p;
                    p->room = chr[i]->room;
                }
            }
        }
    }
    if (curgameparms[18] == 4) {
        escort[0] = 0;
        if (!numEscorts) {
            for (i = lvnumplayers; i < numactivechars + lvnumplayers; i++) {
                if (chrinfo[i].team == 1) {
                    enemyAddToEscortList(chrinfo[i].prop);
                    break;
                }
            }
        }
    }
    if (curgameparms[18] == 7) lvInitStoryState();
    if (curgameparms[18] != 7) {
        switch (lvlevelnum) {
        case 27:
            if (curgameparms[18] != 4) {
                doorOpen(3);
                doorLock(3);
                doorOpen(4);
                doorLock(4);
                doorClose(1);
                doorLock(1);
                doorClose(2);
                doorLock(2);
            } else {
                doorOpen(1);
                doorLock(1);
                doorOpen(2);
                doorLock(2);
                doorOpen(3);
                doorLock(3);
                doorOpen(4);
                doorLock(4);
                doorOpen(5);
                doorLock(5);
                doorOpen(6);
                doorLock(6);
                doorOpen(7);
                doorLock(7);
                doorOpen(8);
                doorLock(8);
            }
            break;
        case 8:
            if (curgameparms[18] == 6) {
                doorClose(1);
                doorClose(2);
                doorClose(3);
                doorClose(4);
                doorClose(5);
                doorOpen(6);
                doorClose(7);
                doorClose(8);
                doorClose(9);
                doorClose(10);
                doorClose(11);
                doorClose(12);
                doorClose(13);
                doorClose(14);
                doorLock(1);
                doorLock(2);
                doorLock(3);
                doorLock(4);
                doorLock(5);
                doorLock(6);
                doorLock(7);
                doorLock(8);
                doorLock(9);
                doorLock(10);
                doorLock(11);
                doorLock(12);
                doorLock(13);
                doorLock(14);
                linkDisable(padGetLinkNum(1092, 1095));
                linkDisable(padGetLinkNum(1098, 1102));
                linkDisable(padGetLinkNum(1081, 1008));
                linkDisable(padGetLinkNum(1193, 1194));
                linkDisable(padGetLinkNum(1185, 1186));
                linkDisable(padGetLinkNum(1128, 1388));
                linkDisable(padGetLinkNum(1152, 1154));
                linkDisable(padGetLinkNum(1036, 1035));
                linkDisable(padGetLinkNum(1265, 1035));
                linkDisable(padGetLinkNum(1040, 1039));
                linkDisable(padGetLinkNum(1040, 1337));
                linkDisable(padGetLinkNum(1360, 1198));
                linkDisable(padGetLinkNum(1194, 1357));
                linkDisable(padGetLinkNum(1128, 1388));
                bgPortalDisableFromRooms(92, 93);
                bgPortalDisableFromRooms(90, 69);
                bgPortalDisableFromRooms(71, 95);
                bgPortalDisableFromRooms(70, 95);
                bgPortalDisable(91);
                bgPortalDisable(92);
                bgPortalDisable(93);
                bgPortalDisableFromRooms(3, 18);
                bgPortalDisableFromRooms(5, 13);
                bgPortalDisableFromRooms(13, 14);
                bgPortalDisableFromRooms(86, 98);
                bgPortalDisableFromRooms(37, 31);
            }
            break;
        }
        enemyPreCalcEnemyRoutes();
    }
    if (curgameparms[18] == 6) {
        numactivechars = 0;
        switch (lvlevelnum) {
        case 9:
            phase = (int)planetphase;
            numphases = 7;
            snipergrp = (int)&planetsnipergrp;
            break;
        case 5:
            phase = (int)industrialphase;
            numphases = 6;
            snipergrp = (int)&industrialsnipergrp;
            break;
        case 12:
            phase = (int)futurephase;
            numphases = 6;
            snipergrp = (int)&futuresnipergrp;
            break;
        case 8:
            phase = (int)mansionphase;
            numphases = 5;
            snipergrp = (int)&mansionsnipergrp;
            break;
        default:
            exit(1);
        }
    }
}


void updatePlayerPadPos(void);
void playerCampingDetection(void);
int lvGetOverseerState(void);
float lvGetOverseerBackSleepTime(void);
int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit,
               float *normal, int *last, int mask, void *ignore, int *panes);

/**
 * Run the AI work done before the characters tick.
 *
 * @behavior MUST run one level event handler, update pad positions and camping detection, test
 *     line of sight for one character, refresh room visibility and put unseen hunters to sleep.
 * @note Quirk: the line test mask is 112 for sleep and player checks and 48 for other targets. A
 *     sleeping character is checked once per four frames.
 */
void aiTickBefore(void) {
    int i, j, k, found, stop;
    int last;
    EnemyChr *c;
    Enemy *hit = 0; register Enemy *target __asm__("$6"); Enemy *goal;
    float delta[3], sleep[3], from[3];

    if (numactivechars > totalmaxactive) totalmaxactive = numactivechars;
    if (setup->handlerCount > 0) {
        int idx = currAIEventHandler;
        void (*call)(void) = setup->handlers[idx];
        currAIEventHandler = idx + 1;
        call();
        if (currAIEventHandler >= setup->handlerCount) currAIEventHandler = 0;
    }
    updatePlayerPadPos();
    playerCampingDetection();
    if (!numactivechars) return;
    if (--checksleepframe <= 0) {
        checksleepframe = 4;
        found = 0; stop = 0;
        do {
            c = CHR(chr[checksleepplayer]);
            if (c->behavior == 8192) {
                found = 1; stop = 1;
            } else if (++checksleepplayer >= numactivechars) {
                checksleepplayer = 0;
                stop = 1;
            }
        } while (!stop);
        if (found) {
            Enemy *e = (Enemy *)c->prop;
            int flags;
            EnemyChr *player = CHR(((Enemy *)players->prop));
            flags = e->flags10;
            e->flags10 &= ~32;
            sleep[0] = e->pos[0];
            sleep[1] = e->pos[1] + 1.6f;
            sleep[2] = e->pos[2];
            delta[0] = players->feet[0] - sleep[0];
            delta[1] = player->shotOrigin[1] - 0.2f - sleep[1];
            delta[2] = players->feet[2] - sleep[2];
            if (bgLineTest(e->room, sleep, delta, 0, 0, 0, 0, 112, (void *)1, 0) == c->target) {
                c->targetVisible = 1;
                enemyFromSleepToAwake((Enemy *)c->prop);
            } else {
                c->targetVisible = 0;
                if (c->shotClock > 1) c->shotClock = 0;
            }
            c->prop->flags10 = flags | 32;
        }
    } else {
        found = 0; stop = 0;
        do {
            c = CHR(chr[updateplayer]);
            goal = (Enemy *)c->target;
            target = goal;
            if (goal && (goal->type & 0x149) && c->behavior != 8192 && c->behavior) {
                found = 1; stop = 1;
            } else if (++updateplayer >= numactivechars) {
                updateplayer = 0;
                stop = 1;
            }
        } while (!stop);
        if (found) {

            from[0] = c->shotOrigin[0];
            from[1] = c->shotOrigin[1];
            from[2] = c->shotOrigin[2];
            chr[updateplayer]->flags10 &= ~32;
            switch (target->type) {
            case 8:
                delta[0] = goal->pos[0] - from[0];
                delta[1] = CHR(goal)->shotOrigin[1] - 0.2f - from[1];
                delta[2] = goal->pos[2] - from[2];
                hit = (Enemy *)bgLineTest(chr[updateplayer]->room, from, delta, 0, 0, 0, 0, 112, (void *)1, 0);
                goal = (Enemy *)c->target;
                break;
            case 1:
            case 64:
                if (target->id == 201 || target->id == 202) {
                    delta[0] = goal->pos[0] + goal->boundsCenter[0] - from[0];
                    delta[1] = goal->pos[1] + 0.25f - from[1];
                    delta[2] = goal->pos[2] + goal->boundsCenter[2] - from[2];
                } else {
                    delta[0] = goal->pos[0] + goal->boundsCenter[0] - from[0];
                    delta[1] = goal->pos[1] + goal->boundsCenter[1] - from[1];
                    delta[2] = goal->pos[2] + goal->boundsCenter[2] - from[2];
                }
                gpos1[0] = from[0];
                gpos1[1] = from[1];
                gpos1[2] = from[2];
                gpos2[0] = from[0] + delta[0];
                gpos2[1] = from[1] + delta[1];
                gpos2[2] = from[2] + delta[2];
                hit = (Enemy *)bgLineTest(chr[updateplayer]->room, from, delta, 0, 0, 0, 0, 48, 0, 0);
                goal = (Enemy *)c->target;
                break;
            case 256:
                delta[0] = goal->pos[0] - from[0];
                delta[1] = goal->pos[1] + 0.5f - from[1];
                delta[2] = goal->pos[2] - from[2];
                gpos1[0] = from[0];
                gpos1[1] = from[1];
                gpos1[2] = from[2];
                gpos2[0] = from[0] + delta[0];
                gpos2[1] = from[1] + delta[1];
                gpos2[2] = from[2] + delta[2];
                hit = (Enemy *)bgLineTest(chr[updateplayer]->room, from, delta, 0, 0, 0, 0, 48, 0, 0);
                goal = (Enemy *)c->target;
                break;
            }
            if (hit == goal) c->targetVisible = 1;
            else if (hit && hit->type == 8) {
                if (c->behavior == 8 && CHR(hit)->team != c->team && curgameparms[18] == 3) {
                    if (CHR(hit)->chrnum < lvnumplayers && players[CHR(hit)->chrnum].campTimer > 4) {
                        c->targetVisible = 0;
                        if (c->shotClock > 1) c->shotClock = 0;
                    } else {
                        c->target = (int)hit;
                        c->targetVisible = 1;
                    }
                } else if (curgameparms[18] != 7 && (c->stateFlags & 1) && CHR(hit)->team != c->team) {
                    c->target = (int)hit;
                    c->targetVisible = 1;
                }
            } else {
                c->targetVisible = 0;
                if (c->shotClock > 1) c->shotClock = 0;
            }
            chr[updateplayer]->flags10 |= 32;
#ifndef VERSION_US_1_1
            c->stateFlags |= 0x4000;
#endif
            if (invisible) c->targetVisible = 0;
        } else {
            c->targetVisible = 0;
            if (c->shotClock > 1) c->shotClock = 0;
        }
        if (found && ++updateplayer >= numactivechars) updateplayer = 0;
    }
    if (++updatedistindex >= numactivechars + lvnumplayers) updatedistindex = 0;
    for (i = 0; i < numactivechars; i++) {
        Enemy *actor = chr[i];
        c = CHR(actor);
        actor->flags10 &= ~0xf000000;
        if (c->hands[1].prop) c->hands[1].prop->flags10 &= ~0xf000000;
        if (c->hands[0].prop) c->hands[0].prop->flags10 &= ~0xf000000;
        for (j = 0; j < lvnumplayers; j++) {
            for (k = 0; k < players[j].numRooms; k++) {
                if (players[j].rooms[k] == chr[i]->room) {
                    chr[i]->flags10 |= 0x1000000 << j;
                    if (c->hands[1].prop) c->hands[1].prop->flags10 |= 0x1000000 << j;
                    if (c->hands[0].prop) c->hands[0].prop->flags10 |= 0x1000000 << j;
                    if (chr[i]->attached) ((ChrInstance *)chr[i]->attached)->prop->flags10 |= 0x1000000 << j;
                }
            }
        }
    }
    last = -1;
    for (j = 0; j < lvnumplayers; j++) {
        for (k = 0; k < numtriggerpads; k++) {
            if (chrinfo[j].curpad == ((int (*)[2])triggerpads)[k][0]) {
                last = k;
                c = &chrinfo[((int (*)[2])triggerpads)[k][1]];
                c->prop->flags10 |= 0x1000000 << j;
                if (c->hands[1].prop) c->hands[1].prop->flags10 |= 0x1000000 << j;
                if (c->hands[0].prop) c->hands[0].prop->flags10 |= 0x1000000 << j;
                if (c->prop->attached) ((ChrInstance *)c->prop->attached)->prop->flags10 |= 0x1000000 << j;
            }
        }
    }

    if (last != -1) {
        if (numtriggerpads > 1) {
            int (*pads)[2] = (int (*)[2])triggerpads;
            int end = numtriggerpads - 1;
            pads[last][0] = pads[end][0];
            /* Copy the character index at the same stride as the pad number. */
            pads = (int (*)[2])((char *)pads + sizeof(int));
            pads[last][0] = pads[end][0];
        }
        numtriggerpads--;
    }
    if (curgameparms[18] == 7 && lvGetOverseerState()) {
        for (i = lvnumplayers; i < numactivechars + lvnumplayers; i++) {
            unsigned mask = 0x69c84c;
            c = &chrinfo[i];
            if (((c->behavior & mask) || c->behavior == 0x1000000) && c->target &&
                !c->targetVisible && !(c->prop->flags10 & 0xf000000) && c->idleTimer > lvGetOverseerBackSleepTime()) {
                c->stateFlags |= 0x800;
                c->queuedBehavior = c->behavior; c->prevBehavior = c->behavior;
                c->behavior = 8192;
                c->stateSeconds = 0; c->idleTimer = 0;
            }
        }
    }
}


void statsAdd(int, int, float);
char *strncpy(char *, const char *, unsigned int);
void checkProgress(Enemy *e);
void enemyCheckSpawnfx(EnemyChr *c);
void updatePos(Enemy *e);
void setAnimation(Enemy *e);
int curAnim(Enemy *e, int anim);
void attack(Enemy *e);
void enemyDefend(Enemy *e);
void trackTarget(Enemy *e);
void followTarget(Enemy *e);
void selectTarget(Enemy *e);
void dying(Enemy *e);
void spawn(Enemy *e);
void findweapon(Enemy *e);
void findbearings(Enemy *e);
void findmypad(Enemy *e);
void robotAI(Enemy *e);
void enemyPatrol(Enemy *e);
void enemySleep(Enemy *e);
void enemyAwake(Enemy *e);
void enemyAmbushLeft(Enemy *e);
void enemyAmbushRight(Enemy *e);
void enemyAmbushCrouch(Enemy *e);
void enemyPillarAlien(Enemy *e);
void enemySnipe1(Enemy *e);
void enemyAmbushWallLeft(Enemy *e);
void enemyAmbushWallRight(Enemy *e);
void enemyWindow(Enemy *e);
void enemyNoRoute(Enemy *e);
#ifdef VERSION_EU
#define ENEMY_FPS 50.0f
#else
#define ENEMY_FPS 60.0f
#endif
/**
 * Run one frame of a character.
 *
 * @behavior MUST advance the character timers by the frame time, apply the animation flag rules
 *     and call the handler of the current state.
 * @param e Character to update.
 * @note Quirk: the frame rate is 50 on EU and 60 elsewhere. State 0 writes the dead state name and
 *     clears the visibility flags.
 */
void enemyTick(Enemy *e) {
    EnemyChr *c = CHR(e);
    float step;
    int flags;
    if (!numactivechars) return;
    if (!c->behavior) {
        c->prop->flags10 &= ~0xf000000;
        c->prop->flags10 &= ~32u;
        strncpy(c->stateName, enemyStateNames[0], 30);
        return;
    }
    step = updateframesf / ENEMY_FPS;
    c->stateSeconds += step;
    c->stuckTimer += step;
    c->hitTimer += step;
    c->shotClock += step;
    c->raiseTimer += step;
    c->tauntTimer += step;
    if (c->behavior != 8192 && c->behavior != 0x20000) c->idleTimer += step;
    if (c->behavior != 16) statsAdd(65, c->chrnum, updateframesf * (1.0f / ENEMY_FPS));
#ifndef VERSION_US_1_1
    if (c->spawnfx && ((SpawnFxGroup *)c->spawnfx)->locked) {
        updatePos(e);
        return;
    }
#endif
    if (c->behavior != 16) checkProgress(e);
    enemyCheckSpawnfx(c);
    if (c->behavior == 0x20000) c->animFlags &= ~16;
    else {
        if ((c->stateFlags & 2) && !(c->animFlags & 16) && c->raiseTimer > 1.0f - c->slowness) {
            c->animFlags |= 16;
            c->raiseTimer = 0;
        }
        if (!(c->stateFlags & 2) && (c->animFlags & 16) && c->raiseTimer > c->slowness * 5.0f) {
            c->animFlags &= ~16;
            c->raiseTimer = 0;
        }
#ifdef VERSION_US_1_1
        if (c->behavior != 0x100000 && !curAnim(e, 449) && !curAnim(e, 477) && !curAnim(e, 478) && !(c->animFlags & 4))
#else
        if (!(c->behavior & 0x180000) && !curAnim(e, 449))
#endif
        {
            if (c->behavior == 4) {
                flags = c->animFlags;
                if (flags & 8) c->animFlags = flags | 16;
            }
        } else {
            flags = c->animFlags;
            c->animFlags = flags | 16;
        }
    }
    switch ((unsigned)c->behavior) {
    case 0x2:
        strncpy(c->stateName, enemyStateNames[1], 30);
        updatePos(e);
        setAnimation(e);
        attack(e);
        break;
    case 0x4:
        strncpy(c->stateName, enemyStateNames[2], 30);
        updatePos(e);
        setAnimation(e);
        enemyDefend(e);
        break;
    case 0x8:
        strncpy(c->stateName, enemyLongStateNames[0], 30);
        updatePos(e);
        trackTarget(e);
        setAnimation(e);
        break;
    case 0x800:
        strncpy(c->stateName, enemyStateNames[3], 30);
        updatePos(e);
        followTarget(e);
        setAnimation(e);
        break;
    case 0x80:
        strncpy(c->stateName, enemyLongStateNames[1], 30);
        updatePos(e);
        selectTarget(e);
        setAnimation(e);
        break;
    case 0x10:
        strncpy(c->stateName, enemyStateNames[4], 30);
        updatePos(e);
        dying(e);
        setAnimation(e);
        break;
    case 0x20:
        strncpy(c->stateName, enemyStateNames[5], 30);
        spawn(e);
        break;
    case 0x40:
        strncpy(c->stateName, enemyStateNames[6], 30);
        updatePos(e);
        findweapon(e);
        setAnimation(e);
        break;
    case 0x100:
        strncpy(c->stateName, enemyLongStateNames[2], 30);
        updatePos(e);
        findbearings(e);
        setAnimation(e);
        break;
    case 0x200:
        strncpy(c->stateName, enemyLongStateNames[3], 30);
        updatePos(e);
        findmypad(e);
        setAnimation(e);
        break;
    case 0x400:
        strncpy(c->stateName, enemyLongStateNames[4], 30);
        robotAI(e);
        break;
    case 0x10000:
        strncpy(c->stateName, enemyStateNames[7], 30);
        updatePos(e);
        enemyPatrol(e);
        setAnimation(e);
        break;
    case 0x2000:
        strncpy(c->stateName, enemyStateNames[8], 30);
        enemySleep(e);
        break;
    case 0x20000:
        strncpy(c->stateName, enemyStateNames[9], 30);
        updatePos(e);
        enemyAwake(e);
        break;
    case 0x8000:
        strncpy(c->stateName, enemyLongStateNames[5], 30);
        updatePos(e);
        enemyAmbushLeft(e);
        break;
    case 0x4000:
        strncpy(c->stateName, enemyLongStateNames[6], 30);
        updatePos(e);
        enemyAmbushRight(e);
        break;
    case 0x80000:
        strncpy(c->stateName, enemyLongStateNames[7], 30);
        updatePos(e);
        enemyAmbushCrouch(e);
        setAnimation(e);
        break;
    case 0x2000000:
        strncpy(c->stateName, enemyLongStateNames[8], 30);
        if (c->stateId > 0) updatePos(e);
        enemyPillarAlien(e);
        break;
    case 0x100000:
        strncpy(c->stateName, enemyStateNames[10], 30);
        updatePos(e);
        enemySnipe1(e);
        setAnimation(e);
        break;
    case 0x400000:
        strncpy(c->stateName, enemyLongStateNames[9], 30);
        updatePos(e);
        enemyAmbushWallLeft(e);
        break;
    case 0x200000:
        strncpy(c->stateName, enemyLongStateNames[10], 30);
        updatePos(e);
        enemyAmbushWallRight(e);
        break;
    case 0x1000000:
        strncpy(c->stateName, enemyStateNames[11], 30);
        updatePos(e);
        enemyWindow(e);
        setAnimation(e);
        break;
    case 0x4000000:
        strncpy(c->stateName, enemyStateNames[12], 30);
        updatePos(e);
        enemyNoRoute(e);
        setAnimation(e);
        break;
    default:
        strncpy(c->stateName, enemyStateNames[13], 30);
        break;
    }
    if (c->behavior != c->prevBehavior) {
        switch ((unsigned)c->behavior) {
        case 2:
        case 0x4000000:
            c->stateId = 0;
            break;
        case 8:
        case 16:
            break;
        }
        c->prevBehavior = c->behavior;
    }
}

/**
 * End the enemy module.
 *
 * @behavior MUST do nothing.
 */
void enemyEnd(void) {
}

/**
 * Free a finished spawn effect.
 *
 * @behavior MUST free the effect and clear the pointer when its state word is 2.
 * @param c Character record that holds the effect pointer.
 */
void enemyCheckSpawnfx(EnemyChr *c) {
    int *fx = c->spawnfx;
    if (fx != 0) {
        switch (fx[1]) {
        case 0:
        case 1:
            break;
        case 2:
            specialfxFreeSpawn(fx);
            c->spawnfx = 0;
            break;
        }
    }
}

void rotateChr(Enemy *e);
void enemyCheckValidPad(int idx);
void enemySetRoom(Enemy *, int);
void chrSelectDeathAnim(Enemy *, int, int, int, int, int);
int curAnimComplete(ChrInstance *model);
void setAnim(Enemy *, int, float, float);
int checkSide(Enemy *, float *, float);
void chrAddFloorMoveToPos(int, float *, float *);
int moveTestDoSlide(int, float *, float *, int *, int, float, float);
float sqrtf(float);
void matrixRotY(float *, float);
void matrixVecRotAligned(float *, EnemyVec *);

/**
 * Move a character by its animation and speed for one frame.
 *
 * @behavior MUST apply fall or root motion, collide and slide, keep the floor height, update the
 *     room, turn the character and adjust its speed.
 * @param e Character to move.
 * @note A character that lands while dead enters the dying state.
 */
void updatePos(Enemy *e) {
    float m[16];
    EnemyVec v;
    float pos[3], d[3];
    EnemyChr *c = CHR(e);
    int idx = c - chrinfo;
    v.x = INST(e)->a.x;
    v.y = INST(e)->a.y;
    v.z = INST(e)->a.z;
    if (c->animFlags & 0x1000) {
        register Enemy *room __asm__("$4");
        int reset;
        double speed;
#ifdef VERSION_EU
        c->fallSpeed -= updateframesf * 0.012f;
#else
        c->fallSpeed -= updateframesf * 0.01f;
#endif
        if (c->fallSpeed < -0.2f) c->fallSpeed = -0.2f;
        v.x = 0;
        v.y = 0;
        speed = c->speed;
        if (speed < 0) speed = 0.0 - speed;
        v.z = (speed + 0.1f) * 0.6f * updateframesf / (double)ENEMY_FPS;
        matrixRotY(m, e->yaw * 3.1415927f / 180.0f);
        matrixVecRotAligned(m, &v);
        pos[0] = e->pos[0] + v.x;
        pos[1] = e->pos[1] + c->fallSpeed * updateframesf;
        pos[2] = e->pos[2] + v.z;
        if ((moveTestDoSlide(idx, e->pos, pos, 0, 1, 1.8f, currentplayer->radius) & 1) ||
            (curAnim(e, 469) && curAnimComplete(INST(e)))) {
            c->animFlags &= ~0x1000;
            if (c->animFlags & 0x20) {
                if (updateframesi > 0) soundStart(206, (int *)e->pos);
                chrSelectDeathAnim(e, -1, 0, 0, 0, 0);
                c->stateFlags |= 0x2000;
                c->prevBehavior = c->behavior;
                c->behavior = 16;
                c->stateSeconds = 0;
                return;
            }
            enemyCheckValidPad(c->chrnum);
            room = e;
            reset = 1;
        } else {
            room = e;
            reset = 0;
        }
        enemySetRoom(room, reset);
        c->stateFlags &= ~0x200u;
        __asm__("" ::: "memory");
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
    } else if (v.x != 0 || v.y != 0 || v.z != 0) {
        if ((e->flags10 & 0xf000000) || (c->behavior & 0x68c000)) {
            if (c->stateFlags & 0x200) enemySetRoom(e, 1);
            matrixRotY(m, e->yaw * 3.1415927f / 180.0f);
            matrixVecRotAligned(m, &v);
            pos[0] = e->pos[0] + v.x;
            pos[2] = e->pos[2] + v.z;
            if ((unsigned)(INST(e)->a.anim - 566) < 41) {
                if (e->pos[1] - 1.0f < c->floorHeight) e->pos[1] = c->floorHeight - 0.59f;
                pos[1] = e->pos[1] + v.y;
                if (pos[1] < c->floorHeight) pos[1] = c->floorHeight;
            } else pos[1] = c->floorHeight;
            if ((unsigned)(INST(e)->a.anim - 524) < 2 && e->pos[1] < c->floorHeight)
                e->pos[1] = c->floorHeight;
            chrAddFloorMoveToPos(idx, pos, &e->yaw);
            c->floorBeforeMove = c->floorHeight;
            if (!(moveTestDoSlide(idx, e->pos, pos, 0, 1, 1.8f, currentplayer->radius) & 1) &&
                c->floorBeforeMove - c->floorHeight > 0.85f && !(c->stateFlags & 0x2000)) {
                e->pos[0] = pos[0];
                e->pos[1] -= 0.01f;
                e->pos[2] = pos[2];
                c->animFlags |= 0x1000;
                setAnim(e, 469, 0.25f, 1.0f);
                if (c->floorBeforeMove - c->floorHeight > 7.0f) {
                    INST(e)->b.frame = 1.0f;
                    if ((c->animFlags & 0x20) && (lvlevelnum == 24 || lvlevelnum == 5) && updateframesi > 0)
                        soundStart(205, (int *)e->pos);
                }
                c->fallSpeed = 0;
            } else {
                e->pos[0] = pos[0];
                e->pos[1] = pos[1];
                e->pos[2] = pos[2];
            }
            c->stateFlags &= ~0x200u;
            enemySetRoom(e, 0);
        } else {
            c->stateFlags |= 0x200;
            if (c->behavior & 0x300) {
                c->floorHeight = e->pos[1];
                enemySetRoom(e, 1);
            } else if ((c->behavior & 0x1084c) && c->curpad >= 0) {
                float scale;
                float inv;
                float len;
                float vx;
                float vy;
                float vz;
                d[0] = c->walkTarget[0] - e->pos[0];
                d[1] = c->walkTarget[1] + 0.2f - e->pos[1];
                d[2] = c->walkTarget[2] - e->pos[2];
                len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
                inv = 1.0f / len;
                vx = v.x * v.x;
                vy = v.y * v.y;
                vz = v.z * v.z;
                __asm__("" : : "f"(inv), "f"(vx + vy + vz));
                scale = inv * sqrtf(vx + vy + vz);
                if (scale < 0.001f) scale = 0;
                e->pos[0] += d[0] * scale;
                e->pos[1] += d[1] * scale;
                e->pos[2] += d[2] * scale;
                c->floorHeight = e->pos[1];
                enemySetRoom(e, 0);
            }
        }
    }
    if (c->behavior != 0x400000 && c->behavior != 0x200000) rotateChr(e);
    if (c->animFlags & 0x403) {
        if (c->animFlags & 2) {
            if (c->animFlags & 0x40) {
                if (c->speed > 0) {
                    c->speed -= c->acceleration;
                    if (c->speed < 0) c->speed = 0;
                } else if (c->speed < 0) {
                    c->speed += c->acceleration;
                    if (c->speed > 0) c->speed = 0;
                }
            } else if (checkSide(e, &c->testPoint[0], 0)) c->speed -= c->acceleration;
            else c->speed += c->acceleration;
        } else c->speed += c->acceleration;
        if (c->speed > c->speedLimit) c->speed = c->speedLimit;
        if (c->speed < -c->speedLimit) c->speed = -c->speedLimit;
    } else if (c->animFlags & 0x80) {
        if (c->animFlags & 0x10) c->speedLimit = c->walkSpeed;
        else c->speedLimit = c->runSpeed;
        c->speed -= c->acceleration;
        if (c->speed > c->speedLimit) c->speed = c->speedLimit;
        if (c->speed < -c->speedLimit) c->speed = -c->speedLimit;
    } else if (c->animFlags & 8) {
        if (c->speed > 0) {
            c->speed -= c->acceleration;
            if (c->speed < 0) c->speed = 0;
        } else if (c->speed < 0) {
            c->speed += c->acceleration;
            if (c->speed > 0) c->speed = 0;
        }
    }
}

double atan2(double, double);
float atan2f(float, float);
float anglediff(float, float);

/**
 * Turn a character toward its move goal and aim at its target.
 *
 * @behavior MUST step the heading, body facing and aim pitch toward their goals at the turn rate
 *     and MUST NOT turn during falls and death animations.
 * @param e Character to turn.
 * @hazard State 4 with the stand flag reads before the drop table when the team has no drop.
 */
void rotateChr(Enemy *e) {
    float vec[3];
    EnemyChr *c = CHR(e);
    float facing = -999.0f;
    float dx, dz, angle, delta, step, inv;
    double mag;
    int anim;
    Enemy *target;
    while (e->yaw < 0) e->yaw += 360.0f;
    if (c->animFlags & 0x1000) return;
    target = (Enemy *)c->target;
    if (target) {
        dx = target->pos[0] - e->pos[0];
        dz = target->pos[2] - e->pos[2];
        if (c->behavior & 0x600000) facing = atan2(-dx, -dz) * 180.0 / 3.1415927f;
        else facing = atan2(dx, dz) * 180.0 / 3.1415927f;
        if (facing < 0) facing += 360.0f;
        c->targetAngle = anglediff(e->yawMin, facing);
    } else c->targetAngle = -999.0f;
    dx = c->walkTarget[0] - e->pos[0];
    dz = c->walkTarget[2] - e->pos[2];
    if (c->animFlags & 0x80) angle = atan2(-dx, -dz) * 180.0 / 3.1415927f;
    else angle = atan2(dx, dz) * 180.0 / 3.1415927f;
    if (angle < 0) angle += 360.0f;
    c->moveAngle = anglediff(e->yaw, angle);
    anim = INST(e)->a.anim;
    if ((unsigned)(anim - 566) < 41 || anim == 472 || anim == 471 ||
        anim == 510 || anim == 509 || (unsigned)(anim - 524) < 6) return;
    if (c->behavior == 0x20000) {
        c->moveAngle = c->targetAngle = anglediff(e->yawMin, levelpads[c->curpad].heading);
        facing = levelpads[c->curpad].heading;
    }
    if (c->behavior == 4 && (c->animFlags & 8)) {
        int i, idx = -1;
        for (i = 0; i < numPickupDrops; ++i) {
            if (c->team == ((NewPickupData *)((Prop *)dropspawn[i].prop)->door)->team) {
                idx = i;
                break;
            }
        }
        c->moveAngle = c->targetAngle = anglediff(e->yawMin, levelpads[((NewPickupData *)((Prop *)dropspawn[idx].prop)->door)->lastPadnum].heading);
        facing = levelpads[((NewPickupData *)((Prop *)dropspawn[idx].prop)->door)->lastPadnum].heading;
    }
    delta = anglediff(e->yaw, facing);
    if (c->animFlags & 0x583) goto rotate;
    if (c->animFlags & 0x208) {
        mag = delta;
        if (mag < 0.0) mag = 0.0 - mag;
        if (mag >= 46.0) {
        rotate:
            delta = c->moveAngle;
            mag = delta;
            if (mag < 0.0) mag = 0.0 - mag;
            step = c->turnRate * updateframesf;
            if (mag > step) {
                if (delta > 0) e->yawMax += step;
                else e->yawMax -= step;
            } else e->yawMax += delta;
            if (e->yawMax > 360.0f) e->yawMax -= 360.0f;
            if (e->yawMax < 0.0f) e->yawMax += 360.0f;
        }
    }
    if (c->target && c->targetVisible && !(c->behavior & 0x61c000)) {
        delta = anglediff(e->yaw, facing);
        mag = delta;
        if (mag < 0.0) mag = 0.0 - mag;
        if (mag > 46.0) {
            if (delta > 0) {
                angle = e->yaw + 46.0f;
                if (angle > 360.0f) angle -= 360.0f;
            } else {
                angle = e->yaw - 46.0f;
                if (angle < 0) angle += 360.0f;
            }
        } else angle = facing;
    } else angle = e->yawMax;
    delta = anglediff(e->yawMin, angle);
    mag = delta;
    if (mag < 0.0) mag = 0.0 - mag;
    step = c->turnRate * updateframesf;
    if (mag > step) {
        if (delta > 0) e->yawMin += step;
        else e->yawMin -= step;
    } else e->yawMin += delta;
    if (e->yawMin > 360.0f) e->yawMin -= 360.0f;
    if (e->yawMin < 0.0f) e->yawMin += 360.0f;
    {
        Enemy *aimTarget = (Enemy *)c->target;
        register Enemy *aimPoint __asm__("$5") = aimTarget;
        if (aimTarget && c->targetVisible && c->behavior != 0x20000) {
            switch (aimTarget->type) {
            case 8: {
                int id = c->hands[1].type;
                if ((id == 8 || id == 11 || id == 13 || id == 25 || (unsigned)(id - 14) < 5) &&
                    aimTarget->pos[1] < e->pos[1] - 0.1f) {
                    vec[0] = aimPoint->pos[0] - c->shotOrigin[0];
                    vec[1] = aimPoint->pos[1] - c->shotOrigin[1];
                    vec[2] = aimPoint->pos[2] - c->shotOrigin[2];
                } else {
                    vec[0] = aimTarget->pos[0] - c->shotOrigin[0];
                    vec[1] = CHR(aimTarget)->shotOrigin[1] - c->shotOrigin[1];
                    vec[2] = aimTarget->pos[2] - c->shotOrigin[2];
                }
                break;
            }
            case 1: case 64:
                if ((unsigned)(aimTarget->id - 201) < 2) {
                    vec[0] = aimPoint->pos[0] + aimPoint->boundsCenter[0] - c->shotOrigin[0];
                    vec[1] = aimPoint->pos[1] - c->shotOrigin[1];
                    vec[2] = aimPoint->pos[2] + aimPoint->boundsCenter[2] - c->shotOrigin[2];
                } else {
                    vec[0] = aimPoint->pos[0] + aimPoint->boundsCenter[0] - c->shotOrigin[0];
                    vec[1] = aimPoint->pos[1] + aimPoint->boundsCenter[1] - c->shotOrigin[1];
                    vec[2] = aimPoint->pos[2] + aimPoint->boundsCenter[2] - c->shotOrigin[2];
                }
                break;
            case 256:
                vec[0] = aimTarget->pos[0] - c->shotOrigin[0];
                vec[1] = aimTarget->pos[1] + 0.5f - c->shotOrigin[1];
                vec[2] = aimTarget->pos[2] - c->shotOrigin[2];
                break;
            }
            inv = 1.0f / sqrtf(vec[0]*vec[0] + vec[1]*vec[1] + vec[2]*vec[2]);
            vec[0] *= inv;
            vec[1] *= inv;
            vec[2] *= inv;
            angle = atan2f(vec[1], sqrtf(vec[0]*vec[0] + vec[2]*vec[2])) * 180.0f / 3.1415927f;
        } else angle = 0;
    }
    delta = anglediff(c->aimPitch, angle);
    mag = delta;
    if (mag < 0.0) mag = 0.0 - mag;
    step = c->turnRate * 0.25f * updateframesf;
    if (mag > step) {
        if (delta > 0) c->aimPitch += step;
        else c->aimPitch -= step;
    } else c->aimPitch += delta;
#ifndef VERSION_US_1_1
    if (c->aimPitch < 0.3f && (curAnim(e, 477) || curAnim(e, 478))) c->aimPitch = 0.3f;
#endif
    c->facing = e->yawMin;
}


int curAnimSlot1(Enemy *, int);
int curAnimSlot2(Enemy *, int);
void curAnimSpeed(ChrInstance *, float);
void extractAnimRoot(Enemy *, float *, float *, float *, int);
void gunChrFire(Enemy *, int *, int, int);
unsigned int newrnd(void);

int enemyFiredAt(Enemy *);
void setZombieAnimation(Enemy *);
void setTimeSplitterAnimation(Enemy *);

#define ENEMY_RANDOM (newrnd() * (1.0f / 4294967296.0f))
#define START_ANIM(id) if (!curAnim(e, id)) setAnim(e, id, blend, 1.0f)
#ifdef VERSION_US_1_1
#define IDLE_REACTION_CHANCE 0.4f
#define CROUCH_IDLE() START_ANIM(113)
#else
#define IDLE_REACTION_CHANCE 0.1f
#define CROUCH_IDLE() \
    if ((c->behavior & 0x80000) && !curAnimBases((struct AnimChr *)e, 113)) setAnim(e, 113, 0.4f, 1.0f); \
    else START_ANIM(113)
#endif
#define REACTING() (curAnim(e, 460) || curAnim(e, 462) || curAnim(e, 463) || curAnim(e, 464))
#define CHOOSE_IDLE() \
    if (c->speed <= INST(e)->a.speed * 0.25f * ENEMY_FPS * c->acceleration) { \
        if (c->animFlags & 4) { \
            CROUCH_IDLE(); \
        } else if (enemyFiredAt(e) && !REACTING() && ENEMY_RANDOM < IDLE_REACTION_CHANCE) { \
            if (c->bagprop) setAnim(e, 463, blend, 1.0f); \
            else if (!c->hands[1].prop) setAnim(e, 460, blend, 1.0f); \
            else if (guns[c->hands[1].type].flags & 2) setAnim(e, 464, blend, 1.0f); \
            else setAnim(e, 462, blend, 1.0f); \
        } else if (!curAnim(e, 3) && !REACTING()) setAnim(e, 3, blend, 1.0f); \
    }
#define TURNING(id) (curAnimSlot1(e, id) && INST(e)->a.done)
#define LEAVING_TURN(id) (TURNING(id) && !curAnimSlot2(e, id))

/**
 * Pick the animation and playback speed of a character.
 *
 * @behavior MUST choose by mode and animation flags and MUST match the playback speed to the
 *     ground speed.
 * @param e Character to animate.
 */
void setAnimation(Enemy *e) {
    EnemyChr *c = CHR(e);
    float start, end, frames, distance, blend, angle, scale;
    double d;
    if (c->animFlags & 0x200) {
        if (curAnimComplete(INST(e)) && (pAnimations[INST(e)->a.anim][3] & 1))
            c->animFlags = c->previousAnimFlags;
        return;
    }
    if (c->mode == 1) {
        setZombieAnimation(e);
        return;
    }
    if (c->animFlags & 0x1020) return;
    if (c->mode == 2) {
        setTimeSplitterAnimation(e);
        return;
    }
    if (c->animFlags & 0x100) {
        if (curAnimComplete(INST(e))) c->animFlags &= ~0x100;
        return;
    }
    if (c->animFlags & 0x400) {
        if (!curAnim(e, 450) && !curAnim(e, 452) && !curAnim(e, 453) && !curAnim(e, 454)) {
            if (c->hands[1].prop) {
                if (ENEMY_RANDOM < 0.5f) setAnim(e, 453, 0.25f, 1.0f);
                else setAnim(e, 454, 0.25f, 1.0f);
            } else setAnim(e, 452, 0.25f, 1.0f);
        }
    } else if (c->animFlags & 8) {
        blend = 0.25f;
        if (c->previousAnimFlags & 2) blend = 0;
        angle = anglediff(e->yawMin, e->yaw);
        if (angle > 45.0f) {
            if (!curAnim(e, 12) && ((!curAnim(e, 13) && !curAnim(e, 123)) ||
                LEAVING_TURN(13) || LEAVING_TURN(123))) {
                if (c->animFlags & 4) setAnim(e, 123, blend, 1.0f);
                else setAnim(e, 13, blend, 1.0f);
            }
        } else if (angle < -45.0f) {
            if (!curAnim(e, 13) && ((!curAnim(e, 12) && !curAnim(e, 122)) ||
                LEAVING_TURN(12) || LEAVING_TURN(122))) {
                if (c->animFlags & 4) setAnim(e, 122, blend, 1.0f);
                else setAnim(e, 12, blend, 1.0f);
            }
        } else if (!curAnim(e, 12) && !curAnim(e, 13) && !curAnim(e, 122) && !curAnim(e, 123)) {
            CHOOSE_IDLE();
        }
        if ((TURNING(12) || TURNING(122) || TURNING(13) || TURNING(123)) &&
            !curAnimSlot2(e, 12) && !curAnimSlot2(e, 122) && !curAnimSlot2(e, 13) && !curAnimSlot2(e, 123)) {
            CHOOSE_IDLE();
        }
        if (INST(e)->a.anim >= 443 && curAnimComplete(INST(e))) {
            if (c->animFlags & 4) {
                CROUCH_IDLE();
            } else START_ANIM(3);
        }
    } else if (c->animFlags & 2) {
        blend = 0.25f;
        if (c->previousAnimFlags & 1) blend = 0;
        if (c->speed > 0) {
            if (c->speed > c->walkSpeed) {
                if (c->animFlags & 4) { START_ANIM(119); }
                else START_ANIM(6);
            } else {
                if (c->animFlags & 4) { START_ANIM(117); }
                else START_ANIM(10);
            }
        } else if (c->speed < -c->walkSpeed) {
            if (c->animFlags & 4) { START_ANIM(118); }
            else START_ANIM(7);
        } else {
            if (c->animFlags & 4) { START_ANIM(116); }
            else START_ANIM(11);
        }
    } else {
        blend = 0.25f;
        if (c->previousAnimFlags & 2) blend = 0;
        if (c->speed >= 0) {
            if (c->speed > c->walkSpeed) {
                if (c->animFlags & 4) {
                    START_ANIM(114);
                } else if (!curAnim(e, 4)) {
                    if (c->watchedPlayer >= 0 && (c->stateFlags & 8) && c->behavior != 2 &&
                        c->tauntTimer > 25.0f && ENEMY_RANDOM > 0.7f) {
                        setAnim(e, 443, blend, 1.0f);
                        c->tauntTimer = 0;
                        c->stateFlags &= ~8;
                    } else setAnim(e, 4, blend, 1.0f);
                } else if (curAnimComplete(INST(e))) {
                    if (c->watchedPlayer >= 0 && (c->stateFlags & 8) &&
                        c->tauntTimer > 25.0f && ENEMY_RANDOM > 0.7f) {
                        setAnim(e, 443, 0.0f, 1.0f);
                        c->tauntTimer = 0;
                        c->stateFlags &= ~8;
                    } else setAnim(e, 4, 0.0f, 1.0f);
                }
            } else if (c->animFlags & 4) {
                START_ANIM(120);
            } else if (enemyFiredAt(e) && !curAnim(e, 444) && !curAnim(e, 445) &&
                       !curAnim(e, 446) && ENEMY_RANDOM < 0.1f) {
                c->speed = c->walkSpeed;
                if (c->hands[1].prop) setAnim(e, 446, blend, 1.3f);
                else setAnim(e, 444, blend, 1.3f);
            } else if ((!curAnim(e, 8) && !curAnim(e, 444) && !curAnim(e, 445) && !curAnim(e, 446)) ||
                       curAnimComplete(INST(e))) setAnim(e, 8, blend, 1.0f);
        } else if (c->speed < -c->walkSpeed) {
            if (c->animFlags & 4) { START_ANIM(115); }
            else START_ANIM(5);
        } else {
            if (c->animFlags & 4) { START_ANIM(121); }
            else START_ANIM(9);
        }
    }
    if (c->animFlags & 2) extractAnimRoot(e, &start, &end, &frames, 0);
    else extractAnimRoot(e, &start, &end, &frames, 2);
    if (c->moveAngle != -999.0f) {
        d = c->moveAngle;
        if (d < 0.0) d = 0.0 - d;
        scale = 1.0 - d / 180.0f * 0.7f;
    } else scale = 1.0f;
    d = end - start;
    if (d < 0.0) d = 0.0 - d;
    distance = d;
    if (curAnim(e, 12) || curAnim(e, 13) || curAnim(e, 122) || curAnim(e, 123)) {
        curAnimSpeed(INST(e), 1.0f);
    } else if (distance != 0 && c->speed != 0) {
        double factor = scale;
        d = c->speed;
        if (d < 0.0) d = 0.0 - d;
        curAnimSpeed(INST(e), factor * (d * frames / (distance * 60.0f)) / 1.05f);
    } else curAnimSpeed(INST(e), 1.0f);
    c->previousAnimFlags = c->animFlags;
}
#undef LEAVING_TURN
#undef TURNING
#undef CHOOSE_IDLE
#undef REACTING
#undef CROUCH_IDLE
#undef IDLE_REACTION_CHANCE
#undef START_ANIM
#undef ENEMY_RANDOM

/**
 * Pick the animation of a zombie character.
 *
 * @behavior MUST handle the fall, get up, turn, idle and walk animations of mode 1.
 * @param e Zombie character.
 */
void setZombieAnimation(Enemy *e) {
    EnemyChr *c = CHR(e);
    float start, end, frames, distance;
    double d;
    if (curAnim(e, 526) || curAnim(e, 527) || curAnim(e, 528) || curAnim(e, 529)) {
        if (curAnimComplete(INST(e))) {
            setAnim(e, 518, 0.0f, 1.0f);
            c->shotPos[0] = 0;
            c->shotPos[1] = 0;
            c->shotPos[2] = 0;
        }
        return;
    }
    if (curAnim(e, 577) && curAnimComplete(INST(e)) && !(e->flags10 & 0x10000000)) {
        ChrInstance *model;
        setAnim(e, 524, 0.0f, 1.0f);
        model = INST(e);
        model->a.pos[1] = e->pos[1] = c->floorHeight;
        model->a.prev[1] = e->pos[1];
        model->a.y = 0.0f;
        return;
    }
    if (curAnim(e, 579) && curAnimComplete(INST(e)) && !(e->flags10 & 0x10000000)) {
        ChrInstance *model;
        setAnim(e, 525, 0.0f, 1.0f);
        model = INST(e);
        model->a.pos[1] = e->pos[1] = c->floorHeight;
        model->a.prev[1] = e->pos[1];
        model->a.y = 0.0f;
        return;
    }
    if (curAnim(e, 577) || curAnim(e, 579)) return;
    if ((curAnim(e, 524) || curAnim(e, 525)) && !curAnimComplete(INST(e))) return;
    if (c->animFlags & 8) {
        float blend = 0.25f;
        float angle = anglediff(e->yawMin, e->yaw);
        if (angle > 45.0f) {
            if (!curAnim(e, 521) || !curAnim(e, 523) ||
                (curAnimSlot1(e, 521) && INST(e)->a.done && !curAnimSlot2(e, 521)) ||
                (curAnimSlot1(e, 523) && INST(e)->a.done && !curAnimSlot2(e, 523))) {
                if (c->hands[1].prop) setAnim(e, 523, 0.25f, 1.1f);
                else setAnim(e, 521, 0.25f, 1.1f);
            }
        } else if (angle < -45.0f) {
            if (!curAnim(e, 520) || !curAnim(e, 522) ||
                (curAnimSlot1(e, 520) && INST(e)->a.done && !curAnimSlot2(e, 520)) ||
                (curAnimSlot1(e, 522) && INST(e)->a.done && !curAnimSlot2(e, 522))) {
                if (c->hands[1].prop) setAnim(e, 522, 0.25f, 1.1f);
                else setAnim(e, 520, 0.25f, 1.1f);
            }
        } else if (!curAnim(e, 520) && !curAnim(e, 522) && !curAnim(e, 521) && !curAnim(e, 523)) {
            if (c->speed <= INST(e)->a.speed * blend * ENEMY_FPS * c->acceleration) {
                if (c->hands[1].prop) {
                    if (!curAnim(e, 519)) setAnim(e, 519, 0.25f, 2.0f);
                } else if (!curAnim(e, 518)) setAnim(e, 518, 0.25f, 2.0f);
            }
        }
        if (((curAnimSlot1(e, 520) && INST(e)->a.done) ||
             (curAnimSlot1(e, 522) && INST(e)->a.done) ||
             (curAnimSlot1(e, 521) && INST(e)->a.done) ||
             (curAnimSlot1(e, 523) && INST(e)->a.done)) &&
            !curAnimSlot2(e, 520) && !curAnimSlot2(e, 522) && !curAnimSlot2(e, 521) && !curAnimSlot2(e, 523)) {
            if (c->speed <= INST(e)->a.speed * 0.25f * ENEMY_FPS * c->acceleration) {
                if (c->hands[1].prop) {
                    if (!curAnim(e, 519)) setAnim(e, 519, 0.25f, 2.0f);
                } else if (!curAnim(e, 518)) setAnim(e, 518, 0.25f, 2.0f);
            }
        }
    } else if (c->hands[1].prop) {
        if (!curAnim(e, 516) && !curAnim(e, 517)) {
            if (newrnd() * (1.0f / 4294967296.0f) < 0.5f) setAnim(e, 516, 0.25f, 2.0f);
            else setAnim(e, 517, 0.25f, 2.0f);
        } else if (curAnimComplete(INST(e))) {
            if (newrnd() * (1.0f / 4294967296.0f) < 0.5f) setAnim(e, 516, 0.0f, 2.0f);
            else setAnim(e, 517, 0.0f, 2.0f);
        }
    } else {
        if (!curAnim(e, 513) && !curAnim(e, 514) && !curAnim(e, 515)) {
            float r = newrnd() * (1.0f / 4294967296.0f);
            if (r < 0.45f) setAnim(e, 513, 0.25f, 2.0f);
            else if (r < 0.9f) setAnim(e, 514, 0.25f, 2.0f);
            else setAnim(e, 515, 0.25f, 2.0f);
        } else if (curAnimComplete(INST(e))) {
            float r = newrnd() * (1.0f / 4294967296.0f);
            if (r < 0.45f) setAnim(e, 513, 0.0f, 2.0f);
            else if (r < 0.9f) setAnim(e, 514, 0.0f, 2.0f);
            else setAnim(e, 515, 0.0f, 2.0f);
        }
    }
    extractAnimRoot(e, &start, &end, &frames, 2);
    d = end - start;
    if (d < 0.0) d = 0.0 - d;
    distance = d;
    if (distance != 0 && c->speed != 0) {
        d = c->speed;
        if (d < 0.0) d = 0.0 - d;
        curAnimSpeed(INST(e), d * frames / (distance * 60.0f) / 1.05f);
    } else curAnimSpeed(INST(e), 1.0f);
    c->previousAnimFlags = c->animFlags;
}

#define SPLITTER_IDLE(blend) \
    if (!curAnim(e, 556) && !curAnim(e, 557) && !curAnim(e, 558) && \
        !curAnim(e, 553) && !curAnim(e, 554) && !curAnim(e, 555)) { \
        setAnim(e, 556 + e->timer, (blend), 1.0f); \
    } else if (curAnimComplete(INST(e))) { \
        if (e->timer) { \
            setAnim(e, 556 + e->timer, 0.25f, 1.0f); \
        } else { \
            float r = newrnd() * (1.0f / 4294967296.0f); \
            if (r < 0.6f) { \
                setAnim(e, 556, 0.25f, 1.0f); \
            } else if (r < 0.8f) { \
                setAnim(e, 553, 0.25f, 1.0f); \
                if (updateframesi > 0) soundDelayStartEx(170, e->pos, 65, 0); \
            } else { \
                setAnim(e, 554, 0.25f, 1.0f); \
                if (updateframesi > 0) soundDelayStartEx(170, e->pos, 65, 0); \
            } \
        } \
    }

/**
 * Pick the animation of a TimeSplitter character.
 *
 * @behavior MUST handle the turn, idle, walk, crouch and attack animations of mode 2 and MUST
 *     fire during the attack animation window.
 * @param e TimeSplitter character.
 */
void setTimeSplitterAnimation(Enemy *e) {
    EnemyChr *c = CHR(e);
    float start, end, frames, distance;
    double d;
    e->timer = 0;
    if (c->stateFlags & 2) {
        if (!curAnim(e, 555)) {
            d = c->targetAngle;
            if (d < 0.0) d = 0.0 - d;
            if (d < 2.0) {
                setAnim(e, 555, 0.25f, 2.0f);
                return;
            }
        }
        if (curAnim(e, 555) && curAnimComplete(INST(e))) {
            c->stateFlags &= ~2;
        } else if (curAnim(e, 555) && INST(e)->a.frame > 1.25f &&
                   INST(e)->a.frame < 1.325f) {
            gunChrFire(e, &c->hands[1].type, 0, 0);
        }
    }
    if (c->animFlags & 8) {
        float angle = anglediff(e->yawMin, e->yaw);
        if (angle > 45.0f) {
            if ((!curAnim(e, 561) && !curAnim(e, 560)) ||
                (curAnimSlot1(e, 561) && INST(e)->a.done && !curAnimSlot2(e, 561)))
                setAnim(e, 561, 0.25f, 1.0f);
        } else if (angle < -45.0f) {
            if ((!curAnim(e, 560) && !curAnim(e, 561)) ||
                (curAnimSlot1(e, 560) && INST(e)->a.done && !curAnimSlot2(e, 560)))
                setAnim(e, 560, 0.25f, 1.0f);
        } else if (!curAnim(e, 560) && !curAnim(e, 561)) {
            SPLITTER_IDLE(0.0f);
        }
        if (((curAnimSlot1(e, 560) && INST(e)->a.done) ||
             (curAnimSlot1(e, 561) && INST(e)->a.done)) &&
             !curAnimSlot2(e, 560) && !curAnimSlot2(e, 561)) {
            SPLITTER_IDLE(0.25f);
        }
    } else if (c->speed >= 0.0f) {
        if (c->speed > c->walkSpeed) {
            if (c->animFlags & 0x800) goto move534;
            if (c->animFlags & 4) goto move533;
            if (!curAnim(e, 530) && !curAnim(e, 531) && !curAnim(e, 532))
                setAnim(e, 530 + e->timer, 0.25f, 1.0f);
        } else if (c->animFlags & 0x800) {
        move534:
            if (!curAnim(e, 534)) setAnim(e, 534, 0.25f, 1.0f);
        } else if (c->animFlags & 4) {
        move533:
            if (!curAnim(e, 533)) setAnim(e, 533, 0.25f, 1.0f);
        } else if (!curAnim(e, 538) && !curAnim(e, 539) && !curAnim(e, 540))
            setAnim(e, 538 + e->timer, 0.25f, 1.0f);
    } else if (c->speed < -c->walkSpeed) {
        if (!curAnim(e, 535) && !curAnim(e, 536) && !curAnim(e, 537))
            setAnim(e, 535 + e->timer, 0.25f, 1.0f);
    }
    extractAnimRoot(e, &start, &end, &frames, 2);
    d = end - start;
    if (d < 0.0) d = 0.0 - d;
    distance = d;
    if (curAnim(e, 555)) curAnimSpeed(INST(e), 2.0f);
    else if (curAnim(e, 561) || curAnim(e, 560)) curAnimSpeed(INST(e), 1.0f);
    else if (distance != 0 && c->speed != 0) {
        d = c->speed;
        if (d < 0.0) d = 0.0 - d;
        curAnimSpeed(INST(e), d * frames / (distance * 60.0f) / 1.05f);
    } else curAnimSpeed(INST(e), 1.0f);
    c->previousAnimFlags = c->animFlags;
}
#undef SPLITTER_IDLE

#ifdef VERSION_US_1_1
#endif

#define NPADS (levelpads)
int routeCalc(int from, int to, int *out, int max);
int hallrouteCalc(int from, int to, int *out, int max);

/**
 * Return the next pad on the route from the current pad to the destination.
 *
 * @behavior MUST build the hall route and the pad route when they are empty and reuse them
 *     otherwise.
 * @param pad Route record that starts with the current pad and the destination pad, followed by
 *     the route buffers.
 * @return The next pad, -1 at the destination or without one, -2 without a start pad or route.
 * @hazard The record MUST be a full route record. An empty route inside one hall MAY read before
 *     the hall route.
 */
int findNextPad(int *pad) {
    NavRoute *r = (NavRoute *)pad;
    NLink *l;
    NLink *l2;
    int s = r->from;
    int d = r->to;
    if (s == d || d < 0) {
        r->numroute = 0;
        r->numhall = 0;
        return -1;
    }
    if (s == -1) {
        r->numroute = 0;
        r->numhall = 0;
        return -2;
    }
    if (r->numroute == 0) {
        if (r->numhall == 0) {
            if (NPADS[s].hall != NPADS[d].hall) {
                r->numhall = hallrouteCalc(s, d, r->hallroute, 250);
                if (r->numhall == 0) {
                    return -2;
                }
            } else {
                r->numroute = routeCalc(s, d, r->route, 250);
            }
        }
        if (r->numroute == 0) {
            int h, x;
            int hall = NPADS[r->from].hall;
            h = r->hallroute[--r->numhall];
            r->route[0] = h;
            l = (NLink *)(h * 20 + (int)levellinks);
            if (NPADS[l->from].hall != hall) {
                x = l->to;
            } else {
                x = l->from;
            }
            if (r->from == x) {
                r->numroute = 1;
            } else {
                r->numroute = routeCalc(r->from, x, &r->route[1], 99) + 1;
            }
        }
    }
    l2 = (NLink *)(r->route[r->numroute - 1] * 20 + (int)levellinks);
    if (l2->from == r->from) {
        return l2->to;
    }
    return l2->from;
}



void enemyCheckValidPad(int idx);

/**
 * Keep the current pad of each player up to date.
 *
 * @behavior MUST move each player to the closest of its pad and the linked pads, and MUST validate
 *     one player every seven frames.
 */
void updatePlayerPadPos(void) {
    int i;
    int pads[20];
    for (i = 0; i < lvnumplayers; i++) {
        EnemyChr *c = CHR(((Enemy *)players[i].prop));
        int n = findpadslinked2pad(c->curpad, &pads[1], 19);
        int best;
        pads[0] = c->curpad;
        best = closestpadinlist(players[i].feet, n + 1, pads);
        if (best != c->curpad) {
            c->curpad = best;
        }
    }
    framecheck++;
    if (framecheck >= 7) {
        enemyCheckValidPad(updatechr);
        framecheck = 0;
        updatechr++;
        if (updatechr >= lvnumplayers) {
            updatechr = 0;
        }
    }
}
float sqrtf(float x);
int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit,
               float *normal, int *last, int mask, void *ignore, int *panes);

/**
 * Repair the current pad of a character that drifted away from it.
 *
 * @behavior MUST switch to the closest pad only when the distances differ by more than 2 units and
 *     the line to it is clear.
 * @param idx Character index. Indices below the player count are players.
 */
void enemyCheckValidPad(int idx) {
    EnemyChr *c = &chrinfo[idx];
    Enemy *e = (Enemy *)c->prop;
    float dir[3], pos[3], dx, dy, dz, nearDist, oldDist;
    int best, next;
    double diff;
    if (c->behavior == 0x610000) return;
    if (idx < lvnumplayers) {
        pos[0] = e->pos[0];
        pos[1] = e->pos[1];
    } else {
        pos[0] = e->pos[0];
        pos[1] = c->floorHeight;
    }
    pos[2] = e->pos[2];
    do {} while (0); /* Needed to match. */
    best = closestpad(pos, 0.0f);
    next = c->padStepsLeft > 0 ? findNextPad(&c->curpad) : -1;
    if (best == c->curpad || best == next || best <= 0) return;
    dx = pos[0] - levelpads[best].pos[0];
    dy = pos[1] - levelpads[best].pos[1];
    dz = pos[2] - levelpads[best].pos[2];
    nearDist = sqrtf(dx * dx + dy * dy + dz * dz);
    dx = pos[0] - levelpads[c->curpad].pos[0];
    dy = pos[1] - levelpads[c->curpad].pos[1];
    dz = pos[2] - levelpads[c->curpad].pos[2];
    oldDist = sqrtf(dx * dx + dy * dy + dz * dz);
    diff = nearDist - oldDist;
    if (diff < 0.0) diff = 0.0 - diff;
    if (diff > 2.0) {
        int hit;
        dir[0] = levelpads[best].pos[0] - pos[0];
        dir[1] = levelpads[best].pos[1] - pos[1];
        dir[2] = levelpads[best].pos[2] - pos[2];
        if (idx >= lvnumplayers) {
            pos[0] = e->pos[0];
            pos[1] = e->pos[1] + 0.5f;
            pos[2] = e->pos[2];
            hit = bgLineTest(e->room, pos, dir, 0, 0, 0, 0, 56, 0, 0);
        } else {
            hit = bgLineTest(e->room, players[idx].eye, dir, 0, 0, 0, 0, 56, 0, 0);
        }
        if (!hit) {
            c->curpad = best;
            c->padStepsLeft = 0;
            c->padRetries = 0;
        }
    }
}

/**
 * Move the current pad of a character to the closest linked pad.
 *
 * @behavior MUST clear the route counters when the pad changes.
 * @param e Character to update.
 */
void updateNPCPadPos(Enemy *e) {
    EnemyChr *c = CHR(e);
    int pads[20];
    int n = findpadslinked2pad(c->curpad, &pads[1], 19);
    int best;
    pads[0] = c->curpad;
    best = closestpadinlist(e->pos, n + 1, pads);
    if (best != c->curpad) {
        c->curpad = best;
        c->padStepsLeft = 0;
        c->padRetries = 0;
    }
}

/**
 * Detect a character that stopped making progress.
 *
 * @behavior MUST compare the position every 0.75 seconds, set the stuck flag below 0.05 units of
 *     movement while not standing and count repeated stalls in state 512.
 * @param e Character to check.
 */
void checkProgress(Enemy *e) {
    EnemyChr *c = CHR(e);
    float dx, dy, dz;
    c->stateFlags &= ~1;
    if (c->stuckTimer < 0.75f) {
        return;
    }
    dx = e->pos[0] - c->stuckPos[0];
    dy = e->pos[1] - c->stuckPos[1];
    dz = e->pos[2] - c->stuckPos[2];
    if (dx * dx + dy * dy + dz * dz < 0.05f * 0.05f && !(c->animFlags & 8)) {
        if (c->behavior != 512) {
            c->stuckCount = 0;
            c->stateFlags |= 1;
        } else {
            c->stateFlags |= 1;
            c->stuckCount++;
        }
    }
    c->stuckTimer = 0.0f;
    c->stuckPos[0] = e->pos[0];
    c->stuckPos[1] = e->pos[1];
    c->stuckPos[2] = e->pos[2];
}


void gunChrMuzzleOff(Enemy *e, int hand);
void gunChrUpdate(Enemy *e, int hand);
void gunChrFire(Enemy *e, int *gun, int mode, int arg);
int gunCanDetonateMines(EnemyChr *c);
void enemyDetonateMines(Enemy *e);
int curAnim(Enemy *e, int anim);
unsigned int newrnd(void);

/**
 * Update the guns of a character and fire bursts.
 *
 * @behavior MUST update both gun hands, detonate mines when allowed and fire while the character
 *     has a burst and aims within range.
 * @param e Character to update.
 */
void enemyGunUpdate(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *target;
    int frames;
    double angle;
    if (!c->behavior || c->mode == 2) return;
    gunChrMuzzleOff(e, 0);
    gunChrMuzzleOff(e, 1);
    gunChrUpdate(e, 0);
    gunChrUpdate(e, 1);
    if (gunCanDetonateMines(c)) enemyDetonateMines(e);
    target = (Enemy *)c->target;
    if (target && target->type == 64) {
        c->stateFlags &= ~6u;
        return;
    }
    {
        int elapsed = c->hands[1].shotTimer;
        frames = updateframesi;
        c->hands[1].shotTimer = elapsed + frames;
    }
    if (c->hands[0].prop) c->hands[0].shotTimer += frames;
    if (c->stateFlags & 4) {
        c->stateFlags &= ~4u;
        c->burstShots = firerange[c->hands[1].type].rate;
        if (!((GameGameParms *)curgameparms)->values[c->chrnum]) c->burstShots /= 2;
    }
    if (!c->targetVisible && !(c->behavior & 0x68c000)) {
        c->stateFlags &= ~2u;
        c->burstShots = 0;
        return;
    }
    if (curgameparms[18] != 7 && (c->stateFlags & 2) && c->hands[1].prop && c->target
        && !(e->flags10 & 0xf000000) && !(((Enemy *)c->target)->flags10 & 0xf000000)) {
        if (c->hands[1].shotTimer >= guns[c->hands[1].type].modes[0].delay[0]) {
            if (newrnd() * (1.0f / 4294967296.0f) > 0.1f) gunChrFire(e, &c->hands[1].type, 0, 0);
            else gunChrFire(e, &c->hands[1].type, 1, 0);
        }
        return;
    }
    if (!(pAnimations[INST(e)->a.anim][3] & 64) || !(c->stateFlags & 2) || !(c->animFlags & 16)) return;
#ifndef VERSION_US_1_1
    if (INST(e)->blend != 0.0f) return;
#endif
    angle = c->targetAngle;
    if (angle < 0.0) angle = 0.0 - angle;
#ifdef VERSION_US_1_1
    if (!(angle < 10.0) || INST(e)->blend != 0.0f) return;
#else
    if (!(angle < 10.0)) {
        angle = c->targetAngle;
        if (angle < 0.0) angle = 0.0 - angle;
        if (!(angle < 45.0) || (!curAnim(e, 478) && !curAnim(e, 477))) return;
    }
#endif
    if (c->mode == 1 && c->hands[1].prop && c->hands[1].shotTimer >= guns[c->hands[1].type].modes[0].delay[0]) {
        if (newrnd() * (1.0f / 4294967296.0f) > 0.1f) gunChrFire(e, &c->hands[1].type, 0, 0);
        else gunChrFire(e, &c->hands[1].type, 1, 0);
        if (--c->burstShots <= 0) {
            c->stateFlags &= ~2u;
            c->burstShots = 0;
        }
        return;
    }
    if (c->hands[1].prop && c->hands[1].shotTimer >= guns[c->hands[1].type].modes[0].delay[0]) {
        if (newrnd() * (1.0f / 4294967296.0f) > 0.1f) gunChrFire(e, &c->hands[1].type, 0, 0);
        else gunChrFire(e, &c->hands[1].type, 1, 0);
        c->burstShots--;
        if (curAnim(e, 449)) c->burstShots = 1;
        else if (c->burstShots <= 0) {
            c->stateFlags &= ~2u;
            c->burstShots = 0;
        }
    }
    if (c->hands[0].prop && (pAnimations[INST(e)->a.anim][3] & 128)
        && c->hands[0].shotTimer >= guns[c->hands[0].type].modes[0].delay[0]) {
        if (newrnd() * (1.0f / 4294967296.0f) > 0.1f) gunChrFire(e, &c->hands[0].type, 0, 0);
        else gunChrFire(e, &c->hands[0].type, 1, 0);
    }
}

#ifdef VERSION_US_1_1
#define MINE_ARM_TIME 2.0f
#else
#define MINE_ARM_TIME 2.65f
#endif
void bulletExplodeRemoteMine(void *m);

/**
 * Detonate the remote mines of a character.
 *
 * @behavior MUST explode each armed and resting mine that is more than 7 units away or older than
 *     6 seconds.
 * @param e Owner of the mines.
 * @note The arm time is 2 seconds on US 1.1 and 2.65 seconds elsewhere.
 */
void enemyDetonateMines(Enemy *e) {
    struct Bullet **mines = CHR(e)->mines;
    int i;
    for (i = 0; i < 20; i++) {
        Bullet *m = mines[i];
        if (m && m->age > MINE_ARM_TIME && m->velocity[0] == 0.0f && m->velocity[1] == 0.0f && m->velocity[2] == 0.0f) {
            float dx = m->pos[0] - e->pos[0];
            float dy = m->pos[1] - e->pos[1];
            float dz = m->pos[2] - e->pos[2];
            if (dx * dx + dy * dy + dz * dz > 49.0f || m->age > 6.0f) {
                bulletExplodeRemoteMine(m);
            }
        }
    }
}

int enemyGetTargetPad(Enemy *e);
int enemyReselectTarget(Enemy *e);
int findNextPad(int *pad);
int selectDrop(Enemy *e);
int lvGetRandomPadExtref(unsigned int flags, float *pos);

/**
 * Run the hunt state that walks to the target.
 *
 * @behavior MUST route to the target pad and switch to attack, target selection, no route or find
 *     bearings as the outcome requires.
 * @param e Character in state 8. It MUST have a target.
 */
void trackTarget(Enemy *e) {
    EnemyChr *c = CHR(e);
    int pad = enemyGetTargetPad(e);
    int p;
    if (c->nextpad != pad && updatedistindex == c->chrnum) {
        c->padStepsLeft = 0;
        c->padRetries = 0;
    }
    c->nextpad = pad;
    p = findNextPad(&c->curpad);
    if (p == -2) {
        c->prevBehavior = c->behavior;
        c->behavior = 0x4000000;
        goto clr;
    }
    if (p != -1) {
        c->walkTarget[0] = levelpads[p].pos[0];
        c->walkTarget[1] = levelpads[p].pos[1];
        c->walkTarget[2] = levelpads[p].pos[2];
    }
    if (c->targetVisible) {
        switch (curgameparms[18]) {
        case 4:
            if (teamflag[c->team] & 0x20) {
                c->prevBehavior = c->behavior;
                c->behavior = 2;
            } else if ((void *)c->target == escort[0]) {
                c->prevBehavior = c->behavior;
                c->behavior = 128;
            } else {
                c->prevBehavior = c->behavior;
                c->behavior = 2;
            }
            goto clr;
        case 1:
            if (c->bagprop && (curgameparms[20] & 0x800)) break;
            if (c->team == CHR(((Enemy *)c->target))->team) break;
            c->prevBehavior = c->behavior;
            c->behavior = 2;
            goto clr;
        default:
#ifndef VERSION_US_1_1
            enemySetMoveMode(e, 1);
#endif
            c->prevBehavior = c->behavior;
            c->behavior = 2;
            goto clr;
        }
    }
    if (enemyReselectTarget(e)) return;
    if (p == -1 && c->curpad == c->nextpad && c->nextpad > 0) {
        switch (curgameparms[18]) {
        case 3:
        case 4:
        case 6:
        case 7:
            enemySetMoveMode(e, 8);
            return;
        case 2:
        case 5:
            if (c->bagprop && ((NewPickupData *)((Prop *)c->bagprop)->door)->team != c->team) {
                c->nextpad = selectDrop(e);
                c->padStepsLeft = 0;
                c->padRetries = 0;
                return;
            }
            c->prevBehavior = c->behavior;
            c->behavior = 128;
            goto clr;
        case 1:
            if (c->bagprop) {
                int prev = c->nextpad;
                int ref = lvGetRandomPadExtref(0xe0002814, ((Enemy *)c->prop)->pos);
                if (!ref) ref = lvGetRandomPadExtref(0xe0005028, ((Enemy *)c->prop)->pos);
                if (!ref) ref = lvGetRandomPadExtref(0xe0006400, ((Enemy *)c->prop)->pos);
                c->nextpad = padNumFromExtref(ref);
                if (findNextPad(&c->curpad) < 0) {
                    int i;
                    for (i = 1; i < 10; ++i) {
                        ref = lvGetRandomPadExtref(0xe0000a00, ((Enemy *)c->prop)->pos);
                        if (ref) {
                            c->nextpad = padNumFromExtref(ref);
                            if (findNextPad(&c->curpad) >= 0) i = 10;
                        }
                    }
                    if (findNextPad(&c->curpad) < 0) c->nextpad = prev;
                }
                c->padStepsLeft = 0;
                c->padRetries = 0;
                return;
            }
            c->prevBehavior = c->behavior;
            c->behavior = 128;
            goto clr;
        }
        return;
    }
    if (p == -1) {
        c->prevBehavior = c->behavior;
        c->behavior = 128;
        goto clr;
    }
    enemySetMoveMode(e, 1);
    c->speedLimit = c->runSpeed;
    {
        float dx = e->pos[0] - c->walkTarget[0];
        float dy = e->pos[1] - c->walkTarget[1];
        float dz = e->pos[2] - c->walkTarget[2];
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->curpad = p;
            c->padStepsLeft--;
        }
    }
    if (c->stateSeconds > 0.3f && (c->stateFlags & 1)) {
        c->prevBehavior = c->behavior;
        c->behavior = 256;
    clr:
        c->stateSeconds = 0;
    }
}

/* Unit vector along the facing direction of an unrotated character. */
EnemyVec enemyFwdVec __attribute__((section(".rodata"), aligned(16))) = {0.0f, 0.0f, 1.0f};


int findNextPad(int *pad);
int enemyChooseDefendPad(Enemy *e);
int enemyCycleThroughTargets(Enemy *e);

/**
 * Run the defend state.
 *
 * @behavior MUST choose a defend pad, walk to it, then stand and watch and attack a visible
 *     target.
 * @param e Character in state 4.
 */
void enemyDefend(Enemy *e) {
    EnemyChr *c = CHR(e);
    int pad = c->nextpad;
    int p = -1;
    if (pad == -1) {
        c->nextpad = enemyChooseDefendPad(e);
        if (c->nextpad == -1) {
            c->prevBehavior = c->behavior;
            c->behavior = 128;
            goto clr;
        }
    }
    if (c->nextpad != pad && updatedistindex == c->chrnum) {
        c->padStepsLeft = 0;
        c->padRetries = 0;
    }
    c->nextpad = pad;
    p = findNextPad(&c->curpad);
    if (p == -2) {
        c->prevBehavior = c->behavior;
        c->behavior = 128;
        goto clr;
    }
    if (p == -1 && c->curpad == c->nextpad) {
        enemySetMoveMode(e, 8);
        if (c->target) {
            if (c->targetVisible) {
                c->prevBehavior = c->behavior;
                c->behavior = 2;
                goto clr;
            }
            if (c->chrnum != updatedistindex) {
                return;
            }
        }
        {
            int t = enemyCycleThroughTargets(e);
            if (t) {
                c->target = t;
            }
        }
        return;
    }
    enemySetMoveMode(e, 1);
    c->speedLimit = c->runSpeed;
    c->walkTarget[0] = levelpads[p].pos[0];
    c->walkTarget[1] = levelpads[p].pos[1];
    c->walkTarget[2] = levelpads[p].pos[2];
    {
        float dx = e->pos[0] - c->walkTarget[0];
        float dy = e->pos[1] - c->walkTarget[1];
        float dz = e->pos[2] - c->walkTarget[2];
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->curpad = p;
            c->padStepsLeft--;
        }
    }
    if (c->stateSeconds > 0.3f && (c->stateFlags & 1)) {
        c->prevBehavior = c->behavior;
        c->behavior = 256;
    clr:
        c->stateSeconds = 0;
    }
}

/**
 * Find the next living enemy after the current target.
 *
 * @behavior MUST search the character list once, wrapping at the end.
 * @param e Character that looks for a target.
 * @return The prop of the next character on another team, or 0 when there is none.
 */
int enemyCycleThroughTargets(Enemy *e) {
    EnemyChr *c = CHR(e);
    int total = numactivechars + lvnumplayers;
    int i, end;
    EnemyChr *ch;
    if (c->target && CHR(((Enemy *)c->target))->chrnum != total - 1) {
        i = CHR(((Enemy *)c->target))->chrnum + 1;
        end = CHR(((Enemy *)c->target))->chrnum;
    } else {
        i = 0;
        end = total - 1;
    }
    ch = (EnemyChr *)(i * sizeof(EnemyChr) + (unsigned int)chrinfo);
    for (;;) {
        if (ch->team != c->team &&!(ch->behavior & 16))
            return (int)ch->prop;
        if (i == total - 1 && end != i) {
            ch = chrinfo;
            i = 0;
        } else if (i != end) {
            ch++;
            i++;
        } else break;
    }
    return 0;
}


float sqrtf(float x);
void matrixRotY(float *m, float a);
void matrixVecRotAligned(float *m, EnemyVec *v);
float checkInFrontOfDir(float *a, float *b, float dot);
int enemyOnPad(Enemy *e, int pad);

/**
 * Choose a free pad next to the team drop base to defend from.
 *
 * @behavior MUST pick the unoccupied linked pad that lies closest to the facing of the base pad.
 * @param e Defending character.
 * @return The pad number, or -1 when none fits.
 * @hazard A team without a drop reads before the drop table.
 */
int enemyChooseDefendPad(Enemy *e) {
    EnemyChr *c = CHR(e);
    int pads[20];
    float d[3];
    EnemyVec fwd = enemyFwdVec;
    float m[16];
    int i;
    int idx = -1;
    int home, n;
    int best;
    float bestv;
    for (i = 0; i < numPickupDrops; i++) {
        if (((NewPickupData *)((Prop *)dropspawn[i].prop)->door)->team == c->team) {
            idx = i;
            break;
        }
    }
    home = ((NewPickupData *)((Prop *)dropspawn[idx].prop)->door)->lastPadnum;
    best = -1;
    bestv = -1.0f;
    n = findpadslinked2pad(home, pads, 20);
    matrixRotY(m, levelpads[home].heading * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &fwd);
    for (i = 0; i < n; i++) {
        float len, v;
        d[0] = levelpads[pads[i]].pos[0] - levelpads[home].pos[0];
        d[1] = levelpads[pads[i]].pos[1] - levelpads[home].pos[1];
        d[2] = levelpads[pads[i]].pos[2] - levelpads[home].pos[2];
        len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        d[0] *= 1.0f / len;
        d[1] *= 1.0f / len;
        d[2] *= 1.0f / len;
        v = checkInFrontOfDir(&fwd.x, d, 0.0f);
        if (v != -1.0f && !enemyOnPad(e, pads[i]) && bestv < v) {
            best = pads[i];
            bestv = v;
        }
    }
    return best;
}

/**
 * Find another character that already heads for a pad.
 *
 * @behavior MUST compare the destination pad of each active character except the caller.
 * @param e Character that asks.
 * @param pad Pad number.
 * @return The index of the other character, or 0 when none is found.
 * @note Quirk: index 0 cannot be told apart from no match.
 */
int enemyOnPad(Enemy *e, int pad) {
    int i;
    EnemyChr *c = CHR(e);
    for (i = 0; i < numactivechars; i++) {
        if (i != c->chrnum && chrinfo[i].nextpad == pad) {
            return i;
        }
    }
    return 0;
}

int suggestTarget(Enemy *e, int target, int mode);

/**
 * Decide whether a character must change its target.
 *
 * @behavior MUST apply the rules of the game mode and update the target or state when they ask for
 *     it.
 * @param e Character to check.
 * @return 1 when the target or state changed and the caller MUST stop, 0 otherwise.
 */
int enemyReselectTarget(Enemy *e) {
    EnemyChr *c = CHR(e);
    int i;
    register int nplayers __asm__("$4");
    int base;
    Prop *target;
    switch (curgameparms[18]) {
    case 6: {
        int count = numBases;
        base = 0;
        if (count > 0) {
            while (((Prop *)c->target)->health >= 1.0f && base < count) {
                currentbase = base;
                c->target = (int)bases[base++].prop;
            }
        } else if (c->target && CHR(((Enemy *)c->target))->animFlags == 32) {
            c->prevBehavior = c->behavior;
            c->behavior = 128;
            c->stateSeconds = 0;
            return 1;
        }
        break;
    }
    case 2:
    case 5:
        if (!c->bagprop && (target = (Prop *)c->target)->type == 64 && (((NewPickupData *)target->door)->state & 4)) {
            c->prevBehavior = c->behavior;
            c->behavior = 128;
            c->stateSeconds = 0;
            return 1;
        }
        if (!c->bagprop) goto haveTarget;
        if (c->stateFlags & 64) {
            c->nextpad = selectDrop(e);
            c->padStepsLeft = 0;
            c->padRetries = 0;
            return 1;
        }
        if (c->bagprop) return 0;
        target = (Prop *)c->target;
    haveTarget: {
        register int type __asm__("$3") = target->type;
        if (type == 64) return 0;
    }
    case 7:
        if (curgameparms[18] == 7 && c->target && CHR(((Enemy *)c->target))->animFlags == 32) {
            c->target = suggestTarget(e, (int)players->prop, 0);
            c->padStepsLeft = 0;
            c->padRetries = 0;
        }
    case 3:
        i = c->watchedPlayer;
        if (i >= 0 && c->target != (int)chrinfo[i].prop && chrinfo[i].team != c->team && chrinfo[i].animFlags != 32 &&
            players[i].hands[1].model &&
            (((Prop *)c->target)->type != 8 || CHR(((Enemy *)c->target))->chrnum >= (nplayers = lvnumplayers)) &&
            *(volatile float *)&players[i].campTimer < 4.0f) {
            c->target = suggestTarget(e, (int)chrinfo[i].prop, 1);
            c->padStepsLeft = 0;
            c->padRetries = 0;
            return 1;
        }
        if (c->hitMarker && c->team != chrinfo[c->attacker].team) {
            c->target = suggestTarget(e, (int)chrinfo[c->attacker].prop, 2);
            c->targetVisible = 1;
            return 1;
        }
        break;
    case 1: {
        int change = 0;
        if (c->bagprop) return 0;
        {
            register Prop *t __asm__("$13");
            target = (Prop *)c->target;
            t = target;
            if (target->type == 64 && ((NewPickupData *)target->door)->state != 1) {
                change = 1;
            } else if (t->type == 8) {
                if (curgameparms[20] & 1) {
                    Enemy *carrier = 0;
                    int attacked = 0;
                    int friendly = 0;
                    for (i = 0; i < numactivechars + lvnumplayers; i++) {
                        if (chrinfo[i].bagprop) {
                            carrier = (Enemy *)chrinfo[i].prop;
                            if (chrinfo[i].team == c->team) friendly = 1;
                        }
                    }
                    if (carrier && CHR(carrier)->team == c->team) {
                        for (i = 0; i < numactivechars + lvnumplayers; i++) {
                            if (chrinfo[i].team != c->team && chrinfo[i].target == (int)carrier &&
                                chrinfo[i].behavior == 2) {
                                attacked = 1;
                                break;
                            }
                        }
                    }
                    if ((t == (Prop *)carrier && friendly && attacked) || (CHR(t)->animFlags & 32) || !carrier ||
                        (target != (Prop *)carrier && !friendly))
                        change = 1;
                } else if (!CHR(target)->bagprop) {
                    change = 1;
                }
            }
        }
        if (change) {
            c->prevBehavior = c->behavior;
            c->behavior = 128;
            c->stateSeconds = 0;
            return 1;
        }
    } break;
    }
    return 0;
}

/**
 * Return the pad of the current target.
 *
 * @behavior MUST read the pad by target type and game mode.
 * @param e Character with a target.
 * @return The pad number, or -1 for a target without one.
 * @hazard The target pointer is not checked for null.
 */
int enemyGetTargetPad(Enemy *e) {
    EnemyChr *c = CHR(e);
    int pad = -1;
    Prop *t;
    if (curgameparms[18] == 1 && c->bagprop != 0) {
        return c->nextpad;
    }
    t = (Prop *)c->target;
    switch (t->type) {
    case 64:
        if (c->bagprop == 0) {
            pad = ((NewPickupData *)t->door)->lastPadnum;
        } else {
            pad = c->nextpad;
        }
        break;
    case 1:
        if (curgameparms[18] == 6) {
            pad = bases[currentbase].navPad;
        }
        break;
    case 8:
        pad = CHR(t)->curpad;
        break;
    case 256:
        pad = ((CarData *)t->door)->curpad;
        break;
    }
    return pad;
}

/**
 * Head for the drop point of the own team.
 *
 * @behavior MUST set the carrying flag 0x80 and clear flag 0x40 when a drop is found.
 * @param e Character that carries the objective.
 * @return The pad of the team drop, or -1 when there is none.
 */
int selectDrop(Enemy *e) {
    EnemyChr *chr = CHR(e);
    int i;
    for (i = 0; i < numPickupDrops; i++) {
        Prop *p = (Prop *)dropspawn[i].prop;
        if (((NewPickupData *)p->door)->team == chr->team) {
            chr->stateFlags = (chr->stateFlags | 0x80) & ~0x40;
            return dropspawn[i].navPad;
        }
    }
    return -1;
}


int findNextPad(int *pad);

/**
 * Run the follow state.
 *
 * @behavior MUST walk to the target pad, stand on arrival and enter find bearings when stuck.
 * @param e Character in state 0x800.
 */
void followTarget(Enemy *e) {
    EnemyChr *c = CHR(e);
    int pad = enemyGetTargetPad(e);
    int p;
    if (c->nextpad != pad && updatedistindex == c->chrnum) {
        c->padStepsLeft = 0;
        c->padRetries = 0;
    }
    c->nextpad = pad;
    p = findNextPad(&c->curpad);
    if (p == -2) {
        c->prevBehavior = c->behavior;
        c->behavior = 128;
        goto clr;
    }
    if (p == -1) {
        enemySetMoveMode(e, 8);
        return;
    }
    enemySetMoveMode(e, 1);
    c->speedLimit = c->runSpeed;
    c->walkTarget[0] = levelpads[p].pos[0];
    c->walkTarget[1] = levelpads[p].pos[1];
    c->walkTarget[2] = levelpads[p].pos[2];
    {
        float dx = e->pos[0] - c->walkTarget[0];
        float dy = e->pos[1] - c->walkTarget[1];
        float dz = e->pos[2] - c->walkTarget[2];
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->curpad = p;
            c->padStepsLeft--;
        }
    }
    if (c->stateSeconds > 0.3f && (c->stateFlags & 1)) {
        int prev;
        c->queuedBehavior = 2048;
        prev = c->behavior;
        c->behavior = 256;
        c->prevBehavior = prev;
    clr:
        c->stateSeconds = 0;
    }
}

unsigned int newrnd(void);

/**
 * Draw a random reaction delay for a character.
 *
 * @behavior MUST pick a range by difficulty, using the story difficulty in mode 7.
 * @param e Character that reacts.
 * @return The delay in seconds, or 0 for an unknown difficulty.
 */
float enemyReactTime(Enemy *e) {
    if (curgameparms[18] == 7) {
        if (curgameparms[19] == 0) return (newrnd() * (1.0f / 4294967296.0f)) * 0.5f + 0.5f;
        if (curgameparms[19] == 1) return (newrnd() * (1.0f / 4294967296.0f)) * 0.2f + 0.2f;
        if (curgameparms[19] == 2) return (newrnd() * (1.0f / 4294967296.0f)) * 0.1f + 0.1f;
    }
    switch (((GameGameParms *)curgameparms)->values[CHR(e)->chrnum]) {
    case 0: return (newrnd() * (1.0f / 4294967296.0f)) + 1.75f;
    case 1: return (newrnd() * (1.0f / 4294967296.0f)) * 0.6f + 0.35f;
    case 2: return (newrnd() * (1.0f / 4294967296.0f)) * 0.4f + 0.1f;
    case 3: return (newrnd() * (1.0f / 4294967296.0f)) * 0.2f + 0.05f;
    case 4: return (newrnd() * (1.0f / 4294967296.0f)) * 0.03f + 0.005f;
    }
    return 0.0f;
}

void enemyAttackObject(Enemy *);
void enemyTimeSplitterAttack(Enemy *);
void enemyPlayActivationSound(Enemy *);
int moveTest(int, float *, float *, float *, int, int, float, float);
void extractAnimRootData(Enemy *, int, float *, float *, float *, int);
void matrixTransRotY(float *, float, float, float, float);
void sceVu0MulMatrix(float *, float *, float *);
Enemy *propSwipeTest(Enemy *, float *, float *, float *, float *, float *);
/* As in gun.c, the EE passes damage in f12 independently of the integer arguments. */
void propDamage(Enemy *, Enemy *, float *, int, float *, float *, int, int, float);

#define VICTIM ((Enemy *)c->target)
#define CLOSE_RANGE firerange[c->hands[1].type].nearDist
#define FAR_RANGE firerange[c->hands[1].type].farDist
#define CHANCE (newrnd() * (1.0f / 4294967296.0f))
#define ATTACK_MODE INST(e)->skel->idx
#define STEP_TEST moveTest(c - chrinfo, e->pos, &c->testPoint[0], 0, 0, 0, 1.8f, currentplayer->radius)

/**
 * Run the attack state against the target.
 *
 * @behavior MUST aim, move and fire through the attack sub states, and MUST hand other targets to
 *     enemyAttackObject.
 * @param e Character in state 2. It MUST have a target.
 */
void attack(Enemy *e) {
    EnemyChr *c = CHR(e);
    EnemyVec v;
    int pads[20], i, count, pad, p;
    float dx, dy, dz, distance, r, inv, squared;
    double angle;
    if (VICTIM->type != 8) {
        enemyAttackObject(e);
        return;
    }
    c->walkTarget[0] = VICTIM->pos[0];
    c->walkTarget[1] = VICTIM->pos[1];
    c->walkTarget[2] = VICTIM->pos[2];
    dx = e->pos[0] - VICTIM->pos[0];
    dy = e->pos[1] - VICTIM->pos[1];
    dz = e->pos[2] - VICTIM->pos[2];
    distance = sqrtf(dx * dx + dy * dy + dz * dz);
    if (c->targetVisible && ((c->mode == 0 && c->shotClock > enemyReactTime(e)) ||
        (c->mode == 1 && c->shotClock > enemyReactTime(e)))) c->stateFlags |= 2;
    if ((levelpads[c->curpad].flags & 2) && c->targetVisible) {
        c->stateId = 0;
        angle = e->pos[1] - VICTIM->pos[1];
        if (angle < 0.0) angle = 0.0 - angle;
        if (angle > 1.5) {
            enemySetMoveMode(e, 8);
            if (c->shotClock > (c->slowness + 0.5f) * 3.0f && c->targetVisible) c->stateFlags |= 6;
        } else {
            pad = enemyGetTargetPad(e);
            c->nextpad = pad;
            p = findNextPad(&c->curpad);
            if (p == -2) goto disengage;
            if (p == -1) {
                if (c->shotClock > c->slowness + 0.5f + 3.0f) c->stateFlags |= 6;
                enemySetMoveMode(e, 8);
                return;
            }
            enemySetMoveMode(e, 1);
            c->speedLimit = c->walkSpeed;
            c->walkTarget[0] = levelpads[p].pos[0];
            c->walkTarget[1] = levelpads[p].pos[1];
            c->walkTarget[2] = levelpads[p].pos[2];
            dx = e->pos[0] - c->walkTarget[0];
            dy = e->pos[1] - c->walkTarget[1];
            dz = e->pos[2] - c->walkTarget[2];
            if (dx * dx + dy * dy + dz * dz < 0.225f * 0.225f) {
                c->curpad = p;
                c->padStepsLeft--;
                enemySetMoveMode(e, 8);
                c->stateFlags |= 6;
                if (c->nextpad != pad) c->padRetries = c->padStepsLeft = 0;
            }
        }
        goto finish;
    }
    updateNPCPadPos(e);
    if (c->mode == 2 && c->stateId != 8) {
        enemyTimeSplitterAttack(e);
        c->stateSeconds = 0;
    } else switch (c->stateId) {
    case 0:
        if (c->shotClock > 5.0f) enemyPlayActivationSound(e);
        if (c->mode == 1) c->stateId = 18;
        else c->stateId = 1;
        break;
    case 1:
        angle = e->pos[1] - VICTIM->pos[1];
        if (angle < 0.0) angle = 0.0 - angle;
        if (angle > 1.5) {
            c->stateId = 2;
            enemySetMoveMode(e, 1);
        } else if (distance < FAR_RANGE) c->stateId = 2;
        else {
            c->speed = c->runSpeed;
            enemySetMoveMode(e, 1);
            c->walkTarget[0] = VICTIM->pos[0];
            c->walkTarget[1] = VICTIM->pos[1];
            c->walkTarget[2] = VICTIM->pos[2];
        }
        break;
    case 2:
        c->walkTarget[0] = VICTIM->pos[0];
        c->walkTarget[1] = VICTIM->pos[1];
        c->walkTarget[2] = VICTIM->pos[2];
        if (distance < (FAR_RANGE + CLOSE_RANGE) * 0.5f) {
        react:
            enemySetMoveMode(e, 8);
            if (c->shotClock > enemyReactTime(e)) {
                c->stateSeconds = 0;
                c->stateId = 3;
            }
        } else if (distance < FAR_RANGE) {
            enemySetMoveMode(e, 1);
            if (c->shotClock > enemyReactTime(e)) {
                c->stateSeconds = 0;
                c->stateFlags |= 2;
            }
        } else {
            angle = e->pos[1] - VICTIM->pos[1];
            if (angle < 0.0) angle = 0.0 - angle;
            if (angle > 1.5) goto react;
            c->stateId = 1;
        }
        break;
    case 3:
        enemySetMoveMode(e, 8);
        angle = c->targetAngle;
        if (angle < 0.0) angle = 0.0 - angle;
        if (angle < 10.0) {
            c->stateId = 7;
            c->stateFlags |= 2;
            c->stateSeconds = 0;
        }
        break;
    case 4:
        enemySetMoveMode(e, 512);
        if (!curAnim(e, 473)) {
            setAnim(e, 473, 0.25f, 1.0f);
            c->stateFlags |= 6;
            c->stateSeconds = 0;
        } else if (c->targetAngle > 5.0f || c->targetAngle < -20.0f || c->stateSeconds > 3.0f) {
            c->stateId = 7;
            c->stateSeconds = 0;
            enemySetMoveMode(e, 8);
        }
        break;
    case 6:
        if (!(guns[c->hands[1].type].flags & 8)) {
            c->stateId = 3;
            break;
        }
        enemySetMoveMode(e, 512);
        if (!curAnim(e, 449)) {
            setAnim(e, 449, 0.25f, 1.2f);
            c->stateFlags |= 6;
            c->stateSeconds = 0;
        } else if (c->targetAngle > 5.0f || c->targetAngle < -20.0f || c->stateSeconds > 3.0f) {
            c->stateId = 7;
            c->stateSeconds = 0;
            enemySetMoveMode(e, 8);
        }
        break;
    case 5:
        enemySetMoveMode(e, 4);
        if (c->stateFlags & 2) c->stateFlags |= 6;
        if (c->stateSeconds > 3.5f) {
            c->animFlags &= ~4;
            c->stateId = 1;
            c->stateSeconds = 0;
        }
        if (distance < CLOSE_RANGE - 2.0f) c->stateId = 12;
        break;
    case 7:
        if (distance > FAR_RANGE + 1.0f) c->stateId = 1;
        else if (distance < CLOSE_RANGE - 2.0f) c->stateId = 12;
        else enemySetMoveMode(e, 8);
        if (c->stateSeconds > enemyReactTime(e)) {
            c->stateSeconds = 0;
            r = CHANCE;
            if (r < c->slowness * 0.1f + 0.15f && distance > CLOSE_RANGE + 1.0f) {
                if (c->slowness < 0.5f && !c->hands[0].prop) c->stateId = 6;
                else c->stateId = 3;
            } else if (r < 0.5f) c->stateId = 3;
            else if (r < 0.65) {
                if (c->slowness < 0.5f) c->stateId = 16;
                else c->stateId = 3;
            } else if (r < 0.8) {
                if (c->slowness < 0.5f) c->stateId = 14;
                else c->stateId = 3;
            } else if ((guns[c->hands[1].type].flags & 1) && !c->hands[0].prop) c->stateId = 4;
            else c->stateId = 3;
        }
        break;
    case 8:
        if (c->mode != 2) enemySetMoveMode(e, 8);
        if (c->animFlags & 256) c->animFlags &= ~256;
        if (c->stateSeconds > 0.6f && !c->targetVisible) {
            c->prevBehavior = c->behavior;
            c->behavior = 256;
            c->stateId = 0;
            goto resetTime;
        }
        if (c->targetVisible) {
            if (c->mode == 1) c->stateId = 18;
            else if (c->mode == 2) c->stateId = 0;
            else c->stateId = 11;
        }
        break;
    case 9:
        count = findpadslinked2pad(c->curpad, pads, 20);
        for (i = 0; i < count; i++) {
            if (enemyGetTargetPad(e) != pads[i] && checkInFront(e, levelpads[pads[i]].pos, 0.0f)) {
                c->walkTarget[0] = levelpads[pads[i]].pos[0];
                c->walkTarget[1] = levelpads[pads[i]].pos[1];
                c->walkTarget[2] = levelpads[pads[i]].pos[2];
                dx = e->pos[0] - c->walkTarget[0];
                dy = e->pos[1] - c->walkTarget[1];
                dz = e->pos[2] - c->walkTarget[2];
                squared = dx * dx + dy * dy + dz * dz;
                if (squared > CLOSE_RANGE * CLOSE_RANGE) {
                    c->stateFlags &= ~2;
                    c->stateId = 10;
                    break;
                }
            }
        }
        if (c->stateId != 10) {
            if (CHANCE > 0.5f) c->stateId = 14;
            else c->stateId = 16;
        }
        break;
    case 10:
        enemySetMoveMode(e, 1);
        c->speedLimit = c->runSpeed;
        dx = e->pos[0] - c->walkTarget[0];
        dy = e->pos[1] - c->walkTarget[1];
        dz = e->pos[2] - c->walkTarget[2];
        squared = dx * dx + dy * dy + dz * dz;
        if (squared < 0.45f * 0.45f) {
            c->stateId = 11;
            c->stateFlags |= 6;
        }
        break;
    case 11:
        if (distance > FAR_RANGE) c->stateId = 1;
        else c->stateId = 2;
        break;
    case 12:
        if (CHANCE < 0.2f) {
            if (CHANCE > 0.5f && c->slowness < 0.5f) c->stateId = 14;
            else c->stateId = 16;
            break;
        }
        if (VICTIM->type == 8 && CHR(VICTIM)->behavior == 2 && CHR(VICTIM)->stateId == 13) {
            c->stateId = 3;
            break;
        }
        dx = e->pos[0] - VICTIM->pos[0];
        dy = e->pos[1] - VICTIM->pos[1];
        dz = e->pos[2] - VICTIM->pos[2];
        angle = dy;
        if (angle < 0.0) angle = 0.0 - angle;
        if (angle > 0.2f) {
            c->stateId = 3;
            break;
        }
        squared = dx * dx + dy * dy + dz * dz;
        inv = 1.0f / sqrtf(squared);
        c->testPoint[0] = dx * inv * (CLOSE_RANGE + 2.0f) + VICTIM->pos[0];
        c->testPoint[1] = dy * inv * (CLOSE_RANGE + 2.0f) + VICTIM->pos[1];
        c->testPoint[2] = dz * inv * (CLOSE_RANGE + 2.0f) + VICTIM->pos[2];
        STEP_TEST;
        dx = e->pos[0] - c->testPoint[0];
        dy = e->pos[1] - c->testPoint[1];
        dz = e->pos[2] - c->testPoint[2];
        squared = dx * dx + dy * dy + dz * dz;
        if (squared > 0.45f * 0.45f) {
            c->stateId = 13;
            c->stateSeconds = 0;
            STATE_LIMIT(c) = sqrtf(squared);
        } else c->stateId = 3;
        break;
    case 13:
        if (c->stateSeconds > enemyReactTime(e)) c->stateFlags &= ~2;
        c->speedLimit = c->walkSpeed;
        enemySetMoveMode(e, 128);
        c->walkTarget[0] = c->testPoint[0];
        c->walkTarget[1] = c->testPoint[1];
        c->walkTarget[2] = c->testPoint[2];
        dx = e->pos[0] - c->walkTarget[0];
        dz = e->pos[2] - c->walkTarget[2];
        squared = dx * dx + dz * dz;
        if (squared < 0.45f * 0.45f || c->blocked) c->stateId = 1;
        else {
            angle = c->targetAngle;
            if (angle < 0.0) angle = 0.0 - angle;
            if (angle > 20.0) c->stateId = 1;
        }
        break;
    case 14: {
        float m[16], x, z, frames;
#ifndef VERSION_US_1_1
        if (!ATTACK_MODE) extractAnimRootData(e, 608, &x, &z, &frames, 0);
        else extractAnimRootData(e, 611, &x, &z, &frames, 0);
#else
        extractAnimRootData(e, 608, &x, &z, &frames, 0);
#endif
        v.x = z - x;
        v.y = 0.0f;
        v.z = 0.0f;
        matrixRotY(m, e->yawMin * 3.1415927f / 180.0f);
        matrixVecRotAligned(m, &v);
        c->testPoint[0] = v.x + e->pos[0];
        c->testPoint[1] = v.y + e->pos[1];
        c->testPoint[2] = v.z + e->pos[2];
        if (STEP_TEST & 2) c->stateId = 3;
        else {
            angle = anglediff(e->yaw, e->yawMin);
            if (angle < 0.0) angle = 0.0 - angle;
            if (angle < 15.0) {
                c->stateId = 15;
                c->stateFlags &= ~2;
            } else c->stateId = 3;
        }
        break;
    }
    case 15:
        if (!curAnim(e, 608) && !curAnim(e, 609) && !curAnim(e, 610)
#ifndef VERSION_US_1_1
            && !curAnim(e, 611) && !curAnim(e, 612) && !curAnim(e, 613)
#endif
        ) {
#ifndef VERSION_US_1_1
            AnimObject *instance;
            Skeleton *rig;
            instance = (AnimObject *)INST(e);
            c->animFlags |= 256;
            /* The rig load precedes the facing update in both later builds. */
            rig = ((volatile AnimObject *)instance)->skeleton;
            e->yaw = e->yawMin;
            if (!rig->idx) setAnim(e, 609, 0.0f, 1.0f);
            else setAnim(e, 612, 0.0f, 1.0f);
#else
            c->animFlags |= 256;
            e->yaw = e->yawMin;
            setAnim(e, 609, 0.0f, 1.0f);
#endif
        } else if (curAnimComplete(INST(e))) {
            c->animFlags &= ~256;
            c->stateId = 3;
            c->stateSeconds = 0;
        }
        break;
    case 16: {
        float m[16], x, z, frames;
        extractAnimRootData(e, 447, &x, &z, &frames, 0);
        v.x = z - x;
        v.y = 0.0f;
        v.z = 0.0f;
        matrixRotY(m, e->yawMin * 3.1415927f / 180.0f);
        matrixVecRotAligned(m, &v);
        c->testPoint[0] = v.x + e->pos[0];
        c->testPoint[1] = v.y + e->pos[1];
        c->testPoint[2] = v.z + e->pos[2];
        if (STEP_TEST & 2) c->stateId = 3;
        else {
            angle = anglediff(e->yaw, e->yawMin);
            if (angle < 0.0) angle = 0.0 - angle;
            if (angle < 15.0) {
                c->stateId = 17;
            } else c->stateId = 3;
        }
        break;
    }
    case 17:
        if (!curAnim(e, 447) && !curAnim(e, 448)) {
            c->animFlags |= 256;
            e->yaw = e->yawMin;
            if (guns[c->hands[1].type].flags & 2) setAnim(e, 447, 0.0f, 1.0f);
            else setAnim(e, 448, 0.0f, 1.0f);
        } else if (curAnimComplete(INST(e))) {
            c->animFlags &= ~256;
            c->stateId = 5;
            c->stateSeconds = 0;
            c->stateFlags |= 6;
            enemySetMoveMode(e, 4);
        }
        break;
    case 18:
        c->speedLimit = c->runSpeed;
        c->walkTarget[0] = VICTIM->pos[0];
        c->walkTarget[1] = VICTIM->pos[1];
        c->walkTarget[2] = VICTIM->pos[2];
        if (c->hands[1].prop) {
            if (distance > 5.0f) enemySetMoveMode(e, 1);
            else enemySetMoveMode(e, 8);
            if (c->stateSeconds > 2.0f && c->targetVisible) {
                c->stateSeconds = 0;
                c->stateFlags |= 2;
            }
        } else if ((curAnim(e, 526) || curAnim(e, 527) || curAnim(e, 528) || curAnim(e, 529)) &&
                   !(e->flags10 & 128)) {
            float m[16], out[16], start[4], end[4], hit[4], dir[4];
            Enemy *other = 0;
            matrixTransRotY(m, e->pos[0], e->pos[1], e->pos[2], e->yaw * 3.1415927f / 180.0f);
            sceVu0MulMatrix(out, m, (float *)INST(e)->mtx + 16 * INST(e)->joints->boneMatrix[3]);
            start[0] = out[12];
            start[1] = out[13];
            start[2] = out[14];
            if (curAnim(e, 527) || curAnim(e, 528)) {
                sceVu0MulMatrix(out, m, (float *)INST(e)->mtx + 16 * INST(e)->joints->boneMatrix[4]);
            } else {
                sceVu0MulMatrix(out, m, (float *)INST(e)->mtx + 16 * INST(e)->joints->boneMatrix[5]);
            }
            end[0] = start[0] + (out[12] - start[0]) * 1.5f;
            end[1] = start[1] + (out[13] - start[1]) * 1.5f;
            end[2] = start[2] + (out[14] - start[2]) * 1.5f;
            if (c->shotPos[0] || c->shotPos[1] || c->shotPos[2])
                other = propSwipeTest(e, start, &c->shotPos[0], end, hit, 0);
            if (other) {
                dir[0] = end[0] - start[0];
                dir[1] = end[1] - start[1];
                dir[2] = end[2] - start[2];
                distance = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
                dir[0] *= distance;
                dir[1] *= distance;
                dir[2] *= distance;
                propDamage(other, e, hit, 1, end, dir, 0, 0, 0.3f);
            }
            c->shotPos[0] = end[0];
            c->shotPos[1] = end[1];
            c->shotPos[2] = end[2];
        } else {
            if (distance < 2.5f) {
                angle = c->targetAngle;
                if (angle < 0.0) angle = 0.0 - angle;
                if (angle < 20.0) {
                    enemySetMoveMode(e, 8);
                    if (updateframesi > 0) soundStart(171 + (newrnd() & 1), (int *)e->pos);
                    r = CHANCE;
                    if (r < 0.25f) setAnim(e, 526, 0.0f, 1.0f);
                    else if (r < 0.5f) setAnim(e, 527, 0.0f, 1.0f);
                    /* The game compares the last two quarters but selects 529 for both. */
                    else if (r < 0.75f) setAnim(e, 529, 0.0f, 1.0f);
                    else setAnim(e, 529, 0.0f, 1.0f);
                    break;
                }
            }
            enemySetMoveMode(e, 1);
        }
        break;
    }
    if (!c->targetVisible && c->stateId != 15 && c->stateId != 8) {
        c->stateId = 8;
    resetTime:
        c->stateSeconds = 0;
        return;
    }
finish:
    if (VICTIM->type == 8 && CHR(VICTIM)->animFlags == 32) {
    disengage:
        c->prevBehavior = c->behavior;
        c->behavior = 128;
        c->stateSeconds = 0;
    }
}
#undef VICTIM
#undef CLOSE_RANGE
#undef FAR_RANGE
#undef CHANCE
#undef ATTACK_MODE
#undef STEP_TEST

int curAnim(Enemy *e, int anim);
int curAnimComplete(ChrInstance *model);
void setAnim(Enemy *e, int anim, float start, float speed);

/**
 * Attack a target that is not a character.
 *
 * @behavior MUST approach, aim and fire through the attack sub states.
 * @param e Character with an object target.
 */
void enemyAttackObject(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *target = (Enemy *)c->target;
    float dx = e->pos[0] - target->pos[0];
    float dy = e->pos[1] - target->pos[1];
    float dz = e->pos[2] - target->pos[2];
    float distance = sqrtf(dx * dx + dy * dy + dz * dz);
    double angle;
    float r;
    if (c->targetVisible && ((c->mode == 0 && c->shotClock > 1.0f) ||
                          (c->mode == 1 && c->shotClock > 2.0f))) c->stateFlags |= 2;
    updateNPCPadPos(e);
    switch (c->stateId) {
    case 0:
        c->stateId = 1;
        break;
    case 1:
        if (distance < 15.0f) c->stateId = 2;
        else {
            c->speed = c->runSpeed;
            enemySetMoveMode(e, 1);
            target = (Enemy *)c->target;
            c->walkTarget[0] = target->pos[0];
            c->walkTarget[1] = target->pos[1];
            c->walkTarget[2] = target->pos[2];
            if (c->hitTimer < 0.15f) c->stateId = 5;
        }
        break;
    case 2:
        c->speedLimit = c->walkSpeed;
        target = (Enemy *)c->target;
        c->walkTarget[0] = target->pos[0];
        c->walkTarget[1] = target->pos[1];
        c->walkTarget[2] = target->pos[2];
        if (distance < 9.0f) {
            c->stateId = 3;
            c->stateSeconds = 0;
        } else if (distance < 15.0f) {
            enemySetMoveMode(e, 1);
            if (c->stateSeconds > 0.6f || c->shotClock > 0.6f) {
                c->stateFlags |= 2;
                c->stateSeconds = 0;
            }
        } else c->stateId = 1;
        break;
    case 3:
        enemySetMoveMode(e, 8);
        angle = c->targetAngle;
        if (angle < 0.0) angle = 0.0 - angle;
        if (angle < 10.0) {
            c->stateId = 7;
            c->stateFlags |= 2;
            c->stateSeconds = 0;
        }
        break;
    case 4:
        enemySetMoveMode(e, 512);
        if (!curAnim(e, 473)) {
            setAnim(e, 473, 0.25f, 1.0f);
            c->stateFlags |= 6;
            c->stateSeconds = 0;
        } else if (c->targetAngle > 5.0f || c->targetAngle < -20.0f || c->stateSeconds > 3.0f) {
            c->stateId = 7;
            c->stateSeconds = 0;
            enemySetMoveMode(e, 8);
        }
        break;
    case 6:
        enemySetMoveMode(e, 512);
        if (!curAnim(e, 449)) {
            setAnim(e, 449, 0.25f, 1.2f);
            c->stateFlags |= 6;
            c->stateSeconds = 0;
        } else if (c->targetAngle > 5.0f || c->targetAngle < -20.0f || c->stateSeconds > 3.0f) {
            c->stateId = 7;
            c->stateSeconds = 0;
            enemySetMoveMode(e, 8);
        }
        break;
    case 5:
        enemySetMoveMode(e, 4);
        if (c->stateFlags & 2) c->stateFlags |= 6;
        if (c->stateSeconds > 3.5f) {
            c->animFlags &= ~4;
            c->stateId = 1;
            c->stateSeconds = 0;
        }
        break;
    case 7:
        if (distance > 16.0f) c->stateId = 1;
        else enemySetMoveMode(e, 8);
        if (c->stateSeconds > 0.2f) {
            c->stateSeconds = 0;
            r = newrnd() * (1.0f / 4294967296.0f);
            if (r < 0.15f && distance > 10.0f) c->stateId = 6;
            else if (r < 0.5f) c->stateId = 3;
            else c->stateId = 4;
        }
        break;
    case 8:
        enemySetMoveMode(e, 8);
        if (c->animFlags & 256) c->animFlags &= ~256;
        if (c->stateSeconds > 0.5f && !c->targetVisible) {
            c->prevBehavior = c->behavior;
            c->behavior = 256;
            c->stateId = 0;
            goto resetTime;
        }
        if (c->targetVisible) c->stateId = 9;
        break;
    case 9:
        if (distance > 15.0f) c->stateId = 1;
        else c->stateId = 2;
        break;
    }
    if (!c->targetVisible && c->stateId != 8) {
        c->stateId = 8;
    resetTime:
        c->stateSeconds = 0;
    }
}

/**
 * Run the attack sub states of a TimeSplitter.
 *
 * @behavior MUST move, crouch or close in and play the attack animations.
 * @param e TimeSplitter character with a target.
 */
void enemyTimeSplitterAttack(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *target = (Enemy *)c->target;
    float dx = e->pos[0] - target->pos[0];
    float dy = e->pos[1] - target->pos[1];
    float dz = e->pos[2] - target->pos[2];
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    c->walkTarget[0] = ((Enemy *)c->target)->pos[0];
    c->walkTarget[1] = ((Enemy *)c->target)->pos[1];
    c->walkTarget[2] = ((Enemy *)c->target)->pos[2];
    switch (c->stateId) {
    case 0:
        enemySetMoveMode(e, 8);
        c->speedLimit = c->runSpeed;
        if (newrnd() * (1.0f / 4294967296.0f) > 0.5f) {
            c->stateId = 4;
        } else {
            c->stateId = 3;
        }
        break;
    case 1:
        enemySetMoveMode(e, 512);
        if (!curAnim(e, 549) && !curAnim(e, 553)) {
            if ((curAnim(e, 533) || curAnim(e, 534)) && curAnimComplete(INST(e))) {
                setAnim(e, 549, 0.25f, 1.0f);
            } else if (!curAnim(e, 533) && !curAnim(e, 534)) {
                c->stateId = 2;
                c->stateFlags |= 2;
            }
        } else if (curAnim(e, 549) && curAnimComplete(INST(e))) {
            setAnim(e, 553, 0.25f, 1.0f);
            if (updateframesi > 0) soundDelayStartEx(170, e->pos, 65, 0);
        } else if (curAnim(e, 553) && curAnimComplete(INST(e))) {
            c->stateId = 2;
            c->stateFlags |= 2;
        }
        break;
    case 2:
        if (c->stateFlags & 2) enemySetMoveMode(e, 8);
        else {
            if (newrnd() * (1.0f / 4294967296.0f) > 0.5f) {
                c->stateId = 4;
            } else {
                c->stateId = 3;
            }
            c->stateFlags &= ~2;
        }
        break;
    case 3:
        if (!(c->animFlags & 0x804)) {
            if (!curAnim(e, 559)) {
                enemySetMoveMode(e, 512);
                setAnim(e, 559, 0.25f, 1.0f);
            } else if (curAnimComplete(INST(e))) {
                enemySetMoveMode(e, 1);
                enemySetMoveMode(e, 4);
            }
        } else {
            enemySetMoveMode(e, 1);
            enemySetMoveMode(e, 4);
        }
        if (dist < 9.0f) c->stateId = 1;
        break;
    case 4:
        if (!(c->animFlags & 0x804)) {
            if (!curAnim(e, 559)) {
                enemySetMoveMode(e, 512);
                setAnim(e, 559, 0.25f, 1.0f);
            } else if (curAnimComplete(INST(e))) {
                enemySetMoveMode(e, 1);
                enemySetMoveMode(e, 2048);
            }
        } else {
            enemySetMoveMode(e, 1);
            enemySetMoveMode(e, 2048);
        }
        if (dist < 9.0f) c->stateId = 1;
        break;
    }
}


void enemyDeleteNPC(Enemy *e);
void *specialfxNewSpawn(int type, float *pos, int colour, EnemyChr *c, Enemy *prop);
#ifdef VERSION_US_1_1

/**
 * Test whether any player can see the room of a character.
 *
 * @behavior MUST compare the character room with every room list of every player. Only US 1.1
 *     builds this function.
 * @param e Character to test.
 * @return 1 when visible and 0 otherwise.
 */
static inline int deathVisible(Enemy *e) {
    int i, j, visible = 0;
    for (i = 0; i < lvnumplayers && !visible; i++) {
        for (j = 0; j < players[i].numRooms && !visible; j++) {
            if (players[i].rooms[j] == e->room) visible = 1;
        }
    }
    return visible;
}
#else
int isRoomVisibleByAnyPlayer(int room);
#define deathVisible(e) isRoomVisibleByAnyPlayer(e->room)
#endif

/**
 * Run the dying state.
 *
 * @behavior MUST play death sounds and, once the body is out of sight or its effect ran, respawn
 *     or delete the character by game mode.
 * @param e Character in state 16.
 */
void dying(Enemy *e) {
    EnemyChr *c = CHR(e);
    int anim;
    enemySetMoveMode(e, 32);
    c->burstShots = 0;
    c->stateFlags &= ~2u;
    if (curAnim(e, 469) && !curAnimComplete(INST(e))) return;
    if ((c->mode == 0 || c->mode == 2) &&
        ((unsigned)((anim = INST(e)->a.anim) - 566) <= 40 || anim == 472 || anim == 471 || anim == 510 ||
         anim == 509) &&
        curAnimComplete(INST(e))) {
        if (!deathVisible(e) || c->spawnPending == 1) {
            switch (curgameparms[18]) {
            case 6:
            case 7: enemyDeleteNPC(e); return;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5: {
                e->flags10 = (e->flags10 & ~0xf000000) | 32;
                c->prevBehavior = c->behavior;
                c->behavior = 32;
                c->stateSeconds = 0.0f;
                setAnim(e, 3, 0.0f, 2.0f);
            } break;
            }
        } else if (!c->spawnPending) {
            specialfxNewSpawn(5, e->pos, -1, c, 0);
            c->spawnPending = 1;
        }
    } else if ((c->mode == 0 || c->mode == 2) && (unsigned)(INST(e)->a.anim - 566) <= 40 &&
               !curAnimComplete(INST(e))) {
        e->flags10 &= ~32u;
        {
            ChrInstance *model = INST(e);
            int index = model->skel->idx == 0 ? model->a.anim - 566 : model->a.anim - 587;
            if (index < 0) index = 0;
            if (index > 19) index = 19;
            if (model->a.frame > deathSoundTime[index] && c->stateId != 99) {
                if (updateframesi > 0) soundStart(deathSound[index], (int *)e->pos);
                c->stateId = 99;
            }
        }
    }
    if (c->mode == 1) {
        if ((curAnim(e, 524) || curAnim(e, 525)) && curAnimComplete(INST(e))) {
            e->flags10 |= 32;
            if (c->previousAnimFlags & 0x400) {
                c->prevBehavior = c->behavior;
                c->behavior = 0x10000;
            } else {
                c->prevBehavior = c->behavior;
                c->behavior = 8;
            }
            c->stateSeconds = 0;
        } else if ((curAnim(e, 524) || curAnim(e, 525)) && !curAnimComplete(INST(e))) {
            e->flags10 |= 32;
        } else if ((curAnim(e, 577) || curAnim(e, 579)) && curAnimComplete(INST(e)) &&
                   (e->flags10 & 0x10000000)) {
            int visible;
#ifdef VERSION_US_1_1
            e->flags10 &= ~32u;
            visible = deathVisible(e);
#else
            visible = deathVisible(e);
            e->flags10 &= ~32u;
#endif
            if (!visible || c->spawnPending == 1) {
                if (curgameparms[18] == 3 && (curgameparms[20] & 32)) {
                    e->flags10 = (e->flags10 & ~0xf000000) | 32;
                    c->prevBehavior = c->behavior;
                    c->behavior = 32;
                    c->stateSeconds = 0.0f;
                    setAnim(e, 3, 0.0f, 2.0f);
                    return;
                } else {
                    enemyDeleteNPC(e);
                    return;
                }
            } else if (!c->spawnPending) {
                specialfxNewSpawn(5, e->pos, -1, c, 0);
                c->spawnPending = 1;
            }
        } else if ((curAnim(e, 577) || curAnim(e, 579)) && !curAnimComplete(INST(e))) {
            if (e->flags10 & 0x10000000)
                e->flags10 &= ~32u;
            else
                e->flags10 |= 32;
            {
                ChrInstance *model = INST(e);
                int index = model->skel->idx == 0 ? model->a.anim - 566 : model->a.anim - 587;
                if (index < 0) index = 0;
                if (index > 19) index = 19;
                if (model->a.frame > deathSoundTime[index] && c->stateId != 99) {
                    if (updateframesi > 0) soundStart(deathSound[index], (int *)e->pos);
                    c->stateId = 99;
                }
            }
        }
    }
}

int *lvGetGunComboNums(void);
void specialfxFreePtr(int);
void chrRespawn(EnemyChr *);
int lvCheckCreateFlags(int);
int lvGetRandomAiSpawn(EnemyChr *);
int campingPad(int);
int moveTest(int, float *, float *, float *, int, int, float, float);
float moveFindFloor(float *, int *, void **, float, float);
int specialfxIsSpace(int, float *, int);
int specialfxGetBestSpawnType(int, float *, int);

/**
 * Place a character in the level and reset it for a new life.
 *
 * @behavior MUST free old effects, reset the record, choose the start state, target and pad, set
 *     the skill values and start the spawn effect. In mode 7 MAY delete a character that its setup
 *     rejects.
 * @param e Character to spawn.
 */
void spawn(Enemy *e) {
    EnemyChr *c = CHR(e);
    int index = c - chrinfo;
    int *guns = lvGetGunComboNums();
    unsigned int flags;
    float from[4], to[4];
    int show, type, colour;
    EnemyPad *pad;
    if (c->spawnfx) {
        specialfxFreeSpawn((int *)c->spawnfx);
        c->spawnfx = 0;
        if (c->effect) {
            specialfxFreePtr(c->effect);
            c->effect = 0;
        }
    }
    flags = c->stateFlags;
    if (flags & 16) {
        int gun = c->combo;
        int mode = c->queuedBehavior;
        int target = c->target;
        int old = c->restoreOnRespawn;
        int state = c->stateId;
        chrRespawn(c);
        c->stateFlags |= 16;
        if (curgameparms[18] == 6) c->target = target;
        else c->target = suggestTarget(e, (int)players->prop, 0);
        c->combo = gun;
        if (mode & 0x40000) {
            c->queuedBehavior = 0;
            mode &= ~0x40000;
            c->behavior = mode;
        } else {
            c->queuedBehavior = mode;
            c->behavior = 8192;
        }
        if (old == -1) {
            if (mode == 65536) c->stateId = state;
            else c->ambushPad = state;
            {
                register int initial __asm__("$3") = 16;
                c->stateFlags = initial;
            }
            if (!(flags & 1)) c->stateFlags |= 32;
            if (flags & 2) c->stateFlags &= ~256;
            else c->stateFlags |= 256;
            if (flags & 4) c->stateFlags |= 1024;
#ifndef VERSION_US_1_1
            if (flags & 8) c->stateFlags |= 32768;
#endif
        }
    } else {
        chrRespawn(c);
        chrClearGuns(c);
        {
            int *parms = curgameparms;
            do {} while (0); /* Needed to match. */
            c->target = 0;
            {
                int mode = parms[18];
                do {} while (0); /* Needed to match. */
                {
                    int seven = 7;
                    if (mode == seven) {
                        int chosen = suggestTarget(e, (int)players->prop, 0);
                        SpawnSetup *s = setup;
                        int n = lvnumplayers;
                        int id = c->chrnum;
                        int total = s->charCount + n;
                        c->target = chosen;
                        if (id < total) {
                            PatrolInfo *p = &s->chars[id - n];
                            if (lvCheckCreateFlags(p->info[2])) {
                                c->curpad = padNumFromExtref(p->info[0]);
                                c->ambushPad = padNumFromExtref(p->info[1]);
                                if (p->info[4] != -1) c->combo = guns[p->info[4]];
                                {
                                    int mode = p->info[3];
                                    if (mode & 0x40000) {
                                        c->queuedBehavior = 0;
                                        c->behavior = mode & ~0x40000;
                                    } else {
                                        c->behavior = 8192;
                                        c->queuedBehavior = p->info[3];
                                    }
                                }
                                if (p->path && !(p->info[3] & 65536)) {
                                    if (p->path & 1) c->stateFlags &= ~32;
                                    if (p->path & 2) c->stateFlags &= ~256;
                                    if (p->path & 4) c->stateFlags |= 1024;
#ifndef VERSION_US_1_1
                                    if (p->path & 8) c->stateFlags |= 32768;
#endif
                                }
                            } else {
                                enemyDeleteNPC(e);
                                return;
                            }
                        } else {
                            c->behavior = 8192;
                            c->queuedBehavior = 8;
                        }
                    } else {
                        int i = 0;
                        if (mode == 4 && e == escort[0]) {
                            c->prevBehavior = c->behavior;
                            c->behavior = 65536;
                            c->stateSeconds = 0;
                            c->curpad = padNumFromExtref(setup->paths->pads[0]);
                            c->target = 0;
                        } else {
                            /* Enter before the first attempt, then count only occupied pads. */
                            goto retry;
                            do {
                                ++i;
                            retry:
                                if (i >= 10) break;
                                c->curpad = lvGetRandomAiSpawn(c);
                            } while (campingPad(c->curpad));
                            campingPad(c->curpad);
                            c->target = 0;
                            switch (c->mode) {
                            case 3:
                                c->hands[0].type = c->hands[1].type = 0;
                                c->stateSeconds = 0;
                                c->combo = 1;
                                c->prevBehavior = c->behavior;
                                c->behavior = 1024;
                                c->stateSeconds = newrnd() * (1.0f / 4294967296.0f);
                                break;
                            case 0:
                                setAnim(e, 3, 0.0f, 2.0f);
                                c->stateSeconds = 0.0f;
                                c->prevBehavior = c->behavior;
                                c->behavior = 64;
                                break;
                            case 1:
                            case 2:
                                c->prevBehavior = c->behavior;
                                c->behavior = 128;
                                c->stateSeconds = 0;
                                break;
                            }
                        }
                        if ((curgameparms[20] & 32) && curgameparms[17] == 24) c->behavior = 8192;
                    }
                }
            }
        }
    }
    c->nextpad = -1;
    c->padStepsLeft = 0;
    c->padRetries = 0;
    e->scale = 1.0f;
    switch ((unsigned)c->queuedBehavior) {
    case 0x80000:
        c->animFlags = 12;
        ((int(*)[2])triggerpads)[numtriggerpads][0] = c->ambushPad;
        ((int(*)[2])triggerpads)[numtriggerpads++][1] = c->chrnum;
        setAnim(e, 113, 0.0f, 1.0f);
        break;
    case 0x4000:
    case 0x8000:
    case 0x200000:
    case 0x400000:
        c->animFlags = 1;
        ((int(*)[2])triggerpads)[numtriggerpads][0] = c->ambushPad;
        ((int(*)[2])triggerpads)[numtriggerpads++][1] = c->chrnum;
        break;
    case 0x2000000:
        c->combo = 0;
        c->animFlags = 8;
        break;
    default:
        c->animFlags = 1;
    }
    {
        float oldY = c->runSpeed;
        int num = c->curpad;
        {
            int size = sizeof(EnemyPad);
            int *par = curgameparms;
            __asm__("" : : "r"(par), "r"(size), "f"(oldY));
            {
                int offset = num * size;

                {
                    EnemyPad *table = levelpads;
                    register float floor __asm__("$f1") = spawnFloor[0];
                    pad = (EnemyPad *)(offset + (int)table);
                    c->speedLimit = oldY;
                    c->floorBeforeMove = floor;
                    c->prevBehavior = 0;
                    c->restoreOnRespawn = 0;
                    c->targetVisible = 0;
                    c->burstShots = 0;
                    e->pos[0] = pad->pos[0];
                    e->pos[1] = pad->pos[1] + 0.2f;
                    e->pos[2] = pad->pos[2];
                    e->yawMax = e->yaw = e->yawMin = pad->heading;
                }
            }
        }
    }
    c->aimPitch = 0.0f;
    c->facing = e->yaw;
    c->stuckPos[0] = e->pos[0];
    c->stuckPos[1] = e->pos[1];
    c->stuckPos[2] = e->pos[2];
    c->weight = 1.0f;
    if (curgameparms[18] == 7) {
        if (curgameparms[19] == 0) c->slowness = (newrnd() * (1.0f / 4294967296.0f) + 2.0f) * 0.2f;
        if (curgameparms[19] == 1) c->slowness = (newrnd() * (1.0f / 4294967296.0f) + 1.0f) * 0.2f;
        if (curgameparms[19] == 2) c->slowness = (newrnd() * (1.0f / 4294967296.0f) + 0.0f) * 0.2f;
        c->miss = 0.5f;
    } else {
        register float skill __asm__("$f5");
        float spread;
        register float base __asm__("$f2");
        unsigned int r = newrnd();
        int id = c->chrnum;
        float delta = 4 - ((unsigned char *)curgameparms)[49 + id];
        float rn;
        register float delay __asm__("$f0");
        register float gain __asm__("$f1");
        register float level __asm__("$f2");
        int slot;
        /* Convert the unsigned sample without overflowing a signed word. */
        if ((int)r >= 0) rn = (int)r;
        else {
            rn = (int)((r & 1) | (r >> 1));
            rn += rn;
        }
        delay = rn * (1.0f / 4294967296.0f);
        level = curgameparms[27];
        skill = level / 40.0f;
        {
            float bias;
            gain = 0.8f;
            rn = 0.01f;
            bias = 0.1f;
            delay = delta + delay;
            level = 0.2f;
            slot = id - lvnumplayers;
            delay += rn;
            gain *= skill;
            delay *= level;
            base = 0.45f;
            spread = gain + bias;
            c->slowness = delay;
            __asm__("" : : "r"(slot), "f"(spread) : "memory");
        }
        delay = 1.0f - skill;
        delay *= base;
        gain = 0.05f;
        base = delay + gain;
        __asm__("" : "+f"(base), "+r"(slot) : : "memory");
        {
            float count = curgameparms[2];
            float value;
            value = (float)slot / count * spread + base;
            /* The original compares the result but stores it on both paths. */
            if (value > 0) c->miss = value;
            else c->miss = value;
        }
    }
    {
        float delay = c->slowness;
        register float total __asm__("$f0") = delay + 0.25f;
        c->spread *= total;
    }
    from[0] = e->pos[0];
    from[1] = e->pos[1];
    from[2] = e->pos[2];
    moveTest(index, e->pos, from, to, 0, 1, 1.8f, currentplayer->radius);
    {
        float height = 1.8f;
        float radius = currentplayer->radius;
        register int n __asm__("$4") = index;
        register float *a __asm__("$5") = from;
        register float *b __asm__("$6") = to;
        __asm__("" : "+f"(height), "+f"(radius) : "r"(n), "r"(a), "r"(b));
        moveTest(n, a, b, 0, 0, 1, height, radius);
    }
    e->previousPos[0] = e->pos[0] = to[0];
    e->previousPos[1] = e->pos[1] = to[1];
    e->previousPos[2] = e->pos[2] = to[2];
    c->floorBeforeMove = moveFindFloor(e->pos, 0, 0, 1.8f, currentplayer->radius);
    enemySetRoom(e, 1);
    show = 0;
    colour = type = -1;
    if (curgameparms[18] == 7) {
        if (lvlevelnum == 9 || lvlevelnum == 27) {
            show = 1;
#ifdef VERSION_US_1_1
            type = specialfxIsSpace(3, e->pos, e->room) ? show : 0;
#else
            type = 1;
#endif
            colour = 2;
        } else if (c->mode == 1 || c->mode == 2) {
            show = 1;
            type = specialfxIsSpace(3, e->pos, e->room) ? 3 : 0;
            colour = 2;
        }
    } else show = !c->skipSpawnfx;
    if (show && deathVisible(e)) {
        if (type == -1) type = specialfxGetBestSpawnType(index, e->pos, e->room);
        c->spawnfx = specialfxNewSpawn(type, e->pos, colour, c, 0);
    }
    c->skipSpawnfx = 0;
    c->stateFlags &= ~0x3000;
}

int findNextPad(int *pad);
void enemySetIdleAnimation(Enemy *e);

Enemy *selectWeaponPad(Enemy *e);

/**
 * Run the weapon search state.
 *
 * @behavior MUST walk to a weapon pickup or to an object target and then select the next state.
 * @param e Character in state 64.
 */
void findweapon(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *t = (Enemy *)c->target;
    int flag = 0;
    int p;
    if (t && t->type == 64) {
        flag = ((NewPickupData *)t->door)->type == 4;
    }
    if (!flag) {
        if (c->mode) {
            c->prevBehavior = c->behavior;
            c->behavior = 8;
            c->stateSeconds = 0;
            return;
        }
        if (c->hands[1].prop == 0) {
            if (c->nextpad < 0 || (c->wantedPickup && !(((Prop *)c->wantedPickup)->flags10 & 1))) {
                Enemy *w = selectWeaponPad(e);
                c->wantedPickup = (int)w;
                if (w) {
                    c->nextpad = ((NewPickupData *)w->door)->lastPadnum;
                } else {
                    enemySetMoveMode(e, 8);
                    enemySetMoveMode(e, 512);
                    enemySetIdleAnimation(e);
                    return;
                }
            }
        }
    }
    enemySetMoveMode(e, 1);
    c->speedLimit = c->runSpeed;
    if (!flag && (c->hands[0].prop || c->hands[1].prop)) {
        c->prevBehavior = c->behavior;
        c->behavior = 128;
        c->stateSeconds = 0;
        return;
    }
    p = findNextPad(&c->curpad);
    if (p == -2) {
        c->prevBehavior = c->behavior;
        c->behavior = 256;
        c->wantedPickup = 0;
        goto clr;
    }
    if (p == -1) {
        if (flag) {
            c->prevBehavior = c->behavior;
            c->behavior = 128;
            c->stateSeconds = 0;
            return;
        }
        c->nextpad = p;
        return;
    }
    c->walkTarget[0] = levelpads[p].pos[0];
    c->walkTarget[1] = levelpads[p].pos[1];
    c->walkTarget[2] = levelpads[p].pos[2];
    {
        float dx = e->pos[0] - c->walkTarget[0];
        float dy = e->pos[1] - c->walkTarget[1];
        float dz = e->pos[2] - c->walkTarget[2];
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->curpad = p;
            c->padStepsLeft--;
        }
    }
    if (c->stateFlags & 1) {
        c->prevBehavior = c->behavior;
        c->behavior = 256;
    clr:
        c->stateSeconds = 0;
    }
}

unsigned int newrnd(void);
int campingPad(int pad);

/**
 * Choose a weapon pickup from the list of the current pad.
 *
 * @behavior MUST prefer a random one of the available pickups on unwatched pads and then any
 *     remaining pickup.
 * @param e Character that looks for a weapon.
 * @return The pickup prop, or null when there is none.
 */
Enemy *selectWeaponPad(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *list[8];
    int n = 0;
    int i;
    int pad;
    Enemy *p;
    int d;
    for (i = 4; i >= 0; i--) {
        pad = c->curpad;
        p = levelpadsextra[pad].slot[i];
        if (p == 0) continue;
        if (!(p->flags10 & 1)) continue;
        d = ((NewPickupData *)p->door)->lastPadnum;
        if (pad == d) continue;
        if (campingPad(d)) continue;
        pad = c->curpad;
        list[n++] = levelpadsextra[pad].slot[i];
    }
    if (n == 1) {
        return list[0];
    }
    if (n >= 2) {
        return list[newrnd() % n];
    }
    pad = c->curpad;
    for (i = 4; i >= 0; i--) {
        p = levelpadsextra[pad].slot[i];
        if (p != 0 && (p->flags10 & 1) && pad != ((NewPickupData *)p->door)->lastPadnum) {
            return p;
        }
    }
    for (i = 4; i >= 0; i--) {
        p = levelpadsextra[pad].slot[i];
        if (p != 0 && pad != ((NewPickupData *)p->door)->lastPadnum) {
            return p;
        }
    }
    return 0;
}

/**
 * Choose a health pickup when the character is hurt.
 *
 * @behavior MUST score each available pickup by inverse distance and MUST set it as target.
 * @param e Character to check.
 * @return The pad of the chosen pickup, or -1 when healthy or not worth the walk.
 * @note Quirk: the target can change even when the return is -1.
 */
int enemyCheckHealth(Enemy *e) {
    EnemyChr *c = CHR(e);
    float health = e->scale * (c->toughness + 1.0f);
    float best = 0.0f;
    int pad = -1;
    int i;
    if (health > 0.9f || newrnd() * (1.0f / 4294967296.0f) < c->slowness)
        return -1;
    for (i = 0; i < numPickupHealth; i++) {
        if (((Enemy *)healthspawn[i].prop)->flags10 & 1) {
            float dx = e->pos[0] - ((Enemy *)healthspawn[i].prop)->pos[0];
            float dy = e->pos[1] - ((Enemy *)healthspawn[i].prop)->pos[1];
            float dz = e->pos[2] - ((Enemy *)healthspawn[i].prop)->pos[2];
            float score = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
            register float hp __asm__("$f1") = e->scale;
            register int kind __asm__("$2") = CHR(((Enemy *)healthspawn[i].prop))->chrnum;
            if (kind == 4) {
                if (hp <= 0.6f) score *= 2.0f;
            } else if (hp >= 0.6f)
                score *= 2.0f;
            if (score > best) {
                best = score;
                *(void **)&c->target = healthspawn[i].prop;
                pad = healthspawn[i].navPad;
            }
        }
    }
    if (pad != -1 && (1.0f - health) * best > 0.01f)
        return pad;
    return -1;
}

int chrCountKills(EnemyChr *);

/**
 * Run the target selection state.
 *
 * @behavior MUST pick a new target by game mode and enter the hunt, weapon search or defend state,
 *     or stand when there is none.
 * @param e Character in state 128.
 * @hazard The candidate list holds 108 entries.
 */
void selectTarget(Enemy *e) {
    Enemy *candidates[108];
    EnemyChr *c = CHR(e);
#define TARGET (*(Enemy **)&c->target)
    Enemy *old = TARGET;
    int previous, i, count, pad, defenders;
    /* The final switch keeps its pad or character test in v1 through the branch slot. */
    register int kind __asm__("$3");
    float best, score, dx, dy, dz, dist, distance;
    float root;
    TARGET = 0;
    switch (curgameparms[18]) {
    case 6:
        if (numBases > 0) TARGET = (Enemy *)bases[currentbase].prop;
        else TARGET = (Enemy *)players[newrnd() % lvnumplayers].prop;
        break;
    case 7:
        TARGET = (Enemy *)suggestTarget(e, (int)players->prop, 0);
        break;
    case 2:
    case 5:
        if (c->bagprop) {
            for (i = 0; i < numPickupDrops; i++) {
                Enemy *drop = dropspawn[i].prop;
                if (((NewPickupData *)drop->door)->team == c->team) {
                    TARGET = drop;
                    c->stateFlags &= ~64;
                    c->stateFlags |= 128;
                }
            }
            break;
        }
        score = enemyMaxScore[0];
        if (!TARGET && !(teamflag[c->team] & 1)) {
            for (i = 0; i < numPickupBags; i++) {
                Enemy *bag = bagspawn[i].prop;
                if (((NewPickupData *)bag->door)->state == 1 && ((NewPickupData *)bag->door)->team != c->team && (bag->flags10 & 1)) {
                    dx = e->pos[0] - bag->pos[0];
                    dy = e->pos[1] - bag->pos[1];
                    dz = e->pos[2] - bag->pos[2];
                    dist = dx * dx + dy * dy + dz * dz;
                    if (dist < score) {
                        score = dist;
                        TARGET = bag;
                        c->stateFlags |= 64;
                        c->stateFlags &= ~128;
                    }
                }
            }
            if (newrnd() * (1.0f / 4294967296.0f) > 0.5f) TARGET = 0;
        }
        score = enemyMaxScore[0];
        if (!TARGET && (teamflag[c->team] & 4)) {
            for (i = 0; i < numactivechars + lvnumplayers; i++) {
                Prop *bag = (Prop *)chrinfo[i].bagprop;
                if (bag && ((NewPickupData *)bag->door)->team == c->team) {
                    Enemy *carrier = (Enemy *)chrinfo[i].prop;
                    dx = e->pos[0] - carrier->pos[0];
                    dy = e->pos[1] - carrier->pos[1];
                    dz = e->pos[2] - carrier->pos[2];
                    dist = dx * dx + dy * dy + dz * dz;
                    if (dist < score) TARGET = carrier;
                    break;
                }
            }
            if (newrnd() * (1.0f / 4294967296.0f) > 0.5f) TARGET = 0;
        }
        if (TARGET) break;
        defenders = 0;
        for (i = lvnumplayers; i < numactivechars + lvnumplayers; i++) {
            if (i != c->chrnum && c->team == chrinfo[i].team &&
                ((chrinfo[i].behavior == 8 && TARGET && TARGET->type == 64) || chrinfo[i].behavior == 2)) {
                if (!(++defenders & 1)) {
                    c->nextpad = enemyChooseDefendPad(e);
                    if (c->nextpad != -1) {
                        goto defend;
                    }
                }
            }
        }
        if (TARGET) break;
    case 3:
        pad = enemyCheckHealth(e);
        if (pad != -1) {
            previous = c->behavior;
            c->behavior = 64;
            c->nextpad = pad;
            goto changed;
        }
        count = 0;
        for (i = 0; i < numactivechars + lvnumplayers; i++) {
            if (chrinfo[i].animFlags == 32 || chrinfo[i].team == c->team) continue;
            if (i < lvnumplayers && players[i].campTimer > 4.0f) continue;
            candidates[count++] = (Enemy *)chrinfo[i].prop;
        }
        best = enemyMaxScore[0];
        for (i = 0; i < count; i++) {
            int kills;
            dx = e->pos[0] - candidates[i]->pos[0];
            dy = e->pos[1] - candidates[i]->pos[1];
            dz = e->pos[2] - candidates[i]->pos[2];
            root = sqrtf(dx * dx + dy * dy + dz * dz);
            distance = root;
            kills = chrCountKills(CHR(candidates[i]));
            if (!kills) kills = 1;
            dist = kills / distance;
            if (dist < best) {
                best = dist;
                TARGET = candidates[i];
            }
        }
        if (!TARGET) goto idle;
        break;
    case 4:
        if (teamflag[c->team] & 16) {
            if (old != escort[0]) TARGET = escort[0];
            else {
                count = 0;
                for (i = 0; i < numactivechars + lvnumplayers; i++) {
                    if ((teamflag[chrinfo[i].team] & 32) && !(chrinfo[i].animFlags & 32))
                        candidates[count++] = (Enemy *)chrinfo[i].prop;
                }
                best = enemyMinScore[0];
                for (i = 0; i < count; i++) {
                    dx = e->pos[0] - candidates[i]->pos[0];
                    dy = e->pos[1] - candidates[i]->pos[1];
                    dz = e->pos[2] - candidates[i]->pos[2];
                    root = sqrtf(dx * dx + dy * dy + dz * dz);
                    dist = 1.0f / root;
                    if (dist > best) {
                        best = dist;
                        TARGET = candidates[i];
                    }
                }
                if (!TARGET) TARGET = escort[0];
            }
        } else TARGET = escort[0];
        break;
    case 1:
        if (!(((NewPickupData *)((Enemy *)bagspawn[0].prop)->door)->state & 4)) {
            TARGET = bagspawn[0].prop;
            c->stateFlags |= 64;
            c->stateFlags &= ~128;
        } else {
            for (i = 0; i < numactivechars + lvnumplayers; i++) {
                if (chrinfo[i].bagprop) TARGET = (Enemy *)chrinfo[i].prop;
            }
            if ((curgameparms[20] & 1) && TARGET && CHR(((Enemy *)TARGET))->team == c->team) {
                Enemy *closest = 0;
                score = enemyMaxScore[0];
                for (i = 0; i < numactivechars + lvnumplayers; i++) {
                    EnemyChr *other = &chrinfo[i];
                    if (other->team != c->team && !(other->animFlags & 32) &&
                        (Enemy *)other->target == TARGET && other->behavior == 2) {
                        Enemy *carrier = TARGET;
                        Enemy *p = (Enemy *)other->prop;
                        float x = carrier->pos[0] - p->pos[0];
                        float y = carrier->pos[1] - p->pos[1];
                        float z = carrier->pos[2] - p->pos[2];
                        dist = x * x + y * y + z * z;
                        if (dist < score) {
                            score = dist;
                            closest = p;
                        }
                    }
                }
                if (closest) TARGET = closest;
            }
        }
        break;
    }
    if (TARGET) {
        Enemy *t = (Enemy *)TARGET;
        c->padStepsLeft = 0;
        c->padRetries = 0;
        kind = t->type;
        switch (kind) {
        case 8:
            c->nextpad = CHR(t)->curpad;
            kind = (unsigned)(c->mode - 1) < 2;
            break;
        case 64: c->nextpad = kind = ((NewPickupData *)t->door)->lastPadnum; break;
        case 256: c->nextpad = kind = ((CarData *)t->door)->curpad; break;
        case 1:
            kind = (int)bases;
            c->nextpad = ((EnemyBase *)kind)[currentbase].navPad;
            break;
        default: goto assign;
        }
        __asm__("" : : "r"(kind));
    assign:
        previous = c->behavior;
        c->behavior = 8;
        goto changed;
    defend:
        previous = c->behavior;
        c->behavior = 4;
    changed:
        c->prevBehavior = previous;
        c->stateSeconds = 0;
    } else {
    idle:
        enemySetMoveMode(e, 8);
    }
#undef TARGET
}

/* Unit vector to the side of an unrotated character. */
EnemyVec enemySideVec __attribute__((section(".rodata"), aligned(16))) = {1.0f, 0.0f, 0.0f};

/**
 * Turn a proposed target into the target to use.
 *
 * @behavior In mode 7 with two or more players MUST replace the first player by a carrier or the
 *     nearest living player, unless `mode` is 1, 3 or 4.
 * @param e Character that looks for a target.
 * @param target Proposed target prop.
 * @param mode Reason code from 0 to 4.
 * @return The target prop.
 * @hazard When every player is farther than the maximum distance the lookup reads before the
 *     character table.
 */
int suggestTarget(Enemy *e, int target, int mode) {
    if (curgameparms[18] == 7) {
        if ((unsigned int)(mode - 3) < 2 || mode == 1) {
            return target;
        }
        if (target == (int)players->prop && lvnumplayers >= 2) {
            int best = -1;
            float bestd = enemyTargetMaxDist[0];
            int i;
            float d, dx, dy, dz;
            for (i = 0; i < lvnumplayers; i++) {
                if (players[i].moveState != 4) {
                    Enemy *t;
                    if (chrinfo[i].bagprop) {
                        return (int)chrinfo[i].prop;
                    }
                    t = (Enemy *)chrinfo[i].prop;
                    dx = t->pos[0] - e->pos[0];
                    dy = t->pos[1] - e->pos[1];
                    dz = t->pos[2] - e->pos[2];
                    d = dx * dx + dy * dy + dz * dz;
                    if (d < bestd) {
                        bestd = d;
                        best = i;
                    }
                }
            }
            if (best == -1) {
                for (i = 0; i < lvnumplayers; i++) {
                    Enemy *t = (Enemy *)chrinfo[i].prop;
                    dx = t->pos[0] - e->pos[0];
                    dy = t->pos[1] - e->pos[1];
                    dz = t->pos[2] - e->pos[2];
                    d = dx * dx + dy * dy + dz * dz;
                    if (d < bestd) {
                        bestd = d;
                        best = i;
                    }
                }
            }
            return (int)chrinfo[best].prop;
        }
    }
    return target;
}
void enemySetRoom(Enemy *e, int reset);

/**
 * Recover a character that lost its route.
 *
 * @behavior MUST move an unseen character to its closest pad, or choose a reachable pad, and then
 *     enter find my pad.
 * @param e Character in state 0x100.
 */
void findbearings(Enemy *e) {
    EnemyChr *c = CHR(e);
    int blocked = 0;
    int tries = 0;
    int pad, i, j;
    float delta[3], origin[3], normal[3], hit[3];
    float dx, dy, dz;
    if (!(e->flags10 & 0xf000000)) {
        int visible = 0;
        pad = closestpad(e->pos, 0.0f);
        for (i = 0; i < lvnumplayers; i++) {
            for (j = 0; j < players[i].numRooms; j++) {
                if (players[i].rooms[j] == levelpads[pad].room) visible = 1;
            }
        }
        if (!visible) {
            float *anim;
            c->curpad = pad;
            c->padStepsLeft = 0;
            c->padRetries = 0;
            e->pos[0] = levelpads[pad].pos[0];
            e->pos[1] = levelpads[pad].pos[1];
            e->pos[2] = levelpads[pad].pos[2];
            e->room = levelpads[pad].room;
            c->stateSeconds = 0;
            c->prevBehavior = c->behavior;
            c->behavior = 512;
            enemySetRoom(e, 0);
            anim = (float *)INST(e);
            anim[32] = 0;
            anim[33] = 0;
            anim[34] = 0;
            anim[26] = e->pos[0];
            anim[27] = e->pos[1];
            anim[28] = e->pos[2];
            anim[29] = e->pos[0];
            anim[30] = e->pos[1];
            anim[31] = e->pos[2];
            return;
        }
    }
    enemySetMoveMode(e, 8);
    if (!c->stuckCount || c->curpad < 0) {
        pad = closestpad(e->pos, 0.0f);
    } else {
        dx = e->pos[0] - levelpads[c->curpad].pos[0];
        dy = e->pos[1] - levelpads[c->curpad].pos[1];
        dz = e->pos[2] - levelpads[c->curpad].pos[2];
        pad = closestpad(e->pos, sqrtf(dx * dx + dy * dy + dz * dz));
    }
    if (pad != -1) {
        delta[0] = levelpads[pad].pos[0] - e->pos[0];
        delta[1] = levelpads[pad].pos[1] - e->pos[1];
        delta[2] = levelpads[pad].pos[2] - e->pos[2];
        origin[0] = c->shotOrigin[0];
        origin[1] = c->shotOrigin[1];
        origin[2] = c->shotOrigin[2];
        blocked = bgLineTest(e->room, origin, delta, 0, hit, normal, 0, 56, 0, 0);
    }
    while (blocked && pad != -1 && tries < 75) {
        dx = e->pos[0] - levelpads[pad].pos[0];
        dy = e->pos[1] - levelpads[pad].pos[1];
        dz = e->pos[2] - levelpads[pad].pos[2];
        pad = closestpad(e->pos, sqrtf(dx * dx + dy * dy + dz * dz));
        if (pad != -1) {
            delta[0] = levelpads[pad].pos[0] - e->pos[0];
            delta[1] = levelpads[pad].pos[1] - e->pos[1];
            delta[2] = levelpads[pad].pos[2] - e->pos[2];
            origin[0] = c->shotOrigin[0];
            origin[1] = c->shotOrigin[1];
            origin[2] = c->shotOrigin[2];
            blocked = bgLineTest(e->room, origin, delta, 0, hit, normal, 0, 56, 0, 0);
        }
        tries++;
    }
    if (pad == -1) {
        pad = closestpad(e->pos, 0.0f);
        e->pos[0] = levelpads[pad].pos[0];
        e->pos[1] = levelpads[pad].pos[1];
        e->pos[2] = levelpads[pad].pos[2];
        e->room = levelpads[pad].room;
    }
    c->curpad = pad;
    c->padStepsLeft = 0;
    c->padRetries = 0;
    c->stateSeconds = 0;
    c->prevBehavior = c->behavior;
    c->behavior = 512;
}

/**
 * Walk back to the current pad and resume.
 *
 * @behavior MUST enter the queued or a fitting state on arrival, attack a visible enemy and enter
 *     find bearings when stuck.
 * @param e Character in state 512.
 */
void findmypad(Enemy *e) {
    EnemyChr *c = CHR(e);
    float dx, dy, dz;
    c->speedLimit = c->walkSpeed;
    enemySetMoveMode(e, 1);
    c->walkTarget[0] = levelpads[c->curpad].pos[0];
    c->walkTarget[1] = levelpads[c->curpad].pos[1];
    c->walkTarget[2] = levelpads[c->curpad].pos[2];
    dx = e->pos[0] - c->walkTarget[0];
    dy = e->pos[1] - c->walkTarget[1];
    dz = e->pos[2] - c->walkTarget[2];
    if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
        if (c->queuedBehavior) {
            c->prevBehavior = c->behavior;
            c->behavior = c->queuedBehavior;
            c->queuedBehavior = 0;
            goto clr;
        } else if (curgameparms[18] == 1 && c->bagprop) {
            c->prevBehavior = c->behavior;
            c->behavior = 8;
            goto clr;
        } else if (!c->hands[1].prop && !c->mode) {
            c->prevBehavior = c->behavior;
            c->behavior = 64;
            c->padRetries = 0;
            c->stateSeconds = 0;
            c->padStepsLeft = 0;
            c->speedLimit = c->runSpeed;
        } else if (c->target) {
            c->prevBehavior = c->behavior;
            c->behavior = 8;
            goto clr;
        } else {
            c->prevBehavior = c->behavior;
            c->behavior = 128;
            goto clr;
        }
    } else if (c->target && c->targetVisible && (((Prop *)c->target)->type == 1 ||
               (((Prop *)c->target)->type == 8 && c->team != CHR(((Enemy *)c->target))->team)) && c->hands[1].prop) {
        c->prevBehavior = c->behavior;
        c->behavior = 2;
        goto clr;
    } else if (c->stateSeconds > 0.5f && (c->stateFlags & 1)) {
        c->prevBehavior = c->behavior;
        c->behavior = 256;
    clr:
        c->stateSeconds = 0;
    }
}



/**
 * Test whether a character notices its target.
 *
 * @behavior MUST check sight, then nearby gunfire, then distance. MUST return 0 while players are
 *     invisible.
 * @param e Character with a target.
 * @return 0 unaware, 1 seen, 2 heard, 3 within 2 units.
 * @hazard The target pointer is not checked for null.
 */
int awareOfTarget(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *t;
    int i;
    float dx, dy, dz;
    if (invisible) {
        return 0;
    }
    if (checkInFront(e, ((Enemy *)c->target)->pos, c->viewConeLimit) && c->targetVisible) {
        return 1;
    }
    if (c->stateFlags & 0x20) {
        for (i = 0; i < lvnumplayers; i++) {
            EnemyChr *ch = &chrinfo[i];
            dx = ch->clearedAfterShot[0] - e->pos[0];
            dy = ch->clearedAfterShot[1] - e->pos[1];
            dz = ch->clearedAfterShot[2] - e->pos[2];
            if (dx * dx + dy * dy + dz * dz < bulletSoundRadius[ch->bulletType]) {
                return 2;
            }
        }
    }
    t = (Enemy *)c->target;
    dx = t->pos[0] - e->pos[0];
    dy = t->pos[1] - e->pos[1];
    dz = t->pos[2] - e->pos[2];
    if (dx * dx + dy * dy + dz * dz < 4.0f) {
        return 3;
    }
    return 0;
}

/**
 * Test whether a point lies within a view cone of a character.
 *
 * @behavior MUST compare the direction to the point with the character facing.
 * @param e Viewer.
 * @param pos Point of 3 floats. SHOULD differ from the viewer position.
 * @param dot Cosine of the cone half angle, from -1 to 1.
 * @return 1 when inside the cone and 0 otherwise.
 */
int checkInFront(Enemy *e, float *pos, float dot) {
    float d[3];
    EnemyVec fwd = enemyFwdVec;
    float m[16];
    float len;
    d[0] = pos[0] - e->pos[0];
    d[1] = pos[1] - e->pos[1];
    d[2] = pos[2] - e->pos[2];
    len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    d[0] *= 1.0f / len;
    d[1] *= 1.0f / len;
    d[2] *= 1.0f / len;
    matrixRotY(m, e->yawMin * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &fwd);
    if (d[0] * fwd.x + d[1] * fwd.y + d[2] * fwd.z > dot) {
        return 1;
    }
    return 0;
}

float sqrtf(float x);
void matrixRotY(float *m, float a);
void matrixVecRotAligned(float *m, EnemyVec *v);

/**
 * Test whether a point lies within a view cone of a pad.
 *
 * @behavior MUST compare the direction from the pad with the pad heading.
 * @param pad Pad number.
 * @param pos Point of 3 floats. SHOULD differ from the pad position.
 * @param dot Cosine of the cone half angle, from -1 to 1.
 * @return 1 when inside the cone and 0 otherwise.
 */
int checkInFrontOfPad(int pad, float *pos, float dot) {
    float d[3];
    EnemyVec fwd = enemyFwdVec;
    float m[16];
    float len;
    d[0] = pos[0] - levelpads[pad].pos[0];
    d[1] = pos[1] - levelpads[pad].pos[1];
    d[2] = pos[2] - levelpads[pad].pos[2];
    len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    d[0] *= 1.0f / len;
    d[1] *= 1.0f / len;
    d[2] *= 1.0f / len;
    matrixRotY(m, levelpads[pad].heading * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &fwd);
    if (d[0] * fwd.x + d[1] * fwd.y + d[2] * fwd.z > dot) {
        return 1;
    }
    return 0;
}

/**
 * Compare two directions against a cosine limit.
 *
 * @behavior MUST return the dot product only when it exceeds the limit.
 * @param a Unit vector of 3 floats.
 * @param b Unit vector of 3 floats.
 * @param dot Cosine limit.
 * @return The dot product, or -1.0 when it does not exceed the limit.
 */
float checkInFrontOfDir(float *a, float *b, float dot) {
    float d = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    if (d > dot) {
        return d;
    }
    return -1.0f;
}

float sqrtf(float x);
void matrixRotY(float *m, float a);
void matrixVecRotAligned(float *m, EnemyVec *v);

/**
 * Test whether a position lies within the facing cone of another character.
 *
 * @behavior MUST compare the direction from `b` to `a` with the facing of `b`.
 * @param a Character to look for.
 * @param b Character whose facing is used.
 * @param dot Cosine of the cone half angle.
 * @return 1 when inside the cone and 0 otherwise.
 */
int checkAimingFront(Enemy *a, Enemy *b, float dot) {
    float d[3];
    EnemyVec fwd = enemyFwdVec;
    float m[16];
    float len;
    d[0] = a->pos[0] - b->pos[0];
    d[1] = a->pos[1] - b->pos[1];
    d[2] = a->pos[2] - b->pos[2];
    len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    d[0] *= 1.0f / len;
    d[1] *= 1.0f / len;
    d[2] *= 1.0f / len;
    matrixRotY(m, CHR(b)->facing * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &fwd);
    if (d[0] * fwd.x + d[1] * fwd.y + d[2] * fwd.z > dot) {
        return 1;
    }
    return 0;
}


/**
 * Test on which side of a character a point lies.
 *
 * @behavior MUST compare the offset to the point with the side axis of the character.
 * @param e Reference character.
 * @param pos Point of 3 floats.
 * @param dot Limit for the unnormalized projection.
 * @return 1 when the projection exceeds the limit and 0 otherwise.
 */
int checkSide(Enemy *e, float *pos, float dot) {
    float d[3];
    EnemyVec side = enemySideVec;
    float m[16];
    d[0] = pos[0] - e->pos[0];
    d[1] = pos[1] - e->pos[1];
    d[2] = pos[2] - e->pos[2];
    matrixRotY(m, e->yawMin * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &side);
    if (d[0] * side.x + d[1] * side.y + d[2] * side.z > dot) {
        return 1;
    }
    return 0;
}

void specialfxFreePtr(int p);
void obInstResetOverride(ChrInstance *ob);
void statsKillMade(EnemyChr *killer, EnemyChr *victim);
void chrSelectDeathAnim(Enemy *e, int, int, int, int, int);
unsigned int newrnd(void);
int gunCanDetonateMines(EnemyChr *c);
void gunDetonateRemoteMines(EnemyChr *c);

/**
 * Kill a character.
 *
 * @behavior MUST record the kill and score, start the death animation, enter the dying state, drop
 *     ammunition, detonate remote mines and clear the guns.
 * @param e Victim.
 * @param killer Killing prop, or null.
 * @param param2 Death animation argument passed to chrSelectDeathAnim.
 * @param param3 Death animation argument passed to chrSelectDeathAnim.
 * @param param4 Death animation argument passed to chrSelectDeathAnim.
 * @param param5 Death animation argument passed to chrSelectDeathAnim.
 * @param param6 Death animation argument passed to chrSelectDeathAnim.
 */
void enemyDie(Enemy *e, Enemy *killer, int param2, int param3, int param4, int param5, int param6) {
    EnemyChr *c = CHR(e);
    EnemyChr *kc;
    if (c->effect) {
        specialfxFreePtr(c->effect);
        c->effect = 0;
    }
    obInstResetOverride(INST(e));
    kc = 0;
    if (killer && killer->type == 8) {
        kc = CHR(killer);
    }
    if (c->mode != 1) {
        statsKillMade(kc, c);
        if (curgameparms[18] == 6 && killer && killer->type == 8) {
            CHR(killer)->score += 10;
        }
    }
    if (curgameparms[18] == 4 && killer && killer->type == 8 && e == escort[0]) {
        CHR(killer)->score += 1;
    }
    if (!(c->animFlags & 0x1000)) {
        chrSelectDeathAnim(e, param2, param3, param4, param5, param6);
    }
    c->stateSeconds = 0;
    c->prevBehavior = c->behavior;
    c->behavior = 16;
    enemySetMoveMode(e, 32);
    if (c->mode == 1) {
        c->shotPos[0] = 0;
        c->shotPos[1] = 0;
        c->shotPos[2] = 0;
    }
    if (c->hands[1].prop) {
        unsigned int r = newrnd();
        int v = r % (int)(guns[c->hands[1].type].quantity * 0.3f) + 5;
        int *p = c->slotAmmo;
        p += guns[c->hands[1].type].ammotype;
        *p = v;
    }
    if (gunCanDetonateMines(c)) {
        gunDetonateRemoteMines(c);
    }
    chrClearGuns(c);
}

void enemyInformOthers(Enemy *e);
int suggestTarget(Enemy *e, int, int);

/**
 * React to a hit from another character.
 *
 * @behavior For a human character that is not the escort MUST turn an idle or hunting one against
 *     an attacker of another team and MUST inform the others.
 * @param e Character that was hit.
 * @param o Attacker.
 */
void enemyInformHit(Enemy *e, Enemy *o) {
    EnemyChr *c = CHR(e);
    if (c->mode == 0) {
        if (curgameparms[18] != 4 || e != (Enemy *)escort[0]) {
            if (c->behavior == 8 || c->behavior == 128 || c->behavior == 0x10000 || c->behavior == 0x20000) {
                if (c->team != CHR(o)->team) {
                    Enemy *t = (Enemy *)suggestTarget(e, (int)o, 3);
                    int old, np;
                    EnemyChr *tc;
                    c->padStepsLeft = 0;
                    tc = CHR(t);
                    c->padRetries = 0;
                    old = c->behavior;
                    np = tc->curpad;
                    c->behavior = 8;
                    c->nextpad = np;
                    c->prevBehavior = old;
                    c->target = (int)t;
                    c->stateSeconds = 0;
                    c->hitTimer = 0;
                }
            }
            enemyInformOthers(e);
        }
    }
}
int bgPortalCrossed(float *, float *, int, int, int);
void propCalcRooms(Enemy *);
float sinf(float), cosf(float);

/* The pad test annuls the goal load on arrival. Keep the count store in
   the jump slot and join one instruction earlier to reload the goal. */
#define ROBOT_PIN(op, args) ".macro " #op " " #args "\n.purgem " #op "\n"
__asm__(ROBOT_PIN(bc1f, skip)
        ROBOT_PIN(lw, count:vararg)
        ROBOT_PIN(sw, pad:vararg)
        ROBOT_PIN(addu, decrement:vararg)
        ROBOT_PIN(sw, remaining:vararg)
        ROBOT_PIN(b, turn)
        ROBOT_PIN(l.s, goal:vararg)
        "bc1fl \\turn\nl.s \\goal\n"
        "lw \\count\nsw \\pad\naddu \\decrement\n"
        "b \\turn-4\nsw \\remaining\n"
        ".endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm\n");

/* Retain the slide result in f6 and f4 until the position stores. */
__asm__(".macro robotSlideCall\n"
        ROBOT_PIN(jal, fn)
        "jal \\fn\n.ifc \\fn,moveTestDoSlide\nrobotSlide\n"
        ".else\nrobotSlideCall\n.endif\n.endm\n.endm\n"
        ".macro robotSlide\n"
        ".macro l.s dst src\n.purgem l.s\n"
        ".ifc \\dst,$f4\nl.s $f6,\\src\n"
        ROBOT_PIN(l.s, origin:vararg)
        "l.s \\origin\n"
        ROBOT_PIN(l.s, y height)
        "l.s $f4,\\height\n"
        ROBOT_PIN(sub.s, delta x from)
        "sub.s \\delta,$f6,\\from\n"
        ROBOT_PIN(s.s, value target)
        "s.s $f4,\\target\nrobotStoreX\n"
        ".endm\n.endm\n.endm\n.endm\n"
        ".else\nl.s \\dst,\\src\nrobotSlide\n.endif\n.endm\n.endm\n"
        ".macro robotStoreX\n"
        ROBOT_PIN(s.s, value target)
        ".ifc \\value,$f4\ns.s $f6,\\target\n"
        ".else\ns.s \\value,\\target\nrobotStoreX\n.endif\n.endm\n.endm\nrobotSlideCall\n");
#undef ROBOT_PIN

/**
 * Run a hovering robot.
 *
 * @behavior MUST follow or circle the player by sub state, bob in height, turn, move with
 *     collision and update its room and pad.
 * @param e Robot character in state 0x400.
 */
void robotAI(Enemy *e) {
    float dir[3];
    EnemyVec pos;
    float m[16];
    EnemyChr *c = CHR(e);
    int idx = c - chrinfo;
    Enemy *target = (Enemy *)suggestTarget(e, (int)players->prop, 0);
    EnemyChr *tc = CHR(target);
    float dx, dy, dz, angle, delta, step;
    double mag;
    int room, prev, r;
    c->target = (int)target;
    c->shotOrigin[0] = e->pos[0];
    c->shotOrigin[1] = e->pos[1] + 1.0f;
    c->shotOrigin[2] = e->pos[2];
    if (!c->targetVisible) {
        int pad;
        c->stateId = 0;
        if (c->nextpad != tc->curpad) {
            c->padStepsLeft = 0;
            c->padRetries = 0;
        }
        c->nextpad = tc->curpad;
        pad = findNextPad(&c->curpad);
        if (pad == -1 || pad == -2) {
            enemySetMoveMode(e, 8);
            return;
        }
        enemySetMoveMode(e, 1);
        c->speedLimit = c->walkSpeed;
        c->walkTarget[0] = levelpads[pad].pos[0];
        c->walkTarget[1] = levelpads[pad].pos[1];
        c->walkTarget[2] = levelpads[pad].pos[2];
        dx = e->pos[0] - c->walkTarget[0];
        dy = e->pos[1] - c->walkTarget[1];
        dz = e->pos[2] - c->walkTarget[2];
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->padStepsLeft--;
            c->curpad = pad;
        }
        __asm__ volatile("");
    } else {
        switch (c->stateId) {
        case 0:
            enemySetMoveMode(e, 1);
            c->speedLimit = c->runSpeed;
            c->stateId = 1;
            break;
        case 1:
            enemySetMoveMode(e, 1);
            c->walkTarget[0] = players->feet[0];
            c->walkTarget[1] = players->feet[1];
            c->walkTarget[2] = players->feet[2];
            dx = c->walkTarget[0] - e->pos[0];
            dy = c->walkTarget[1] - e->pos[1];
            dz = c->walkTarget[2] - e->pos[2];
            if (dx * dx + dy * dy + dz * dz < 100.0f) c->stateId = 6;
            break;
        case 2:
            enemySetMoveMode(e, 1);
            break;
        case 3: {
            int pads[20], i, n;
            enemySetMoveMode(e, 1);
            n = findpadslinked2pad(c->curpad, pads, 20);
            for (i = 0; i < n; i++) {
                c->walkTarget[0] = levelpads[pads[i]].pos[0];
                c->walkTarget[1] = levelpads[pads[i]].pos[1];
                c->walkTarget[2] = levelpads[pads[i]].pos[2];
                dx = c->walkTarget[0] - e->pos[0];
                dy = c->walkTarget[1] - e->pos[1];
                dz = c->walkTarget[2] - e->pos[2];
                if (dx * dx + dy * dy + dz * dz > 100.0f) c->stateId = 4;
            }
            break;
        }
        case 4:
            enemySetMoveMode(e, 1);
            dx = c->walkTarget[0] - e->pos[0];
            dy = c->walkTarget[1] - e->pos[1];
            dz = c->walkTarget[2] - e->pos[2];
            if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) c->stateId = 1;
            break;
        case 6:
            enemySetMoveMode(e, 8);
            c->walkTarget[0] = players->feet[0];
            c->walkTarget[1] = players->feet[1];
            c->walkTarget[2] = players->feet[2];
            dx = c->walkTarget[0] - e->pos[0];
            dy = c->walkTarget[1] - e->pos[1];
            dz = c->walkTarget[2] - e->pos[2];
            if (dx * dx + dy * dy + dz * dz > 64.0f) c->stateId = 1;
            if (c->stuckTimer > 0.5f) {
                c->stateFlags |= 2;
                c->stuckTimer = 0;
            }
            break;
        case 5:
            break;
        }
    }
    dx = c->walkTarget[0] - e->pos[0];
    dz = c->walkTarget[2] - e->pos[2];
    angle = atan2(dx, dz) * 180.0 / 3.1415927f;
    delta = anglediff(e->yaw, angle);
    mag = delta;
    if (mag < 0.0) mag = 0.0 - mag;
    step = c->turnRate * updateframesf;
    if (mag > step) {
        if (delta > 0) e->yaw += step;
        else e->yaw -= step;
    } else e->yaw += delta;
    while (e->yaw > 360.0f) e->yaw -= 360.0f;
    while (e->yaw < 0.0f) e->yaw += 360.0f;
    if (c->animFlags == 1) {
        c->speed += c->acceleration;
        if (c->speed > c->speedLimit) c->speed = c->speedLimit;
        if (c->speed < -c->speedLimit) c->speed = -c->speedLimit;
    } else if (c->acceleration > 0) {
        c->speed -= c->acceleration;
        if (c->speed < 0) c->speed = 0;
    } else {
        c->speed += c->acceleration;
        if (c->speed > 0) c->speed = 0;
    }
    pos.x = 0;
    pos.y = 0;
    pos.z = c->speed / ENEMY_FPS;
    matrixRotY(m, e->yaw * 3.1415927f / 180.0f);
    matrixVecRotAligned(m, &pos);
    pos.x = e->pos[0] + pos.x;
    pos.y = 0.35f + cosf(c->stateSeconds * 2) * 0.15f + sinf(c->stateSeconds * 5) * 0.1f
            + cosf(c->stateSeconds * 7) * 0.05f;
    pos.z = e->pos[2] + pos.z;
    moveTestDoSlide(idx, e->pos, &pos.x, 0, 1, 1.8f, currentplayer->radius);
    {
        float z = pos.z - e->previousPos[2];
        float x = pos.x - e->previousPos[0];
        dir[1] = 1;
        dir[2] = z;
        e->pos[1] = pos.y;
        e->pos[0] = pos.x;
        e->pos[2] = pos.z;
        dir[0] = x;
    }
    propCalcRooms(e);
    room = bgPortalCrossed(&e->previousPos[0], dir, e->room, 0, 0);
    prev = 0;
    r = 0;
    if (room) {
        do {
            r = bgPortalCrossed(&e->previousPos[0], dir, room, prev, 0);
            prev = room;
            room = r;
        } while (r != prev);
    }
    e->room = r;
    updateNPCPadPos(e);
}

void *memdbAlloc(int);
int dlSetZB(int);
void dlSetClipTag(int);
void matrixTrans(float *, float, float, float);
void sceVu0MulMatrix(float *, float *, float *);
void sceVu0CopyMatrix(float *, float *);

/**
 * Draw a debug line into the display list.
 *
 * @behavior MUST draw a thin quad from `a` to `b` when the current player has a view matrix.
 * @param a Start point of 3 floats.
 * @param b End point of 3 floats.
 * @param input Packed colour. Its bytes are reversed for the display list.
 * @param unused Ignored.
 */
void drawLine(float *a, float *b, unsigned int input, float unused) {
    register u32 col __asm__("$20") = input;
    float t[16], r[16], m[16], out[16];
    u32 *p = memdbAlloc(112);
    if (currentplayer->viewMatrix) {
        int zb = dlSetZB(3);
        u32 *q;
        dlSetClipTag(0);
        q = memdbAlloc(80);
        matrixTrans(t, 0.0f, 0.0f, 0.0f);
        matrixRotY(r, 0.0f);
        sceVu0MulMatrix(m, t, r);
        sceVu0MulMatrix(out, (float *)currentplayer->viewMatrix, m);
        sceVu0CopyMatrix(out, (float *)currentplayer->viewMatrix);

        gfxtag->id = 48;
        gfxtag->next = q;
        gfxtag->qwc = 5;
        gfxtag++;
        *q++ = 0x01000404;
        *q++ = 0x6c048004;
        *q++ = ((u32 *)out)[0];
        *q++ = ((u32 *)out)[1];
        *q++ = ((u32 *)out)[2];
        {
            register u32 word __asm__("$4") = ((u32 *)out)[3];
            *q++ = word;
        }
        *q++ = ((u32 *)out)[4];
        *q++ = ((u32 *)out)[5];
        *q++ = ((u32 *)out)[6];
        *q++ = ((u32 *)out)[7];
        *q++ = ((u32 *)out)[8];
        *q++ = ((u32 *)out)[9];
        *q++ = ((u32 *)out)[10];
        *q++ = ((u32 *)out)[11];
        *q++ = ((u32 *)out)[12];
        *q++ = ((u32 *)out)[13];
        *q++ = ((u32 *)out)[14];
        *q++ = ((u32 *)out)[15];
        *q++ = 0x140007a8;
        *q++ = 0x11000000;

        gfxtag->id = 48;
        gfxtag->next = p;
        gfxtag->qwc = 7;
        gfxtag++;
        *p++ = 0x6c018000;
        *p++ = 0x8004;
        *p++ = 0x30264000;
        *p++ = 1042;
        *p++ = 0;
        *p++ = 0x6c048018;
        *(float *)p++ = a[0] + 0.1f;
        *(float *)p++ = a[1];
        *(float *)p++ = a[2];
        *(float *)p++ = 1.0f;
        *(float *)p++ = a[0] - 0.1f;
        *(float *)p++ = a[1];
        *(float *)p++ = a[2];
        *(float *)p++ = 1.0f;
        *(float *)p++ = b[0] + 0.1f;
        *(float *)p++ = b[1];
        *(float *)p++ = b[2];
        *(float *)p++ = 1.0f;
        *(float *)p++ = b[0] - 0.1f;
        *(float *)p++ = b[1];
        *(float *)p++ = b[2];
        *(float *)p++ = 1.0f;
        *p++ = 0x6e04c058;
        {
            u32 mid = col >> 8;
            register u32 copy __asm__("$5") = mid;
            u32 hi;
            register u32 lo __asm__("$4");
            u32 color;
            register int j __asm__("$20");

            mid &= 255;
            copy &= 0xff00;
            mid <<= 16;
            hi = col >> 24;
            mid |= copy;
            lo = col << 24;
            hi |= lo;
            color = hi | mid;
            for (j = 3; j >= 0; j--)
                *p++ = color;
        }
        *p = 0x14000000;
        dlSetClipTag(1);
        dlSetZB(zb);
    }
}

/**
 * Record a weapon pickup.
 *
 * @behavior MUST store the prop and pad and advance the count up to 35.
 * @param prop Pickup prop.
 * @param pad Pad number.
 * @hazard The table holds 35 entries. A call past a full table writes out of bounds.
 */
void enemyAddToWeaponList(void *prop, int pad) {
    weaponspawn[numPickupWeapons].navPad = pad;
    weaponspawn[numPickupWeapons].prop = prop;
    if (numPickupWeapons < 35) {
        numPickupWeapons++;
    }
}

/**
 * Record a bag pickup.
 *
 * @behavior MUST store the prop and pad and advance the count up to 6.
 * @param prop Pickup prop.
 * @param pad Pad number.
 * @hazard The table holds 6 entries. A call past a full table writes out of bounds.
 */
void enemyAddToBagList(void *prop, int pad) {
    bagspawn[numPickupBags].navPad = pad;
    bagspawn[numPickupBags].prop = prop;
    if (numPickupBags < 6) {
        numPickupBags++;
    }
}

/**
 * Record a health pickup.
 *
 * @behavior MUST store the prop and pad and advance the count up to 25.
 * @param prop Pickup prop.
 * @param pad Pad number.
 * @hazard The table holds 25 entries. A call past a full table writes out of bounds.
 */
void enemyAddToHealthList(void *prop, int pad) {
    healthspawn[numPickupHealth].navPad = pad;
    healthspawn[numPickupHealth].prop = prop;
    if (numPickupHealth < 25) {
        numPickupHealth++;
    }
}

/**
 * Record a drop point.
 *
 * @behavior MUST store the prop and pad and advance the count up to 20.
 * @param prop Drop prop.
 * @param pad Pad number.
 * @hazard The table holds 20 entries. A call past a full table writes out of bounds.
 */
void enemyAddToDropList(void *prop, int pad) {
    dropspawn[numPickupDrops].navPad = pad;
    dropspawn[numPickupDrops].prop = prop;
    if (numPickupDrops < 20) {
        numPickupDrops++;
    }
}
/* The count is read once before the type test and again after closestpad; read only inside the test, it takes
   another register. */

/**
 * Record a base prop.
 *
 * @behavior MUST store a prop of type 201 or 202 with its closest pad and advance the count up to
 *     10.
 * @param prop Prop to inspect.
 * @note The count is read once before the type test and again after closestpad. Matching needs
 *     both reads.
 * @hazard The table holds 10 entries. A call past a full table writes out of bounds.
 */
void enemyAddToPropList(void *prop) {
    Enemy *p = prop;
    int n = numBases;
    if (p->id == 201 || p->id == 202) {
        bases[n].prop = p;
        bases[numBases].navPad = closestpad(p->pos, 0.0f);
        if (numBases < 10) {
            numBases++;
        }
    }
}

/**
 * Return the number of bases.
 *
 * @behavior MUST return `numBases`.
 * @return The base count.
 */
int enemyGetNumBases(void) {
    return numBases;
}

/**
 * Return the prop of a base.
 *
 * @behavior MUST read the base table without a range check.
 * @param idx Base index from 0 to numBases - 1.
 * @return The base prop.
 */
Prop *enemyGetBase(int idx) {
    return bases[idx].prop;
}

/**
 * Record an escort prop.
 *
 * @behavior MUST store the prop and advance the count up to 5.
 * @param p Escort prop.
 * @hazard The table holds 5 entries. A call past a full table writes out of bounds.
 */
void enemyAddToEscortList(void *p) {
    escort[numEscorts] = p;
    if (numEscorts < 5) {
        numEscorts++;
    }
}
int bgPortalCrossed(float *from, float *dir, int room, int prev, int flags);
void propCalcRooms(Enemy *);
int moveFindRoom(float *, float, float);
float moveFindFloor(float *, int *, void **, float, float);
void matrixTransRotY(float *, float, float, float, float);

/**
 * Update the room and eye position of a character.
 *
 * @behavior MUST take the room of the current pad for unseen characters and follow portal
 *     crossings otherwise, with a floor based fallback.
 * @param e Character to update.
 * @param reset Nonzero restarts the room tracking from the current position.
 */
void enemySetRoom(Enemy *e, int reset) {
    EnemyChr *c = CHR(e);
    float from[4], dir[4], m[16], out[16];
    int room, prev, r;
    if (!(e->flags10 & 0xf000000) && c->curpad != -1) {
        e->room = levelpads[c->curpad].room;
        c->origin[0] = e->pos[0];
        c->origin[1] = e->pos[1] + 1.6f;
        c->origin[2] = e->pos[2];
        from[0] = levelpads[c->curpad].pos[0];
        from[1] = levelpads[c->curpad].pos[1] + 1.6f;
        from[2] = levelpads[c->curpad].pos[2];
        dir[0] = c->origin[0] - from[0];
        dir[1] = c->origin[1] - from[1];
        dir[2] = c->origin[2] - from[2];
        room = e->room;
        prev = 0;
        r = 0;
        if (room) {
            do {
                r = bgPortalCrossed(from, dir, room, prev, 0);
                prev = room;
                room = r;
            } while (r != prev);
        }
        e->room = r;
        if (!r) e->room = levelpads[c->curpad].room;
    } else {
        propCalcRooms(e);
        if (reset) {
            e->room = moveFindRoom(e->pos, 1.8f, currentplayer->radius);
            c->origin[0] = e->pos[0];
            c->origin[1] = e->pos[1];
            c->origin[2] = e->pos[2];
        }
        from[0] = c->origin[0];
        from[1] = c->origin[1];
        from[2] = c->origin[2];
        dir[0] = e->pos[0] - from[0];
        dir[1] = e->pos[1] + 1.6f - from[1];
        dir[2] = e->pos[2] - from[2];
        c->origin[0] = from[0] + dir[0];
        c->origin[1] = from[1] + dir[1];
        c->origin[2] = from[2] + dir[2];
        room = e->room;
        prev = 0;
        r = 0;
        if (room) {
            do {
                r = bgPortalCrossed(from, dir, room, prev, 0);
                prev = room;
                room = r;
            } while (r != prev);
        }
        e->room = r;
        if (!r && (e->flags10 & 0xf000000)) {
            float pos[3];
            pos[0] = e->pos[0];
            pos[1] = e->pos[1] + 1.2f;
            pos[2] = e->pos[2];
            e->pos[1] = pos[1] = moveFindFloor(pos, 0, 0, 1.8f, currentplayer->radius);
            e->room = moveFindRoom(e->pos, 1.8f, currentplayer->radius);
            if (!e->room) {
                e->pos[0] = levelpads[c->curpad].pos[0];
                e->pos[1] = levelpads[c->curpad].pos[1];
                e->pos[2] = levelpads[c->curpad].pos[2];
                e->room = levelpads[c->curpad].room;
            }
            c->origin[0] = e->pos[0];
            c->origin[1] = e->pos[1];
            c->origin[2] = e->pos[2];
        }
    }
    if ((e->flags10 & 128) || !(e->flags10 & 0xf000000)) {
        c->shotOrigin[0] = e->pos[0];
        c->shotOrigin[1] = e->pos[1] + 1.6f;
        c->shotOrigin[2] = e->pos[2];
    } else {
        ChrInstance *inst;
        matrixTransRotY(m, e->pos[0], e->pos[1], e->pos[2], e->yaw * 3.1415927f / 180.0f);
        inst = INST(e);
        sceVu0MulMatrix(out, m, (float *)inst->mtx + 16 * inst->joints->boneMatrix[3]);
        c->shotOrigin[0] = out[12];
        c->shotOrigin[1] = out[13] - 0.15f;
        c->shotOrigin[2] = out[14];
        if (c->mode == 2) {
            c->shotOrigin[0] = e->pos[0];
            c->shotOrigin[1] = e->pos[1] + 1.5f;
            c->shotOrigin[2] = e->pos[2];
        }
    }
}

/**
 * Change the movement flags of a character.
 *
 * @behavior MUST set and clear animation flags for the mode and ignore other values.
 * @param e Character to change.
 * @param mode 1 move, 4 crouch, 8 stand, 32 die, 128 back off, 512 one shot animation, 1024
 *     patrol, 2048 flag 0x800.
 */
void enemySetMoveMode(Enemy *e, int mode) {
    EnemyChr *c = CHR(e);
    switch (mode) {
    case 1:
        c->animFlags = (c->animFlags | 0x1) & ~0xe8c;
        break;
    case 4:
        c->animFlags = (c->animFlags | 0x4) & ~0x200;
        break;
    case 2048:
        c->animFlags = (c->animFlags | 0x800) & ~0x200;
        break;
    case 8:
        c->animFlags = (c->animFlags | 0x8) & ~0xe81;
        break;
    case 32:
        c->animFlags = (c->animFlags & 0x1000) | 0x20;
        break;
    case 128:
        c->animFlags = (c->animFlags | 0x80) & ~0xe09;
        break;
    case 512:
        c->previousAnimFlags = c->animFlags;
        c->animFlags |= 0x200;
        break;
    case 1024:
        c->animFlags = (c->animFlags | 0x400) & ~0xa0d;
        break;
    }
}
int curAnim(Enemy *e, int anim);
void setAnim(Enemy *e, int anim, float start, float speed);

/**
 * Run the patrol state.
 *
 * @behavior MUST walk the pad list of the patrol path in a loop. Outside mode 4 MUST attack a
 *     noticed target.
 * @param e Character in state 0x10000.
 */
void enemyPatrol(Enemy *e) {
    EnemyChr *c = CHR(e);
    int *path;
    int p;
    if (curgameparms[18] == 4)
        path = setup->paths[0].pads;
    else if (c->stateFlags & 0x10)
        path = setup->paths[c->stateId].pads;
    else
        path = setup->paths[setup->chars[c->chrnum - lvnumplayers].path].pads;
    enemySetMoveMode(e, 1024);
    switch (path[c->pathIndex]) {
    case -3:
    case -2:
        break;
    case -1:
        c->padStepsLeft = 0;
        c->padRetries = 0;
        c->nextpad = padNumFromExtref(path[0]);
        c->pathIndex = 0;
        c->queuedBehavior = 0;
        break;
    }
    p = findNextPad(&c->curpad);
    if (curgameparms[18] != 4) {
        int aware = awareOfTarget(e);
        if (aware != 3) {
            if (aware) {
                int prev = c->behavior;
                c->speedLimit = c->runSpeed;
                c->behavior = 2;
                c->prevBehavior = prev;
                c->stateSeconds = 0;
                return;
            }
        } else if (!curAnim(e, 450)) {
            setAnim(e, 450, 0.25f, 1.0f);
        }
    }
    {
        register int last __asm__("$20") = -1;
        if (p == -2) {
            enemySetMoveMode(e, 8);
            return;
        }
        if (p == last) {
            c->pathIndex++;
            c->padStepsLeft = 0;
            c->padRetries = 0;
            if (path[c->pathIndex] == -1) c->pathIndex = 0;
            c->nextpad = padNumFromExtref(path[c->pathIndex]);
            findNextPad(&c->curpad);
            __asm__ volatile("");
            return;
        }
    }
    c->speedLimit = 1.4f;
    c->walkTarget[0] = levelpads[p].pos[0];
    c->walkTarget[1] = levelpads[p].pos[1];
    c->walkTarget[2] = levelpads[p].pos[2];
    {
        float dx = e->pos[0] - c->walkTarget[0];
        float dy = e->pos[1] - c->walkTarget[1];
        float dz = e->pos[2] - c->walkTarget[2];
        if (dx * dx + dy * dy + dz * dz < 0.45f * 0.45f) {
            c->curpad = p;
            c->padStepsLeft--;
        }
    }
}
int curAnimComplete(ChrInstance *model);
int enemyTriggered(Enemy *e);

/* The repeated read of CHR(e) after each setAnim keeps the two calls separate. */

/**
 * Run the right side ambush state.
 *
 * @behavior MUST wait until triggered, play the ambush animation and then attack. MUST also attack
 *     when it notices its target.
 * @param e Character in state 0x4000.
 */
void enemyAmbushRight(Enemy *e) {
    EnemyChr *c = CHR(e);
    enemySetMoveMode(e, 8);
    c->walkTarget[0] = e->pos[0];
    c->walkTarget[1] = e->pos[1];
    c->walkTarget[2] = e->pos[2];
    c->targetAngle = 0.0f;
    if (enemyTriggered(e) && !curAnim(e, 447) && !curAnim(e, 448)) {
        if (guns[c->hands[1].type].flags & 2) {
            setAnim(e, 448, 0.0f, 1.0f);
            c = CHR(e);
        } else {
            setAnim(e, 447, 0.0f, 1.0f);
            c = CHR(e);
        }
    } else if (curAnim(e, 447) || curAnim(e, 448)) {
        if (curAnimComplete(INST(e))) {
            c->stateFlags |= 6;
            c->prevBehavior = c->behavior;
            c->behavior = 2;
            c->stateSeconds = 0;
        }
    } else {
        enemySetMoveMode(e, 8);
        enemySetIdleAnimation(e);
        if (awareOfTarget(e)) {
            c->prevBehavior = c->behavior;
            c->behavior = 2;
            c->stateSeconds = 0;
        }
    }
}

/* The repeated read of CHR(e) after each setAnim keeps the calls separate. */

/**
 * Run the left side ambush state.
 *
 * @behavior MUST wait until triggered, play the ambush animation and then attack. MUST also attack
 *     when it notices its target.
 * @param e Character in state 0x8000.
 */
void enemyAmbushLeft(Enemy *e) {
    EnemyChr *c = CHR(e);
    enemySetMoveMode(e, 8);
    c->walkTarget[0] = e->pos[0];
    c->walkTarget[1] = e->pos[1];
    c->walkTarget[2] = e->pos[2];
    c->targetAngle = 0.0f;
    if (enemyTriggered(e) && !curAnim(e, 609) && !curAnim(e, 608)
#ifndef VERSION_US_1_1
            && !curAnim(e, 612) && !curAnim(e, 611)
#endif
    ) {
#ifndef VERSION_US_1_1
        if (!INST(e)->skel->idx) {
#endif
            if (guns[c->hands[1].type].flags & 2) {
                setAnim(e, 609, 0.0f, 1.0f);
                c = CHR(e);
            } else {
                setAnim(e, 608, 0.0f, 1.0f);
                c = CHR(e);
            }
#ifndef VERSION_US_1_1
        } else {
            if (guns[c->hands[1].type].flags & 2) {
                setAnim(e, 612, 0.0f, 1.0f);
                c = CHR(e);
            } else {
                setAnim(e, 611, 0.0f, 1.0f);
                c = CHR(e);
            }
        }
#endif
    } else if (curAnim(e, 609) || curAnim(e, 608)
#ifndef VERSION_US_1_1
            || curAnim(e, 612) || curAnim(e, 611)
#endif
    ) {
        if (curAnimComplete(INST(e))) {
            c->prevBehavior = c->behavior;
            c->behavior = 2;
            c->stateSeconds = 0;
        } else {
            c->stateFlags |= 6;
        }
    } else {
        enemySetMoveMode(e, 8);
        enemySetIdleAnimation(e);
        if (awareOfTarget(e)) {
            c->prevBehavior = c->behavior;
            c->behavior = 2;
            c->stateSeconds = 0;
        }
    }
}

float atan2f(float, float);
void rotateChr(Enemy *);

/**
 * Run the ambush from behind a wall on the right.
 *
 * @behavior MUST hide, step out to fire and step back through the sub states, and MUST attack
 *     openly when the target gets behind the wall.
 * @param e Character in state 0x200000 with a target.
 */
void enemyAmbushWallRight(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *target;
    float angle, dx, dy, dz, dist, y;
    double height;
    enemySetMoveMode(e, 8);
    c->walkTarget[0] = e->pos[0];
    c->walkTarget[1] = e->pos[1];
    c->walkTarget[2] = e->pos[2];
    c->targetAngle = 0.0f;
    switch (c->stateId) {
    case 0:
        if (!curAnim(e, 457)) {
            y = e->pos[1];
            angle = levelpads[c->curpad].heading;
            e->yawMax = angle;
            c->facing = angle;
            e->yawMin = angle;
            e->yaw = angle;
            setAnim(e, 457, 0.0f, 0.0f);
            e->pos[1] = y;
            c->testPoint[0] = e->pos[0];
            c->testPoint[1] = e->pos[1];
            c->testPoint[2] = e->pos[2];
        }
        if (enemyTriggered(e)) c->stateId = 1;
        if (checkInFrontOfPad(c->curpad, ((Enemy *)c->target)->pos, 0.0f)) {
            setAnim(e, 3, 0.0f, 1.0f);
            c->stateSeconds = 0.0f;
            c->prevBehavior = c->behavior;
            c->behavior = 2;
        }
        return;
    case 1:
        target = (Enemy *)c->target;
        height = e->pos[1] - target->pos[1];
        if (height < 0.0) height = 0.0 - height;
        if (height < 2.0) {
            setAnim(e, 457, 0.0f, 1.0f);
            c->stateId = 2;
            angle = atan2f(levelpads[c->curpad].pos[0] - ((Enemy *)c->target)->pos[0],
                           levelpads[c->curpad].pos[2] - ((Enemy *)c->target)->pos[2]) *
                    180.0f / 3.1415927f;
            while (angle < 0.0f) angle += 360.0f;
            while (angle >= 360.0f) angle -= 360.0f;
            e->yawMax = angle;
            c->facing = angle;
            e->yawMin = angle;
            e->yaw = angle;
        } else if (checkInFrontOfPad(c->curpad, target->pos, 0.0f)) {
            setAnim(e, 3, 0.0f, 1.0f);
            c->stateSeconds = 0.0f;
            c->prevBehavior = c->behavior;
            c->behavior = 2;
        }
        return;
    case 2:
        if (INST(e)->a.frame > 0.86f && INST(e)->a.frame < 1.0f && !(c->stateFlags & 2)) c->stateFlags |= 6;
        if (curAnimComplete(INST(e))) {
            target = (Enemy *)c->target;
            dx = e->pos[0] - target->pos[0];
            dy = e->pos[1] - target->pos[1];
            dz = e->pos[2] - target->pos[2];
            {
                /* Keep the target in a saved register across the sqrtf fallback. */
                float sum = dx * dx + dy * dy + dz * dz;
                __asm__(""
                        :
                        :
                        : "$5", "$2", "$3", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
                          "$24", "$25", "$16");
                dist = sqrtf(sum);
            }
            if (!checkInFrontOfPad(c->curpad, ((Enemy *)c->target)->pos, 0.0f) &&
                ((newrnd() * (1.0f / 4294967296.0f)) < 0.8f || dist > 6.0f)) {
                c->stateId = 3;
            } else {
                e->yaw += 180.0f;
                e->yawMin += 180.0f;
                e->yawMax = e->yaw;
                if (e->yaw > 360.0f) e->yaw -= 360.0f;
                if (e->yawMin > 360.0f) e->yawMin -= 360.0f;
                setAnim(e, 3, 0.0f, 1.0f);
                c->prevBehavior = c->behavior;
                c->behavior = 2;
                c->stateSeconds = 0.0f;
                c->stateFlags |= 6;
                enemySetMoveMode(e, 1);
                c->walkTarget[0] = ((Enemy *)c->target)->pos[0];
                c->walkTarget[1] = ((Enemy *)c->target)->pos[1];
                c->walkTarget[2] = ((Enemy *)c->target)->pos[2];
                rotateChr(e);
            }
        }
        return;
    case 3:
        if (!(c->stateFlags & 2)) {
            setAnim(e, 458, 0.0f, 1.0f);
            c->stateSeconds = 0.0f;
            if ((newrnd() * (1.0f / 4294967296.0f)) > 0.25f)
                STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) + 1.0f;
            else
                STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 2.0f;
            c->stateId = 4;
        } else if (!curAnim(e, 456) && checkInFrontOfPad(c->curpad, ((Enemy *)c->target)->pos, 0.0f)) {
            e->yaw += 180.0f;
            e->yawMin += 180.0f;
            e->yawMax = e->yaw;
            if (e->yaw > 360.0f) e->yaw -= 360.0f;
            if (e->yawMin > 360.0f) e->yawMin -= 360.0f;
            setAnim(e, 3, 0.0f, 1.0f);
            c->prevBehavior = c->behavior;
            c->behavior = 2;
            c->stateSeconds = 0.0f;
            c->stateFlags |= 6;
            enemySetMoveMode(e, 1);
            c->walkTarget[0] = ((Enemy *)c->target)->pos[0];
            c->walkTarget[1] = ((Enemy *)c->target)->pos[1];
            c->walkTarget[2] = ((Enemy *)c->target)->pos[2];
            rotateChr(e);
        }
        return;
    case 4:
        if (c->stateSeconds > STATE_LIMIT(c) && curAnimComplete(INST(e))) {
            if (updateframesi > 0) soundStart(138, 0);
            c->stateId = 1;
            e->pos[0] = levelpads[c->curpad].pos[0];
            e->pos[1] = levelpads[c->curpad].pos[1];
            e->pos[2] = levelpads[c->curpad].pos[2];
        }
        if (curAnimComplete(INST(e))) {
            e->pos[0] = levelpads[c->curpad].pos[0];
            e->pos[1] = levelpads[c->curpad].pos[1];
            e->pos[2] = levelpads[c->curpad].pos[2];
            if (checkInFrontOfPad(c->curpad, ((Enemy *)c->target)->pos, 0.0f)) {
                setAnim(e, 3, 0.0f, 1.0f);
                c->prevBehavior = c->behavior;
                c->behavior = 2;
                c->stateSeconds = 0.0f;
                c->stateFlags |= 6;
                enemySetMoveMode(e, 1);
                c->walkTarget[0] = ((Enemy *)c->target)->pos[0];
                c->walkTarget[1] = ((Enemy *)c->target)->pos[1];
                c->walkTarget[2] = ((Enemy *)c->target)->pos[2];
                rotateChr(e);
            }
        }
        return;
    }
}

/**
 * Run the ambush from behind a wall on the left.
 *
 * @behavior MUST hide, step out to fire and step back through the sub states, and MUST attack
 *     openly when the target gets behind the wall.
 * @param e Character in state 0x400000 with a target.
 */
void enemyAmbushWallLeft(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *target;
    float angle, dx, dy, dz, dist, y;
    double height;
    enemySetMoveMode(e, 8);
    c->walkTarget[0] = e->pos[0];
    c->walkTarget[1] = e->pos[1];
    c->walkTarget[2] = e->pos[2];
    c->targetAngle = 0.0f;
    switch (c->stateId) {
    case 0:
        if (!curAnim(e, 455)) {
            y = e->pos[1];
            angle = levelpads[c->curpad].heading;
            e->yawMax = angle;
            c->facing = angle;
            e->yawMin = angle;
            e->yaw = angle;
            setAnim(e, 455, 0.0f, 0.0f);
            e->pos[1] = y;
            c->testPoint[0] = e->pos[0];
            c->testPoint[1] = e->pos[1];
            c->testPoint[2] = e->pos[2];
        }
        if (enemyTriggered(e)) c->stateId = 1;
        if (checkInFrontOfPad(c->curpad, ((Enemy *)c->target)->pos, 0.0f)) {
            setAnim(e, 3, 0.0f, 1.0f);
            c->stateSeconds = 0.0f;
            c->prevBehavior = c->behavior;
            c->behavior = 2;
        }
        return;
    case 1:
        target = (Enemy *)c->target;
        height = e->pos[1] - target->pos[1];
        if (height < 0.0) height = 0.0 - height;
        if (height < 2.0) {
            setAnim(e, 455, 0.0f, 1.0f);
            c->stateId = 2;
            angle = atan2f(levelpads[c->curpad].pos[0] - ((Enemy *)c->target)->pos[0],
                           levelpads[c->curpad].pos[2] - ((Enemy *)c->target)->pos[2]) *
                    180.0f / 3.1415927f;
            while (angle < 0.0f) angle += 360.0f;
            while (angle >= 360.0f) angle -= 360.0f;
            e->yawMax = angle;
            c->facing = angle;
            e->yawMin = angle;
            e->yaw = angle;
        } else if (checkInFrontOfPad(c->curpad, target->pos, 0.0f)) {
            setAnim(e, 3, 0.0f, 1.0f);
            c->stateSeconds = 0.0f;
            c->prevBehavior = c->behavior;
            c->behavior = 2;
        }
        return;
    case 2:
        if (INST(e)->a.frame > 0.86f && INST(e)->a.frame < 1.0f && !(c->stateFlags & 2)) c->stateFlags |= 6;
        if (curAnimComplete(INST(e))) {
            target = (Enemy *)c->target;
            dx = e->pos[0] - target->pos[0];
            dy = e->pos[1] - target->pos[1];
            dz = e->pos[2] - target->pos[2];
            {
                /* Keep the target in a saved register across the sqrtf fallback. */
                float sum = dx * dx + dy * dy + dz * dz;
                __asm__(""
                        :
                        :
                        : "$5", "$2", "$3", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
                          "$24", "$25", "$16");
                dist = sqrtf(sum);
            }
            if (!checkInFrontOfPad(c->curpad, ((Enemy *)c->target)->pos, 0.0f) &&
                ((newrnd() * (1.0f / 4294967296.0f)) < 0.8f || dist > 6.0f)) {
                c->stateId = 3;
            } else {
                e->yaw += 180.0f;
                e->yawMin += 180.0f;
                e->yawMax = e->yaw;
                if (e->yaw > 360.0f) e->yaw -= 360.0f;
                if (e->yawMin > 360.0f) e->yawMin -= 360.0f;
                setAnim(e, 3, 0.0f, 1.0f);
                c->prevBehavior = c->behavior;
                c->behavior = 2;
                c->stateSeconds = 0.0f;
                c->stateFlags |= 6;
                enemySetMoveMode(e, 1);
                c->walkTarget[0] = ((Enemy *)c->target)->pos[0];
                c->walkTarget[1] = ((Enemy *)c->target)->pos[1];
                c->walkTarget[2] = ((Enemy *)c->target)->pos[2];
                rotateChr(e);
            }
        }
        return;
    case 3:
        if (!(c->stateFlags & 2)) {
            setAnim(e, 456, 0.0f, 1.0f);
            c->stateSeconds = 0.0f;
            if ((newrnd() * (1.0f / 4294967296.0f)) > 0.25f)
                STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) + 1.0f;
            else
                STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 2.0f;
            c->stateId = 4;
        } else if (!curAnim(e, 456) && checkInFrontOfPad(c->curpad, ((Enemy *)c->target)->pos, 0.0f)) {
            e->yaw += 180.0f;
            e->yawMin += 180.0f;
            e->yawMax = e->yaw;
            if (e->yaw > 360.0f) e->yaw -= 360.0f;
            if (e->yawMin > 360.0f) e->yawMin -= 360.0f;
            setAnim(e, 3, 0.0f, 1.0f);
            c->prevBehavior = c->behavior;
            c->behavior = 2;
            c->stateSeconds = 0.0f;
            c->stateFlags |= 6;
            enemySetMoveMode(e, 1);
            c->walkTarget[0] = ((Enemy *)c->target)->pos[0];
            c->walkTarget[1] = ((Enemy *)c->target)->pos[1];
            c->walkTarget[2] = ((Enemy *)c->target)->pos[2];
            rotateChr(e);
        }
        return;
    case 4:
        if (c->stateSeconds > STATE_LIMIT(c) && curAnimComplete(INST(e))) {
            if (updateframesi > 0) soundStart(138, 0);
            c->stateId = 1;
            e->pos[0] = levelpads[c->curpad].pos[0];
            e->pos[1] = levelpads[c->curpad].pos[1];
            e->pos[2] = levelpads[c->curpad].pos[2];
        } else if (curAnimComplete(INST(e))) {
            e->pos[0] = levelpads[c->curpad].pos[0];
            e->pos[1] = levelpads[c->curpad].pos[1];
            e->pos[2] = levelpads[c->curpad].pos[2];
            if (checkInFrontOfPad(c->curpad, ((Enemy *)c->target)->pos, 0.0f)) {
                setAnim(e, 3, 0.0f, 1.0f);
                c->prevBehavior = c->behavior;
                c->behavior = 2;
                c->stateSeconds = 0.0f;
                c->stateFlags |= 6;
                enemySetMoveMode(e, 1);
                c->walkTarget[0] = ((Enemy *)c->target)->pos[0];
                c->walkTarget[1] = ((Enemy *)c->target)->pos[1];
                c->walkTarget[2] = ((Enemy *)c->target)->pos[2];
                rotateChr(e);
            }
        }
        return;
    }
}

/* Aim direction of a crouching ambusher. */
EnemyVec crouchDirection __attribute__((section(".rodata"), aligned(8))) = {0.0f, 0.707f, 0.707f};


/**
 * Test whether a player set off the ambush of a character.
 *
 * @behavior MUST fire when a player stands on the trigger pad, and then target that player. Except
 *     on US 1.1 MUST also fire for a player within 4 units.
 * @param e Ambushing character.
 * @return 1 when triggered and 0 otherwise.
 */
int enemyTriggered(Enemy *e) {
    EnemyChr *chr = CHR(e);
    int i;
    setup = lvGetLevelSetup(lvlevelnum);
    for (i = 0; i < lvnumplayers; i++) {
        if (chrinfo[i].curpad == chr->ambushPad) {
            chr->target = suggestTarget(e, (int)chrinfo[i].prop, 4);
            chr->stateFlags |= 0x1000;
            return 1;
        }
#ifndef VERSION_US_1_1
        if ((players[i].feet[0] - e->pos[0]) * (players[i].feet[0] - e->pos[0]) +
                (players[i].feet[1] - e->pos[1]) * (players[i].feet[1] - e->pos[1]) +
                (players[i].feet[2] - e->pos[2]) * (players[i].feet[2] - e->pos[2]) < 16.0f) {
            return 1;
        }
#endif
    }
    return 0;
}
int enemyFiredAt(Enemy *e);
void npcThrowGrenade(Enemy *, EnemyVec *, Enemy *);

#define CROUCH_RND() (newrnd() * (1.0f / 4294967296.0f))
#define CROUCH_FRAME INST(e)->a.frame

/**
 * Run the crouching ambush state.
 *
 * @behavior MUST cycle through duck, peek, fire, lean and grenade sub states and MUST leave the
 *     ambush when the target is close or outside the view cone.
 * @param e Character in state 0x80000 with a target.
 * @note Versions differ in the distance test and in the timing and odds of the sub states.
 */
void enemyAmbushCrouch(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *target;
    float dx, dy, dz, dist;
#ifdef VERSION_US_1_1
    if (lvnumplayers > 1) c->target = checkCoopTarget(e);
#endif
    e->pos[0] = levelpads[c->curpad].pos[0];
    e->pos[2] = levelpads[c->curpad].pos[2];
#ifndef VERSION_US_1_1
    if (lvnumplayers > 1) c->target = checkCoopTarget(e);
#endif
    target = (Enemy *)c->target;
    dx = target->pos[0] - e->pos[0];
    dz = target->pos[2] - e->pos[2];
#ifdef VERSION_US_1_1
    dist = dx * dx + dz * dz;
#else
    dy = target->pos[1] - e->pos[1];
    dist = dx * dx + dy * dy + dz * dz;
    if (c->targetVisible && (c->stateFlags & 0x4000)) {
        c->walkTarget[0] = target->pos[0];
        c->walkTarget[1] = target->pos[1];
        c->walkTarget[2] = target->pos[2];
    }
#endif
    switch (c->stateId) {
    case 0:
        enemySetMoveMode(e, 4);
        c->stateId = 1;
        STATE_LIMIT(c) = CROUCH_RND() * 2.0f + 0.5f;
        c->stateSeconds = 0;
        c->testPoint[0] = e->yawMin;
        break;
    case 1:
        enemySetMoveMode(e, 4);
        if (c->stateSeconds > STATE_LIMIT(c) && !enemyFiredAt(e)) {
            c->stateId = 2;
            STATE_LIMIT(c) = CROUCH_RND() * 0.01f + 0.2f;
            c->stateSeconds = 0;
        }
        break;
    case 2:
        c->animFlags &= ~4;
        enemySetMoveMode(e, 8);
        if (c->stateSeconds > STATE_LIMIT(c)) {
            if (!(c->stateFlags & 0x400) && dist > 100.0f && CROUCH_RND() < 0.2f) {
                c->stateId = 3;
            } else if (c->targetVisible) {
                c->stateId = 5;
                c->stateFlags |= 6;
#ifndef VERSION_US_1_1
                STATE_LIMIT(c) = CROUCH_RND() * 0.01f + 0.2f;
                c->stateSeconds = 0;
#endif
            }
        }
        break;
    case 3: {
        EnemyVec dir = crouchDirection;
        float m[16];
        enemySetMoveMode(e, 512);
        if (!curAnim(e, 459)) {
            setAnim(e, 459, 0.25f, 1.6f);
        } else if (!curAnimComplete(INST(e)) && CROUCH_FRAME > 3.2f) {
            float inv = 1.0f / sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            dir.x *= inv;
            dir.y *= inv;
            dir.z *= inv;
            matrixRotY(m, e->yawMin * 3.1415927f / 180.0f);
            matrixVecRotAligned(m, &dir);
            npcThrowGrenade(e, &dir, (Enemy *)c->target);
            c->stateId = 4;
        }
        break;
    }
    case 4:
        if (curAnimComplete(INST(e))) {
            c->stateId = 1;
            STATE_LIMIT(c) = CROUCH_RND() * 3.0f + 3.0f;
        }
        break;
    case 5:
#ifdef VERSION_US_1_1
        if (!(c->stateFlags & 2))
#else
        if (!(c->stateFlags & 2) && c->stateSeconds > STATE_LIMIT(c))
#endif
        {
#ifdef VERSION_US_1_1
            float r = CROUCH_RND();
            if (r < 0.4f) {
                enemySetMoveMode(e, 4);
                c->stateId = 1;
                STATE_LIMIT(c) = CROUCH_RND() * 2.0f + 0.5f;
                c->stateSeconds = 0;
            } else if (r < 0.8f) c->stateId = 6;
            else {
                c->stateId = 2;
                STATE_LIMIT(c) = 0.1f;
                c->stateSeconds = 0;
            }
#else
            float r = CROUCH_RND();
            if (r < 0.3) {
                c->stateId = 2;
                STATE_LIMIT(c) = 0.1f;
                c->stateSeconds = 0;
            } else if (r < 0.7 && !(c->stateFlags & 0x8000)) c->stateId = 6;
            else {
                enemySetMoveMode(e, 4);
                c->stateId = 1;
                STATE_LIMIT(c) = CROUCH_RND() * 2.0f + 0.5f;
                c->stateSeconds = 0;
            }
#endif
        } else enemySetMoveMode(e, 8);
        if (!c->targetVisible) {
            enemySetMoveMode(e, 4);
            c->stateId = 1;
            STATE_LIMIT(c) = CROUCH_RND() * 2.0f + 0.5f;
            c->stateSeconds = 0;
            c->stateFlags &= ~2u;
        }
        break;
    case 6:
        if (!curAnim(e, 477) && !curAnim(e, 478)) {
            enemySetMoveMode(e, 512);
#ifdef VERSION_US_1_1
            if (guns[c->hands[1].type].flags & 2) setAnim(e, 478, 0.25f, 1.0f);
            else setAnim(e, 477, 0.25f, 1.0f);
#else
            if (guns[c->hands[1].type].flags & 2) setAnim(e, 478, 0.4f, 1.0f);
            else setAnim(e, 477, 0.4f, 1.0f);
#endif
        } else if (curAnim(e, 477) || curAnim(e, 478)) {
#ifdef VERSION_US_1_1
            if (curAnim(e, 477) && CROUCH_FRAME > 0.6f && CROUCH_FRAME < 2.6f && !(c->stateFlags & 2)) c->stateFlags |= 6;
            if (curAnim(e, 478) && CROUCH_FRAME > 0.27f && CROUCH_FRAME < 1.6f && !(c->stateFlags & 2)) c->stateFlags |= 6;
#else
            if (curAnim(e, 477) && CROUCH_FRAME > 0.7f && CROUCH_FRAME < 2.6f && !(c->stateFlags & 2)) c->stateFlags |= 6;
            if (curAnim(e, 478) && CROUCH_FRAME > 0.5f && CROUCH_FRAME < 1.5f && !(c->stateFlags & 2)) c->stateFlags |= 6;
#endif
            if (curAnimComplete(INST(e))) {
                STATE_LIMIT(c) = CROUCH_RND() * 0.01f + 0.2f;
                c->stateSeconds = 0;
                c->stateId = 2;
                setAnim(e, 113, 0.25f, 1.0f);
            }
        }
        break;
    }
    c->testPoint[1] = e->yawMin;
    e->yawMin = c->testPoint[0];
    if ((!checkInFront(e, ((Enemy *)c->target)->pos, c->viewConeLimit) && c->targetVisible) || dist < 20.0f) {
        c->prevBehavior = c->behavior;
        c->behavior = 8;
        c->stateSeconds = 0;
    } else if (c->stateId != 6 && dist < 65.0f
#ifndef VERSION_US_1_1
               && !(c->stateFlags & 0x8000)
#endif
    ) c->stateId = 6;
    e->yawMin = c->testPoint[1];
}
#undef CROUCH_RND
#undef CROUCH_FRAME

#ifdef VERSION_US_1_1
#endif

int *lvGetGunComboNums(void);

/**
 * Run the alien that hides on a pillar.
 *
 * @behavior MUST wait until a player is within 10 units, play the drop animation and then hunt.
 * @param e Character in state 0x2000000.
 */
void enemyPillarAlien(Enemy *e) {
    EnemyChr *c = CHR(e);
    float dist[2];
    int *combo;
    int i;
#ifndef VERSION_US_1_1
    clearDist(dist, 0, sizeof(dist));
#endif
    combo = lvGetGunComboNums();
    for (i = 0; i < lvnumplayers; i++) {
        float dx = players[i].feet[0] - e->pos[0];
#ifndef VERSION_US_1_1
        float dy = players[i].feet[1] - e->pos[1];
#endif
        float dz = players[i].feet[2] - e->pos[2];
#ifdef VERSION_US_1_1
        dist[i] = dx * dx + dz * dz;
#else
        dist[i] = dx * dx + dy * dy + dz * dz;
#endif
    }
    switch (c->stateId) {
    case 0:
        if (!curAnim(e, 476))
            setAnim(e, 476, 0.0f, 0.0f);
        for (i = 0; i < lvnumplayers; i++) {
            if (dist[i] <= 100.0f) {
                c->stateId = 1;
                c->stateTime = 0;
                c->stateSeconds = 0;
                c->target = (int)*(Prop **)&players[i].prop;
                break;
            }
        }
        break;
    case 1:
        if (!curAnim(e, 475)) {
            c->combo = combo[0];
            setAnim(e, 475, 0.0f, 1.0f);
        } else if (curAnimComplete(INST(e))) {
            setAnim(e, 3, 0.0f, 1.0f);
            c->stateSeconds = 0.0f;
            c->prevBehavior = c->behavior;
            c->behavior = 8;
        }
        break;
    }
}
int enemyFiredAt(Enemy *e);
int checkCoopTarget(Enemy *e);

/**
 * Run the sniper state.
 *
 * @behavior MUST alternate hiding, peeking and firing, and in mode 6 MUST switch to a base that is
 *     still standing.
 * @param e Character in state 0x100000.
 */
void enemySnipe1(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *target;
    int i, count;
    if (lvnumplayers > 1) c->target = checkCoopTarget(e);
    target = (Enemy *)c->target;
    if (!target) return;
#ifndef VERSION_US_1_1
    if (c->targetVisible && (c->stateFlags & 0x4000))
#endif
    {
        c->walkTarget[0] = target->pos[0];
        c->walkTarget[1] = target->pos[1];
        c->walkTarget[2] = target->pos[2];
    }
    switch (c->stateId) {
    case 0:
        enemySetMoveMode(e, 8);
        c->stateId = 2;
        STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 0.5f;
        c->stateSeconds = 0.0f;
        c->spread *= 0.25f;
        break;
    case 1:
        enemySetMoveMode(e, 4);
        if (c->stateSeconds > STATE_LIMIT(c)) {
            c->stateId = 2;
            STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 0.5f + 0.2f;
            c->stateSeconds = 0.0f;
        }
        break;
    case 2:
        c->animFlags &= ~4;
        enemySetMoveMode(e, 8);
        if (c->stateSeconds > STATE_LIMIT(c)) {
            c->stateId = 3;
            c->stateFlags |= 2;
        }
        break;
    case 3:
        if (!(c->stateFlags & 2)) {
#ifdef VERSION_US_1_1
            if (newrnd() * (1.0f / 4294967296.0f) < 0.1f) {
                enemySetMoveMode(e, 4);
                c->stateId = 1;
                STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 1.0f;
                c->stateSeconds = 0.0f;
                break;
            }
#endif
            c->stateId = 2;
            STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 1.0f;
            c->stateSeconds = 0.0f;
        } else enemySetMoveMode(e, 8);
        break;
    case 4:
        if (!(c->stateFlags & 2)) {
#ifdef VERSION_US_1_1
            if (newrnd() * (1.0f / 4294967296.0f) < 0.9f)
#else
            if (newrnd() * (1.0f / 4294967296.0f) < 0.009f)
#endif
            {
                enemySetMoveMode(e, 8);
                c->stateId = 2;
                STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 1.0f;
                c->stateSeconds = 0.0f;
            } else {
                c->stateId = 1;
                STATE_LIMIT(c) = newrnd() * (1.0f / 4294967296.0f) + 1.0f;
                c->stateSeconds = 0.0f;
            }
        }
#ifdef VERSION_US_1_1
        else enemySetMoveMode(e, 8);
#endif
        break;
    case 5:
        count = numBases;
        for (i = 0; i < count; i++) {
            if (!(bases[i].prop->health >= 1.0f)) break;
        }
        c->stateId = 0;
        c->target = (int)bases[i].prop;
        return;
    case 6:
        if (c->stateSeconds > 2.0f) {
            if (!c->targetVisible) {
                i = newrnd() % lvnumplayers;
                c->stateId = 0;
                c->target = (int)players[i].prop;
            } else c->stateId = 0;
        } else if (c->targetVisible) c->stateId = 0;
        return;
    }
    if (curgameparms[18] == 6) {
        if (((Prop *)c->target)->health >= 1.0f) {
            c->stateId = 5;
            c->stateSeconds = 0;
        } else if (c->stateId != 6 && c->stateId != 1 && !(c->animFlags & 4) && !c->targetVisible) {
            c->stateId = 6;
            c->stateSeconds = 0;
        }
    }
}
#ifdef VERSION_US_1_1
#else
#endif

/**
 * Run the window shooter state.
 *
 * @behavior MUST alternate ducking, peeking and firing, and MUST duck when fired at.
 * @param e Character in state 0x1000000.
 */
void enemyWindow(Enemy *e) {
    EnemyChr *c = CHR(e);
    int fired = 0;
    float chance = 0.05f;
    if (c->stateId == 1) chance = 0.25f;
    if ((newrnd() * (1.0f / 4294967296.0f)) < chance) fired = enemyFiredAt(e);
    if (lvnumplayers > 1) c->target = checkCoopTarget(e);
    switch (c->stateId) {
    case 0:
        enemySetMoveMode(e, 8);
        c->stateId = 2;
        STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 0.5f;
        c->stateSeconds = 0.0f;
        c->spread *= 0.25f;
        break;
    case 1:
        c->stateFlags &= ~2u;
        c->stateFlags &= ~4u;
        enemySetMoveMode(e, 4);
        if (c->stateSeconds > STATE_LIMIT(c)) {
            c->stateId = 2;
            STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 0.5f + 0.2f;
            c->stateSeconds = 0.0f;
        }
        break;
    case 2:
        c->animFlags &= ~4;
        enemySetMoveMode(e, 8);
        if (fired) {
            enemySetMoveMode(e, 4);
            c->stateId = 1;
            STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 1.0f;
            c->stateSeconds = 0.0f;
        }
        if (c->stateSeconds > STATE_LIMIT(c)) {
            c->stateId = 3;
            c->stateFlags |= 6;
        }
        break;
    case 3:
        if (fired || !(c->stateFlags & 2)) {
            if (fired || (newrnd() * (1.0f / 4294967296.0f)) < 0.1f) {
                enemySetMoveMode(e, 4);
                c->stateId = 1;
                STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 1.0f;
                c->stateSeconds = 0.0f;
            } else {
                c->stateId = 2;
                STATE_LIMIT(c) = (newrnd() * (1.0f / 4294967296.0f)) * 2.0f + 1.0f;
                c->stateSeconds = 0.0f;
            }
        } else {
            enemySetMoveMode(e, 8);
        }
        break;
    }
}

/**
 * Run the state of a character that has no route to its target.
 *
 * @behavior MUST stand and fire at a visible target, and MUST look for another reachable target or
 *     objective.
 * @param e Character in state 0x4000000.
 */
void enemyNoRoute(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *target = (Enemy *)c->target;
    int i, t;
    double d;
    if (target) {
        c->walkTarget[0] = target->pos[0];
        c->walkTarget[1] = target->pos[1];
        c->walkTarget[2] = target->pos[2];
    }
    enemySetMoveMode(e, 8);
    switch (c->stateId) {
    case 0:
        c->stateId = 3;
        STATE_LIMIT(c) = newrnd() * (1.0f / 4294967296.0f) * 2.0f + 0.5f;
        c->stateSeconds = 0;
        c->curpad = closestpad(e->pos, c->stateSeconds);
        break;
    case 1:
        d = c->targetAngle;
        if (d < 0.0) d = 0.0 - d;
        if (d < 5.0) {
            if (c->targetVisible) c->stateId = 4;
            else c->stateId = 2;
        }
        if (c->chrnum == updatedistindex && !c->targetVisible) c->stateId = 2;
        break;
    case 2:
        if (curgameparms[18] == 1 || curgameparms[18] == 5 || curgameparms[18] == 2) {
            for (i = 0; i < numPickupBags; i++) {
                Prop *p = bagspawn[i].prop;
                if (((NewPickupData *)p->door)->state == 1 && ((NewPickupData *)p->door)->team != c->team && (p->flags10 & 1)) {
                    c->prevBehavior = c->behavior;
                    c->behavior = 128;
                    c->stateSeconds = 0;
                    return;
                }
            }
        }
        t = enemyCycleThroughTargets(e);
        if (t) c->target = t;
        if (c->target) {
            EnemyChr *other = CHR(((Enemy *)c->target));
            c->stateId = 1;
            c->nextpad = other->curpad;
            if (c->nextpad >= 0) {
                c->padStepsLeft = 0;
                c->padRetries = 0;
                if (findNextPad(&c->curpad) >= 0) {
                    c->prevBehavior = c->behavior;
                    c->behavior = 8;
                    c->stateSeconds = 0;
                }
            }
        }
        break;
    case 3:
        if (c->target && c->targetVisible) {
            if (c->stateSeconds > STATE_LIMIT(c)) {
                c->stateId = 4;
                c->stateFlags |= 2;
            }
        } else c->stateId = 2;
        break;
    case 4:
        if (!(c->stateFlags & 2)) {
            c->stateId = 3;
            STATE_LIMIT(c) = newrnd() * (1.0f / 4294967296.0f) * 0.5f + 0.2f;
            c->stateSeconds = 0;
        }
        break;
    }
}
#ifdef VERSION_US_1_1
#else
#endif

/**
 * Run the sleep state.
 *
 * @behavior MUST stand or crouch and wake when a player can see it.
 * @param e Character in state 0x2000.
 */
void enemySleep(Enemy *e) {
    if (CHR(e)->queuedBehavior == 0x80000) {
        enemySetMoveMode(e, 8);
        enemySetMoveMode(e, 4);
    } else {
        enemySetMoveMode(e, 8);
    }
    if (e->flags10 & 0x0f000000) {
        enemyFromSleepToAwake(e);
    }
}
int suggestTarget(Enemy *e, int, int);

/**
 * Wake a sleeping character.
 *
 * @behavior MUST pick a target and enter the queued ambush state or the awake state.
 * @param e Sleeping character.
 */
void enemyFromSleepToAwake(Enemy *e) {
    EnemyChr *chr = CHR(e);
    if ((curgameparms[20] & 0x20) && curgameparms[17] == 24) {
        int prev = chr->behavior;
        chr->behavior = 8;
        chr->target = (int)chrinfo[0].prop;
        chr->prevBehavior = prev;
    } else {
        int target = suggestTarget(e, (int)players->prop, 0);
        e->flags10 &= ~0x80U;
        chr->target = target;
        if (chr->queuedBehavior & 0x0069c000) {
            int prev = chr->behavior;
            chr->behavior = chr->queuedBehavior;
            chr->prevBehavior = prev;
            chr->queuedBehavior = 0;
        } else {
            int prev = chr->behavior;
            chr->behavior = 0x20000;
            chr->prevBehavior = prev;
        }
    }
    chr->stateSeconds = 0;
}

int awareOfTarget(Enemy *e);
void enemyInformOthers(Enemy *e);
void enemySetIdleAnimation(Enemy *e);

/**
 * Run the awake state.
 *
 * @behavior MUST watch the target and enter the queued state and inform the others once the target
 *     is noticed.
 * @param e Character in state 0x20000.
 */
void enemyAwake(Enemy *e) {
    EnemyChr *c = CHR(e);
    Enemy *t;
    if (c->queuedBehavior == 0x80000) {
        enemySetMoveMode(e, 8);
        enemySetMoveMode(e, 4);
    } else {
        enemySetMoveMode(e, 8);
    }
    t = (Enemy *)c->target;
    if (t) {
        c->walkTarget[0] = t->pos[0];
        c->walkTarget[1] = t->pos[1];
        c->walkTarget[2] = t->pos[2];
        if ((c->stateFlags & 0x800) && c->targetVisible) {
            c->stateFlags &= ~0x800;
            c->prevBehavior = c->behavior;
            c->behavior = c->queuedBehavior;
            c->stateSeconds = 0;
            c->queuedBehavior = 0;
            enemyInformOthers(e);
            return;
        }
        if (awareOfTarget(e)) {
            c->prevBehavior = c->behavior;
            c->behavior = c->queuedBehavior;
            c->stateSeconds = 0;
            c->queuedBehavior = 0;
            enemyInformOthers(e);
            return;
        }
        t = (Enemy *)c->target;
        if (t && lvnumplayers >= 2) {
#ifdef VERSION_US_1_1
            if (CHR(t)->chrnum == 1 && chrinfo[0].animFlags != 32) {
                c->target = (int)players[0].prop;
            } else if (chrinfo[1].animFlags != 32) {
                c->target = (int)players[1].prop;
            }
#else
            if ((c->stateFlags & 0x4000) && !c->targetVisible) {
                if (CHR(t)->chrnum == 1 && chrinfo[0].animFlags != 32) {
                    int tg = (int)players[0].prop;
                    c->stateFlags &= ~0x4000;
                    c->target = tg;
                } else if (chrinfo[1].animFlags != 32) {
                    int tg = (int)players[1].prop;
                    c->stateFlags &= ~0x4000;
                    c->target = tg;
                }
            }
#endif
        } else {
            c->target = (int)players[0].prop;
        }
    } else {
        c->target = (int)players[0].prop;
    }
done:
    if (c->type != 31 || c->queuedBehavior != 0x2000000) {
        enemySetIdleAnimation(e);
    }
}

/**
 * Play the wake up sound of a character.
 *
 * @behavior MUST choose the sound by character type and stay silent while no frames pass.
 * @param e Character that wakes.
 */
void enemyPlayActivationSound(Enemy *e) {
    EnemyChr *chr = CHR(e);
    if (updateframesi > 0) {
        switch (chr->type) {
        case 78:
            soundDelayStartEx(816, e->pos, 20, 0);
            break;
        case 79:
            soundDelayStartEx(655, e->pos, 20, 0);
            break;
        case 49:
            soundStart(655, (int *)e->pos);
            break;
        default:
            if (chr->mode == 0) {
                soundStart(188, (int *)e->pos);
            }
            break;
        }
    }
}

unsigned int newrnd(void);
#define IDLE_RND() (newrnd() * (1.0f / 4294967296.0f))

/**
 * Play a random idle animation.
 *
 * @behavior MUST do nothing for a crouching character and MUST use animation 3 in mode 7.
 * @param e Character to animate.
 */
void enemySetIdleAnimation(Enemy *e) {
    if (CHR(e)->animFlags & 4) {
        return;
    }
    if (curgameparms[18] != 7) {
        if ((!curAnim(e, 450) && !curAnim(e, 451)) || (curAnim(e, 3) && curAnimComplete(INST(e)))) {
            float r = IDLE_RND();
            if (r < 0.2f) {
                setAnim(e, 3, 0.0f, IDLE_RND() * 0.4f + 0.8f);
            } else if (r < 0.6f) {
                setAnim(e, 450, 0.0f, IDLE_RND() * 0.4f + 0.8f);
            } else {
                setAnim(e, 451, 0.0f, IDLE_RND() * 0.4f + 0.8f);
            }
        } else if (curAnimComplete(INST(e))) {
            setAnim(e, 3, 0.0f, IDLE_RND() * 0.4f + 1.0f);
        }
    } else if (!curAnim(e, 3)) {
        setAnim(e, 3, 0.0f, IDLE_RND() * 0.4f + 1.0f);
    }
}

/**
 * Alert nearby sleeping characters.
 *
 * @behavior In mode 7 MUST wake each listening character that is within its hearing range or in
 *     the same room line, and give it the caller target.
 * @param e Character that raises the alarm.
 */
void enemyInformOthers(Enemy *e) {
    EnemyChr *mychr = CHR(e);
    int i;
    if (curgameparms[18] != 7) {
        return;
    }
    for (i = 0; i < numactivechars; i++) {
        Enemy *o;
        EnemyChr *oc;
        int inform = 0;
        o = chr[i];
        oc = CHR(o);
        if (o != e && (oc->behavior & 0x32000) && (oc->stateFlags & 0x100)) {
            float from[3], dir[3];
            int room, prev, r;
            float dx = o->pos[0] - e->pos[0];
            float dy = o->pos[1] - e->pos[1];
            float dz = o->pos[2] - e->pos[2];
            if (dx * dx + dy * dy + dz * dz < oc->informRadiusSq) {
                inform = 1;
            }
            from[0] = e->pos[0];
            from[1] = e->pos[1] + 1.6f;
            from[2] = e->pos[2];
            dir[0] = o->pos[0] - e->pos[0];
            dir[1] = o->pos[1] - e->pos[1];
            dir[2] = o->pos[2] - e->pos[2];
            room = bgPortalCrossed(from, dir, e->room, 0, 0);
            prev = 0;
            r = 0;
            if (room) {
                do {
                    r = bgPortalCrossed(from, dir, room, prev, 0);
                    prev = room;
                    room = r;
                } while (r != prev);
            }
            if (r == chr[i]->room) {
                inform = 1;
            }
        }
        if (inform) {
            oc->target = suggestTarget(e, mychr->target, 1);
            if (oc->queuedBehavior) {
                oc->prevBehavior = oc->behavior;
                oc->behavior = oc->queuedBehavior;
            } else {
                oc->prevBehavior = oc->behavior;
                oc->behavior = 8;
            }
            oc->stateSeconds = 0;
            enemyPlayActivationSound(e);
        }
    }
}

/**
 * Test whether a player stands on a pad.
 *
 * @behavior MUST compare the pad of every player with the pad of the reference.
 * @param extref External pad reference.
 * @return 1 when a player is there and 0 otherwise.
 */
int enemyStoryPlayerAtPad(int extref) {
    int i;
    for (i = 0; i < lvnumplayers; i++) {
        if (chrinfo[i].curpad == padNumFromExtref(extref)) {
            return 1;
        }
    }
    return 0;
}

int lvCheckCreateFlags(int flags);
int lvGetPadExtrefFromData(int data);
int enemyCreateNPC(int pad, int type, int head, int item, int flags, int state, int mode);

/**
 * Run the spawn points of the level setup.
 *
 * @behavior MUST activate spawn points whose conditions hold and create characters at their rate
 *     and limits.
 * @hazard enemyCreateNPC returns -1 on failure, which passes the success test and writes before
 *     the character table.
 */
void enemyAIDefaultSpawnHandler1(void) {
    int i, j;
    int *combo = lvGetGunComboNums();
    for (i = 0; i < setup->count; i++) {
        SpawnPoint *p = &setup->points[i];
        if (!lvCheckCreateFlags(p->create)) continue;
        if (!(p->active & 1)) {
            for (j = 0; j < lvnumplayers; j++) {
                if ((p->active & 4) && !chrinfo[j].bagprop) continue;
                if (!(p->active & 2) || chrinfo[j].curpad == padNumFromExtref(p->trigger))
                    p->active |= 1;
            }
        }
        if (!(p->active & 1)) continue;
        if (p->count < (p->total & 0xffff) && totactivespawnedchars < 10 && p->alive < (p->limits & 0xffff)) {
            int spawn = 0;
            if (p->count == 0) spawn = 1;
            else {
#ifdef VERSION_EU
                p->timer -= updateframesf / 50.0f;
#else
                p->timer -= updateframesf / 60.0f;
#endif
                if (p->timer <= 0.0f) spawn = 1;
            }
            if (spawn) {
                int pad = lvGetPadExtrefFromData(p->paddata);
                if (pad) {
                    int item = p->combo == -1 ? -1 : combo[p->combo];
                    int type, head, idx;
                    lvGetChrTypeNumFromSetup(p->id, &type, &head);
                    idx = enemyCreateNPC(pad, type, head, item, p->flags,
                                         padNumFromExtref((p->total & 0xffff0000) >> 16), (p->limits & 0xffff0000) >> 16);
                    if (idx) {
                        totactivespawnedchars++;
                        p->count++;
                        chrinfo[idx].group = (SpawnPoint *)p;
                        p->alive++;
                    }
                }
                p->timer = p->delay;
            }
        }
    }
}

/**
 * Run the tomb level event.
 *
 * @behavior Once a player carries the objective MUST open the doors and links on difficulty 2.
 */
void enemyAITombHandler1(void) {
    if (story_state1 == 0) {
        int i;
        int found = 0;
        for (i = 0; i < lvnumplayers; i++) {
            if (chrinfo[i].bagprop != 0) {
                found = 1;
            }
        }
        if (found) {
            if (curgameparms[19] == 2) {
                doorOpen(6);
                linkEnable(padGetLinkNum(1169, 1505));
                doorOpen(1);
                linkEnable(padGetLinkNum(1029, 1428));
            }
            story_state1 = 1;
        }
    }
}

/**
 * Run the Chinese level event.
 *
 * @behavior Once a player carries the objective MUST open the portal and door of difficulty 0 or
 *     1.
 */
void enemyAIChineseHandler1(void) {
    if (story_state1 == 0) {
        int i;
        int found = 0;
        for (i = 0; i < lvnumplayers; i++) {
            if (chrinfo[i].bagprop != 0) {
                found = 1;
            }
        }
        if (found) {
            if (curgameparms[19] == 0) {
                bgPortalEnableFromRooms(30, 33);
                doorUnlock(1);
            }
            if (curgameparms[19] == 1) {
                bgPortalEnableFromRooms(36, 35);
                doorUnlock(2);
            }
            story_state1 = 1;
        }
    }
}

/**
 * Run the mansion level event.
 *
 * @behavior On difficulty 1 or 2 MUST open door 14 once two spawned characters have appeared and
 *     fewer than two remain.
 */
void enemyAIMansionHandler1(void) {
    if ((unsigned int)(curgameparms[19] - 1) < 2) {
        if (story_state1 != 1) {
            if (story_state1 < 2) {
                if (story_state1 == 0 && totactivespawnedchars >= 2) {
                    story_state1 = 1;
                }
            }
        } else {
            if (totactivespawnedchars < 2) {
                story_state1 = 2;
                doorOpen(14);
                if (updateframesi > 0) {
                    soundStart(43, 0);
                }
            }
        }
    }
}

/**
 * Run the docks level event.
 *
 * @behavior MUST do nothing.
 */
void enemyAIDocksHandler1(void) {
}

int propControlPanelActivated(void);
void doorClose(int door);
void doorLock(int door);
void linkDisable(int link);

/**
 * Run the scifi level events.
 *
 * @behavior MUST change doors and links when the control panel is used and again when a player
 *     carries the objective.
 */
void enemyAIScifiHandler1(void) {
    if (story_state1 != 1) {
        if (story_state1 < 2) {
            if (story_state1 == 0) {
                if (propControlPanelActivated()) {
                    doorClose(1);
                    doorLock(1);
                    linkDisable(padGetLinkNum(1215, 1216));
                    doorOpen(2);
                    doorLock(2);
                    linkEnable(padGetLinkNum(1141, 1381));
                    doorOpen(4);
                    doorLock(4);
                    linkEnable(padGetLinkNum(1237, 1152));
                    story_state1 = 1;
                }
            }
        }
    } else {
        int i;
        int found = 0;
        for (i = 0; i < lvnumplayers; i++) {
            if (chrinfo[i].bagprop != 0) {
                found = 1;
            }
        }
        if (found) {
            doorClose(3);
            doorLock(3);
            linkDisable(padGetLinkNum(1075, 1076));
            story_state1 = 2;
        }
    }
}

/**
 * Run the village level event.
 *
 * @behavior Once a player carries the objective MUST open door 1 and its portal and link.
 */
void enemyAIVillageHandler1(void) {
    if (story_state1 == 0) {
        int i;
        int found = 0;
        for (i = 0; i < lvnumplayers; i++) {
            if (chrinfo[i].bagprop != 0) {
                found = 1;
            }
        }
        if (found) {
            bgPortalEnableFromRooms(18, 21);
            doorOpen(1);
            linkEnable(padGetLinkNum(1324, 1127));
            story_state1 = 1;
        }
    }
}

/**
 * Run the launch level events.
 *
 * @behavior MUST open the next pair of doors and its link as a player reaches each of four pads in
 *     order.
 * @param e Unused.
 */
void enemyAILaunchHandler1(Enemy *e) {
    switch (story_state1) {
    case 0:
        if (enemyStoryPlayerAtPad(1747)) {
            doorOpen(5);
            doorOpen(6);
            if (updateframesi > 0) {
                soundStart(45, 0);
            }
            linkEnable(padGetLinkNum(1742, 1018));
            story_state1 = 1;
        }
        break;
    case 1:
        if (enemyStoryPlayerAtPad(1027)) {
            doorOpen(7);
            doorOpen(8);
            if (updateframesi > 0) {
                soundStart(45, 0);
            }
            linkEnable(padGetLinkNum(1029, 1030));
            story_state1 = 2;
        }
        break;
    case 2:
        if (enemyStoryPlayerAtPad(1059)) {
            doorOpen(1);
            doorOpen(2);
            if (updateframesi > 0) {
                soundStart(45, 0);
            }
            linkEnable(padGetLinkNum(1065, 1067));
            story_state1 = 3;
        }
        break;
    case 3:
        if (enemyStoryPlayerAtPad(1064)) {
            doorOpen(3);
            doorOpen(4);
            if (updateframesi > 0) {
                soundStart(45, 0);
            }
            linkEnable(padGetLinkNum(1070, 1570));
            story_state1 = 4;
        }
        break;
    case 4:
        break;
    }
}
/* Formats of the state debug print and of the last stand messages. */
char stateFmt[] __attribute__((section(".rodata"), aligned(8))) = " %d %d: %s";
char positionFmt[] __attribute__((section(".rodata"), aligned(8))) = "%.1f %.1f %.1f %.1f ";
char pathFmt[] __attribute__((section(".rodata"), aligned(8))) = "%d %d %d p %d dest %d";
#ifdef VERSION_US_1_1
char phaseFmt[] __attribute__((section(".rodata"), aligned(8))) = "Phase %d";
char bonusFmt[] __attribute__((section(".rodata"), aligned(8))) = "~Phase %d Complete !\nPhase Bonus: %d points";
#else
char bonusFmt[] __attribute__((section(".rodata"), aligned(8))) = "~%s %d %s\n%s %d %s";
#endif

#ifdef VERSION_US_1_1
#define FIREDAT_DOT 0.985f
#else
#define FIREDAT_DOT 0.996f
#endif
int checkAimingFront(Enemy *e, Enemy *t, float f);

/**
 * Test whether the target is shooting at a character.
 *
 * @behavior MUST report a target that fired within 10 ticks while aiming at the character. Except
 *     on US 1.1 it MUST also be more than 5 units away.
 * @param e Character to test.
 * @return 1 when fired at and 0 otherwise.
 */
int enemyFiredAt(Enemy *e) {
    Enemy *t = (Enemy *)CHR(e)->target;
    int r = 0;
    int v;
    if (t == 0 || CHR(t) == 0) {
        goto out;
    }
    {
#ifndef VERSION_US_1_1
        float dx = t->pos[0] - e->pos[0];
        float dy = t->pos[1] - e->pos[1];
        float dz = t->pos[2] - e->pos[2];
        float d = dx * dx + dy * dy + dz * dz;
#endif
        if (CHR(t)->chrnum < lvnumplayers) {
            if (players[CHR(t)->chrnum].hands[1].model == 0) {
                goto out;
            }
            v = players[CHR(t)->chrnum].hands[1].tick;
        } else {
            if (chrinfo[CHR(t)->chrnum].hands[1].prop == 0) {
                goto out;
            }
            v = chrinfo[CHR(t)->chrnum].hands[1].shotTimer;
        }
        if (v < 10
#ifndef VERSION_US_1_1
            && d > 25.0f
#endif
        ) {
            r = checkAimingFront(e, t, FIREDAT_DOT) != 0;
        }
    }
out:
    return r;
}

/**
 * Remove a computer character.
 *
 * @behavior MUST disable the character and its prop, clear its guns and release its spawn point
 *     count.
 * @param e Character to remove.
 */
void enemyDeleteNPC(Enemy *e) {
    EnemyChr *chr = CHR(e);
    Prop *prop;
    SpawnPoint *group;
    chr->behavior = 0;
    prop = chr->prop;
    prop->flags10 = (prop->flags10 & ~0x21) | 0x80;
    chrClearGuns(chr);
    chr->curpad = -1;
    group = chr->group;
    if (group != 0) {
        chr->group = 0;
        totactivespawnedchars--;
        group->alive--;
    }
}
void propDelete(int prop);
void chrSelectTeam(EnemyChr *c);
void obInstSetAnim(ChrInstance *model, int anim, float speed);

/**
 * Create a computer character at run time.
 *
 * @behavior MUST reuse the last dead slot or add one up to 100 characters and set its gun, start
 *     state and animation.
 * @param pad External pad reference.
 * @param type Character type.
 * @param head Head model.
 * @param item Gun id, or -1 for none.
 * @param flags Queued start state.
 * @param state Sub state, used for ambush style states.
 * @param mode State flags, or -1 to keep them. Used for ambush style states.
 * @return The character index, or -1 when no slot is free.
 */
int enemyCreateNPC(int pad, int type, int head, int item, int flags, int state, int mode) {
    int i;
    int idx = -1;
    Enemy *e;
    for (i = lvnumplayers; i < numactivechars + lvnumplayers; i++) {
        if (!chrinfo[i].behavior) idx = i;
    }
    if (idx == -1 && numactivechars < 100)
        idx = lvnumplayers + numactivechars++;
    if (idx == -1) return -1;
    if (chrinfo[idx].prop) {
        propDelete(chrinfo[idx].prop);
        chrinfo[idx].prop = 0;
    }
    {
        float zero = 0.0f;
        e = chrNew(type, head, 0, idx, zero, zero, zero, zero, padNumFromExtref(pad), 1);
    }
    chr[idx - lvnumplayers] = e;
    chrSelectTeam(CHR(e));
    chrClearGuns(&chrinfo[idx]);
    chrinfo[idx].stateFlags |= 0x10;
    if (item != -1)
        chrinfo[idx].combo = item;
    else
        chrinfo[idx].combo = 0;
    chrinfo[idx].queuedBehavior = flags;
    if (flags & 0x69c000) {
        chrinfo[idx].stateId = state;
        if (mode != -1) chrinfo[idx].stateFlags = mode | 0x10;
        chrinfo[idx].restoreOnRespawn = -1;
    }
    if (head == 31 && (flags & 0x2000000))
        obInstSetAnim(INST(chr[idx - lvnumplayers]), 476, 0.0f);
    else
        obInstSetAnim(INST(chr[idx - lvnumplayers]), 3, 1.0f);
    return idx;
}
int sprintf(char *, const char *, ...);
void textPrint(int *, int *, char *, int);

unsigned long long fptodp(float);

/**
 * Print the AI state of every active character.
 *
 * @behavior MUST print one row per character that is not dead or asleep. US 1.1 also draws a sight
 *     line for character 10.
 */
void debugPrintStateInfo(void) {
    char text[112];
#ifdef VERSION_US_1_1
    float start[4], end[4], delta[4];
#endif
    int x, y;
    int row = 0;
    int i;
    int zb = dlSetZB(3);
#ifdef VERSION_US_1_1
    dlSetClipTag(0);
    dlSetClipTag(0);
#endif
    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        EnemyChr *c = (EnemyChr *)(i * sizeof(EnemyChr) + (unsigned int)chrinfo);
        Enemy *p = (Enemy *)c->prop;
        if (c->behavior && c->behavior != 8192) {
            x = 0;
            y = 105 + row * 10;
            sprintf(text, stateFmt, c->chrnum, c->stateId, c->stateName);
            textPrint(&x, &y, text, 0x7f7f7f7f);
            sprintf(text, positionFmt, fptodp(p->pos[0]), fptodp(p->pos[1]), fptodp(p->pos[2]), fptodp(p->yawMin));
            x = 195;
            textPrint(&x, &y, text, 0x7f7f7f7f);
            x = 395;
            sprintf(text, pathFmt, p->room, !!(p->flags10 & 0xf000000), c->targetVisible, c->curpad, c->nextpad);
            textPrint(&x, &y, text, 0x7f7f7f7f);
            row++;
        }
    }
    dlSetZB(zb);
#ifdef VERSION_US_1_1
    {
        int saved = dlSetZB(3);
        dlSetClipTag(0);
        {
            EnemyChr *c = &chrinfo[10];
            Enemy *target = (Enemy *)c->target;
            if (target) {
                EnemyChr *other = CHR(target);
                start[0] = c->hands[1].muzzle[0] + c->aimDir[0] * 20.0f;
                start[1] = c->hands[1].muzzle[1] + c->aimDir[1] * 20.0f;
                start[2] = c->hands[1].muzzle[2] + c->aimDir[2] * 20.0f;
                end[0] = c->hands[1].muzzle[0];
                end[1] = c->hands[1].muzzle[1];
                end[2] = c->hands[1].muzzle[2];
                start[0] = c->shotOrigin[0];
                start[1] = c->shotOrigin[1];
                start[2] = c->shotOrigin[2];
                delta[0] = target->pos[0] - start[0];
                delta[1] = other->shotOrigin[1] - 0.2f - start[1];
                delta[2] = target->pos[2] - start[2];
                end[0] = start[0] + delta[0];
                end[1] = start[1] + delta[1];
                end[2] = start[2] + delta[2];
                drawLine(start, end, 0x64005a, 0.0f);
            }
        }
        dlSetClipTag(1);
        dlSetZB(saved);
    }
#endif
}

StandNPC *lvGetRandomLastStandNPC(int group);
char *vafmt(char *, ...);
void hudMessage(int, char *);

#define PHASES ((StandPhase *)phase)
#define ATTACK (PHASES[curphase].attacks[curattack])
#define SNIPERS ((StandSnipers *)snipergrp)

/**
 * Run the waves of the last stand mode.
 *
 * @behavior In mode 6 MUST spawn attack waves and snipers on their timers, award the bonus after
 *     each phase and advance the phase.
 */
void enemyAIFutureLastStandHandler(void) {
    int bonus = 0, alive, i;
    int *combo;
    int idx;
    char *message;
    float dt;
    if (curgameparms[18] != 6) return;
    combo = lvGetGunComboNums();
    if (phasedelay == -666.0f) phasedelay = numphases > 0 ? PHASES[0].delay : 3.0f;
    if (sniperinterval == -666.0f)
        sniperinterval = (SNIPERS->max - SNIPERS->min) * (newrnd() * (1.0f / 4294967296.0f)) + SNIPERS->min;
    alive = 0;
    dt = updateframesf / ENEMY_FPS;
    phasetimer += dt;
    {
        int n;
        for (n = 0; n < numactivechars; ++n)
            if (chrinfo[n + lvnumplayers].behavior) ++alive;
    }
    if (numphases > 0 && alive < maxchrs) {
        phasedelay -= dt;
        attackchrdelay -= dt;
        if (phasedelay <= 0 && attackchrdelay <= 0) {
            if (attackloopnum >= 0) {
                StandNPC *npc = lvGetRandomLastStandNPC(ATTACK.group);
                if (!attackloopnum && !curattack && !attackchrnum) {
#ifdef VERSION_US_1_1
                    message = vafmt(phaseFmt, curphasehud);
#else
                    message = vafmt(phaseFmt, languages[cur_language][107], curphasehud);
#endif
                    if (updateframesi > 0) soundStart(220, 0);
                    for (i = 0; i < lvnumplayers; ++i)
                        if (players[i].moveState != 4) hudMessage(i, message);
                }
                if (npc) {
                    int pnum;
                    register int anum __asm__("$9");
                    register StandPhase *phases __asm__("$10");
                    int type, head;
                    register int item __asm__("$17") = npc->item == -1 ? -1 : combo[npc->item];
                    lvGetChrTypeNumFromSetup(npc->type, &type, &head);
                    idx = enemyCreateNPC(npc->padnum, type, head, item, npc->flags | 0x40000, -1, -1);
                    pnum = curphase;
                    if (numBases > 0) {
                        int phaseOffset = sizeof(StandPhase);
                        register int attackOffset __asm__("$6");
                        anum = curattack;
                        __asm__("" : : "r"(phaseOffset), "r"(anum));
                        phaseOffset = pnum * phaseOffset;
                        attackOffset = anum * (int)sizeof(StandAttack);
                        phases = PHASES;
                        chrinfo[idx].target =
                            (int)bases[((StandPhase *)((char *)(phaseOffset + (int)phases) + attackOffset))->attacks[0].base].prop;
                    } else {
                        chrinfo[idx].target = (int)players[newrnd() % lvnumplayers].prop;
                        if (lvnumplayers > 1) {
                            int target = checkCoopTarget((Enemy *)chrinfo[idx].prop);
                            phases = PHASES;
                            pnum = curphase;
                            chrinfo[idx].target = target;
                        } else {
                            phases = PHASES;
                            pnum = curphase;
                        }
                        anum = curattack;
                    }
                    ++alive;
                    if (++attackchrnum < phases[pnum].attacks[anum].count)
                        attackchrdelay = phases[pnum].attacks[anum].spacing;
                    else {
                        attackchrdelay = phases[pnum].attacks[anum].delay;
                        attackchrnum = 0;
                        curattack = ++anum;
                        {
                            register int more __asm__("$3") = anum < phases[pnum].count;
                            if (!more) {
                                curattack = 0;
                                if (++attackloopnum >= phases[pnum].loops) attackloopnum = -1;
                            }
                        }
                    }
                }
            }
            if (attackloopnum == -1 && alive <= 0) {
                if (numBases > 0) {
                    int j;
                    for (j = 0; j < numBases; ++j)
                        bonus += (int)((1.0f - bases[j].prop->health) * 1000.0f);
                    bonus *= curphasehud;
                } else if (PHASES[curphase].time > 0 && phasetimer > 0) {
                    bonus = (int)((PHASES[curphase].time / phasetimer) * 1000.0f);
                    if (bonus > 0) bonus *= curphasehud;
                    else bonus = 0;
                } else bonus = 0;
#ifdef VERSION_US_1_1
                message = vafmt(bonusFmt, curphasehud, bonus);
#else
                message = vafmt(bonusFmt, languages[cur_language][107], curphasehud, languages[cur_language][108],
                                languages[cur_language][109], bonus, languages[cur_language][110]);
#endif
                if (updateframesi > 0) soundStart(220, 0);
                for (i = 0; i < lvnumplayers; ++i) {
                    if (players[i].moveState != 4 || numBases > 0) {
                        hudMessage(i, message);
                        CHR(((Enemy *)players[i].prop))->score += bonus;
                    }
                }
                attackloopnum = 0;
                {
                    register int pn __asm__("$8");
                    int old;
                    register int total __asm__("$2");
                    ++curphasehud;
                    pn = curphase;
                    old = pn;
                    total = numphases;
                    curphase = ++pn;
                    if (pn >= total) {
                        pn = old;
                        curphase = pn;
                    }
                    phasetimer = 0;
                    {
                        register int off __asm__("$2") = pn * sizeof(StandPhase);
                        off += phase;
                        phasedelay = *(float *)off;
                    }
                    attackchrdelay = 0;
                }
            }
        }
    }
    if (SNIPERS->group >= 0 && attackloopnum >= 0 && (phasedelay <= 0 || numphases <= 0)) {
        sniperinterval -= dt;
        if (sniperinterval < 0) sniperinterval = 0;
        if (sniperinterval == 0) {
            register StandNPC *npc __asm__("$16");
            if (alive < maxchrs && (npc = lvGetRandomLastStandNPC(SNIPERS->group))) {
                int type, head;
                register int item __asm__("$17") = combo[npc->item];
                lvGetChrTypeNumFromSetup(npc->type, &type, &head);
                idx = enemyCreateNPC(npc->padnum, type, head, item, npc->flags | 0x40000, -1, -1);
                snipertarget = newrnd() % numBases;
                if (snipertarget < numBases) {
                    while (bases[snipertarget].prop->health >= 1.0f)
                        if (++snipertarget >= numBases) snipertarget = 0;
                    chrinfo[idx].target = (int)bases[snipertarget].prop;
                } else {
                    chrinfo[idx].target = (int)players[snipertarget - numBases].prop;
#ifndef VERSION_US_1_1
                    if (lvnumplayers > 1) chrinfo[idx].target = checkCoopTarget((Enemy *)chrinfo[idx].prop);
#endif
                }
                sniperinterval = -666.0f;
                {
                    int frames = updateframesi;
                    chrinfo[idx].targetVisible = 1;
                    if (frames > 0) soundStart(221, 0);
                }
            } else sniperinterval = -666.0f;
        }
    }
}
#undef PHASES
#undef ATTACK
#undef SNIPERS

/**
 * Run the AI work done after the characters tick.
 *
 * @behavior MUST do nothing.
 */
void aiEndTick(void) {
}


/**
 * Rank the weapon pickups that each pad leads to.
 *
 * @behavior MUST store per pad up to five pickups ordered by weapon value and route cost.
 */
void enemyPreCalcEnemyRoutes(void) {
    int i, j, k, m, g, bestIndex;
    register int n __asm__("$5");
    int slot;
    int *combo = lvGetGunComboNums();
    int pads[5];
    NavRoute route;
    float distance[5];
    Enemy *props[5];
    int count[5];
    int choices[5];
    NewPickupData *data;
    float cost, best, score;
    clearDist(count, 0, sizeof(count));
    clearDist(choices, 0, sizeof(choices));
    for (i = 0; i < numPickupWeapons; i++) {
        data = (NewPickupData *)((Enemy *)weaponspawn[i].prop)->door;
        for (k = 0; k < 5; k++) {
            if (data->quantity == combo[k]) count[k]++;
        }
    }
    for (j = 0; j < 5; j++) {
        if (!count[j]) {
            m = -1;
            for (k = 0; k < 5; k++) {
                if (count[k] > 0) m = k;
            }
            choices[j] = combo[m];
        } else {
            choices[j] = combo[j];
            count[j]--;
        }
    }
    for (j = 0; j < 5; j++) {
    }
    for (j = 0; j < numpads; j++) {
        for (k = 0; k < 5; k++) {
            distance[k] = routeMax[0];
            levelpadsextra[j].slot[k] = 0;
        }
        for (i = 0; i < numPickupWeapons; i++) {
            data = (NewPickupData *)((Enemy *)weaponspawn[i].prop)->door;
            if (j != weaponspawn[i].navPad) {
                route.from = j;
                route.to = weaponspawn[i].navPad;
                route.numroute = 0;
                route.numhall = 0;
                lastroutecost = 0;
                lasthallroutecost = 0;
                if (findNextPad(&route.from) != -2) cost = lastroutecost + lasthallroutecost;
                else cost = routeMax[0];
            } else cost = 0;
            n = -1;
            for (k = 0; k < 5; k++) {
                if (data->quantity == choices[k] && cost < distance[k]) {
                    n = k;
                    break;
                }
            }
            if (n != -1 && cost < distance[n]) {
                distance[n] = cost;
                pads[n] = weaponspawn[i].navPad;
                props[n] = weaponspawn[i].prop;
            }
        }
        for (k = 0; k < 5; k++) {
            best = routeMax[0];
            bestIndex = -1;
            for (g = 0; g < 5; g++) {
                if (distance[g] != routeMax[0]) {
                    if (distance[g] != 0) {
                        score = (1.0f + (100 - guncombos[choices[g]][0]) / 100.0f) / (distance[g] * distance[g]);
                    } else score = 1000000.0f;
                    if (score < best) {
                        best = score;
                        bestIndex = g;
                    }
                }
            }
            if (bestIndex != -1) {
                levelpadsextra[j].slot[k] = props[bestIndex];
                distance[bestIndex] = routeMax[0];
            }
        }
    }
}

/**
 * Check all enemy routes.
 *
 * @behavior MUST do nothing.
 */
void enemyCheckAllRoutes(void) {
}

/**
 * Record an explosion.
 *
 * @behavior MUST do nothing.
 */
void enemyAddToExplosionList(void) {
}

/**
 * Forget an explosion.
 *
 * @behavior MUST do nothing.
 */
void enemyRemoveFromExplosionList(void) {
}




/* The original writes these positions and compares squared distance against -1. */

/**
 * Test for an explosion near a character.
 *
 * @behavior MUST write the character position into every explosion entry and MUST return -1.
 * @param e Character to test.
 * @return Always -1.
 * @bug The distance starts at -1 and no squared distance is lower, so no explosion is ever found.
 */
int enemyExplosionNearby(Enemy *e) {
    float distance = -1.0f;
    int i, best = -1;
    for (i = 0; i < numExplosions; i++) {
        float x = aiexplosiondata[i][0] = e->pos[0];
        float y = aiexplosiondata[i][1] = e->pos[1];
        float z = aiexplosiondata[i][2] = e->pos[2];
        float dist = x * x + y * y + z * z;
        if (dist < distance) {
            distance = dist;
            best = i;
        }
    }
    if (best != -1 && distance < 16.0f)
        return checkInFront(e, aiexplosiondata[best], 0.0f) != 0;
    return -1;
}

/**
 * Update the camping record of each player.
 *
 * @behavior MUST clear the camping timer and move the camp point when the player is more than 6
 *     units away from it.
 * @note The timer is cleared on every call, not only when the player moves.
 */
void playerCampingDetection(void) {
    int i;
    for (i = 0; i < lvnumplayers; i++) {
        EnemyPlayer *p = &players[i];
        float x = p->feet[0] - p->camp[0];
        float y = p->feet[1] - p->camp[1];
        float z = p->feet[2] - p->camp[2];
        p->campTimer = 0;
        if (x * x + y * y + z * z > 36.0f) {
            int index = chrinfo[i].curpad;
            p->campTimer = 0;
            p->camp[0] = levelpads[index].pos[0];
            p->camp[1] = levelpads[index].pos[1];
            p->camp[2] = levelpads[index].pos[2];
        }
    }
}

/**
 * Test whether a pad is in view of a camping player.
 *
 * @behavior MUST check the rooms of each player whose camping timer exceeds 4.
 * @param pad Pad number.
 * @return 1 when watched and 0 otherwise.
 */
int campingPad(int pad) {
    int i, j;
    for (i = 0; i < lvnumplayers; i++) {
        if (players[i].campTimer > 4.0f) {
            for (j = 0; j < players[i].numRooms; j++) {
                if (players[i].rooms[j] == levelpads[pad].room) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/**
 * Test whether a room is drawn for any player.
 *
 * @behavior MUST search the room list of every player.
 * @param room Room number.
 * @return 1 when listed and 0 otherwise.
 */
int enemyRoomDrawn(int room) {
    int i, j;
    for (i = 0; i < lvnumplayers; i++) {
        for (j = 0; j < players[i].numRooms; j++) {
            if (players[i].rooms[j] == room) {
                return 1;
            }
        }
    }
    return 0;
}

/**
 * Find the drop point on a pad.
 *
 * @behavior MUST search the drop table.
 * @param pad Pad number.
 * @return The table entry, or null when there is none.
 */
EnemySpawn *enemyGetPadProp(int pad) {
    int i;
    for (i = 0; i < numPickupDrops; i++) {
        if (dropspawn[i].navPad == pad) {
            return &dropspawn[i];
        }
    }
    return 0;
}

/**
 * Switch a story target to the other player when it is out of sight.
 *
 * @behavior In mode 7, or mode 6 on level 8, MUST return the other living player for an unseen
 *     character target and keep the target otherwise.
 * @param e Character with a target.
 * @return The target prop to use.
 */
int checkCoopTarget(Enemy *e) {
#ifdef VERSION_US_1_1
    EnemyChr *c = CHR(e);
#else
    EnemyChr *c = CHR(e);
#endif
    if ((curgameparms[18] == 7 || (curgameparms[18] == 6 && lvlevelnum == 8)) &&
        c->target && ((Prop *)c->target)->type == 8 && !c->targetVisible
#ifndef VERSION_US_1_1
        && (c->stateFlags & 0x4000)
#endif
    ) {
        if (CHR(((Enemy *)c->target))->chrnum == 0) {
            if (chrinfo[1].animFlags != 32) {
                register int target __asm__("$2") = (int)players[1].prop;
#ifndef VERSION_US_1_1
                c->stateFlags &= ~0x4000;
#endif
                return target;
            }
        } else if (chrinfo[0].animFlags != 32) {
            register int target __asm__("$2") = (int)players[0].prop;
#ifndef VERSION_US_1_1
            c->stateFlags &= ~0x4000;
#endif
            return target;
        }
    }
    return c->target;
}

/*
 * Zero filled state of this unit, in memory order. It stands after the functions so that the code is
 * compiled against the plain declarations of the headers.
 */

/* Attack wave and sniper state of the current level. */
int totalmaxactive __attribute__((section(".sbss"))) = 0;
int numExplosions __attribute__((section(".sbss"))) = 0;
int numphases __attribute__((section(".sbss"))) = 0;
int curattack __attribute__((section(".sbss"))) = 0;
int attackloopnum __attribute__((section(".sbss"))) = 0;
int attackchrnum __attribute__((section(".sbss"))) = 0;
float phasedelay __attribute__((section(".sbss"))) = 0.0f;
float phasetimer __attribute__((section(".sbss"))) = 0.0f;
float attackchrdelay __attribute__((section(".sbss"))) = 0.0f;
float sniperinterval __attribute__((section(".sbss"))) = 0.0f;
int snipertarget __attribute__((section(".sbss"))) = 0;
int curphase __attribute__((section(".sbss"))) = 0;
int curphasehud __attribute__((section(".sbss"))) = 0;
int maxchrs __attribute__((section(".sbss"))) = 0;
int phase __attribute__((section(".sbss"))) = 0;
int snipergrp __attribute__((section(".sbss"))) = 0;

/* Trigger pads found by the last scan. */
int triggerpads[208] __attribute__((section(".bss"))) = {0};
