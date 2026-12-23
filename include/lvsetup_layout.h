#ifndef LVSETUP_LAYOUT_H
#define LVSETUP_LAYOUT_H

typedef struct {
    unsigned char pad00[72];
    int gametype;
    unsigned char pad4c[24];
    unsigned char teams[4];
} LvTsParms;

typedef struct {
    unsigned char pad0[16];
    void *props;
    int numprops;
    unsigned char pad18[8];
    void *extrefs;
    int numextrefs;
    unsigned char pad28[72];
} LvTileSetSetup;

typedef struct {
    int unknown;
    int count;
    int pad;
    struct {
        int id;
        int rest[6];
    } pads[0];
} TilePads;

typedef struct {
    int pad00;
    int pad04;
    int prop;
    int pickup;
    int ammo, pad14, quantity;
    unsigned char pad1c[372];
} LvGun;

typedef struct {
    int extref;
    unsigned char pad04[16];
    int group;
} LastStandSpawn;

typedef struct {
    unsigned char pad00[40];
    LastStandSpawn *spawns;
    int count;
} LastStandLevel;

typedef struct {
    unsigned char pad00[680];
    int curpad;
    unsigned char pad2ac[2032];
    int active;
    unsigned char padaa0[1904];
} LastStandCharacter;

typedef struct {
    unsigned int flags;
    int unused;
    int mask;
    int padnum;
} SpawnPad;

typedef struct {
    unsigned char pad0[32];
    SpawnPad *pads;
    int count;
} SpawnLevel;

typedef struct {
    unsigned char pad0[140];
    float pos[3];
    unsigned char pad98[36];
    float look[3];
    unsigned char padc8[1620];
} LvsetupPlayer;

typedef struct {
    int kind;
    int propid;
    float x;
    float y;
    float z;
    float angle;
    int extref;
    unsigned char pad1c[16];
    int padnum;
} LvsetupLvSetupProp;

typedef struct {
    int kind;
    int extref;
    int count;
    int padnum;
} LvSetupExtref;

typedef struct {
    unsigned char pad0[16];
    LvsetupLvSetupProp *props;
    int numprops;
    unsigned char pad18[8];
    LvSetupExtref *extrefs;
    int numextrefs;
} LvsetupLvSetup;

typedef struct {
    int type;
    float pos[3];
    int param;
} LvEffect;

typedef struct {
    unsigned int flags;
    int prop;
    unsigned char pad08[20];
} LvPreA;

typedef struct {
    unsigned int flags;
    int prop;
    int type;
    float height;
    int pad10, options, extref;
    float x, y, z, angle;
    int padnum;
} LvPreB;

typedef struct {
    int create;
    int prop;
    int volume, options;
} LvPreC;

typedef struct {
    unsigned int flags;
    int prop;
    int args[6];
} LvPreD;

typedef struct {
    int create;
    int prop;
    int flags, owner;
    float pos[3], yaw, origin[3], range, min, max, angle, velocity;
} LvPreE;

typedef struct {
    unsigned char pad00[8];
    LvPreA *a;
    int numa;
    LvPreB *b;
    int numb;
    LvPreC *c;
    int numc;
    unsigned char pad20[40];
    LvPreD *d;
    int numd;
    LvPreE *e;
    int nume;
    LvPreA *f;
    int numf;
    LvEffect *fx;
    int numfx, intensity, weather;
} LvPreSetup;

typedef struct {
    unsigned char pad00[100];
    unsigned char teams[4];
} LvPreParms;

typedef struct {
    int name;
    int group;
    int pad8;
    int prop;
} LvItemDef;
typedef struct {
#ifdef VERSION_US_1_1
    int pad00;
    int other;
    int gun;
    int pad0c;
#else
    short pad00, other, gun, pad06;
#endif
} LvGunCombo;
typedef struct {
    int extref;
    unsigned int flags;
    int pad8;
    float pos[3];
    int pad18;
} LvPad;

#endif
