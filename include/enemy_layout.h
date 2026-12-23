#ifndef ENEMY_LAYOUT_H
#define ENEMY_LAYOUT_H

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
    int unk1e4;
    unsigned char pad1e8[620 - 488];
    int slotAmmo[15];
    int pad;
    int nextpad;
    unsigned char pad2b0[1000];
    int unk698;
    unsigned char pad69c[1000];
    int unka84;
    unsigned char pada88[8];
    unsigned int unka90;
    int animFlags;
    int previousAnimFlags;
    int unka9c;
    int unkaa0;
    int unkaa4;
    int stateId, stateTime;
    char stateName[52];
    int unkae4;
    unsigned char padaec[100];
    int unkb4c;
    unsigned char padb50[12];
    int unkb5c;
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
    int unk180;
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
    float unk18;
} EnemyPad;

typedef struct {
    int unk0;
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
    int create, id, combo, flags, trigger, pad, limits, total;
    float delay;
    int active, count, alive;
    float timer;
} SpawnPoint;

typedef struct { int info[5], path; } PatrolInfo;

typedef struct { int *pads; int unk4; } PatrolPath;

typedef struct {
    int pad[10];
    PatrolInfo *chars;
    int unk2c;
    PatrolPath *paths;
    int pad34;
    void (**handlers)(void);
    int handlerCount;
    SpawnPoint *points;
    int count;
} SpawnSetup;

#endif
