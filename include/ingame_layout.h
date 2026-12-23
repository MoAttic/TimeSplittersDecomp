#ifndef INGAME_LAYOUT_H
#define INGAME_LAYOUT_H

#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 title;
    u16 pad6;
} MenuPage;

typedef struct {
    void (*tick)(MenuPage *);
    u8 pad4[4];
    u16 title;
    u16 padA;
} IgmItem;

typedef struct {
    u8 pad0[24];
    u16 *controls;
    int bindings[18];
    u8 pad64[296 - 100];
    int state;
    u8 pad1[1820 - 300];
} IgmPlayer;

typedef struct {
    u8 pad0[68];
    int challenge;
    int mode;
    int pad4c;
    u32 flags;
} IngameGameParms;

typedef struct GameVar {
    int value;
    int min;
    int max;
    int flags;
    void *display;
    void (*onChange)(struct GameVar *);
    u8 pad18[12];
    int step;
} GameVar;

typedef struct {
    int x0, x1, xc, width, halfWidth;
    int y0, y1, yc;
    u8 pad20[56];
    int scaleShift;
    int ywide;
} IgmWindow;

typedef struct {
    u8 pad0[12];
    int joyflags;
    int joyhold;
    int numpages;
    u8 pad18[16];
    int closing;
} IgmFront;

typedef struct {
    int pad[3];
    int height;
} IgmFont;

typedef struct {
    int label;
    int pad4;
    u16 title;
    u16 flags;
    GameVar *var;
    u16 dir[4];
    u8 pad18[8];
} ControlItem;

typedef struct {
    u16 count, height;
    u8 pad4[8];
    u8 cursor[4];
    ControlItem items[1];
} ControlList;

typedef struct {
    int id;
    int pad[3];
    const char *name;
    u32 colour;
    int team, unused;
    s16 scores[108];
    u8 padEnd[4624 - 248];
} RankChr;

typedef struct {
    u8 pad0[352];
    RankChr *chr;
} RankProp;

typedef struct {
    int count;
    u16 scale;
    u8 pad6[10];
} SetupMenu;

typedef struct {
#ifdef VERSION_US_1_1
    const char *title;
    u8 pad4[56];
    const char *description;
#else
    s16 title;
    u8 pad2[58];
    s16 description;
#endif
} IgmChallenge;

typedef struct {
    u8 pad[1400];
    struct { int valid, score; } results[0];
} IgmStats;

typedef struct {
    int solo[3];
    int coop[3];
    int pad[3];
} DscLevel;

typedef struct {
    u8 pad0[328];
    DscLevel levels[1];
} DscStats;

typedef struct {
    u8 pad0[520];
    float timer;
} EscortState;

typedef struct {
    EscortState *state;
    int pad4[4];
} EscortInfo;

typedef struct {
    u8 pad0[248];
    int kills;
} DlsChr;

typedef struct {
    u8 pad0[352];
    DlsChr *chr;
} DlsProp;

typedef struct {
    u8 pad0[384];
    DlsProp *prop;
} DlsPlayer;

#endif
