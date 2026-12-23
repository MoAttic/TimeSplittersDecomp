#ifndef BOSS_LAYOUT_H
#define BOSS_LAYOUT_H


typedef unsigned int BossWord;
typedef struct {
    unsigned char pad0[128];
    unsigned int madr;
} DmaChan;

typedef struct {
    int pad[4], flags;
} BossProp;

typedef struct {
    int index, left, top, right, bottom;
    unsigned char pad14[364];
    BossProp *prop;
    unsigned char pad184[1372];
    BossWord *matrix;
    unsigned char pad6e4[56];
} BossPlayer;

typedef struct {
    unsigned short qwc;
    unsigned char pad, id;
    BossWord next, reserved[2];
} BossTag;

typedef struct {
    int busy;
    int frame;
    int count;
} BossDbInfo;

typedef struct {
    int players, local, bots, numteams;
    unsigned char teams[5], characters[28], values[15];
    int level, pad, mode, time, flags, pad2, limit, limit2, rest[4];
} BossParms;

#endif
