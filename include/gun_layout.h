#ifndef GUN_LAYOUT_H
#define GUN_LAYOUT_H

typedef struct {
    unsigned char pad0[292];
    unsigned short flags;
} GunFlashOb;

typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
} GunFlashInfo;

typedef struct {
    int type;
    int clip[15];
    GunFlashInfo *info;
    int unk44;
    float muzzle[3];
    unsigned char pad54[24];
} GunFlashChr;

typedef struct {
    unsigned char pad0[24];
    int *prefs;
} GunSwitchPlayer;

typedef struct {
    unsigned char pad0[356];
    GunSwitchPlayer *player;
} GunSwitchProp;

typedef struct {
    unsigned char pad0[260];
    int combo;
    int unk108;
    GunFlashChr left;
    GunFlashChr right;
    int flags;
    int inventory[33];
    int ammo[34];
    unsigned char pad2f4[3020 - 756];
    GunSwitchProp *prop;
    unsigned char padbd0[4544 - 3024];
    int mines[20];
} GunChr;

typedef struct {
    unsigned char pad0[268];
    float fov1;
    float fov2;
} GunZoomPlayer;

typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
    unsigned char pad24[352 - 36];
    GunChr *chr;
} GunProp;

typedef struct {
    int chr;
    unsigned char pad4[168];
    int *unkac;
    unsigned char padb0[260 - 176];
    int type;
    unsigned char pad108[484 - 264];
    int x484;
} GunHand;

typedef struct {
    unsigned char pad0[612];
    GunProp *prop;
    unsigned char pad268[756 - 616];
    int unk2f4;
    unsigned char pad2f8[1820 - 760];
} GunPlayer;

typedef struct {
    int index;
    unsigned char pad4[16];
    int viewFlags;
    unsigned char pad18[236];
    float viewFov;
    unsigned char pad108[120];
    GunProp *prop;
    unsigned char pad184[20];
    char leftView[192];
    char rightView[192];
} GunCurrentPlayer;

typedef struct {
    unsigned char pad0[3020];
    void *gun;
    unsigned char padbd0[4624 - 3024];
} GunChrEntry;

typedef struct {
    unsigned char pad0[44];
    int shot;
    int alternateShot;
    int echo;
    unsigned char pad38[80];
} GunHandInfo;

typedef struct {
    int object, model;
    unsigned char pad8[44];
    GunHandInfo left;
    GunHandInfo right;
    unsigned char pad144[76];
} GunSoundInfo;

typedef struct {
    int type, pad[6];
    float speed, spread;
    int pad24[5];
    float offset, scale, pad40[2], recoil, pad4c[5], shake, pad64[7], duration;
} ShotMode;

typedef struct {
    int pad[2], delay[2], more[3];
    float speed, spread;
    int rest[25];
} RemoteMode;

typedef struct {
    int type, pad[3];
    float radius, damage, force;
    int rest[27];
} EffectMode;

typedef union {
    ShotMode shot;
    RemoteMode remote;
    EffectMode effect;
} GunMode;

typedef struct {
    unsigned char pad0[16];
    int ammotype;
    int clipsize;
    unsigned char pad18[20];
    float fov1;
    float fov2;
    GunMode modes[2];
    unsigned char pad144[64];
    int shotDelay, flag;
    int delay;
} GunInfo;

#endif
