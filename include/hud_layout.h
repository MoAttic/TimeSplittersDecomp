#ifndef HUD_LAYOUT_H
#define HUD_LAYOUT_H

#include "types.h"

typedef struct {
    u8 hdr[256];
    float health;
    int flash, lastPain;
    int painTimer;
    int flashTimer;
    int scoretime;
    int scoreval;
    char msg[63];
    u8 msgend;
    int msgtimer;
} HudParms;

typedef struct {
    int id;
    int hdr[34];
    float pos[3];
    int pad98[31];
    float heading;
    int pad118[4];
    int deathState;
} HudPlayer;

typedef struct {
    int hdr[3];
    int h;
} HudFont;

typedef struct {
    u16 w;
    u16 h;
    int pad[9];
} HudTexInfo;

typedef struct {
    int pad0[88];
    void *data;
} HudProp;

typedef struct {
    int pad0[4];
    int team;
} HudBagData;

typedef struct {
    int pad0[121];
    HudProp *bagprop;
} HudPlayerData;

typedef struct {
    int hdr[96];
    HudProp *prop;
} HudPlayerFull;

typedef struct {
    int pad0[5];
    int tex;
} HudTexName;

typedef struct { int pad[4], ammo, capacity, rest[94]; } HudGun;

typedef struct { int flags, id, type, pad[9]; } HudItem;

typedef struct { int pad[4]; HudItem *items; int count; } HudSetup;

typedef struct {
    int pad0[5];
    u32 col;
    int pad18[56];
    int score;
} HudLSData;

typedef struct {
    int pad[4];
    u32 flags;
    int pad14[7];
    float pos[3];
} RadarProp;

typedef struct {
    int pad[5];
    u32 colour;
    u8 pad18[2692];
    int active;
    u8 padAA0[300];
    RadarProp *prop;
    u8 padBD0[1600];
} RadarChr;

typedef struct { RadarProp *prop; int pad[4]; } HudEscort;

extern HudEscort escort;

#endif
