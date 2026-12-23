#ifndef STATS_LAYOUT_H
#define STATS_LAYOUT_H

typedef struct {
    unsigned char pad0[72];
    int gametype;
    int pad4c;
    int flags;
} StatsGameParms;

typedef struct {
    int totals[16];
    int gunUses[34];
    float gunTimes[33];
    float gunTimeLast;
    int splitters;
    int wins;
    int distance;
    unsigned char earned[48];
} StatsLifeStats;

typedef struct { int pad[6]; int team; char rest[4596]; } StatsChrInfo;

extern StatsChrInfo *chrinfo;

#endif
