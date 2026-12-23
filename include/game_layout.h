#ifndef GAME_LAYOUT_H
#define GAME_LAYOUT_H

#include "types.h"

typedef struct {
    int players, local, bots, numteams;
    u8 teams[33], values[15];
    int levelnum;
    int challenge;
    int gametype;
    int difficulty;
    int flags;
    int timeWarned;
    int timeLimit;
    int teamScoreLimit;
    int scorelimit;
    u8 active[5], pad69[3];
    int total;
} GameGameParms;

typedef struct {
    int pad0;
    int id;
    u8 pad8[8];
} RankEntry;

typedef struct {
    int id;
    u8 pad4[16];
} LastStandInfo;

typedef struct {
    u8 pad0[16];
    char *name;
    u8 pad14[228];
    int alive;
    u8 padfc[232];
    int hasBag;
    u8 pad1e8[4136];
} ChrInfo;

typedef struct {
    u8 pad0[248];
    int state;
    u8 padfc[680 - 252];
    int destpad;
} EscortData;

typedef struct {
    u8 pad0[8];
    int mode;
    u8 padc[340];
    EscortData *data;
} EscortObject;

typedef struct {
    int flags;
    int propnum;
    int type;
    u8 padc[12];
    int extref;
    u8 pad1c[16];
    int kobagPos;
} LvSetupProp;

typedef struct {
    u8 pad0[16];
    LvSetupProp *props;
    int numprops;
} LvSetup;

typedef struct {
    int id;
    unsigned char pad04[12];
} RankChallengeChr;

typedef struct {
    unsigned char pad00[48];
    RankChallengeChr *characters;
} RankChallenge;

typedef struct {
    int plays;
    unsigned time;
    unsigned solo[3], coop[3];
    int arcadePlays;
} LevelStats;

typedef struct {
    int wins, score;
} ChallengeStats;

typedef struct {
    int chars[80];
    LevelStats levels[30];
    ChallengeStats challenges[27];
    int story[85];
    int completed;
    int pad[13];
    int arcade[99];
    int challenge[99];
} StatusStats;

typedef struct {
    int pad;
    short id;
} StatusChar;

typedef struct {
    u8 pad[352];
    StatusChar *chr;
} StatusProp;

typedef struct {
    u8 pad[296];
    int state;
    u8 gap[84];
    StatusProp *prop;
    u8 tail[1432];
} StatusPlayer;

typedef struct {
    int extref;
    int pad4[2];
    float pos[3];
    int pad18;
} BagPad;

typedef struct {
    u8 pad0[20];
    float height;
    u8 pad18[12];
    int padnum;
    u8 pad28[24];
    int dest;
    int state;
} BagData;

typedef struct {
    u8 pad0[16];
    int flags;
    u8 pad14[28];
    float pos[3];
    u8 pad3c[292];
    BagData *data;
} BagProp;

typedef struct {
    u8 pad0[252];
    int deadline;
} LsData;

typedef struct {
    u8 pad0[48];
    float pos[3];
    u8 pad3c[292];
    LsData *data;
} LsProp;

typedef struct {
    u8 pad0[296];
    int state;
    u8 pad12c[84];
    LsProp *prop;
    u8 pad184[1432];
} LsPlayer;

typedef struct {
    unsigned char pad00[12];
    unsigned int flags;
    int repeatTimer;
    int numPages;
} GameTickFront;

typedef struct {
    unsigned char bytes[1820];
} BagTagPlayer;

#endif
