#ifndef BOSS_LAYOUT_H
#define BOSS_LAYOUT_H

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

#endif
