#ifndef PROP_LAYOUT_H
#define PROP_LAYOUT_H

#include "texbuf.h"

#include "dmatag.h"

#include "types.h"

typedef struct {
    void *fn;
    void (*damage)(void);
    void *data;
} PropHandler;

typedef struct {
    int type;
    void *ob;
    char *name;
    int obnum;
    int relocState[2];
    int flags;
} PropDef;

typedef struct {
    int index;
    int movement;
    float origin[3];
    int locked;
    int open;
    int direction;
    float progress;
    float travel;
} DoorData;

typedef struct {
    unsigned char pad[12];
    int damageState;
} DestructibleData;

typedef struct {
    unsigned char pad[16];
    unsigned int flags;
} GunData;

typedef struct {
    unsigned char pad0[12];
    int count;
    int start;
    int marker;
} PropGeometryRecord;

typedef struct {
    unsigned char pad0[7];
    signed char kind;
    const PropGeometryRecord *positions;
    const PropGeometryRecord *attributes;
    unsigned char pad10[52];
    unsigned short partFlags;
    unsigned char pad46[2];
    int offset;
    unsigned char pad4c[4];
} PropPart;

typedef struct {
    int numparts;
    int mtxCount;
    int lightCount;
} PropObModel;

typedef struct {
    unsigned char pad0[16];
    unsigned int flags;
} PropObDefinition;

typedef struct {
    PropObModel *model;
    void *mtx;
    unsigned char pad8[16];
    float lightData[2];
    unsigned char pad20[212];
    PropObDefinition *definition;
    void *overridePtrs;
    unsigned char padf8[40];
    unsigned short flags;
} ObInstance;

typedef struct {
    int number;
    unsigned char pad4[8];
    int room;
} PropChr;

typedef struct Prop {
    int extref;
    int id;
    int type;
    int room;
    unsigned int flags10;
    unsigned int previousFlags;
    int extraFlags;
    unsigned int flags;
    ObInstance *ob;
    float basePos[3];
    float pos[3];
    float fpos[3];
    float pitch;
    float yaw;
    float yawMin, yawMax;
    float rollOffset;
    float rollAngle;
    float roll;
    float rollAxis[3];
    float previousPos[3];
    float previousPitch;
    float previousYaw;
    float previousRollOffset;
    int previousMode;
    int mode;
    int rooms[10];
    int numRooms;
    struct Prop *attached;
    int attachUnk1;
    int attachUnk2;
    unsigned char padc8[44];
    PropChr *chr;
    unsigned char padf8[88];
    int parentIndex, childIndex, timer, previousTimer;
    DoorData *door;
    int handlerFlags;
    PropHandler handlers[10];
    int floorList;
    int *wallList;
    int fading;
    int fadeFrames;
    unsigned char pad1f0[12];
    float boundsCenter[3];
    float scale;
    float boundsHalfHeight;
    float boundsHalfWidth;
    float health;
    GunData *gunData;
    unsigned int colour;
    short partIndex, textureIndex;
#ifndef VERSION_US_1_1
    unsigned int previousColour;
    unsigned char pad228[24];
#else
    unsigned char pad224[12];
#endif
    int poolIndex;
    unsigned char poolPadding[12];
} Prop;

typedef struct {
    unsigned char pad[112];
} PropHead;

typedef struct {
    unsigned char pad0[16];
    int team;
    unsigned char pad14[48];
    int state;
} BagState;

typedef struct {
    unsigned char pad0[352];
    BagState *data;
} BagHolder;

typedef struct {
    int number;
    unsigned char pad4[20];
    int team;
    unsigned char pad1c[484 - 28];
    int dropTarget;
    unsigned char pad1e8[2708 - 488];
    int flags;
} BagChr;

typedef struct {
    unsigned char pad[20];
    int texnum;
} PickupPreloadTexture;

typedef struct {
    int joynum;
    unsigned char pad4[32];
    int actionButton;
    unsigned char pad28[100];
    float position[3];
    float origin[3];
    unsigned char pada4[220];
    Prop *prop;
    unsigned char pad184[1376];
    int updateLights;
    unsigned char pad6e8[52];
} AimPlayer;

typedef struct {
    unsigned short type;
    unsigned char pad2[2];
    float v[8];
} PropWallData;

typedef struct {
    unsigned char pad0[88];
    int *anims;
    void *partTypes;
    int animNumber;
    unsigned char pad64[40];
    float animFrame;
} PropObAnim;

typedef struct {
    unsigned char pad0[8];
    int state;
    unsigned char padc[2696];
    int flags2708;
    unsigned char pad2712[4];
    int flags2716;
    unsigned char pad2720[256];
    float aim[3];
    unsigned char pad2988[1532];
    int *fx;
} ChrData;

typedef struct {
    unsigned char pad0[12];
    int start;
    int count;
    int marker;
} CentreRecord;

typedef struct {
    int vertCount;
    float (*verts)[3];
    unsigned char pad8[16];
} CentreVerts;

typedef struct {
    unsigned char pad0[8];
    CentreRecord *positions;
    CentreRecord *attributes;
    unsigned char pad10[4];
    CentreVerts first;
    CentreVerts second;
    unsigned char pad44[12];
} CentrePart;

typedef struct {
    unsigned char pad[100];
    void *link;
    unsigned char tail[36];
} PropRemoteSlot;

typedef struct {
    unsigned char pad[32];
    int *partTypes;
} PropPartTypes;

typedef struct {
    int owner;
    unsigned char pad4[60];
    int active;
    int timer;
} RTLink;

typedef struct {
    int id;
    unsigned char pad4[4];
    float pos[3];
    float dir[3];
    float pitch;
    float yaw;
    unsigned char pad28[4];
} DoorVolume;

typedef struct {
    unsigned char pad0[104];
    float phase;
    float claw;
    float leftLeg;
    float rightLeg;
} LobsterData;

typedef struct {
    unsigned char pad0[72];
    float *pivots;
} LobsterPart;

typedef struct {
    int type;
    int pad4;
    float amount;
    int gun;
    int team;
    float yoff;
    float home[3];
    int curSlot;
    int homeSlot;
    int ammoA;
    int ammoB;
    unsigned char pad34[12];
    int padnum;
    int state;
    unsigned char pad48[20];
    int carrierSlot;
    int hoverSlot;
    float scale;
    float phase;
} PickupData;

typedef struct {
    int number;
    int pad4;
    int type;
    float health;
    int pad10[2];
    int team;
    unsigned char pad1c[232];
    int gun;
    unsigned char pad108[220];
    Prop *bag;
    int hasGun[33];
    int ammo[30];
    unsigned char pad2e4[1968];
    int aiMode;
    int pad2712;
    int state;
    unsigned char pad2720[300];
    Prop *prop;
    unsigned char pad3024[1600];
} PickupChr;

typedef struct {
    unsigned char pad0[4];
    unsigned int flags;
    unsigned char pad8[20];
} PickupTickPad;

typedef struct {
    unsigned char pad0[28];
    int flags;
    unsigned char pad20[368];
} PickupGun;

#ifdef VERSION_US_1_1
typedef struct {
    unsigned char pad0[12];
    const char *name;
} PickupCombo;
#else
typedef struct {
    unsigned char pad0[6];
    short text;
} PickupCombo;
#endif

typedef struct {
    unsigned char pad0[1820];
} PickupPlayer;

typedef struct {
    Prop *prop;
    int pad4[4];
} PickupEscort;

typedef struct {
    int number;
    unsigned char pad4[20];
    int team;
    unsigned char pad1c[220];
    int bagScore;
    unsigned char padfc[2768];
    Prop *prop;
    unsigned char padbd0[1600];
} DropChr;

typedef struct {
    unsigned char pad0[16];
    int team;
    unsigned char pad14[4];
    float home[3];
    int room;
    int homeRoom;
} DropBag;

typedef struct {
    unsigned char pad0[4];
    short head;
    unsigned char pad6[3018];
    int headId;
} HeadSourceData;

typedef struct {
    unsigned char pad0[36];
    void *matrices;
} HeadSkeleton;

typedef struct {
    PropObModel *model;
    unsigned char pad4[88];
    HeadSkeleton *skeleton;
} HeadSourceOb;

typedef struct {
    unsigned char pad0[64];
    int bounces;
    float lifetime;
    float rotVelX;
    float rotVelY;
    float rotVelZ;
    float rotX;
    float rotY;
    float rotZ;
    Prop *owner;
    float velocity[3];
} HeadData;

typedef struct {
    int joy;
    unsigned char pad4[32];
    int useMask;
    unsigned char pad28[100];
    float pos[3];
    unsigned char pad98[124];
    float yaw;
    unsigned char pad118[4];
    float pitch;
    unsigned char pad120[8];
    int mode;
} RTPlayer;

typedef struct {
    unsigned char pad0[24];
    int team;
    unsigned char pad1c[232];
    int combo;
    int pendingCombo;
    unsigned char pad10c[2440];
    int flags;
    unsigned char padab8[256];
    float aimPitch;
    float aimYaw;
    unsigned char padba0[44];
    Prop *prop;
    unsigned char padbd0[1508];
    Prop *remote;
} RTChr;

typedef struct {
    unsigned char pad0[2];
    unsigned short flags;
} RTPad;

typedef struct {
    unsigned char pad0[24];
    RTPad *padstate;
    unsigned char pad1c[356];
    Prop *prop;
    unsigned char pad184[1432];
} RTPlayerSlot;

typedef struct {
    unsigned char pad0[20];
    int paused;
} RTFront;

typedef struct {
    unsigned char pad0[28];
    int flags;
    unsigned char pad20[368];
} ChrTickGun;

typedef struct {
    unsigned char pad0[28];
    int team;
} ChrTickTeam;

typedef struct {
    unsigned char pad0[20];
    int matrix;
    int muzzle;
    int flash;
} ChrAfterSkeleton;

typedef struct {
    unsigned char pad0[4];
    float (*matrices)[4][4];
    unsigned char pad8[84];
    ChrAfterSkeleton *skeleton;
    int anim;
    float frame;
} ChrAfterOb;

typedef struct {
    int mode;
    unsigned char pad4[32];
    int prevPadIndex;
    unsigned char pad28[12];
    float restPos[3];
    int padIndex;
    int state;
    int chrIndex;
    int timer;
    float spin[3];
} PickupDropData;

typedef struct {
    unsigned char pad0[4];
    unsigned int flags;
    unsigned char pad8[20];
} DropPad;

typedef struct {
    int number;
    unsigned char pad4[256];
    int gun;
    unsigned char pad108[356];
    int ammo[15];
    int curpad;
    unsigned char pad2ac[2336];
    void *prop;
} PdChr;

typedef struct {
    unsigned char pad0[16];
    int ammoType;
    unsigned char pad14[380];
} PdGun;

typedef struct {
    unsigned char pad0[4];
    unsigned int flags;
    unsigned char pad8[4];
    float pos[3];
    unsigned char pad18[4];
} PdPad;

typedef struct {
    unsigned char pad0[20];
    float yOffset;
    unsigned char pad18[12];
    int lastPadnum;
    int anchorPadnum;
    unsigned char pad2c[8];
    float target[3];
    int padnum;
    int phase;
    int number;
    int frames;
    float step[3];
} PdData;

typedef struct {
    PropObModel *model;
    void *mtx[5];
    void *light[2];
    unsigned char pad20[216];
    void *overridePtrs;
} PropTickOb;

typedef struct {
    unsigned char pad0[72];
    float *pivot;
} AttachPart;

typedef struct {
#ifdef VERSION_US_1_1
    unsigned char pad0[548];
#else
    unsigned char pad0[564];
#endif
    float pos[3];
} AttachProp;

typedef struct {
    int kind;
    float victim;
    float attacker;
    int reservedc;
} PdChallengeMod;

typedef struct {
    unsigned char pad0[48];
    PdChallengeMod *mods;
} PdChallengeSetup;

typedef struct {
    int name;
#ifdef VERSION_US_1_1
    int longName;
#endif
    short *sounds;
    unsigned char pad8[36];
} PdChrDef;

typedef struct {
    unsigned char pad0[268];
    int flash;
    unsigned char pad110[80];
} PdHud;

typedef struct {
    void *chunks[6];
} PropOverride;

typedef struct WallMem {
    struct WallMem *next;
    int used;
} WallMem;

typedef struct PropWall PropWall;

typedef struct PropFloor PropFloor;

typedef struct {
    PropWall **walls;
    int *wallParts;
    PropFloor **floors;
    int *floorParts;
} PropOrigBounds;

struct PropFloor {
    unsigned int count;
    unsigned short type, flags;
    float vertices[0][3];
};

typedef void PropDamageHandler(Prop *, float, Prop *, const float *, int, const float *, const float *);

typedef struct {
    int flags;
    int state;
    int team;
    float pitch;
    float pitchTarget;
    float yaw;
    float yawTarget;
    float roll;
    float pitchMin;
    float pitchMax;
    float yawMin;
    float yawMax;
    float rollMin;
    float rollMax;
    float pitchVel;
    float yawVel;
    float rollVel;
    float origin[3];
    float aim[3];
    float range;
    Prop *target;
    RTLink *link;
    int zoomFlag;
    float useYaw;
    float usePitch;
    int timer;
    int room;
    float recoil[4];
} RTRemote;

#ifdef VERSION_US_1_1
typedef struct {
    const char *names[4];
} DropTeamNames;
#else
typedef struct {
    short text[4];
} DropTeamText;
#endif

typedef union {
    float f[16];
    void *v;
    ObInstance *o;
    int i[16];
} HeadMtx;

typedef struct {
    float mtx[16];
    int state;
    float timer;
    float rot[3];
    float ang[3];
    Prop *owner;
    float vel[3];
} HeadTickData;

typedef struct {
    int padnum;
    void *padptr;
} DropPadProp;

typedef struct {
    int x0;
    int x1;
    int xCenter;
    int width;
    int halfWidth;
    int y0;
    int y1;
} PropWindow;

typedef struct {
#ifdef VERSION_US_1_1
    const char *name;
#else
    short text;
    short pad2;
#endif
    int colour;
} PdTeam;

typedef struct {
    unsigned char pad0[12];
    float position[3];
    unsigned char pad18[4];
} PickupPad;

typedef struct {
    int type;
    int variant;
    float height;
    int quantity;
    int flags;
    float yOffset;
    float pos[3];
    int lastPadnum;
    int anchorPadnum;
    int argA;
    int argB;
    unsigned char pad34[12];
    int homeSlot;
    int phase;
    unsigned char pad48[20];
    int slot;
    int posIndex;
    float scale;
    float random;
    unsigned char pad6c[12];
} NewPickupData;

typedef struct {
    float m[4][4];
} CorpseMtx;

typedef struct {
    unsigned char pad0[32];
    void *limbOb[2];
    float limbPos[2][3];
    float limbDir[2][3];
    unsigned char pad88[8];
    CorpseMtx mtx96;
    CorpseMtx mtx160;
    float centre[3];
    int limbFlags[2];
    unsigned char pad244[48];
    unsigned short deathFlags;
} CorpseOb;

typedef struct {
    int index;
    float aimPitch;
    float aimYaw;
    float reservedc;
} CorpseData;

typedef struct {
    int kind;
    unsigned char pad4[20];
    float pos[3];
    unsigned char pad24[56];
    int reserved5c;
} PropPickupData;

typedef float AnimMtx[4][4];

typedef struct {
    PropObModel *model;
    AnimMtx *mtx;
    AnimMtx *view[4];
} AnimOb;

typedef struct {
    unsigned char pad0[1764];
    AnimMtx *mtx;
    unsigned char pad6e8[52];
} PlayerMtxHolder;

typedef struct {
    unsigned char pad0[2976];
    float direction[3];
} AimDirectionRef;

#endif
