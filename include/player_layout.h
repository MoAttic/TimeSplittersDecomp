#ifndef PLAYER_LAYOUT_H
#define PLAYER_LAYOUT_H

typedef struct {
    unsigned char pad0[48];
    int *chrs;
    int padextref;
    int startgun;
} PlayerChallengeSetup;

typedef struct {
    unsigned char pad0[260];
    int combo;
    unsigned char pad108[224];
    int combos[33];
} PlayerStartGunChr;

typedef struct {
    unsigned char pad0[352];
    PlayerStartGunChr *chr;
} PlayerStartGunProp;

typedef struct {
    unsigned char pad0[384];
    PlayerStartGunProp *prop;
} PlayerStartGun;

typedef struct {
    unsigned char pad0[116];
    int chr;
    unsigned char pad78[2936 - 120];
} PlayerSignon;

typedef struct { int pad[170], padnum, pad2[958]; void *fx; } StartChr;

typedef struct {
    int pad[12];
    float pos[3], pad2[4], angle, pad3[8], prev[3];
    int pad4[57];
    StartChr *chr;
} StartProp;

typedef struct {
    int index, pad[25];
    float radius, pad2[2], height, pad3[3], limit, pad4, pos[3], eye[3];
    float pad5[28], angle, pad6, pitch;
    int roll;
    float pad7[13], prev[3], prevEye[3], pad8[4];
    StartProp *prop;
    int pad9[102], room, pad10[6], respawnPending, pad11[14];
    float camera[3];
    int room2, room3, camRoomPrev, pad12[221], hitFlash, pad13[3], hitTimer, hitAngle;
    float minimum;
} StartPlayer;

typedef struct {
    int values[19];
} PscControls;

typedef struct {
    unsigned short preset;
    unsigned short flags;
    PscControls controls;
} PscConfig;

typedef struct {
    unsigned char pad0[24];
    PscConfig *cfg;
    PscControls controls;
} PscPlayer;

typedef struct {
    unsigned char pad0[292];
    int spawned;
    unsigned char pad128[340 - 296];
    int startPlaced;
    unsigned char pad158[820 - 344];
    void *scratch;
    unsigned char pad338[1820 - 824];
} PlayerPos;

typedef struct {
    int index;
    unsigned char pad4[20];
    PscConfig *prefs;
    unsigned char pad28[76];
    float height, minimum, eye, offset, rest, bob, phase, radius, speed;
    float origin[3], pos[3], up[3], dir[4][3];
    float pad224, axis[8], fov[4], turn[4];
    int mode;
    float drift[4], scale[3], delta[4];
    int state;
    float motion[6];
    unsigned char pad368[16];
    struct RestartProp *prop, *sky;
    int state392[4], right[4];
    unsigned char pad424[124];
    int clips[3];
    unsigned char pad560[40];
    int left[4];
    unsigned char pad616[124];
    int clips2[3];
    unsigned char pad752[40];
    int flags, room, reserved800;
    float view[4];
    int (*targets)[3];
    int moving;
    float sway[7];
    unsigned char pad856[28];
    float previous[3];
    int roomA, roomB, cam, camPrev;
    unsigned char pad912[848];
    float rotation[3];
    int reserved1772;
    float tilt[4];
    unsigned char tail[28];
} RestartPlayer;

typedef struct RestartProp {
    int pad[3], id;
    unsigned int flags;
    int pad20[3];
    void *ob;
    int pad36[3];
    float pos[3];
    int pad60[73];
    int *chr;
    RestartPlayer *player;
    int pad360[40];
    float scale;
    int pad524[3];
    struct RestartProp *marker;
} RestartProp;

typedef struct {
#ifdef VERSION_US_1_1
    int pad[6];
#else
    int pad[5];
#endif
    float height, minimum, eye, radius, speed;
    int pad40;
} RestartDef;

typedef struct {
    unsigned char pad0[260];
    int combo;
    unsigned char pad108[8];
    int leftclip[15];
    unsigned char pad140[48];
    int rightclip[15];
} PlayerClearChr;

typedef struct {
    unsigned char pad0[352];
    PlayerClearChr *chr;
} PlayerClearProp;

typedef struct {
    unsigned char pad0[384];
    PlayerClearProp *prop;
    unsigned char pad184[20];
    int leftstate;
    unsigned char pad19c[8];
    void *leftgun;
    unsigned char pad1a8[124];
    void *leftsub1;
    void *leftsub2;
    unsigned char pad22c[44];
    int rightstate;
    unsigned char pad25c[8];
    void *rightgun;
    unsigned char pad268[124];
    void *rightsub1;
    void *rightsub2;
} PlayerClear;

typedef struct {
#ifdef VERSION_US_1_1
    unsigned char pad0[32];
#else
    unsigned char pad0[28];
#endif
    float eyeheight;
#ifdef VERSION_US_1_1
    unsigned char pad24[12];
#else
    unsigned char pad20[12];
#endif
} PrChrDef;

typedef struct {
    unsigned char pad0[104];
    float pos1[3];
    float pos2[3];
    float vel[3];
} PrOb;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
    unsigned char pad14[12];
    PrOb *ob;
    unsigned char pad24[16];
    float y;
} PrProp;

typedef struct {
    unsigned char pad0[4];
    short def;
    unsigned char pad6[2894];
    float reservedb54;
} PrChr;

typedef struct {
    int visible;
    unsigned char pad4[8];
} PrTarget;

typedef struct {
    int index;
    unsigned char pad4[16];
    int flags;
    unsigned char pad18[88];
    float eyeheight;
    unsigned char pad74[12];
    float bob;
    unsigned char pad84[8];
    float pos[3];
    unsigned char pad98[108];
    float fov0;
    float fov1;
    float fov2;
    float fov3;
    unsigned char pad114[20];
    int deathState;
    unsigned char pad12c[84];
    PrProp *prop;
    unsigned char pad184[416];
    float lookDelta[4];
    PrTarget *targets;
    unsigned char pad338[56];
    float spinAngle;
    float lastPos[3];
    unsigned char pad380[880];
    float reserved6f0[2];
} PrPlayer;

typedef struct {
    unsigned char pad0[268];
    int reserved10c;
    int hitFlash;
    unsigned char pad114[76];
} PrHud;

typedef struct PlayerDieProp PlayerDieProp;

typedef struct {
    int index;
    unsigned char pad4[12];
    const char *name;
    unsigned char pad14[236];
    PlayerDieProp *killer;
    unsigned char pad104[2708 - 260];
    int deathFlags;
    unsigned char pada98[4520 - 2712];
    void *spawnfx;
} PlayerDieChr;

struct PlayerDieProp {
    unsigned char pad0[8];
    int type;
    unsigned char padc[20];
    void *object;
    unsigned char pad24[316];
    PlayerDieChr *chr;
};

typedef struct {
    int index;
    unsigned char pad4[16];
    int flags;
    unsigned char pad18[272];
    int deathState;
    unsigned char pad12c[84];
    PlayerDieProp *prop;
} PlayerDie;

typedef struct {
    char message[256];
    unsigned char pad100[16];
    int messageTimer;
    unsigned char pad114[76];
} PlayerHud;

typedef struct {
    unsigned char pad0[20];
    int jointIndex;
} AaModel;

typedef struct {
    unsigned char pad0[4];
    float (*mtx)[16];
    unsigned char pad8[84];
    AaModel *model;
} AaObj;

typedef struct {
    unsigned char pad0[24];
    int team;
} AaPChr;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
    unsigned char pad14[12];
    AaObj *obj;
    unsigned char pad24[12];
    float x;
    float y;
    float z;
    unsigned char pad3c[16];
    float angle;
    unsigned char pad50[272];
    AaPChr *chr;
} AaProp;

typedef struct {
    int visible;
    float score;
    float weight;
} AaTarget;

typedef struct {
    unsigned char pad0[152];
    float pos[3];
    unsigned char pada4[24];
    float aim[3];
    unsigned char padc8[184];
    AaProp *prop;
    unsigned char pad184[408];
    int room;
    unsigned char pad320[20];
    AaTarget *targets;
    unsigned char pad338[996];
} AaPlayer;

typedef struct {
    unsigned char pad0[24];
    int team;
    unsigned char pad1c[2676];
    int flags;
    unsigned char pada94[8];
    int behavior;
    unsigned char padaa0[56];
    int target;
    unsigned char padadc[240];
    AaProp *prop;
    unsigned char padbd0[1600];
} AaChr;

typedef struct {
    unsigned char pad0[8];
    int kind;
} AaHit;

typedef struct {
    unsigned char pad0[296];
    int state;
} AaCur;

typedef struct {
    unsigned char pad[2708];
    int flags, unknown, state;
    unsigned char pad2720[300];
    AaProp *prop;
    unsigned char pad3024[1600];
} ViewChr;

typedef struct {
    unsigned char pad[256];
    AaProp *focus;
} ViewActor;

typedef struct {
    int index;
    unsigned char pad4[100];
    float height, minimum, eye, offset, pad120, bob;
    unsigned char pad128[12];
    float origin[3], pos[3], pad164[6], aim[3];
    unsigned char pad200[184];
    AaProp *prop;
    unsigned char pad388[408];
    int room;
    unsigned char pad800[992];
    int timer;
#ifdef VERSION_US_1_1
    float goal[3], dir[3];
#else
    float dir[3];
    int scanning;
    AaProp *best;
    float dot;
#endif
} ViewPlayer;

typedef struct {
    unsigned char pad0[80];
    float x;
    float y;
    unsigned char pad58[344 - 88];
    int animslot;
} TestProp;

typedef struct {
    int playernum;
    unsigned char pad4[32];
    int but1;
    int but2;
    unsigned char pad2c[276 - 44];
    float val;
    unsigned char pad118[384 - 280];
    TestProp *prop;
} TestPlayer;

typedef struct {
    int pad[740];
    float weight, padb94;
    int turning;
    float yaw, padba0[382], floor;
} ChrMotion;

typedef struct {
    int pad[8], *model, pad24[10];
    float heading, body, direction, pad58[66];
    ChrMotion *chr;
} PropMotion;

typedef struct {
    int pad[5], flags, pad18[30];
    float height, pad94[19], offset, pade4[12], yaw;
    int pad118[4], state, pad12c[21];
    PropMotion *prop;
} AnimPlayer;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
} DbgChr;

typedef struct {
    unsigned char pad0[140];
    float x;
    float y;
    float z;
    unsigned char pad98[384 - 152];
    DbgChr *chr;
    unsigned char pad184[796 - 388];
    int room;
    unsigned char pad320[1960 - 800];
    float tx;
    float ty;
    float tz;
    unsigned char pad7ac[2204 - 1972];
    int target;
} DbgPlayer;

typedef struct {
    int index;
    int x1;
    int y1;
    int x2;
    int y2;
} PlayerWin;

typedef struct { int flags, pad[2], index; } StartRef;

typedef struct { int pad[8]; StartRef *refs; int count; } StartLevel;

typedef struct { int pad[3]; float pos[3], angle; } StartPad;

typedef char sizeCheck[sizeof(RestartPlayer)==1820 ? 1 : -1];

typedef struct { unsigned char header[21], chr[14], teams[4], more[33]; int mode, field, flags; } RestartParms;

typedef struct { int pad[67]; int a,b; int tail[19]; } RestartHud;

#endif
