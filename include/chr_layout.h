#ifndef CHR_LAYOUT_H
#define CHR_LAYOUT_H

#include "types.h"

typedef struct CnChr CnChr;

typedef struct {
    short bodyId;
    short name;
#ifdef VERSION_US_1_1
    char *text;
#endif
    int sounds;
    int model;
    int model2;
    u8 pad[24];
    float scale;
} ChrDef;

typedef struct {
    unsigned char pad0[24];
    int team;
    int reserved1c;
    short losses[2296];
} ChrLossEntry;

typedef struct {
    unsigned char pad0[16];
    int homeTeam;
} ChrFlag;

typedef struct {
    unsigned char pad0[352];
    ChrLossEntry *chr;
} ChrTeamProp;

typedef struct {
    unsigned char pad0[352];
    ChrFlag *flag;
} ChrFlagProp;

typedef struct {
    unsigned char pad0[108];
    int owner;
} ChrMine;

typedef struct {
    unsigned char pad0[8];
    int mode;
    unsigned char padc[260 - 12];
    int combo;
    int clearTimer;
    int lefttype;
    unsigned char pad110[332 - 272];
    void *leftprop;
    unsigned char pad150[376 - 336];
    int righttype;
    unsigned char pad17c[440 - 380];
    void *rightprop;
    unsigned char pad1bc[484 - 444];
    void *bagprop;
    int clip[33];
    unsigned char pad26c[2704 - 620];
    unsigned int flags;
    unsigned char pada94[3020 - 2708];
    void *prop;
    unsigned char padbd0[4544 - 3024];
    ChrMine *mines[20];
} ChrGunClear;

typedef struct {
    u8 pad0[16];
    float *now;
    float *prev;
} FloorMotion;

typedef struct {
    int kind, id;
    u8 pad8[40];
    float pos[3];
    u8 pad3c[16];
    float yaw;
    u8 pad50[32];
    float prev[3];
    int reserved7c;
    float prevYaw;
    u8 pad84[352 - 132];
    FloorMotion *motion;
    u8 pad164[480 - 356];
    int *stamp;
} MovingFloor;

typedef struct {
    u8 pad0[4508];
    int stamp;
    MovingFloor *floor;
    u8 pad11a4[108];
} FloorChr;

typedef struct {
    int *strips;
    float *verts;
    int pad8[2];
    unsigned char *flags;
} BbSub;

typedef struct {
    signed char type;
    signed char mtxidx;
    signed char parent;
    signed char child;
    unsigned char pad4[4];
    void *geom;
    unsigned char padc[8];
    BbSub sub;
    unsigned char pad28[40];
} BbPart;

typedef struct {
    int *strips;
    float *verts;
    int pad8[2];
    unsigned char *flags;
} FpSub;

typedef struct {
    signed char type;
    signed char mtxidx;
    signed char parent;
    signed char child;
    unsigned char pad4[4];
    void *geom;
    unsigned char padc[8];
    FpSub sub;
    unsigned char pad28[40];
} FpPart;

typedef struct {
    int numparts;
} FpModel;

typedef struct {
    FpModel *model;
    float (*mtx)[16];
} FpOb;

typedef struct {
    signed char bone, kind;
    short pad;
    float radiusSq, a[3], b[3];
} ChrHitShape;

typedef struct {
    int pad[755];
    struct {
        int pad[8];
        FpOb *ob;
    } *prop;
    int reserved[3];
    float min[3], max[3];
    ChrHitShape parts[0];
} ChrBounds;

typedef struct {
    int *count;
    float (*bones)[16];
} ChrHitOb;

typedef struct {
    int pad[8];
    ChrHitOb *ob;
    int more[3];
    float pos[3], unused[4], yaw;
    int rest[68];
    struct {
        int pad[759];
        float min[3], max[3];
        ChrHitShape parts[0];
    } *chr;
} ChrHitProp;

typedef struct {
    unsigned char pad0[292];
    unsigned short flags;
} CnObj;

typedef struct {
    unsigned char pad0[12];
    float x;
    float y;
    float z;
    float angle;
} CnPad;

typedef struct {
    unsigned char pad0[16];
    int type;
    unsigned char pad14[12];
    CnObj *obj;
    unsigned char pad24[40];
    float reserved4c;
    float lastTime;
    unsigned char pad54[268];
    CnChr *chr;
} CnProp;

struct CnChr {
    int chrnum;
    short type;
    short head;
    int mode;
    int padc;
    char *name;
    int colour;
    int team;
    int pad1c;
    unsigned char state[216];
    int reservedf8;
    unsigned char padfc[80];
    int reserved14c;
    unsigned char pad150[104];
    int reserved1b8;
    unsigned char pad1bc[40];
    int dropTarget;
    unsigned char pad1e8[2352];
    float scale;
    unsigned char padb1c[176];
    CnProp *prop;
    unsigned char padbd0[1600];
};

typedef struct {
    int pad[4];
    unsigned flags;
    int pad2[3];
    struct RespawnObject *obj;
    int pad3[3];
    float pos[3], pad4[5], angle, pad5[109], alpha;
} RespawnProp;

typedef struct {
    int idx;
    int pad4[4];
    unsigned int col;
    int team;
} ChrSelect;

typedef struct {
    int index;
    int flags;
    unsigned char pad8[20];
} SdPad;

typedef struct {
    unsigned char pad0[12];
    int mode;
} SdSkel;

typedef struct {
    unsigned char pad0[88];
    SdSkel *skel;
} SdModel;

typedef struct {
    unsigned char pad0[8];
    int mode;
    unsigned char padc[668];
    int curpad;
    unsigned char pad2ac[2024];
    int flags;
    unsigned char pada98[148];
    float f2860;
    unsigned char padb30[12];
    float f2876;
} SdChr;

typedef struct {
    unsigned char pad0[32];
    SdModel *model;
    unsigned char pad24[316];
    SdChr *chr;
    int animBusy;
} SdProp;

typedef struct {
    unsigned char pad0[24];
    int team;
    unsigned char pad1C[220];
    int score;
    unsigned char padFC[4372];
} ChrScoreEntry;

#endif
