#ifndef STATS_LAYOUT_H
#define STATS_LAYOUT_H

typedef struct {
    unsigned char pad0[72];
    int gametype;
    int pad4c;
    int flags;
} StatsGameParms;

typedef struct {
    int unk00[16];
    int unk40[34];
    float unkc8[33];
    float unk14c;
    int unk150;
    int unk154;
    int unk158;
    unsigned char unk15c[48];
} StatsLifeStats;

typedef struct { int pad[6]; int team; char rest[4596]; } StatsChrInfo;

extern StatsChrInfo *chrinfo;

#endif
