#ifndef ENEMY_LAYOUT_H
#define ENEMY_LAYOUT_H

#include "types.h"

typedef struct {
    unsigned char pad0[16];
    int team;
} EnemyDropData;

typedef struct {
    unsigned char pad0[352];
    EnemyDropData *data;
} EnemyDropProp;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
} EnemyProp;

typedef struct {
    unsigned char pad0[44];
    int count;
} EnemyGroup;

typedef struct {
    int idx;
    short type;
    short pad6;
    int species;
    unsigned char padc[12];
    int team;
    unsigned char pad1c[332 - 28];
    EnemyProp *left;
    unsigned char gap150[440 - 336];
    EnemyProp *right;
    unsigned char gap1bc[484 - 444];
    int dropTarget;
    unsigned char pad1e8[620 - 488];
    int slotAmmo[15];
    int curpad;
    int nextpad;
    unsigned char pad2b0[1000];
    int padStepsLeft;
    unsigned char pad69c[1000];
    int padRetries;
    unsigned char pada88[8];
    unsigned int stateFlags;
    int animFlags;
    int previousAnimFlags;
    int behavior;
    int prevBehavior;
    int queuedBehavior;
    int stateId, stateTime;
    char stateName[52];
    int target;
    unsigned char padaec[100];
    int reservedb4c;
    unsigned char padb50[12];
    int reservedb5c;
    unsigned char padb60[60];
    float facing;
    unsigned char padb9c[44];
    EnemyProp *prop;
    unsigned char padbd0[8];
    EnemyGroup *group;
    unsigned char padbdc[4544 - 3036];
    char *mines[20];
} EnemyChr;

typedef struct {
    unsigned char pad0[88];
    void *rig;
} EnemyInstance;

typedef struct {
    unsigned char pad0[140];
    float pos[3];
    unsigned char pad98[384 - 152];
    int prop;
    unsigned char pad184[868 - 388];
    float camp[3];
    float camptimer;
    unsigned char pad374[24];
    int numrooms;
    int rooms[227];
} EnemyPlayer;

typedef struct {
    unsigned char pad0[10];
    short hall;
    float pos[3];
    float heading;
} EnemyPad;

typedef struct {
    int reserved0;
    int type;
    unsigned char pad8[8];
    unsigned int flags10;
    unsigned char pad14[28];
    float pos[3];
    unsigned char pad3c[20];
    float yawMin;
    unsigned char pad54[352 - 84];
    EnemyChr *chr;
    unsigned char pad164[4516 - 356];
    int *spawnfx;
} Enemy;

typedef struct {
    int create, id, combo, flags, trigger, paddata, limits, total;
    float delay;
    int active, count, alive;
    float timer;
} SpawnPoint;

typedef struct { int info[5], path; } PatrolInfo;

typedef struct { int *pads; int padCount; } PatrolPath;

typedef struct {
    int pad[10];
    PatrolInfo *chars;
    int charCount;
    PatrolPath *paths;
    int pad34;
    void (**handlers)(void);
    int handlerCount;
    SpawnPoint *points;
    int count;
} SpawnSetup;

typedef struct {
    int navPad;
    int prop;
} EnemyBase;

/* Type name unconfirmed. Each entry holds a pad number and the prop placed on it (see lvLevelSetup). */
typedef struct {
    int navPad;
    void *prop;
} EnemySpawn;

typedef struct { unsigned char pad[4524]; int enabled; } ResetChr;

typedef struct { int pad0[2]; int numchars; unsigned char pad0c[9]; unsigned char chrs[51]; int gametype; } EpGameParms;

typedef struct { float x, y, z; } EnemyVec;

typedef struct {
    char pad[1764];
    float *matrix;
} LinePlayer;

typedef struct {
    int pad0[4];
    int slot;
    int pad14;
    int maxammo;
    int flags;
    unsigned char pad20[28];
    int interval;
    unsigned char pad40[336];
} DieGun;

typedef struct {
    int from;
    int to;
    int route[250];
    int numroute;
    int hallroute[250];
    int numhall;
} NavRoute;

typedef struct {
    int flags;
    int from;
    int to;
    int a;
    int b;
} NLink;

/* A pad seen with the short at 8, the hall that the route code compares. */
typedef struct { unsigned char p0[8]; short hall; unsigned char pa[18]; } NPad;

typedef struct {
    unsigned char pad[49];
    unsigned char difficulty[21];
} ReactParms;

typedef struct {
    float nearDist, farDist;
    int rate;
} AttackRange;

typedef struct {
    unsigned char pad0[8];
    int type;
    unsigned char padc[340];
    EnemyChr *data;
} EnemyTarget;

typedef struct {
    unsigned char pad0[8];
    Enemy *slot[5];
} PadExtra;

typedef struct {
    unsigned short qwc;
    unsigned char pad, id;
    void *addr;
    int spare[2];
} LineTag;

typedef struct {
    int count, group, base;
    float spacing, delay;
} StandAttack;

typedef struct {
    float delay;
    int loops;
    StandAttack attacks[10];
    int count;
    float time;
} StandPhase;

typedef struct { int group; float min, max; } StandSnipers;

typedef struct { int padnum, unused, type, flags, item; } StandNPC;

#endif
