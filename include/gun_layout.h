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
    int shotTimer;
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
    int pendingCombo;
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
    int *gunIds;
    unsigned char padb0[260 - 176];
    int type;
    unsigned char pad108[484 - 264];
    int x484;
} GunHand;

typedef struct {
    unsigned char pad0[612];
    GunProp *prop;
    unsigned char pad268[756 - 616];
    int reserved2f4;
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

typedef struct {
#ifdef VERSION_US_1_1
    int rank;
    int left;
    int right;
    int reserved6;
#else
    short rank;
    short left;
    short right;
    short reserved6;
#endif
} ComboPair;

typedef struct {
    int max;
    int pad4;
} AmmoInfo;

typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
    void *ob;
    unsigned char pad24[12];
    float localPos[3], velocity[3];
    float rx, ry, pad50[2], rz;
    unsigned char pad5c[44];
    int meshMode, meshModeNext;
#ifdef VERSION_US_1_1
    unsigned char pad90[548 - 144];
#else
    unsigned char pad90[564 - 144];
#endif
    float pos[3];
} GcuProp;

typedef struct {
    unsigned char pad0[7];
    signed char count;
    unsigned char pad8[64];
    float *verts;
    unsigned char pad4c[4];
} FuseSeg;

typedef struct {
    unsigned char pad0[32];
    int **segs;
    unsigned char pad24[12];
    float pos[3];
    unsigned char pad3c[12];
    float rx;
    float ry;
    unsigned char pad50[8];
    float rz;
} FuseOb;

typedef struct {
    int state, timer, pad8;
    FuseOb *model;
    int pad10[9], mode, empty, pad3c[5];
    float recoil, pad54, speed;
    int pad5c[8], flag;
    float kick;
    int pad84;
    float angle;
    GcuProp *first, *second;
    int tick, delay, reserved9c, active, reserveda4;
    GunProp *prop;
    GunFlashChr *hand;
    int fired, player;
} ReloadState;

typedef struct { int pad[16]; FuseOb *prop; int pad44[4]; float a[3], b[3]; } HandCaseRec;

typedef struct { int pad[3]; FuseOb *prop; int pad10[3]; float a[3], b[3], pad34[4], offset[3]; int pad50[23]; HandCaseRec *hand; int padb0, player; } CaseFireState;

typedef struct { int pad[86]; int left, right; } GunCaseRec;

typedef struct {
    int pad[85], muzzle, pad158[4], sparks, pivot, pad170[4], part, tail[3];
} ShotGun;

typedef struct {
    int state;
    float timer;
    int pad;
    FuseOb *model;
    float pos[3], pad1c[6];
    int mode, empty;
    float distance, pad40, offset[3], recoil, pad54[2], shake[3], impulse[3], shakeTime, flash;
    int pad7c[8], sent, active, reserveda4;
    GcuProp *prop;
    GunFlashChr *hand;
    int fired, player, count;
    float duration;
} ShotState;

typedef struct { float xyz[3]; } ShotVector;

typedef struct {
    int pad[9], cost, altCost, pad2c[7];
    float recoil, pad4c, speed, pad54[6], kick;
    int pad70[6];
} FireMode;

typedef struct ChrShotProp ChrShotProp;

typedef struct {
    int index, pad, kind, padc[694];
    ChrShotProp *target;
    int padae8[4];
    float origin[3], padb04[4], miss, padb18[31], spread, padb98[2], aim[3];
} ChrShooter;

typedef struct {
    int *base;
    float (*parts)[16];
    int pad[21], *bones;
} ChrShotModel;

struct ChrShotProp {
    int pad[2], kind, room, flags, pad14[3];
    ChrShotModel *model;
    int pad24[3];
    float pos[3], pad3c[4], ry, pad50[68];
    ChrShooter *chr;
    int pad164[38];
    float center[3];
};

typedef struct {
    int index;
    unsigned char pad[3];
    signed char count;
    int rest[16];
    float (*points)[3];
    int end;
} RemoteSegment;

typedef struct {
    RemoteSegment *segment;
    float (*matrix)[16];
    unsigned char pad[284];
    unsigned short flags;
} RemoteModel;

typedef struct {
    int pad[57];
    float up[3], side[3];
    int more[144];
    int tracking;
    float target[3];
} RemotePlayer;

typedef struct { int pad[89]; RemotePlayer *player; } RemoteOwner;

typedef struct {
    int pad[24];
    RemoteOwner *owner;
    int unused, part;
    int more[4];
    float pulse[2], spare, active;
} RemoteState;

typedef struct {
    int pad, type, unused[6];
    RemoteModel *model;
    int more[3];
    float pos[3], spare[4], angle;
    int tail[68];
    RemoteState *state;
} RemoteProp;

typedef struct {
    int type;
    unsigned char pad4[68];
    float pos[3];
    unsigned char pad54[28];
} NtgShot;

typedef struct {
    unsigned char pad0[24];
    int part;
} NtgModel;

typedef struct {
    unsigned char pad0[4];
    unsigned char *mtx;
    unsigned char pad8[84];
    NtgModel *model;
} NtgOb;

typedef struct {
    int gun;
} NtgChr;

typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
    NtgOb *ob;
    unsigned char pad24[12];
    float pos[3];
    unsigned char pad3c[16];
    float ry;
    unsigned char pad50[272];
    NtgChr *chr;
} NtgProp;

typedef struct FireEffect {
    int type, pad[2];
    float color[3], pos[3], last[3], velocity[3], spin[3];
    float age, damage, force, tint[3];
    GcuProp *model;
    int room, source, player, trail[2], flags, timer, pad128[3];
    GcuProp *extra1, *extra2;
    int unused;
    float radius;
    int hitCount, more[11], trailEmitter, glowEmitter, shotCount, active;
    NtgProp *owner;
    int sourceHitId, sourceHitSlot, tail[6], targetSlot, lockState;
    float scale;
    int flag, id;
} FireEffect;

typedef struct {
    int pad[728], clock, type;
    float pos[3];
    int more[403];
    FireEffect *mines[20];
} FireActor;

typedef struct { int pad[4]; float pos[3]; int more[31]; int tick; } FireState;

typedef struct {
    unsigned char pad0[32];
    GunFlashOb *ob;
    unsigned char pad24[36];
    int animFrame;
    int animSpeed;
    unsigned char pad50[8];
    int animBlend;
} ResetGunSub;

typedef struct {
    int state;
    int animId;
    unsigned char pad8[4];
    ResetGunSub *sub;
    unsigned char pad10[44];
    int recoilTimer;
    int recoilStep;
    int swayX;
    int swayY;
    int swayZ;
    int swayVel;
    int shellA;
    int shellB;
    int kickTimer;
    int kickVel;
    int kickOffset;
    unsigned char pad68[12];
    int bobTimer;
    int bobPhase;
    int bobAmount;
    int reloadTimer;
    int reloadPhase;
    int aimTimer;
    int aimPhase;
    int idleTimer;
    int idleDelay;
    int reloadAnim;
    int fireReady;
    int reloadStage;
    int reloadDone;
    unsigned char pada8[16];
    int shellsLoaded;
    int ejectTimer;
} ResetGun;

typedef struct {
    unsigned char pad0[68];
    int shotTimer;
} ResetGunOwner;

typedef struct {
    int pad[3];
    FuseOb *model;
    int pad10[9], mode, empty;
    float shift, pad40, offset[3], recoil, angle, spin;
    float drift[3], velocity[3], weight, shake;
    int phase;
    float kick, returnAngle;
    int pad88[4], tick, fired, pada0, ejected, pada8[5];
    float rumble;
} PartsState;

typedef struct {
    int pad[17];
    float damp, speed, decay, pad50, spinDecay, strength, shakeDecay, pad60, weightDecay;
    float kickSpeed, kickLimit, kickDecay, returnSpeed, returnLimit, returnDecay, pad80, rumbleDecay;
} PartsMode;

typedef struct {
    int pad[13];
    PartsMode modes[2];
    int pad144[7], pivot[4], matrix[4], pad180, delay, stages, pad18c;
} PartsInfo;

typedef struct {
    unsigned char pad0[12];
    FuseOb *ob;
} FuseGun;

typedef struct {
    int index;
    unsigned char pad4[1768];
    float *mtx;
} FusePlayer;

typedef struct {
    int type;
    int clip[15];
    GcuProp *prop;
} GcuHand;

typedef struct {
    unsigned char pad0[24];
    int left;
    int right;
} GcuSub;

typedef struct {
    unsigned char pad0[92];
    GcuSub *sub;
} GcuObj;

typedef struct {
    unsigned char pad0[48];
    float pos[3];
} GcuPos;

typedef struct {
    unsigned char pad0[260];
    int combo;
    int pendingCombo;
    GcuHand left;
    unsigned char padl[108 - 68];
    GcuHand right;
    unsigned char padr[3020 - 376 - 68];
    GcuPos *prop;
} GcuChr;

typedef struct {
    unsigned char pad0[32];
    GcuObj *obj;
    unsigned char pad24[12];
    float x, y, z;
    unsigned char pad3c[352 - 60];
    GcuChr *chr;
} GcuOwner;

typedef struct {
    int state;
    int model;
    unsigned char pad8[392];
} GcuGun;

typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned int flags;
    unsigned char pad14[12];
    void *inst;
    unsigned char pad24[100];
    int meshMode;
    int meshModeNext;
} CpgOb;

typedef struct {
    int index;
    unsigned char pad4[16];
    unsigned int flags;
    unsigned char pad18[240];
    float fov;
    float fov1;
    float fov2;
    unsigned char pad114[108];
    GcuOwner *prop;
} CpgPlayer;

typedef struct {
    int obj;
    int model;
    unsigned char pad8[36];
    float fov1;
    float fov2;
} CpgInfo;

typedef struct {
    int index;
    unsigned char pad4[56];
    int next, prev;
    unsigned char pad44[296 - 68];
    int state;
    unsigned char pad12c[40];
    int speed;
    unsigned char pad158[36];
    float stride;
    GunProp *prop;
    int reserved184;
    float phase, sway, bob;
    float recoilPitch;
    ResetGun left, right;
} TickPlayer;

#endif
