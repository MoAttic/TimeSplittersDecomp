#ifndef FRONT_MPG_LAYOUT_H
#define FRONT_MPG_LAYOUT_H

#include "types.h"

typedef struct {
    void *tick;
    void *draw;
    u16 firstbox;
    u16 reservedA;
    int reservedC;
    int reserved10;
    int x;
    int y;
    int w;
    int h;
    int closing;
} PageDef40;

typedef struct {
    PageDef40 *def;
    u16 cur;
    u16 reserved6;
    void *boxes;
    int numboxes;
} PageInfo;

typedef struct {
    int activePlayer;
    PageInfo *pages;
    int reserved8;
    int flags;
    int joyhold;
    int numpages;
    int pad18[4];
    int pageState;
} FrontState;

typedef struct {
    u8 text[1024];
    int (*func)(int);
    int colour;
    int arg;
    int state;
} MsgBox;

typedef struct {
    int lastMode;
    int stateFlags;
    int playerFlags[4];
    int messageTimer;
    int gamemode;
    int story_lvl;
    int arcadeIdx;
    int arcadeLevel;
    int challenge;
    int selectedMode;
    int demotimer;
    int modeCount;
    u8 allowedteams[4];
} MpgState;

typedef struct {
    u8 pad0[4];
    s16 id;
    u8 pad6[2966];
    float angle;
} CharData;

typedef struct {
    int pad[3];
    int mode;
} FrontAnimState;

typedef struct {
    int id;
    u8 pad4[84];
    FrontAnimState *state;
    int *parts;
    int anim;
    float frame;
    u8 pad68[24];
    float offset[3];
    float speed;
    u8 pad90[148];
    u16 bits;
} FrontAnimOb;

typedef struct {
    u8 pad0[12];
    int owner;
    u32 flags;
    u8 pad14[12];
    FrontAnimOb *ob;
    u8 pad24[12];
    float x, y, z;
    u8 pad3c[16];
    float heading;
    int spin;
    float angle;
    u8 pad58[256];
    int animTime;
    int unk15c;
    CharData *chr;
#ifdef VERSION_US_1_1
    u8 pad164[204];
#else
    u8 pad164[220];
#endif
    int player;
} CharProp;

typedef struct {
    int x;
    int w;
    int centerX;
    int padc[2];
    int y;
    int h;
    int centerY;
    int fullHeight;
    int pad24[13];
    int xwide, ywide;
} WindowInfo;

typedef struct {
    char pad0[8];
    int cur;
    int width;
} FontInfo;

typedef struct {
#ifdef VERSION_US_1_1
    char *title;
#else
    s16 title_idx;
    s16 pad2;
#endif
    int level, mode, flags;
    u8 pad10[32];
    int *chrs;
    u8 pad34[8];
#ifdef VERSION_US_1_1
    char *name;
#else
    s16 name_idx;
#endif
} ChallengeSetup;

typedef struct {
#ifdef VERSION_US_1_1
    char *name;
    char *longName;
    s16 *sounds;
    u8 pad[8];
#else
    s16 name_idx, long_idx;
    s16 *sounds;
    u8 pad[8];
#endif
    int gender;
    u8 tail[24];
} FrontMpgChrDef;

typedef struct {
    int value;
    u8 pad[20];
    char *units;
    u8 pad1c[12];
} GameVarUnits;

typedef struct {
    int players, localPlayers, bots, teamCount;
    u8 teams[5], chr[14], team[14], skill[14], pad3f;
    int level, challenge, mode, difficulty, flags, pad54;
    int time, kills, score;
    int pad64[3];
} GameParams;

typedef struct {
    u8 name[32];
    int prefs[24];
    u8 pad80[2936 - 128];
} MpgSignon;

typedef struct {
    int player;
    unsigned char pad4[148];
    float pos[3];
    unsigned char pada4[12];
    float forward[3];
    unsigned char padbc[1572];
    u32 *projection, *view, *combined;
} FrontStageCamera;

typedef struct {
    int header, selected, id;
    int pad[2];
    u8 data[1];
} SignonFile;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
    unsigned char pad14[12];
    FrontAnimOb *ob;
    unsigned char pad24[12];
    float pos[3];
#ifdef VERSION_US_1_1
    unsigned char pad3c[500];
#else
    unsigned char pad3c[516];
#endif
    int player;
} FrontStage;

typedef struct {
    int games, frames, kills, losses, killsWithoutDying, rapidKills, longestStreak;
    int shots, hits;
    float headshots, otherHits[3];
    int headsShotOff, headsPunchedOff, glassBroken;
    int gunUses[34];
    float gunTime[34];
    int splitters;
    int wins;
    float distance;
    signed char earned[48];
} LifeStats;

typedef struct {
    int value, min, max;
    int pad[4];
    int width;
    int tail[2];
} StatsOption;

#ifdef VERSION_US_1_1
typedef struct { int pad[3]; char *name; } GunCombo;
#else
typedef struct { s16 pad[3]; s16 name; } GunCombo;
#endif

extern GunCombo guncombos[];

#endif
