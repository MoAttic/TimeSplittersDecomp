/* TimeSplitters (USA) v2.00, prop/prop.c. */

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
    int unk10[2];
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
    signed char unk7;
    const PropGeometryRecord *positions;
    const PropGeometryRecord *attributes;
    unsigned char pad10[56];
    int offset;
    unsigned char pad4c[4];
} PropPart;

typedef struct {
    int numparts;
    int unk4;
    int lightCount;
} PropObModel;

typedef struct {
    void *chunks[6];
} PropOverride;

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
} PropOb;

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
    unsigned char pad18[4];
    unsigned int flags;
    PropOb *ob;
    unsigned char pad24[12];
    float pos[3];
    float fpos[3];
    float pitch;
    float yaw;
    unsigned char pad50[8];
    float rollOffset;
    float unk5c;
    float roll;
    unsigned char pad64[12];
    float previousPos[3];
    float previousPitch;
    float previousYaw;
    float previousRollOffset;
    unsigned char pad88[4];
    int mode;
    int rooms[10];
    int numRooms;
    struct Prop *attached;
    int attachUnk1;
    int attachUnk2;
    unsigned char padc8[44];
    PropChr *chr;
    unsigned char padf8[104];
    DoorData *door;
    unsigned char pad164[4];
    PropHandler handlers[6];
    unsigned char pad1b0[48];
    int floorList;
    int *wallList;
    int unk1e8;
    int unk1ec;
    unsigned char pad1f0[12];
    float boundsCenter[3];
    unsigned char pad208[4];
    float boundsHalfHeight;
    float boundsHalfWidth;
    float health;
    GunData *gunData;
#ifdef VERSION_US_1_1
    unsigned char pad21c[36];
#else
    unsigned char pad21c[52];
#endif
} Prop;

typedef struct WallMem {
    struct WallMem *next;
    int used;
} WallMem;

typedef struct {
    unsigned char pad[112];
} PropHead;

typedef struct {
    unsigned char pad0[16];
    int team;
    unsigned char pad14[48];
    int state;
} BagData;

typedef struct {
    unsigned char pad0[352];
    BagData *data;
} BagProp;

typedef struct {
    int number;
    unsigned char pad4[20];
    int team;
    unsigned char pad1c[484 - 28];
    int unk1e4;
    unsigned char pad1e8[2708 - 488];
    int flags;
} BagChr;

extern int curgameparms[];
extern int restart;
extern int lvlevelnum;
extern int lvnumplayers;
extern int num_props;
extern int num_deleted_props;
extern Prop *levelprops;
extern void *leveldoors;
extern void *levelcars;
extern void *levelremotes;
extern void *levelchrremotes;
extern PropHead *levelheads;
extern unsigned char *levelgfxpointers;
extern int numgfxpointers;
extern void *levelpickups;
extern int headused[15];
extern int tmpPickupDataUsed[];
extern int corpseDataUsed[];
extern int controlPanelActivated;
extern int s_PropWallMem[];
typedef struct PropWall PropWall;
typedef struct PropFloor PropFloor;

typedef struct {
    PropWall **walls;
    int *wallParts;
    PropFloor **floors;
    int *floorParts;
} PropOrigBounds;

extern PropDef proptable[];
extern PropOrigBounds PropWallsFloors[];
extern Prop *doors[];

struct Prop *propNew(void);

void pickupposRestart(void);
void preloadAddTexName(const char *name, void *arg);
typedef struct {
    unsigned char pad[20];
    int texnum;
} PickupPreloadTexture;
PickupPreloadTexture *preloadGetTexName(const char *name);
extern const char pickupPositionTexture[];
extern int num_pickuppos;
extern int pickuppos_texnum;
void propRestartWallMem(void);
void preloadAddOb(int obnum, int arg);
void propDelete(Prop *p);
void obInstDelete(PropOb *ob);
void propUnattach(Prop *p);
void propRemovePropFromCollisionList(Prop *p);
void propDamage(Prop *p, float damage, Prop *source, const float *pos, int hitPart,
                int hitType, const float *hitDirection, int damageType, int flags);
void nullOverridePointers(Prop *p);
void sceVu0UnitMatrix(float *m);
int soundStart(int sound, float *pos);
void propSetRoom(Prop *p);
int bgRoomGetLevel(int room);
int isroomvisible(int room);
void *memAlloc(int size, int align);
int propNumBallelsNotBlownUp(void);
int isRoomVisibleByAnyPlayer(int room);
void obInstSetOverrideStates(void *ob, int a1, int a2, int a3, int a4);
int newrnd(void);
void specialfxNewSpawn(int type, float *pos, int rnd, int a3, Prop *p);

extern int viewbg;
extern Prop *p_roomprops[213][100];
extern int p_numroomprops[214];
extern Prop *s_PropsDoCollisionsCanPush[300];
extern Prop *s_PropsDoCollisionsCanNotPush[300];
extern int s_NumPropsDoCollisionsCanPush;
extern int s_NumPropsDoCollisionsCanNotPush;
extern int s_NumDeletedPropsDoCollisionsCanPush;
extern int s_NumDeletedPropsDoCollisionsCanNotPush;

__asm__(".include \"asm/data/prop/prop.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(".pushsection .rodata,\"a\",@progbits\n.set pickupPositionTexture, . + 0x5848\n.popsection");
__asm__(".pushsection .rodata,\"a\",@progbits\n"
        ".set bagSecuredTeamText, . + 0x5750\n"
        ".set bagSecuredPlayerText, . + 0x5768\n"
        ".popsection");
#else
__asm__(".pushsection .rodata,\"a\",@progbits\n.set pickupPositionTexture, . + 0x5778\n.popsection");
#endif
__asm__(".pushsection .rodata,\"a\",@progbits\n"
        ".set propKeyFilename, . + 0x5230\n"
        ".popsection");
__asm__(".include \"asm/data/prop/prop.c.0/rodata.0000_5350.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/lit4.0000_0008.s\"");
#ifdef VERSION_US_1_1
__asm__(".pushsection .sdata,\"aw\",@progbits\n.set propKillDamage, . + 0xe10\n.popsection");
#else
__asm__(".pushsection .sdata,\"aw\",@progbits\n.set propKillDamage, . + 0xe00\n.popsection");
#endif
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
#if defined(VERSION_US_1_1)
        ".set pivotPi, . - 0x1e74\n"
        ".set pickupHeightMode7, . - 0x1cd8\n"
        ".set pickupHeightRaised, pickupHeightMode7 + 4\n"
        ".set pickupHeightDefault, pickupHeightMode7 + 8\n"
#elif defined(VERSION_EU)
        ".set pivotPi, . - 0x3658\n"
        ".set pickupHeightMode7, . - 0x34b8\n"
#else
        ".set pivotPi, . - 0x1f78\n"
        ".set pickupHeightMode7, . - 0x1dd8\n"
#endif
#ifndef VERSION_US_1_1
        ".set pickupHeightType8, pickupHeightMode7 + 4\n"
        ".set pickupHeightRaised, pickupHeightMode7 + 8\n"
        ".set pickupHeightDefault, pickupHeightMode7 + 12\n"
#endif
#ifdef VERSION_US_1_1
        ".set autogunDamagePi, pickupHeightMode7 + 52\n"
#else
        ".set autogunDamagePi, pickupHeightMode7 + 56\n"
#endif
        ".set deergunDamagePi, autogunDamagePi + 4\n"
        ".set deergunBlastOffset, autogunDamagePi + 8\n"
        ".set roomSearchMargin, pivotPi + 28\n"
        ".set propBoundsMin, . + 0xdc0\n"
        ".set propBoundsMax, . + 0xdc4\n"
        ".set propKeyEntryFormat, . + 0xdc8\n"
        ".set propKeyBackupFormat, . + 0xdd0\n"
        ".set doorTravel280, pivotPi + 12\n"
        ".set doorTravel170, pivotPi + 16\n"
        ".set doorTravel171, pivotPi + 20\n"
        ".set doorTravel172, pivotPi + 24\n"
        ".set baseDamageFirstThreshold, autogunDamagePi - 8\n"
        ".set baseDamageThirdThreshold, autogunDamagePi - 4\n"
#ifdef VERSION_US_1_1
        ".set noPropFloor, . + 0xe0c\n"
#else
        ".set noPropFloor, . + 0xdf4\n"
#endif
        ".popsection");
__asm__(".include \"asm/data/prop/prop.c.0/sdata.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/sbss.s\"");
__asm__(".include \"asm/data/prop/prop.c.0/bss.s\"");

int propControlPanelActivated(void) {
    return controlPanelActivated;
}

void propRestartWallMem(void) {
    WallMem *w = (WallMem *)s_PropWallMem;
    while (w != 0) {
        w->used = 0;
        w = w->next;
    }
}
void propResetWallMem(void) {
    s_PropWallMem[0] = 0;
    propRestartWallMem();
}
void *propAllocWallMem(int size) {
    WallMem *w = (WallMem *)s_PropWallMem;
    if (size > 4096) {
        return 0;
    }
    while (1) {
        if (4096 - w->used >= size) {
            void *ret = (unsigned char *)(w + 1) + w->used;
            w->used += size;
            return ret;
        }
        if (w->next != 0) {
            w = w->next;
        } else {
            w->next = (WallMem *)memAlloc(4112, 1);
            w = w->next;
            w->next = 0;
            w->used = 0;
        }
    }
}
void propGetOriginalWalls(int propNum, PropWall ***walls, int **parts) {
    PropWall **originalWalls = PropWallsFloors[propNum].walls;
    int *originalParts = PropWallsFloors[propNum].wallParts;
    *walls = originalWalls;
    *parts = originalParts;
}

void propGetOriginalFloors(int propNum, PropFloor ***floors, int **parts) {
    PropFloor **originalFloors = PropWallsFloors[propNum].floors;
    int *originalParts = PropWallsFloors[propNum].floorParts;
    *parts = originalParts;
    *floors = originalFloors;
}

void propDump(const Prop *props, int count) {
    if (count > 0) {
        do {
            register int type __asm__("$2") = props->type;
            if (type != 128) {
                type = type < 129;
            }
            /* Keep the type classification from the original debug scan. */
            __asm__ volatile ("" : "+r" (type));
            props++;
        } while (--count != 0);
    }
}
extern int max_props, numdoors, numcars, numremotes, numpickups;
extern int lastreactionframenum;
extern unsigned char tmpPickupData[2400];
extern int tmpPickupDataProp[20], tmpPickupDataFramenum[20];
extern unsigned char corpseData[480];
void *memset(void *dst, int value, unsigned int size);

void propRestart(void) {
    num_props = 0;
    num_deleted_props = 0;
    numdoors = 0;
    numcars = 0;
    numremotes = 0;
    numpickups = 0;
    numgfxpointers = 0;
    s_NumPropsDoCollisionsCanNotPush = 0;
    s_NumPropsDoCollisionsCanPush = 0;
    s_NumDeletedPropsDoCollisionsCanNotPush = 0;
    s_NumDeletedPropsDoCollisionsCanPush = 0;

    memset(tmpPickupData, 0, sizeof(tmpPickupData));
    memset(tmpPickupDataUsed, 0, 20 * sizeof(int));
    memset(tmpPickupDataProp, 0, sizeof(tmpPickupDataProp));
    memset(tmpPickupDataFramenum, 0, sizeof(tmpPickupDataFramenum));
    memset(corpseData, 0, sizeof(corpseData));
    memset(corpseDataUsed, 0, 30 * sizeof(int));
    memset(levelprops, 0, max_props * sizeof(*levelprops));
    memset(leveldoors, 0, 608);
    memset(levelcars, 0, 560);
    memset(levelremotes, 0, 3504);
    memset(levelchrremotes, 0, 2704);
    memset(levelheads, 0, 1680);
    memset(levelpickups, 0, 14400);
    memset(headused, 0, sizeof(headused));
    memset(levelgfxpointers, 0, 4800);
    lastreactionframenum = 0;
    propRestartWallMem();
}
extern unsigned char headrelocated[80];

void propReset(void) {
    register unsigned int initialized __asm__("$3");
    register unsigned char *gfx __asm__("$2");
    PropOrigBounds *bounds;
    unsigned int relocated;
    register int i __asm__("$4");

    max_props = lvlevelnum == 102 ? 20 : 300;
    levelprops = memAlloc(max_props * sizeof(*levelprops), 1);
    leveldoors = memAlloc(608, 1);
    levelcars = memAlloc(560, 1);
    levelremotes = memAlloc(3504, 1);
    levelchrremotes = memAlloc(2704, 1);
    levelheads = memAlloc(1680, 1);
    levelpickups = memAlloc(14400, 1);
    gfx = memAlloc(4800, 1);
    /* Preserve the original relocation and store order under ee-gcc. */
    __asm__ ("lui %0,%%hi(proptable)" : "=r" (initialized), "+r" (gfx));
    levelgfxpointers = gfx;
    __asm__ ("addiu %0,%0,%%lo(proptable)\n\tli %1,%3"
            : "+r" (initialized), "=r" (i) : "m" (levelgfxpointers), "i" (713 - 1));
    initialized += 20;
    __asm__ ("" : "+r" (initialized), "+r" (i));
    do {
        *(void **)(initialized - 16) = 0;
        i--;
        *(int *)initialized = 0;
        initialized += sizeof(*proptable);
    } while (i >= 0);
    bounds = PropWallsFloors;
    for (i = 712; i >= 0; i--, bounds++) {
        bounds->walls = 0;
        bounds->floors = 0;
    }
    propResetWallMem();
    propRestart();
    relocated = (unsigned int)headrelocated;
    __asm__ ("" : "+r" (relocated));
    relocated += sizeof(headrelocated) - 1;
    i = sizeof(headrelocated) - 1;
    __asm__ ("" : "+r" (relocated), "+r" (i));
    do {
        *(unsigned char *)relocated = 0;
        i--;
        relocated--;
    } while (i >= 0);
}
void propEnd(void) {
    if (!restart) {
        levelprops = 0;
        leveldoors = 0;
        levelcars = 0;
        levelremotes = 0;
        levelchrremotes = 0;
        levelheads = 0;
        levelpickups = 0;
        levelgfxpointers = 0;
    }
}
char *propGetName(int type) {
    return proptable[type].name;
}

void propSetOb(int type, void *ob) {
    proptable[type].ob = ob;
}

void propSetHandler(Prop *p, int idx, void *fn, void *data) {
    p->handlers[idx].data = data;
    p->handlers[idx].fn = fn;
}

int getPropType(int type) {
    return proptable[type].type;
}

void propAddPreLoad(int type) {
    PropDef *def = &proptable[type];
    preloadAddOb(def->obnum, 0);
}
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

extern AimPlayer *currentplayer;
int hittestLineBox(float *origin, float *direction, float *min, float *max);

Prop *propGetAimProp(void) {
    float min[3], max[3];
    Prop *aimProp = 0;
    int i;
    float radius = 0.5f;

    for (i = 0; i < num_props; i++) {
        unsigned int offset = i * sizeof(Prop);
        Prop *p = (Prop *)(offset + (unsigned int)levelprops);
        min[0] = p->pos[0] - radius;
        min[1] = p->pos[1] - radius;
        min[2] = p->pos[2] - radius;
        max[0] = p->pos[0] + radius;
        max[1] = p->pos[1] + radius;
        max[2] = p->pos[2] + radius;
        if (hittestLineBox(currentplayer->origin,
                (float *)((unsigned char *)currentplayer->prop->door + 2976), min, max)) {
            aimProp = &levelprops[i];
        }
    }
    return aimProp;
}
typedef struct {
    unsigned short type;
    unsigned char pad2[2];
    float v[8];
} PropWallData;

__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set propWallsPi, pivotPi - 12\n"
        ".set propWallMin, propKeyEntryFormat - 0x18\n"
        ".set propWallMax, propKeyEntryFormat - 0x14\n"
        ".popsection");
extern float propWallsPi;
extern float propWallMin[];
extern float propWallMax[];
void matrixTransRotY(float *matrix, float x, float y, float z, float angle);
void matrixVecMulAligned(float *matrix, float *vector);

void propCalculateWalls(Prop *p, int animated) {
    float matrix[16];
    float a[4];
    float b[4];
    PropWallData **walls;
    int *parts;
    register PropWallData *source __asm__("$16");
    register PropWallData *wall __asm__("$17");
    register float minY __asm__("$f22") = propWallMin[0];
    register float maxY __asm__("$f21") = propWallMax[0];
    float height;
    int i;

    if (p->wallList == 0) {
        return;
    }
    propGetOriginalWalls(p->id, (PropWall ***)&walls, &parts);
    matrixTransRotY(matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * propWallsPi / 180.0f);
    for (i = 0; (source = walls[i]) != 0; i++) {
        height = source->v[3] - source->v[1];
        a[0] = source->v[0];
        a[1] = source->v[1];
        wall = ((PropWallData **)p->wallList)[i];
        a[2] = source->v[2];
        b[0] = source->v[4];
        b[1] = source->v[1];
        b[2] = source->v[6];
        if (animated) {
            matrixVecMulAligned((float *)((char *)p->ob->mtx + parts[i] * 64), a);
            matrixVecMulAligned((float *)((char *)p->ob->mtx + parts[i] * 64), b);
        }
        matrixVecMulAligned(matrix, a);
        matrixVecMulAligned(matrix, b);
        wall->type = source->type;
        wall->v[0] = a[0];
        wall->v[1] = wall->v[5] = a[1];
        wall->v[2] = a[2];
        wall->v[4] = b[0];
        wall->v[3] = wall->v[7] = b[1] + height;
        wall->v[6] = b[2];
        if (p->id == 311) {
            if (wall->v[1] < minY) {
                minY = wall->v[1];
            }
            if (maxY < wall->v[3]) {
                maxY = wall->v[3];
            }
        }
    }
    if (p->id == 311) {
        for (i = 0; (source = walls[i]) != 0; i++) {
            PropWallData *w = ((PropWallData **)p->wallList)[i];

            w->v[5] = minY;
            w->v[1] = minY;
            w->v[7] = maxY;
            w->v[3] = maxY;
        }
    }
}
__asm__(".include \"asm/fn/propCalculateFloors.s\"");
__asm__(".include \"asm/fn/propCalculateWallsFloorsOriginal.s\"");
typedef struct {
    unsigned char pad0[12];
    int start;
    int count;
    int marker;
} CentreRecord;

typedef struct {
    int unk0;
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

extern const float propBoundsMin[], propBoundsMax[];
extern float s_PropCentrePos[][3];
void matrixRotY(float matrix[4][4], float angle);

void propCalculateCentrePos(Prop *p) {
    float matrix[4][4];
    float centre[3];
    float min[3];
    float max[3];
    PropObModel *model = p->ob->model;
    int n = model->numparts;
    CentrePart *parts = (CentrePart *)((char *)model - n * 80);
    int i;

    min[0] = min[1] = min[2] = propBoundsMin[0];
    max[0] = max[1] = max[2] = propBoundsMax[0];
    for (i = 0; i < n; i++) {
        CentrePart *part = &parts[i];
        CentreRecord *r = part->positions;
        CentreVerts *block = &part->first;
        int j, k;

        if (r != 0) {
            for (; r->marker >= 0; r++) {
                float *v = block->verts[r->start];

                for (j = 0; j < r->count; j++) {
                    for (k = 0; k < 3; k++) {
                        if (v[k] < min[k]) {
                            min[k] = v[k];
                        }
                        if (max[k] < v[k]) {
                            max[k] = v[k];
                        }
                    }
                    v += 3;
                }
            }
        }
        r = part->attributes;
        block = &part->second;
        if (r != 0) {
            for (; r->marker >= 0; r++) {
                float *v = block->verts[r->start];

                for (j = 0; j < r->count; j++) {
                    for (k = 0; k < 3; k++) {
                        if (v[k] < min[k]) {
                            min[k] = v[k];
                        }
                        if (max[k] < v[k]) {
                            max[k] = v[k];
                        }
                    }
                    v += 3;
                }
            }
        }
    }
    centre[0] = min[0] + (max[0] - min[0]) * 0.5f;
    centre[1] = min[1] + (max[1] - min[1]) * 0.5f;
    centre[2] = min[2] + (max[2] - min[2]) * 0.5f;
    s_PropCentrePos[p->id][0] = centre[0];
    s_PropCentrePos[p->id][1] = centre[1];
    s_PropCentrePos[p->id][2] = centre[2];
    matrixRotY(matrix, p->yaw * 3.1415927f / 180.0f);
    matrixVecMulAligned((float *)matrix, centre);
    p->boundsCenter[0] = centre[0];
    p->boundsCenter[1] = centre[1];
    p->boundsCenter[2] = centre[2];
    if ((max[0] - min[0]) * 0.5f > (max[2] - min[2]) * 0.5f) {
        p->boundsHalfWidth = (max[0] - min[0]) * 0.5f;
    } else {
        p->boundsHalfWidth = (max[2] - min[2]) * 0.5f;
    }
    p->boundsHalfHeight = (max[1] - min[1]) * 0.5f;
    if (p->id == 310) {
        p->boundsHalfWidth += p->boundsHalfWidth;
    }
}
__asm__(".include \"asm/data/prop/prop.c.0/lit4.000c_002c.s\"");
__asm__(".include \"asm/fn/propAllocateWallsFloors.s\"");
int propNeedsWallsFloorsCalculating(int type) {
    return proptable[type].flags & 6;
}

int propNeedsBoundsCalculating(int type) {
    return proptable[type].flags & 1;
}

int propDoCollisionsCanNotPush(int type) {
    return proptable[type].flags & 0x10;
}

int propDoCollisionsCanPush(int type) {
    return proptable[type].flags & 8;
}
void propPutPropInCollisionList(Prop *p) {
    int i;

    if (propDoCollisionsCanPush(p->id)) {
        register int deleted __asm__("$2") = s_NumDeletedPropsDoCollisionsCanPush;
        __asm__("" : "+r"(deleted));
        if (deleted == 0) {
            int index = s_NumPropsDoCollisionsCanPush;
            s_NumPropsDoCollisionsCanPush = index + 1;
            s_PropsDoCollisionsCanPush[index] = p;
        } else {
            register int holes __asm__("$8") = deleted;
            int count = s_NumPropsDoCollisionsCanPush;
            __asm__("" : "+r"(holes));
            for (i = 0; i < count; i++) {
                if (s_PropsDoCollisionsCanPush[i] == 0) {
                    s_PropsDoCollisionsCanPush[i] = p;
                    break;
                }
            }
            __asm__("addiu %0,%1,-1" : "=r"(deleted) : "r"(holes) : "memory");
            s_NumDeletedPropsDoCollisionsCanPush = deleted;
        }
    } else if (propDoCollisionsCanNotPush(p->id)) {
        register int deleted __asm__("$2") = s_NumDeletedPropsDoCollisionsCanNotPush;
        __asm__("" : "+r"(deleted));
        if (deleted == 0) {
            int index = s_NumPropsDoCollisionsCanNotPush;
            s_NumPropsDoCollisionsCanNotPush = index + 1;
            s_PropsDoCollisionsCanNotPush[index] = p;
        } else {
            register int holes __asm__("$8") = deleted;
            int count = s_NumPropsDoCollisionsCanNotPush;
            __asm__("" : "+r"(holes));
            for (i = 0; i < count; i++) {
                if (s_PropsDoCollisionsCanNotPush[i] == 0) {
                    s_PropsDoCollisionsCanNotPush[i] = p;
                    break;
                }
            }
            __asm__("addiu %0,%1,-1" : "=r"(deleted) : "r"(holes) : "memory");
            s_NumDeletedPropsDoCollisionsCanNotPush = deleted;
        }
    }
}
PropHead *getfreehead(void) {
    int i;
    PropHead *h = levelheads;
    for (i = 0; i < 15; i++) {
        if (!headused[i]) {
            headused[i] = 1;
            return h;
        }
        h++;
    }
    return 0;
}

void freehead(PropHead *head) {
    int i;
    PropHead *h = levelheads;
    int *used = headused;
    for (i = 0; i < 15; i++) {
        if (h == head) {
            *used = 0;
            return;
        }
        used++;
        h++;
    }
}
__asm__(".include \"asm/fn/propNew.s\"");
typedef void PropDamageHandler(Prop *, float, Prop *, const float *, int, const float *, const float *);
PropDamageHandler drumDamage, crateDamage, baseDamage, autogunDamage, deergunDamage;
void metalcrateDamage(void);
void controlActivate(Prop *p);
Prop *propNewAt(int id, float x, float y, float z, float yaw) __asm__("propNew");

void initDamagedProps(Prop *p) {
    register PropOb *ob __asm__("$5");
    register unsigned int flags __asm__("$4");
    register unsigned short obFlags __asm__("$3");
    register void (*damage)(void) __asm__("$2");
    register unsigned int gunFlags __asm__("$2");
    register void (*gunDamage)(void) __asm__("$3");
    register int weapon __asm__("$4");
    float x, y, z;
    Prop *gun;

    switch (p->id) {
    case 194:
    case 197:
        ob = p->ob;
        flags = p->flags10;
        damage = (void (*)(void))drumDamage;
        obFlags = ob->flags;
        flags |= 0x10;
        __asm__("" : "+r"(damage), "+r"(flags), "+r"(obFlags));
        p->handlers[3].damage = damage;
        obFlags |= 4;
        goto setDamageFlags;
    case 200:
        ob = ((volatile Prop *)p)->ob;
        goto crateSetup;
    case 195:
    case 288:
    case 293:
        ob = p->ob;
crateSetup:
        flags = p->flags10;
        damage = (void (*)(void))crateDamage;
        goto setCrateDamage;
    case 201:
    case 202:
        ob = p->ob;
        flags = p->flags10;
        __asm__("" : "+r"(ob), "+r"(flags));
        damage = (void (*)(void))baseDamage;
        goto setCrateDamage;
    case 291:
    case 292:
        ob = p->ob;
        __asm__("" : "+r"(ob));
        damage = metalcrateDamage;
        flags = p->flags10;
setCrateDamage:
        __asm__("" : "+r"(damage));
        obFlags = ob->flags;
        flags |= 0x10;
        __asm__("" : "+r"(damage), "+r"(flags), "+r"(obFlags));
        p->handlers[3].damage = damage;
        obFlags |= 2;
setDamageFlags:
        p->flags10 = flags;
        ob->flags = obFlags;
        return;
    case 420:
        gunFlags = p->flags10 | 0x10;
        gunDamage = (void (*)(void))autogunDamage;
        x = p->pos[0];
        y = p->pos[1];
        z = p->pos[2];
        weapon = 421;
        goto createGun;
    case 423:
        gunFlags = p->flags10;
        __asm__("" : "+r"(gunFlags));
        gunDamage = (void (*)(void))deergunDamage;
        x = p->pos[0];
        __asm__("ori %0,%0,0x10" : "+r"(gunFlags) : "r"(gunDamage), "f"(x) : "memory");
        y = p->pos[1];
        z = p->pos[2];
        __asm__("addiu %0,$0,424" : "=r"(weapon) : "f"(y), "f"(z));
createGun:
        __asm__("" : "+r"(gunFlags), "+r"(gunDamage));
        p->flags10 = gunFlags;
        p->handlers[3].damage = gunDamage;
        gun = propNewAt(weapon, x, y, z, p->yaw);
        flags = gun->flags10;
        __asm__("" : "+r"(flags));
        {
            register unsigned int keepFlags __asm__("$3");
            __asm__("lui %0,0xffff\nori %0,%0,0xffde" : "=r"(keepFlags) : "r"(flags));
            __asm__("" : "+r"(gun) : "r"(keepFlags));
            p->gunData = (GunData *)gun;
            __asm__("" : "+r"(flags) : "m"(p->gunData));
            flags &= keepFlags;
        }
        gun->flags10 = flags;
        return;
    case 287: {
        register void (*activate)(Prop *) __asm__("$4") = controlActivate;
        register unsigned int controlFlags __asm__("$3");
        register unsigned short controlObFlags __asm__("$2");
        volatile Prop *control = p;
        ob = p->ob;
        controlFlags = p->flags10 | 4;
        controlObFlags = ob->flags | 4;
        controlPanelActivated = 0;
        __asm__("" : "+r"(activate), "+r"(controlFlags), "+r"(controlObFlags));
        control->flags10 = controlFlags;
        ((volatile PropOb *)ob)->flags = controlObFlags;
        control->handlers[2].fn = (void *)activate;
        return;
    }
    }
}
int getPropViewportDrawFlags(void) {
    switch (lvnumplayers) {
        case 1:
            return 0x01000000;
        case 2:
            return 0x03000000;
        case 3:
            return 0x07000000;
        case 4:
            return 0x0f000000;
    }
    return 0;
}
extern const char propKeyFilename[], propKeyEntryFormat[], propKeyBackupFormat[];
void *malloc(unsigned long size);
void free(void *pointer);
unsigned int strlen(const char *string);
int sprintf(char *buffer, const char *format, ...);
int fileSize(const char *name);
void fileCopy(const char *source, const char *destination);
void fileSave(const char *name, void *source, int count);

void WritePropKeyFile(void) {
    char backup[1000];
    const char *filename = propKeyFilename;
    register unsigned long capacity __asm__("$4") = 1000000UL & ~0xffffUL;
    char *buffer;
    char *cursor;
    int i;

    __asm__ ("ori %0,%0,%1" : "+r" (capacity) : "i" (1000000UL & 0xffffUL));
    buffer = malloc(capacity);
    cursor = buffer;
    for (i = 0; i < 713; i++) {
        sprintf(cursor, propKeyEntryFormat, proptable[i].name, i);
        cursor += strlen(cursor);
    }
    sprintf(backup, propKeyBackupFormat, filename);
    if (fileSize(filename) > 0) {
        fileCopy(filename, backup);
        fileSave(filename, buffer, cursor - buffer);
    } else {
        fileSave(filename, buffer, cursor - buffer);
    }
    free(buffer);
}
__asm__(".pushsection .rodata,\"a\",@progbits\n"
        ".set propEditFilenameFormat, propKeyFilename + 0x20\n"
        ".set propEditHeaderMacros, propKeyFilename + 0x48\n"
        ".set propEditHeaderKey, propKeyFilename + 0x88\n"
        ".set propEditHeaderCount, propKeyFilename + 0xb0\n"
        ".set propEditHeaderProps, propKeyFilename + 0xe0\n"
        ".set propEditEntryFormat, propKeyFilename + 0x100\n"
        ".popsection");
extern const char propEditFilenameFormat[], propEditHeaderMacros[], propEditHeaderKey[];
extern const char propEditHeaderCount[], propEditHeaderProps[], propEditEntryFormat[];

/* The R5900 three operand madd, which the mips4 assembler does not know. */
__asm__(".macro madd d,s,t\n"
        ".irp r,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31\n"
        ".ifc \\d,$\\r\n.set .Lmaddd,\\r\n.endif\n"
        ".ifc \\s,$\\r\n.set .Lmadds,\\r\n.endif\n"
        ".ifc \\t,$\\r\n.set .Lmaddt,\\r\n.endif\n"
        ".endr\n"
        ".word 0x70000000 | (.Lmadds << 21) | (.Lmaddt << 16) | (.Lmaddd << 11)\n"
        ".endm");

void propEditSave(void) {
    char filename[64];
    char backup[1000];
    char *buffer;
    char *cursor;
    int count = 0;
    int i;

    sprintf(filename, propEditFilenameFormat, lvlevelnum);
    buffer = malloc(1000000);
    for (i = 0; i < num_props; i++) {
        if (levelprops[i].extref != -1) {
            count++;
        }
    }
    sprintf(buffer, propEditHeaderMacros);
    cursor = buffer + strlen(buffer);
    sprintf(cursor, propEditHeaderKey);
    cursor += strlen(cursor);
    sprintf(cursor, propEditHeaderCount, 1, count);
    cursor += strlen(cursor);
    sprintf(cursor, propEditHeaderProps);
    cursor += strlen(cursor);
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];

        if (p->extref != -1) {
            sprintf(cursor, propEditEntryFormat, p->extref, proptable[p->id].name,
                    p->pos[0], p->pos[1], p->pos[2], p->yaw);
            cursor += strlen(cursor);
        }
    }
    sprintf(backup, propKeyBackupFormat, filename);
    if (fileSize(filename) > 0) {
        fileCopy(filename, backup);
        fileSave(filename, buffer, cursor - buffer);
    } else {
        fileSave(filename, buffer, cursor - buffer);
    }
    free(buffer);
    WritePropKeyFile();
}
__asm__(".purgem madd");
int propGetNewExtref(void) {
    int best = 1000;
    int i;
    for (i = 0; i < num_props; i++) {
        int val = ((int *)&levelprops[i])[0];
        if (val != -1 && val > best) {
            best = val;
        }
    }
    return best + 1;
}
void propDelete(Prop *p) {
    /* Keep the original register assignment and store order under ee-gcc. */
    register int type __asm__ ("$6");
    register int headType __asm__ ("$5");
    register int deleted __asm__ ("$4");
    register unsigned int flags __asm__ ("$3");
    register unsigned int deleteMask __asm__ ("$2");

    if (p->ob != 0) {
        obInstDelete(p->ob);
        p->ob = 0;
    }
    if (p->attached != 0) {
        propUnattach(p);
    }
    flags = p->flags10;
    deleteMask = 0x80000000;
    deleted = -1;
    type = p->type;
    flags |= deleteMask;
    headType = 2048;
    __asm__ ("" : "+r" (deleted) : "r" (headType), "r" (type), "r" (flags));
    p->extref = deleted;
    __asm__ ("" : "+r" (flags) : "m" (p->extref));
    p->flags10 = flags;
    if (type == headType) {
        freehead((PropHead *)p->door);
    }
    num_deleted_props++;
    propRemovePropFromCollisionList(p);
}
void propRemovePropFromCollisionList(Prop *p) {
    int i;

    if (propDoCollisionsCanPush(p->id)) {
        for (i = 0; i < s_NumPropsDoCollisionsCanPush; i++) {
            if (s_PropsDoCollisionsCanPush[i] == p) {
                s_PropsDoCollisionsCanPush[i] = 0;
                s_NumDeletedPropsDoCollisionsCanPush++;
                break;
            }
        }
    } else if (propDoCollisionsCanNotPush(p->id)) {
        for (i = 0; i < s_NumPropsDoCollisionsCanNotPush; i++) {
            if (s_PropsDoCollisionsCanNotPush[i] == p) {
                s_PropsDoCollisionsCanNotPush[i] = 0;
                s_NumDeletedPropsDoCollisionsCanNotPush++;
                break;
            }
        }
    }
}
int remoteGetPivoteOffset(Prop *p) {
    PropObModel *m = p->ob->model;
    PropPart *part = (PropPart *)m - m->numparts;
    if (p->id == 425) {
        return part->offset;
    }
    if (part->unk7 == 1) {
        return part->offset;
    }
    return part->offset + 12;
}
extern const float pivotPi;
void matrixRotY(float matrix[4][4], float angle);
void matrixVecRotAligned(float matrix[4][4], float *vector);

void remoteGetPivotePos(Prop *p, float *result) {
    float offset[3];
    float matrix[4][4];
    const float *pivot = (const float *)remoteGetPivoteOffset(p);

    offset[0] = pivot[0];
    offset[1] = pivot[1];
    offset[2] = pivot[2];
    matrixRotY(matrix, p->yaw * pivotPi / 180.0f);
    matrixVecRotAligned(matrix, offset);
    result[0] = offset[0] + p->pos[0];
    result[1] = offset[1] + p->pos[1];
    result[2] = offset[2] + p->pos[2];
}
__asm__(".include \"asm/fn/remotePropNew.s\"");
typedef struct {
    int id;
    unsigned char pad4[4];
    float pos[3];
    float dir[3];
    float pitch;
    float yaw;
    unsigned char pad28[4];
} DoorVolume;

DoorVolume *bgGetVolume(int id);
Prop *doorNew(int id, float x, float y, float z, int direction);
Prop *doorNewInVolume(int id, int volumeId, int direction) {
    DoorVolume *volume = bgGetVolume(volumeId);
    const double pi = 3.141592653589793;
    Prop *p;

    p = doorNew(id, volume->pos[0], volume->pos[1], volume->pos[2], direction);
    p->rollOffset = 0.0f;
    p->mode = 2;
    p->pitch = (float)((volume->pitch * 180.0f) / pi);
    p->yaw = (float)((volume->yaw * 180.0f) / pi);
    return p;
}
__asm__(".include \"asm/data/prop/prop.c.0/rodata.5358_5360.s\"");
void doorActivate(Prop *p) {
    p->flags |= 1;
}
void obInstSetAnim(void *ob, int anim, float speed);
extern Prop *doors[];
extern const float doorTravel280, doorTravel170, doorTravel171, doorTravel172;

Prop *doorNew(int id, float x, float y, float z, int index) {
    Prop *p = propNewAt(id, x, y, z, 0.0f);
    DoorData *data = p->door;
    register int movement __asm__("$2");
    float travel;

    obInstSetAnim(p->ob, 1, 0.0f);
    p->flags10 |= 4;
    propSetHandler(p, 2, doorActivate, 0);
    data->origin[0] = x;
    data->origin[1] = y;
    data->origin[2] = z;
    data->progress = 0.0f;
    data->index = index;
    data->locked = 0;
    data->open = 0;
    data->direction = 0;
    if (index >= 0) {
        doors[index] = p;
    }
    switch (p->id) {
    case 169:
    case 173:
        travel = 1.5f;
        data->movement = 0;
        goto setTravel;
    case 192:
        travel = 2.0f;
        movement = 1;
        goto setMovement;
    case 280:
        travel = doorTravel280;
        movement = 1;
        goto setMovement;
    case 193:
        travel = 2.75f;
        data->movement = 0;
setTravel:
        data->travel = travel;
        break;
    case 170:
        travel = doorTravel170;
        movement = 2;
        goto setMovement;
    case 171:
        travel = doorTravel171;
        movement = 3;
        __asm__ ("" : "+f" (travel));
        goto setMovement;
    case 172:
        travel = doorTravel172;
        movement = 3;
        __asm__ ("" : "+f" (travel) : "i" (172));
        goto setMovement;
    case 174:
    case 175:
    case 179:
    case 180:
    case 181:
    case 182:
    case 183:
        travel = 2.75f;
        movement = 3;
        goto setMovement;
    case 282:
        travel = 3.0f;
        movement = 3;
setMovement:
        __asm__ ("" : "+r" (movement));
        data->movement = movement;
        __asm__ ("" : : "m" (data->movement));
        data->travel = travel;
        break;
    default:
        data->movement = 0;
        break;
    }
    return p;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/rodata.5528_5798.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/rodata.5528_56f8.s\"");
#endif
struct Prop *gunNew(void) {
    return propNew();
}
extern const float roomSearchMargin;
int moveFindRoom(float *position, float horizontalMargin, float verticalMargin);
int bgRoomBBIntersection(float *bounds, int *rooms, int max);

void propCalcRooms(Prop *p) {
    float bounds[6];
    float position[3];
    register int intersect __asm__("$4");

    if (p->flags10 & 0x40000000) {
        return;
    }
    if ((unsigned int)lvlevelnum - 102 < 2u) {
        p->rooms[0] = 0;
        p->numRooms = 0;
        return;
    }
    if (p->type == 2) {
        p->numRooms = 1;
        p->rooms[0] = p->id - 512;
        return;
    }
    if (p->type == 256 || p->type == 4) {
        intersect = 1;
    } else {
        int room;
        register int one __asm__("$3");
        position[0] = p->pos[0] + p->boundsCenter[0];
        position[1] = p->pos[1] + p->boundsCenter[1];
        position[2] = p->pos[2] + p->boundsCenter[2];
        room = moveFindRoom(position, roomSearchMargin, roomSearchMargin);
        one = 1;
        __asm__ ("" : "+r" (one) : "r" (room));
        p->rooms[0] = room;
        intersect = one;
        __asm__ ("" : "+r" (one) : "r" (intersect));
        p->numRooms = one;
        __asm__ ("" : "+r" (intersect) : "m" (p->numRooms));
        if (room != 0) {
            intersect = 0;
        }
    }
    if (intersect) {
        float x = p->pos[0] + p->boundsCenter[0];
        float y = p->pos[1] + p->boundsCenter[1];
        float z = p->pos[2] + p->boundsCenter[2];
        bounds[0] = x - p->boundsHalfWidth;
        bounds[1] = y - p->boundsHalfHeight;
        bounds[2] = z - p->boundsHalfWidth;
        bounds[3] = x + p->boundsHalfWidth;
        bounds[4] = y + p->boundsHalfHeight;
        bounds[5] = z + p->boundsHalfWidth;
        p->numRooms = bgRoomBBIntersection(bounds, p->rooms, 10);
    }
}
void propSetRoom(Prop *p) {
    int i;
    int bestRoom;
    int bestLevel;

    if (p->flags10 & 0x40000000) {
        return;
    }
    if (p->numRooms < 2) {
        p->room = p->rooms[0];
        return;
    }
    bestRoom = 0;
    bestLevel = 999;
    for (i = 0; i < p->numRooms; i++) {
        int room = p->rooms[i];
        int level = bgRoomGetLevel(room);
        if (level < bestLevel && level >= 0 && isroomvisible(room)) {
            bestLevel = level;
            bestRoom = room;
        }
    }
    if (bestRoom > 0) {
        p->room = bestRoom;
    }
}
unsigned long long fptodp(float value);
float dptofp(unsigned long long value);
unsigned long long propSqrtDouble(unsigned long long value) __asm__("sqrt");
void StatsAdd(int stat, int character, float value);

/* Preserve the original zero load before the single precision comparison. */
__asm__(".macro mtc1 source, destination\n"
        ".ifc \\source,$0\n.word 0x44800000\n"
        ".else\nmtc1 \\source, \\destination\n.endif\n.endm");
void propUpdate(Prop *p) {
    float x = p->pos[0];
    register float y __asm__("$f4");
    register float z __asm__("$f3");
    register float pitch __asm__("$f0");
    register float yaw __asm__("$f1");
    register float rollOffset __asm__("$f2");
    unsigned int flags;
    volatile Prop *cached = p;

    if (p->flags10 & 0x40000000) {
        goto readPosition;
    }
    if (x != p->previousPos[0]) {
        goto updateRooms;
    }
    y = p->pos[1];
    __asm__("" : "+f"(y));
    if (y != p->previousPos[1]) {
        goto updateRooms;
    }
    z = p->pos[2];
    __asm__("" : "+f"(z));
    if (z != p->previousPos[2] || p->yaw != p->previousYaw || p->numRooms == 0) {
updateRooms:
        propCalcRooms(p);
        x = p->pos[0];
readPosition:
        y = p->pos[1];
        z = p->pos[2];
        __asm__("" : "+f"(y), "+f"(z));
    }

    if (p->type == 8) {
        float delta[3];
        float dx;
        register float dy __asm__("$f1");
        register float dz __asm__("$f2");
        register float xSquare __asm__("$f12");
        register float ySquare __asm__("$f3");
        register float zSquare __asm__("$f0");
        float savedX, savedY, savedZ;
        float previousX = p->previousPos[0];
        float previousY = p->previousPos[1];
        float previousZ = p->previousPos[2];
        float distance;

        __asm__("" : "+f"(previousX), "+f"(previousY), "+f"(previousZ));
        dx = x - previousX;
        __asm__("" : "+f"(previousY) : "f"(dx));
        dy = y - previousY;
        __asm__("" : "+f"(dy), "+f"(previousZ));
        dz = z - previousZ;
        __asm__("" : "+f"(dx), "+f"(dy), "+f"(dz));
        xSquare = dx * dx;
        __asm__("" : "+f"(dx) : "f"(xSquare));
        delta[0] = dx;
        __asm__("" : "+f"(dy) : "m"(delta[0]));
        ySquare = dy * dy;
        __asm__("" : "+f"(dy) : "f"(ySquare));
        delta[1] = dy;
        __asm__("" : "+f"(dz) : "m"(delta[1]));
        zSquare = dz * dz;
        __asm__("" : "+f"(dz) : "f"(zSquare));
        delta[2] = dz;
        __asm__("" : "+f"(xSquare), "+f"(ySquare) : "m"(delta[2]));
        xSquare += ySquare;
        __asm__("" : "+f"(xSquare));
        fptodp(xSquare + zSquare);
        __asm__("" : "+m"(delta));
        savedX = delta[0];
        savedY = delta[1];
        savedZ = delta[2];
        distance = dptofp(propSqrtDouble(fptodp(savedX * savedX + savedY * savedY + savedZ * savedZ)));
        if (distance > 0.0f) {
            StatsAdd(46, ((PropChr *)p->door)->number, distance);
        }
        x = p->pos[0];
        __asm__("" : "+f"(x) : : "memory");
        y = p->pos[1];
        z = p->pos[2];
        __asm__("" : "+f"(y), "+f"(z));
    }
    pitch = p->pitch;
    yaw = p->yaw;
    rollOffset = p->rollOffset;
    flags = p->flags10;
    __asm__("" : "+f"(pitch), "+f"(yaw), "+f"(rollOffset), "+r"(flags));
    cached->previousPos[0] = x;
    cached->previousFlags = flags;
    cached->previousPos[1] = y;
    cached->previousPos[2] = z;
    cached->previousPitch = pitch;
    cached->previousYaw = yaw;
    cached->previousRollOffset = rollOffset;
}
__asm__(".purgem mtc1");
void propUpdateRooms(void) {
    int i;
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        if (!(*(unsigned long long *)&p->flags10 & 0x00000000c0000000ULL)) {
            propSetRoom(p);
        }
    }
}
int propChrCanPickupBag(BagChr *chr, BagProp *bag) {
    BagData *data = bag->data;
    int can = 0;
    if (!(chr->flags & 0x1020) && chr->unk1e4 == 0 && data->state != 4) {
        can = 1;
        if (curgameparms[18] != 1 && chr->team == data->team) {
            can = 0;
        }
    }
    return can;
}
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

extern int gameframe;
extern float g_SinTable[];
void obInstSetAnim(void *ob, int anim, float speed);
void matrixTrans(void *m, float x, float y, float z);
void matrixRotZXY(float *matrix, float x, float y, float z);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void sceVu0CopyMatrix(void *m0, void *m1);

void lobsterPropTick(Prop *p) {
    LobsterData *d = (LobsterData *)p->door;
    float frame = (float)gameframe;
    float tmp[4][4];
    LobsterPart *part;
    float *m;
    float *pivot;
    int i;

    d->claw = (g_SinTable[(int)((d->phase + frame * 0.1f) * 325.94931f + 0.5f) & 2047] * 0.5f + 0.5f) * 45.0f;
    {
        int idx = (int)((d->phase + frame * 0.05f) * 325.94931f + 0.5f) & 2047;

        d->leftLeg = g_SinTable[idx] * 35.0f;
        d->rightLeg = g_SinTable[idx] * -35.0f;
    }
    obInstSetAnim(p->ob, 1, 0.0f);
    if (p->flags10 & 0x100) {
        return;
    }
    for (i = 0; i < p->ob->model->unk4; i++) {
        sceVu0UnitMatrix((float *)p->ob->mtx + i * 16);
    }
    part = (LobsterPart *)((char *)p->ob->model - p->ob->model->numparts * 80);
    m = (float *)p->ob->mtx + 48;
    pivot = part->pivots;
    matrixTrans(m, pivot[0], pivot[1], pivot[2]);
    matrixRotZXY((float *)tmp, d->claw * 3.1415927f / 180.0f, 0.0f, 0.0f);
    sceVu0MulMatrix(m, m, tmp);
    matrixTrans(tmp, -pivot[0], -pivot[1], -pivot[2]);
    sceVu0MulMatrix(m, m, tmp);

    pivot = part->pivots + 15;
    m = (float *)p->ob->mtx + 80;
    matrixTrans(m, pivot[0], pivot[1], pivot[2]);
    matrixRotZXY((float *)tmp, 0.0f, d->leftLeg * 3.1415927f / 180.0f, 0.0f);
    sceVu0MulMatrix(m, m, tmp);
    matrixTrans(tmp, -pivot[0], -pivot[1], -pivot[2]);
    sceVu0MulMatrix(m, m, tmp);

    pivot = part->pivots + 12;
    m = (float *)p->ob->mtx + 128;
    matrixTrans(m, pivot[0], pivot[1], pivot[2]);
    matrixRotZXY((float *)tmp, 0.0f, d->rightLeg * 3.1415927f / 180.0f, 0.0f);
    sceVu0MulMatrix(m, m, tmp);
    matrixTrans(tmp, -pivot[0], -pivot[1], -pivot[2]);
    sceVu0MulMatrix(m, m, tmp);

    sceVu0CopyMatrix((float *)p->ob->mtx + 96, (float *)p->ob->mtx + 80);
    sceVu0CopyMatrix((float *)p->ob->mtx + 144, (float *)p->ob->mtx + 128);
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/lit4.003c_0064.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/lit4.003c_0068.s\"");
#endif
__asm__(".include \"asm/fn/pickupPropTick.s\"");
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

#ifdef VERSION_US_1_1
typedef struct {
    const char *names[4];
} DropTeamNames;

__asm__(".pushsection .rodata,\"a\",@progbits\n"
        ".set bagDropTeamNames, propKeyFilename + 0x4e8\n"
        ".set bagDropScoredFormat, propKeyFilename + 0x4f8\n"
        ".set bagDropIndirectText, propKeyFilename + 0x510\n"
        ".popsection\n"
        ".pushsection .sdata,\"aw\",@progbits\n"
        ".set bagDropScoredText, propKeyBackupFormat + 0x28\n"
        ".popsection");
extern const char bagDropTeamNames[];
extern const char bagDropScoredFormat[], bagDropIndirectText[], bagDropScoredText[];
#else
typedef struct {
    short text[4];
} DropTeamText;

__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set bagDropPairFormat, propKeyBackupFormat + 8\n"
        ".set bagDropTeamText, propKeyBackupFormat + 16\n"
        ".popsection");
extern const char bagDropTeamText[];
extern const char bagDropPairFormat[];
extern int cur_language;
extern const char **languages[];
#endif
#ifdef VERSION_EU
#define BAG_DROP_SCORE 264
#else
#define BAG_DROP_SCORE 304
#endif

extern AimPlayer *players;
extern DropChr *dropChrs __asm__("chrinfo");
extern int dropNumActiveChars __asm__("numactivechars");
void playerMessage(AimPlayer *player, const char *message);
void hudShowScore(int player, int value);
void hudMessage(int player, const char *message);
char *vafmt(const char *format, ...);
void bagSecuredMessage(BagChr *character);
void propMakeVisible(Prop *p);

void propDropBagOnDrop(void *character, void *pad, Prop *p) {
    DropChr *chr = character;
    Prop *chrProp = chr->prop;
    DropBag *padBag;
    register DropBag *bag __asm__("$21");
    int secured = 0;
    int i;

    p->flags10 = (p->flags10 | 2) & ~0x40;
    padBag = (DropBag *)((Prop *)pad)->door;
    bag = (DropBag *)p->door;
    if (chr->team == padBag->team) {
        if (bag->team != padBag->team) {
            StatsAdd(39, chr->number, 1.0f);
            chr->bagScore++;
            for (i = 0; i < lvnumplayers; i++) {
                if (((DropChr *)players[i].prop->door)->team == chr->team) {
                    hudShowScore(i, BAG_DROP_SCORE);
                }
                if (((DropChr *)players[i].prop->door)->team == bag->team) {
#ifdef VERSION_US_1_1
                    DropTeamNames names = *(const DropTeamNames *)bagDropTeamNames;

                    playerMessage(&players[i], vafmt(bagDropScoredFormat, names.names[chr->team - 1]));
#else
                    DropTeamText text = *(const DropTeamText *)bagDropTeamText;

                    playerMessage(&players[i], vafmt(bagDropPairFormat,
                            languages[cur_language][text.text[chr->team - 1]],
                            languages[cur_language][1149]));
#endif
                }
            }
            if (chr->number < lvnumplayers) {
                hudShowScore(chr->number, BAG_DROP_SCORE);
#ifdef VERSION_US_1_1
                hudMessage(chr->number, bagDropScoredText);
#else
                hudMessage(chr->number, languages[cur_language][1150]);
#endif
            }
        } else {
            bagSecuredMessage((BagChr *)chr);
            secured = 1;
        }
    } else if (bag->team != padBag->team) {
        int found = 0;
        int j;

        for (j = 0; j < lvnumplayers + dropNumActiveChars && !found; j++) {
            DropChr *other = (DropChr *)(j * sizeof(DropChr) + (unsigned int)dropChrs);

            if (other->team == padBag->team) {
                other->bagScore++;
                found = 1;
#ifdef VERSION_US_1_1
                hudMessage(j, bagDropIndirectText);
#else
                hudMessage(j, languages[cur_language][1156]);
#endif
                StatsAdd(39, j, 1.0f);
            }
        }
    }
    soundStart(233, chrProp->pos);
    if (curgameparms[18] == 5) {
        p->flags10 &= ~1;
    } else {
        bag->room = bag->homeRoom;
        p->pos[0] = bag->home[0];
        p->pos[1] = bag->home[1];
        p->pos[2] = bag->home[2];
        p->previousPos[0] = p->pos[0];
        p->previousPos[1] = p->pos[1];
        p->previousPos[2] = p->pos[2];
        if (!secured) {
            propMakeVisible(p);
        }
    }
}
extern AimPlayer *players;
void playerMessage(AimPlayer *player, const char *message);
#ifdef VERSION_US_1_1
extern const char bagSecuredTeamText[], bagSecuredPlayerText[];
#else
extern int cur_language;
extern const char **languages[];
#endif

void bagSecuredMessage(BagChr *character) {
    int i;

    StatsAdd(38, character->number, 1.0f);
    for (i = 0; i < lvnumplayers; i++) {
        unsigned int offset = i * sizeof(AimPlayer);
        AimPlayer *player = (AimPlayer *)(offset + (unsigned int)players);
        if (((BagChr *)player->prop->door)->team == character->team && i != character->number) {
#ifdef VERSION_US_1_1
            playerMessage(player, bagSecuredTeamText);
#else
            playerMessage(player, languages[cur_language][1151]);
#endif
        }
    }
    if (character->number < lvnumplayers) {
#ifdef VERSION_US_1_1
        playerMessage(&players[character->number], bagSecuredPlayerText);
#else
        playerMessage(&players[character->number], languages[cur_language][1152]);
#endif
    }
}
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
    int unk64;
    float unk68;
    float unk72;
    float unk76;
    float unk80;
    float unk84;
    float unk88;
    float unk92;
    Prop *owner;
    float velocity[3];
} HeadData;

extern float updateframesf;
void transformHead(PropOb *ob, void *parts, void *matrices);
int soundDelayStartEx(int snd, float *pos, int vol, int delay);

Prop *headPropNew(Prop *source, float *velocity) {
    Prop *head;
    HeadData *data;
    PropDef *def;
    PropOb *ob;
    PropObModel *model;
    char *parts;
    register HeadSourceData *sourceData __asm__("$5");
    signed char *relocated;

    if (source->flags10 & 0x20000000 || ((HeadSourceData *)source->door)->headId == -1) {
        return 0;
    }
    head = propNewAt(((HeadSourceData *)source->door)->headId, source->pos[0], source->pos[1], source->pos[2], 0.0f);
    relocated = &((signed char *)headrelocated)[0];
    def = &proptable[head->id];
    ob = head->ob;
    model = ob->model;
    parts = (char *)model - model->numparts * 80;
    sourceData = (HeadSourceData *)source->door;
    if (relocated[sourceData->head] == 0) {
        transformHead(ob, parts, ((HeadSourceOb *)source->ob)->skeleton->matrices);
        def->unk10[0] = 2;
        relocated[((HeadSourceData *)source->door)->head] = 1;
    }
    data = (HeadData *)head->door;
    data->unk68 = 4.0f;
    source->flags10 |= 0x20000000;
    data->owner = source;
    data->unk64 = 0;
#ifdef VERSION_US_1_1
    data->velocity[0] = velocity[0];
    data->velocity[1] = velocity[1];
    data->velocity[2] = velocity[2];
#else
    head->flags10 = (head->flags10 & 0xfffffffe) | 0x40000000;
    data->velocity[0] = velocity[0] / updateframesf;
    data->velocity[1] = velocity[1] / updateframesf;
    data->velocity[2] = velocity[2] / updateframesf;
#endif
    data->unk84 = 0.0f;
    data->unk88 = 0.0f;
    data->unk92 = 0.0f;
    data->unk72 = 0.0f;
    data->unk76 = 0.0f;
    data->unk80 = 0.0f;
#ifdef VERSION_US_1_1
    head->flags10 = (head->flags10 & 0xfffffffe) | 0x40000000;
#endif
    soundDelayStartEx(211, 0, 15, 0);
    head->room = data->owner->room;
    return head;
}
__asm__(".include \"asm/fn/headPropTick.s\"");
void matrixTrans(void *m, float x, float y, float z);
extern int updateframesi;
extern float updateframesf;

/* On the R5900 the float compare can follow these zero moves immediately. */
__asm__(".macro mtc1 source, destination\n"
        ".ifnc \\source,$0\n.error \"unexpected door zero source\"\n.endif\n"
        ".ifc \\destination,$f3\n.word 0x44801800\n.endif\n"
        ".ifc \\destination,$f12\n.word 0x44806000\n.endif\n"
        ".ifc \\destination,$f13\n.word 0x44806800\n.endif\n"
        ".ifc \\destination,$f20\n.word 0x4480a000\n.endif\n"
        ".endm");
void doorPropTick(Prop *p) {
    DoorData *d = p->door;
    float prog;

    if (p->flags & 1) {
        if (d->locked == 0) {
            d->open = 1 - d->open;
        }
    }
    prog = d->progress;
    if (d->open) {
        if (prog < 1.0f) {
            prog = d->progress = prog + updateframesf * 0.02f;
        }
        if (1.0f < prog) {
            d->progress = 1.0f;
            prog = 1.0f;
        }
    } else {
        if (0.0f < prog) {
            prog = d->progress = prog - updateframesf * 0.02f;
        }
        if (prog < 0.0f) {
            d->progress = 0.0f;
            prog = 0.0f;
        }
    }
    if (prog == 1.0f) {
        if (d->locked == 0) {
            d->direction += updateframesi;
        }
        if (d->direction >= 181) {
            d->open = 0;
        }
    } else {
        d->direction = 0;
    }
    switch (d->movement) {
    case 0:
        matrixTrans(p->ob->mtx, -d->travel * prog, 0.0f, 0.0f);
        break;
    case 1:
        matrixTrans(p->ob->mtx, d->travel * prog, 0.0f, 0.0f);
        break;
    case 2: {
        PropOb *ob = p->ob;
        char *parts = (char *)ob->model - ob->model->numparts * 80;
        int a = parts[3];
        int b = (parts + a * 80)[4];

        sceVu0UnitMatrix(ob->mtx);
        matrixTrans((float *)p->ob->mtx + a * 16, -d->travel * d->progress, 0.0f, 0.0f);
        matrixTrans((float *)p->ob->mtx + b * 16, d->travel * d->progress, 0.0f, 0.0f);
        break;
    }
    case 3:
        matrixTrans(p->ob->mtx, 0.0f, d->travel * prog, 0.0f);
        break;
    }
}
__asm__(".purgem mtc1");
void doorLock(int idx) {
    doors[idx]->door->locked = 1;
}

void doorUnlock(int idx) {
    doors[idx]->door->locked = 0;
}

void doorOpen(int idx) {
    doors[idx]->door->open = 1;
}

void doorClose(int idx) {
    doors[idx]->door->open = 0;
}
void remoteGetStandPos(Prop *p, float yaw, float *position) {
    float standingOffset[3];
    float offset[3];
    float matrix[4][4];
    const float *pivot = (const float *)remoteGetPivoteOffset(p);

    offset[0] = pivot[0];
    offset[1] = pivot[1];
    offset[2] = pivot[2];
    matrixRotY(matrix, p->yaw * 3.14159265f / 180.0f);
    matrixVecRotAligned(matrix, offset);
    offset[0] += p->pos[0];
    offset[1] += p->pos[1];
    offset[2] += p->pos[2];
    standingOffset[0] = 0.0f;
    standingOffset[1] = pivot[1];
    standingOffset[2] = 0.75f;
    matrixRotY(matrix, yaw * 3.14159265f / 180.0f);
    matrixVecRotAligned(matrix, standingOffset);
    position[0] = offset[0] - standingOffset[0];
    position[1] = offset[1] - standingOffset[1];
    position[2] = offset[2] - standingOffset[2];
}
float atan2f(float y, float x);

float remoteGetStandAngle(Prop *p, const float *position) {
    float offset[3];
    float matrix[4][4];
    const float *pivot = (const float *)remoteGetPivoteOffset(p);
    float angle;

    offset[0] = pivot[0];
    offset[1] = pivot[1];
    offset[2] = pivot[2];
    matrixRotY(matrix, p->yaw * 3.14159265f / 180.0f);
    matrixVecRotAligned(matrix, offset);
    offset[0] += p->pos[0];
    offset[1] += p->pos[1];
    offset[2] += p->pos[2];
    angle = atan2f(offset[0] - position[0], offset[2] - position[2]) * 180.0f / 3.14159265f;
    if (angle < 0.0f) {
        angle += 360.0f;
    } else if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    return angle;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/lit4.0074_00d8.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/lit4.0078_00dc.s\"");
#endif
__asm__(".include \"asm/fn/remotePropTick.s\"");
__asm__(".include \"asm/fn/chrPropTick.s\"");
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
    unsigned char pad0[8];
    int state;
    unsigned char padc[4508];
    int *fx;
} ChrAfterData;

extern float updateframesf;
extern float g_SinTable[2048];
void matrixVecMul(float *matrix, float *vector);
void matrixTransRotY(float *matrix, float x, float y, float z, float angle);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
int *specialfxNew(int type, float *pos, float *a, float *b, int c, int d, int e);
void specialfxUpdatePos(int *fx, float *pos, float *a, float *b);
void specialfxFreePtr(void *fx);
void obInstSetOverrideCol(void *ob, float alpha, int r, int g, int b);

/* The R5900 compare can follow these moves at once, so no delay goes between. */
__asm__(".macro mtc1 source, destination\n"
        ".ifc \\source,$0\n"
        ".ifc \\destination,$f0\n.word 0x44800000\n.endif\n"
        ".ifc \\destination,$f12\n.word 0x44806000\n.endif\n"
        ".endif\n"
        ".ifc \\source,$1\n"
        ".ifc \\destination,$f0\n.word 0x44810000\n.endif\n"
        ".ifc \\destination,$f1\n.word 0x44810800\n.endif\n"
        ".endif\n"
        ".endm");
void chrPropTickAfter(Prop *p) {
    Prop *gun = *(Prop **)((unsigned char *)p + 536);
    ChrAfterData *data;
    ChrAfterOb *ob;

    if (gun != 0) {
        float offset[3] = {-0.05f, 0.0f, 0.17f};
        float matrix[4][4];
        float y;
        float height;

        if ((p->flags10 & 0x0f000000) && !(*(long long *)&p->flags10 & 0x80000180)) {
            matrixRotY(matrix, *(float *)((unsigned char *)p + 80) * 3.14159265f / 180.0f);
            matrixVecMul((float *)matrix, offset);
            gun = *(Prop **)((unsigned char *)p + 536);
            gun->pos[0] = p->pos[0] + offset[0];
            gun->pos[2] = p->pos[2] + offset[2];
            gun->yaw += updateframesf * 2.0f;
            ob = (ChrAfterOb *)p->ob;
            height = ob->matrices[ob->skeleton->matrix][3][1];
            y = p->pos[1];
        } else {
            y = p->pos[1];
            height = y + 2.0f;
        }
        gun->flags10 &= ~1;
        gun->pos[1] = y + height + 0.4f;
        gun->flags10 |= p->flags10 & 1;
        gun->room = p->room;
    }
    data = *(ChrAfterData **)((unsigned char *)p + 352);
    if (data->state == 2) {
        ob = (ChrAfterOb *)p->ob;
        if (ob->anim == 553 && 0.0f <= ob->frame && ob->frame < 3.5f) {
            float first[4][4];
            float second[4][4];
            float base[4][4];
            float unused[8];
            register int *fx __asm__("$3");
            int type;

            if (*(long long *)&p->flags10 & 0x180) {
                return;
            }
            if (!(p->flags10 & 0x0f000000) || !(p->flags10 & 1)) {
                return;
            }
            matrixTransRotY((float *)base, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.14159265f / 180.0f);
            sceVu0MulMatrix((float *)first, (float *)base,
                    (float *)((ChrAfterOb *)p->ob)->matrices[((ChrAfterOb *)p->ob)->skeleton->muzzle]);
            sceVu0MulMatrix((float *)second, (float *)base,
                    (float *)((ChrAfterOb *)p->ob)->matrices[((ChrAfterOb *)p->ob)->skeleton->flash]);
            fx = data->fx;
            if (fx == 0) {
                {
                    int k = 11;
                    int r = newrnd();

                    if ((r & 1) == 0) {
                        k = 10;
                    }
                    data->fx = specialfxNew(k, p->pos, first[3], second[3], -1, -1, 0);
                }
                return;
            }
            type = *fx;
            if (((ChrAfterOb *)p->ob)->frame >= 1.3f) {
                float level = g_SinTable[((int)((((ChrAfterOb *)p->ob)->frame - 1.3f) / 2.2f
                        * 3.141592653589793 * 0.5 * 325.94931f + 0.5f) + 512) & 2047];

                if (type == 11) {
                    obInstSetOverrideCol(p->ob, level * 0.7f, 255, 220, 196);
                } else {
                    obInstSetOverrideCol(p->ob, level * 0.7f, 128, 128, 255);
                }
            }
            specialfxUpdatePos(data->fx, p->pos, first[3], second[3]);
            return;
        }
        if (data->fx != 0) {
            obInstSetOverrideCol(p->ob, 0.0f, 0, 0, 0);
            specialfxFreePtr(data->fx);
            data->fx = 0;
        }
    }
}
__asm__(".purgem mtc1");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/rodata.57b8_58e0.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/rodata.5718_5810.s\"");
#endif
void corpsePropTick(Prop *p) {
    if (!(p->flags10 & 0x100)) {
        p->flags10 |= 1;
    } else {
        p->flags10 &= ~1;
    }
}
void gunPropTick(void) {
}

typedef struct {
    int mode;
    unsigned char pad4[32];
    int unk36;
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
    int unk0;
    void *pad;
} DropPadProp;

extern DropPad *dropPads __asm__("levelpads");
extern unsigned char *chrinfo;
extern int updateframesi;
extern float updateframesf;
DropPadProp *enemyGetPadProp(void);
void propDropBagOnDrop(void *chr, void *pad, Prop *p);

void droppingPickupPropTick(Prop *p) {
    PickupDropData *data = (PickupDropData *)p->door;
    DropPadProp *padProp;
    register int state __asm__("$4");
    register int mode __asm__("$3");

    if (p->attached != 0 || p->attachUnk2 != 0 || data == 0) {
        return;
    }
    state = data->state;
    if (state != 2 || p->ob->mtx == 0) {
        return;
    }
    data->timer -= updateframesi;
    if (data->timer <= 0) {
        mode = data->mode;
        if (mode == state) {
            soundStart(196, p->pos);
            if (curgameparms[18] != 7) {
                p->unk1e8 = 1;
#ifdef VERSION_EU
                p->unk1ec = 600;
#else
                p->unk1ec = 720;
#endif
            }
            p->pitch = 0;
            p->rollOffset = 90.0f;
            mode = data->mode;
        } else if (mode == 1) {
            p->pitch = 0;
            p->rollOffset = 0;
        }
        p->pos[0] = data->restPos[0];
        data->state = 1;
        {
            register float restY __asm__("$f1") = data->restPos[1];

            p->pos[1] = restY;
        }
        data->unk36 = data->padIndex;
        /* Keep the mode test's 1 in $2 below the state store so both share one load. */
        __asm__ volatile ("");
        p->pos[2] = data->restPos[2];
        {
            register int one __asm__("$2") = 1;

            if (mode != one) {
                return;
            }
        }
        padProp = enemyGetPadProp();
        if (padProp == 0) {
            return;
        }
        if (data->padIndex >= 0) {
            dropPads[data->padIndex].flags &= 0xfffeffff;
        }
        data->padIndex = -1;
        propDropBagOnDrop(chrinfo + data->chrIndex * 4624, padProp->pad, p);
        return;
    }
    p->pos[0] += p->fpos[0] * updateframesf;
    p->pos[1] += p->fpos[1] * updateframesf;
    p->pos[2] += p->fpos[2] * updateframesf;
    p->pitch += data->spin[0] * updateframesf;
    p->yaw += data->spin[1] * updateframesf;
    p->rollOffset += data->spin[2] * updateframesf;
}
typedef struct {
    int number;
    unsigned char pad4[256];
    int gun;
    unsigned char pad108[356];
    int ammo[15];
    int pad;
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
    int unk24;
    int unk28;
    unsigned char pad2c[8];
    float target[3];
    int padnum;
    int unk44;
    int number;
    int frames;
    float step[3];
} PdData;

#ifdef VERSION_US_1_1
#define DROP_ATTACH_OFFSET 548
#else
#define DROP_ATTACH_OFFSET 564
#endif

extern PdGun guns[];
extern PdPad *pdPads __asm__("levelpads");
int lvIsValidGunCombo(int gun);
int findpadslinked2pad(int pad, int *list, int max);
int checkInFront(void *prop, float *pos, float angle);
Prop *propNewPickup(int id, int type, float height, int quantity, int flags,
        float x, float y, float z, float f4, float f5, float f6, float f7, int a4, int a5, int a6);

void propDrop(Prop *p, PdChr *chrArg, int *thrown) {
    register PdChr *chr __asm__("$22") = chrArg;
    register int numVisible __asm__("$21");
    Prop *parent = (Prop *)p->attached->chr;
    PdData *data;
    float delta[3];
    int linked[20];
    int visible[20];
    int count;
    int i;
    float best;
    float yOffset;

    if (!(parent->flags10 & 0x80) && (parent->flags10 & 0x0f000000)) {
        p->pos[0] = parent->pos[0] + *(float *)((unsigned char *)p + DROP_ATTACH_OFFSET);
        p->pos[1] = parent->pos[1] + *(float *)((unsigned char *)p + DROP_ATTACH_OFFSET + 4);
        p->pos[2] = parent->pos[2] + *(float *)((unsigned char *)p + DROP_ATTACH_OFFSET + 8);
    }
    if (thrown != 0) {
        Prop *pickup = 0;

        if ((unsigned int)(chr->gun - 1) < 32) {
            lvIsValidGunCombo(chr->gun);
            if ((unsigned int)(chr->gun - 1) < 32 && lvIsValidGunCombo(chr->gun)) {
                int id = *thrown;

                switch (id) {
                case 14:
                case 15:
                case 16:
                case 18:
                case 25:
                    break;
                default: {
                    register int off __asm__("$2") = id * 400;
                    register char *table __asm__("$3") = (char *)guns;
                    int type;
                    int ammo;

                    __asm__("addu %0,%0,%1" : "+r" (table) : "r" (off));
                    type = ((PdGun *)table)->ammoType;
                    {
                        register char *slot __asm__("$2");

                        __asm__("sll %0,%1,2\n\taddu %0,%2,%0" : "=&r" (slot) : "r" (type), "r" (chr));
                        ammo = *(int *)(slot + 620);
                    }

                    if (ammo > 0) {
                        pickup = propNewPickup(p->id, 2, 0.0f, chr->gun, 0, p->pos[0], p->pos[1], p->pos[2],
                                0.0f, 0.0f, 0.0f, 0.15f, type, ammo, 1);
                    }
                    break;
                }
                }
            }
        }
        propDelete(p);
        p = pickup;
    } else {
        p->pitch = 0;
        p->attachUnk1 = -1;
        p->yaw = 0;
        p->rollOffset = 0;
        p->attached = 0;
        p->attachUnk2 = 0;
    }
    if (p == 0) {
        return;
    }
    p->mode = 2;
    p->flags10 &= ~0x80;
    p->flags10 &= ~0x40000000;
    data = (PdData *)p->door;
    numVisible = 0;
    i = 0;
    p->ob->flags = 0;
    obInstSetAnim(p->ob, 0, 0.0f);
    data->unk44 = 2;
    data->number = chr->number;
    data->padnum = -1;
    best = 10000.0f;
    count = findpadslinked2pad(chr->pad, linked, 19);
    linked[count] = chr->pad;
    count++;
    for (; i < count; i++) {
        PdPad *pad = &pdPads[linked[i]];

        if (pad->pos[1] - p->pos[1] <= 0.2f && checkInFront(chr->prop, pad->pos, 0.0f)) {
            visible[numVisible++] = linked[i];
        }
    }
    for (i = 0; i < numVisible; i++) {
        PdPad *pad = &pdPads[visible[i]];

        {
        float dx = pad->pos[0] - p->pos[0];
        float dy = pad->pos[1] - p->pos[1];
        float dz = pad->pos[2] - p->pos[2];
        float dist = dx * dx + dy * dy + dz * dz;

        if (dist < best && dist < 14.0f && !(pad->flags & 0x10000)) {
            data->padnum = visible[i];
            best = dist;
        }
        }
    }
    if (data->padnum == -1) {
        data->padnum = chr->pad;
        best = 10000.0f;
        for (i = 0; i < count; i++) {
            PdPad *pad = &pdPads[linked[i]];
            float dx = pad->pos[0] - p->pos[0];
            float dy = pad->pos[1] - p->pos[1];
            float dz = pad->pos[2] - p->pos[2];
            float dist = dx * dx + dy * dy + dz * dz;

            if (dist < best) {
                data->padnum = linked[i];
                best = dist;
            }
        }
    }
    if (thrown == 0) {
        p->flags10 |= 3;
        if (data->padnum != data->unk28) {
            p->flags10 |= 0x40;
        } else {
            p->flags10 &= ~0x40;
        }
        data->unk24 = data->padnum;
    }
    pdPads[data->padnum].flags |= 0x10000;
    {
        PdPad *pad = &pdPads[data->padnum];

        data->target[0] = pad->pos[0];
        data->target[1] = pad->pos[1] + data->yOffset;
        data->target[2] = pad->pos[2];
    }
    delta[0] = data->target[0] - p->pos[0];
    delta[1] = data->target[1] - p->pos[1];
    delta[2] = data->target[2] - p->pos[2];
    if (thrown) {
        data->frames = 20;
    } else {
        data->frames = 10;
    }
    p->fpos[0] = delta[0] / (float)data->frames;
    p->fpos[2] = delta[2] / (float)data->frames;
    p->fpos[1] = delta[1] / (float)data->frames;
    data->step[0] = p->fpos[0] * 50.0f;
    data->step[1] = p->fpos[1] * 50.0f;
    data->step[2] = p->fpos[2] * 50.0f;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/lit4.0104_0108.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/lit4.0108_010c.s\"");
#endif
void propUnattach(Prop *p) {
    p->attachUnk1 = -1;
    p->flags10 &= ~0x40000000;
    p->attached = 0;
    p->attachUnk2 = 0;
    if (p->ob != 0 && p->ob->mtx != 0) {
        int i;
        for (i = 0; i < p->ob->model->unk4; i++) {
            sceVu0UnitMatrix((float *)p->ob->mtx + i * 16);
        }
    }
}
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
#ifdef VERSION_US_1_1
        ".set propTickPi, pivotPi + 0xf8\n"
#else
        ".set propTickPi, pivotPi + 0xfc\n"
#endif
        ".popsection");
extern float propTickPi;
extern float s_PropCentrePos[][3];
extern int gameframe;

typedef struct {
    PropObModel *model;
    void *mtx[5];
    void *light[2];
    unsigned char pad20[216];
    void *overridePtrs;
} PropTickOb;

char *memdbAlloc(int size);
void animUpdate(void *ob);
void pickupPropTick(Prop *p);
void headPropTick(Prop *p);
void doorPropTick(Prop *p);
void chrPropTick(Prop *p);
void specialPropTick(Prop *p);
void carPropTick(Prop *p);
void remotePropTick(Prop *p);
void waterPropTick(Prop *p);
void corpsePropTick(Prop *p);
void droppingPickupPropTick(Prop *p);
void gunPropTick(void);
void matrixRotY(float matrix[4][4], float angle);
void propCalculateFloors(Prop *p, int animated);

void propTickBefore(void) {
    int i;

    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        int size;

        if ((int)p->flags10 < 0) {
            continue;
        }
        size = ((PropTickOb *)p->ob)->model->unk4;
        if (size == 0) {
            PropTickOb *ob = (PropTickOb *)p->ob;

            ob->mtx[0] = 0;
            ob->mtx[1] = 0;
            ob->mtx[2] = 0;
            ob->mtx[3] = 0;
            ob->mtx[4] = 0;
        } else {
            size <<= 6;
            size += 15;
            size &= 0xfffffff0U;
            ((PropTickOb *)p->ob)->mtx[0] = memdbAlloc(size);
            ((PropTickOb *)p->ob)->mtx[1] = memdbAlloc(size);
            ((PropTickOb *)p->ob)->mtx[2] = memdbAlloc(size);
            ((PropTickOb *)p->ob)->mtx[3] = memdbAlloc(size);
            ((PropTickOb *)p->ob)->mtx[4] = memdbAlloc(size);
            p->flags10 &= ~0x100;
        }
        if (((PropTickOb *)p->ob)->model->lightCount != 0) {
            int lightSize = ((PropTickOb *)p->ob)->model->unk4;

            if (lightSize == 0 || !(p->flags10 & 0xf000000)) {
                lightSize = 64;
            } else {
                lightSize <<= 6;
                lightSize += 15;
                lightSize &= 0xfffffff0U;
            }
            ((PropTickOb *)p->ob)->light[0] = memdbAlloc(lightSize);
            ((PropTickOb *)p->ob)->light[1] = memdbAlloc(64);
        }
        if (((PropTickOb *)p->ob)->overridePtrs != 0) {
            nullOverridePointers(p);
        }
    }
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        void *ob = p->ob;
        float matrix[4][4];
        float centre[3];
        register float yaw __asm__("$f1");
        int type;

        if (!(p->flags10 & 0x80000100)) {
            if (p->attached == 0) {
                switch (p->type) {
                case 64:
                    droppingPickupPropTick(p);
                    break;
                case 2048:
                    headPropTick(p);
                    break;
                }
            }
            if (!(p->flags10 & 0x80000100)) {
                if (p->attached == 0 && p->type == 64 && (p->flags10 & 2)) {
                    if (*(int *)p->door == 16 && !(p->flags10 & 0x100) && gameframe >= 6) {
                        p->flags10 |= 1;
                    }
                    if (p->flags10 & 1) {
                        pickupPropTick(p);
                    }
                }
                if (!(p->flags10 & 0x80000100) && p->attached == 0) {
                    animUpdate(ob);
                    type = p->type;
                    if (type == 64) goto ticked;
                    if (type >= 65) goto high;
                    if (type == 4) goto door;
                    if (type < 5) goto ticked;
                    if (type == 16) goto gun;
                    if (type >= 17) goto ticked;
                    if (type == 8) goto chr;
                    goto ticked;
high:
                    if (type == 512) goto remote;
                    if (type >= 513) goto higher;
                    if (type == 128) goto special;
                    if (type == 256) goto car;
                    goto ticked;
higher:
                    if (type == 2048) goto ticked;
                    if (type >= 2049) goto highest;
                    if (type == 1024) goto water;
                    goto ticked;
highest:
                    if (type != 4096) goto ticked;
                    corpsePropTick(p);
                    goto ticked;
car:
                    carPropTick(p);
                    goto ticked;
special:
                    specialPropTick(p);
                    goto ticked;
door:
                    doorPropTick(p);
                    goto ticked;
chr:
                    chrPropTick(p);
                    goto ticked;
gun:
                    ((void (*)(Prop *))gunPropTick)(p);
                    goto ticked;
remote:
                    remotePropTick(p);
                    goto ticked;
water:
                    waterPropTick(p);
ticked:
                    p->flags = 0;
                    if (p->pos[0] == p->previousPos[0] && p->pos[1] == p->previousPos[1]
                        && p->pos[2] == p->previousPos[2] && (yaw = p->yaw) == p->previousYaw) {
                        goto rotate;
                    }
                    propCalculateWalls(p, 1);
                    propCalculateFloors(p, 1);
                    yaw = p->yaw;
                    p->flags = 0;
                    goto rotate;
                }
            }
        }
        yaw = p->yaw;
rotate:
        __asm__ volatile("");
        {
            register float angle __asm__("$f12") = propTickPi;
            register float half __asm__("$f0") = 180.0f;

            angle = yaw * angle;
            matrixRotY(matrix, angle / half);
        }
        centre[0] = s_PropCentrePos[p->id][0];
        centre[1] = s_PropCentrePos[p->id][1];
        centre[2] = s_PropCentrePos[p->id][2];
        matrixVecMulAligned((float *)matrix, centre);
        p->boundsCenter[0] = centre[0];
        p->boundsCenter[1] = centre[1];
        p->boundsCenter[2] = centre[2];
    }
}
void propAttachUpdate(Prop *p);
void headPropTick(Prop *p);
void chrPropTickAfter(Prop *p);
void obInstLightUpdate(PropOb *ob);

/* Each pass loads its lighting mask into a callee-saved register. Keep the
 * inlined lighting update on the same register across the callback. */
static __inline__ void propUpdateObjectLighting(Prop *p, int attached) {
    PropOb *ob = p->ob;
    if (ob->model->lightCount != 0) {
        register PropObDefinition *definition __asm__("$3") = ob->definition;
        register unsigned int flags __asm__("$3");
        register int updated __asm__("$5");
        register unsigned int lightFlags __asm__("$2");
        __asm__("" : "+r"(definition));
        flags = definition->flags;
        __asm__("" : "+r"(flags));
        if (attached) {
            register unsigned int lightMask __asm__("$20");
            __asm__("" : "=r"(lightMask));
            lightFlags = flags & lightMask;
        } else {
            register unsigned int lightMask __asm__("$21");
            __asm__("" : "=r"(lightMask));
            lightFlags = flags & lightMask;
        }
        __asm__("daddu %0,$0,$0" : "=r"(updated) : "r"(lightFlags));
        if (lightFlags) {
            register unsigned int disabled __asm__("$2");
            __asm__("" : "+r"(flags));
            disabled = flags & 0x100;
            __asm__("" : "+r"(disabled));
            if (!disabled && currentplayer->updateLights) {
                obInstLightUpdate(ob);
                updated = 1;
            }
        }
        if (!updated) {
            ((volatile PropOb *)p->ob)->lightData[1] = 0.0f;
            ((volatile PropOb *)p->ob)->lightData[0] = 0.0f;
        }
    }
}

void propTickAfter(void) {
    register int i __asm__("$17");
    register int count __asm__("$4") = num_props;
    register unsigned int offset __asm__("$19");
    __asm__("" : "+r"(count));
    i = 0;
    if (count > 0) {
        register unsigned int skip __asm__("$18") = 0x80000000;
        register int characterType __asm__("$20");
        register unsigned int mask __asm__("$21") = 0xf000000;
        __asm__("" : "+r"(skip));
        __asm__("" : "+r"(mask));
        __asm__("ori %0,%0,0x100" : "+r"(skip) : "r"(mask));
        __asm__("addiu %0,$0,8" : "=r"(characterType) : "r"(skip));
        __asm__("daddu %0,$0,$0" : "=r"(offset) : "r"(characterType));
        do {
            Prop *p = (Prop *)((unsigned char *)levelprops + offset);
            if (p->flags10 & skip || p->attached != 0) {
                goto nextUnattached;
            }
            if (p->handlers[5].fn != 0) {
                ((void (*)(Prop *, void *))p->handlers[5].fn)(p, p->handlers[5].data);
            }
            propUpdateObjectLighting(p, 0);
            __asm__("" : : "r"(mask));
            propUpdate(p);
            count = num_props;
            if (p->type == characterType) {
                chrPropTickAfter(p);
                count = num_props;
            }
nextUnattached:
            i++;
            __asm__("" : "+r"(count));
            offset += sizeof(Prop);
        } while (i < count);
    }
    __asm__("" : "+r"(count));
    i = 0;
    if (count > 0) {
        register unsigned int skip __asm__("$18") = 0x80000000;
        register int headType __asm__("$21");
        register unsigned int mask __asm__("$20");
        offset = 0;
        __asm__("ori %0,%0,0x100" : "+r"(skip) : "r"(offset));
        __asm__("addiu %0,$0,2048" : "=r"(headType) : "r"(skip));
        __asm__("lui %0,0xf00" : "=r"(mask) : "r"(headType));
        __asm__("" : "+r"(headType), "+r"(mask) : "r"(skip));
        do {
            Prop *p = (Prop *)((unsigned char *)levelprops + offset);
            if (p->flags10 & skip || p->attached == 0) {
                goto nextAttached;
            }
            propAttachUpdate(p);
            if (p->type == headType) {
                headPropTick(p);
            }
            if (p->handlers[5].fn != 0) {
                ((void (*)(Prop *, void *))p->handlers[5].fn)(p, p->handlers[5].data);
            }
            propUpdateObjectLighting(p, 1);
            __asm__("" : : "r"(mask));
            propUpdate(p);
            count = num_props;
            if (p->flags & 4) {
                propUnattach(p);
                count = num_props;
            }
nextAttached:
            i++;
            __asm__("" : "+r"(count));
            offset += sizeof(Prop);
        } while (i < count);
    }
}
int joyNewBut(int joy);

void propTickPlayer(void) {
    int i;
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        if ((*(const unsigned long long *)&p->flags10 & 0x80000004ULL) == 4) {
            if (joyNewBut(currentplayer->joynum) & currentplayer->actionButton) {
                float dx = currentplayer->position[0] - p->pos[0];
                float dy = currentplayer->position[1] - p->pos[1];
                float dz = currentplayer->position[2] - p->pos[2];
                if (dx * dx + dy * dy + dz * dz < 6.25f) {
                    PropHandler *handler = &p->handlers[2];
                    p->flags |= 1;
                    if (handler->fn != 0) {
                        ((void (*)(Prop *, void *))handler->fn)(p, handler->data);
                    }
                }
            }
        }
    }
}
void propGfxRoomPreproc(void) {
    int i;
    for (i = 212; i >= 0; i--) {
        p_numroomprops[i] = 0;
    }
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        if (viewbg == 0 && p->type == 2) {
            continue;
        }
        if (p_numroomprops[p->room] < 100
#ifndef VERSION_US_1_1
            && (unsigned int)p->room < 214
#endif
        ) {
            p_roomprops[p->room][p_numroomprops[p->room]++] = p;
        }
    }
}
typedef struct {
    int x0;
    int x1;
    int xCenter;
    int width;
    int halfWidth;
    int y0;
    int y1;
} PropWindow;

extern PropWindow window;
void dlSetClip(int x0, int y0, int x1, int y1);
void obInstGfx(PropOb *ob, int renderPass);

void propGfxRoom(int room, int renderPass) {
    int i;
    for (i = 0; i < p_numroomprops[room]; i++) {
        Prop *p = p_roomprops[room][i];
        if ((*(const unsigned long long *)&p->flags10 & 0x80000001ULL) == 1) {
            if (p->id == 310) {
                dlSetClip(window.x0, window.y0, window.x1, window.y1);
            }
            obInstGfx(p->ob, renderPass);
        }
    }
}
typedef struct {
    unsigned char pad0[72];
    float *pivot;
} AttachPart;

void sceVu0CopyMatrix(void *m0, void *m1);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void matrixTrans(void *m, float x, float y, float z);
void matrixRotZXY(float *matrix, float x, float y, float z);
void matrixTransRotZXY(float *matrix, float x, float y, float z, float rx, float ry, float rz);

typedef struct {
#ifdef VERSION_US_1_1
    unsigned char pad0[548];
#else
    unsigned char pad0[564];
#endif
    float pos[3];
} AttachProp;
#define ATTACH_POS(p) (((AttachProp *)(p))->pos)
#define ATT(p) ((PropOb *)(p)->attached)
#define OWNER(p) ((Prop *)ATT(p)->definition)

void propAttachUpdate(Prop *p) {
    float tmp[4][4];
    float unused[4][4];
    float spin[4][4];
    int i;

    if ((OWNER(p)->flags10 & 0x80) || !(OWNER(p)->flags10 & 0x0f000000) || ATT(p)->mtx == 0) {
        for (i = 0; i < p->ob->model->unk4; i++) {
            sceVu0UnitMatrix((float *)p->ob->mtx + i * 16);
        }
        p->pos[0] = OWNER(p)->pos[0];
        p->room = OWNER(p)->room;
        p->pos[1] = OWNER(p)->pos[1] + 0.75f;
        p->pos[2] = OWNER(p)->pos[2];
        ATTACH_POS(p)[0] = p->pos[0];
        ATTACH_POS(p)[1] = p->pos[1];
        ATTACH_POS(p)[2] = p->pos[2];
        return;
    }
    sceVu0CopyMatrix(p->ob->mtx, (float *)ATT(p)->mtx + p->attachUnk1 * 16);
    switch (p->type) {
    case 16:
    case 32:
        if (p->attachUnk2 & 1) {
            matrixTransRotZXY((float *)tmp, 0.115f, -0.0431f, 0.00251f, 3.1415927f, -1.5707964f, 0.0f);
        } else if (p->attachUnk2 & 2) {
            matrixTransRotZXY((float *)tmp, 0.115f, -0.0431f, -0.00251f, 3.1415927f, -1.5707964f, 0.0f);
        }
        break;
    case 64:
        matrixTransRotZXY((float *)tmp, 0.148f, -0.02415f, -0.026f, 1.5707964f, -1.2913691f, 0.0f);
        break;
    case 1:
    case 2048:
        sceVu0UnitMatrix((float *)tmp);
        break;
    }
    sceVu0MulMatrix(p->ob->mtx, p->ob->mtx, tmp);
    p->pos[0] = OWNER(p)->pos[0];
    p->pos[1] = OWNER(p)->pos[1];
    p->pos[2] = OWNER(p)->pos[2];
    p->pitch = OWNER(p)->pitch;
    p->yaw = OWNER(p)->yaw;
    p->rollOffset = OWNER(p)->rollOffset;
    for (i = 1; i < p->ob->model->unk4; i++) {
        sceVu0UnitMatrix((float *)p->ob->mtx + i * 16);
    }
    {
        float *m = (float *)p->ob->mtx;

        ATTACH_POS(p)[0] = m[12];
        ATTACH_POS(p)[1] = m[13];
        ATTACH_POS(p)[2] = m[14];
        if (p->type == 32 && (unsigned int)(p->id - 374) >= 5 && p->id != 385) {
            PropObModel *model = p->ob->model;
            AttachPart *part = (AttachPart *)((char *)model - model->numparts * 80);

            if (((PropPart *)part)->unk7 > 0 && model->numparts >= 2) {
                float *pivot = part->pivot;
                float *bone = m + 16;

                matrixTrans(spin, pivot[0], pivot[1], pivot[2]);
                sceVu0MulMatrix(bone, bone, spin);
                matrixRotZXY((float *)spin, 0.0f, 0.0f,
                        (float)(unsigned int)newrnd() * 2.3283064e-10f * 360.0f * 3.1415927f / 180.0f);
                sceVu0MulMatrix(bone, bone, spin);
                matrixTrans(spin, -pivot[0], -pivot[1], -pivot[2]);
                sceVu0MulMatrix(bone, bone, spin);
            }
        }
    }
    p->room = ((Prop *)((PropOb *)p->attached)->definition)->room;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/lit4.0148_01c0.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/lit4.014c_01c8.s\"");
#endif
void propSetAttached(Prop *p, Prop *parent, int a2, int a3) {
    p->flags10 = (p->flags10 & ~0x20) | 0x40000000;
    p->mode = 3;
    p->attachUnk1 = a2;
    p->attachUnk2 = a3;
    p->attached = parent;
    p->room = parent->chr->room;
}
void propSetMtxRoll(Prop *p, PropOb *ob, const float pos[3], float roll, float yaw) {
    p->roll = roll;
    p->unk5c = 0.0f;
    p->fpos[0] = pos[0];
    p->mode = 4;
    p->ob->model->unk4 = 1;
    p->fpos[1] = pos[1];
    p->fpos[2] = pos[2];
}
Prop *propGetNext(Prop *p, int type) {
    int wraps = 0;
    Prop *end = &levelprops[num_props - 1];
    Prop *cur = p ? p : levelprops;
    cur++;
    if (cur > end) {
        cur = levelprops;
        wraps = 1;
    }
    while (wraps < 4) {
        if (cur == p) {
            return 0;
        }
        if (cur->type == type || (type == -1 && cur->type != 2)) {
            return cur;
        }
        cur++;
        if (cur > end) {
            cur = levelprops;
            wraps++;
        }
    }
    return 0;
}

Prop *propGetNum(int id) {
    int n = num_props;
    Prop *p = levelprops;
    while (n > 0 && p->id != id) {
        p++;
        n--;
    }
    return n ? p : 0;
}
__asm__(".include \"asm/fn/propLineTestRoom.s\"");
__asm__(".include \"asm/fn/MoveTestPropWalls.s\"");
__asm__(".include \"asm/fn/propMoveTestRoom.s\"");
extern const float noPropFloor[3];
float moveFindFloorHeight(int floors, int numFloors, float *position, int *flags);

float propFindFloorHeightRoom(int room, float *position, int *flags, void **floorProp) {
    float highest = noPropFloor[0];
    int bestFlags = 0;
    Prop *bestProp = 0;
    int currentFlags;
    int group;

    for (group = 0; group < 2; group++) {
        Prop **props;
        int count;
        int i;

        if (group == 0) {
            props = s_PropsDoCollisionsCanNotPush;
            count = s_NumPropsDoCollisionsCanNotPush;
        } else {
            props = s_PropsDoCollisionsCanPush;
            count = s_NumPropsDoCollisionsCanPush;
        }
        for (i = 0; i < count; i++) {
            Prop *p = props[i];
            if (p != 0 && (p->flags10 & 0x20) && (p->room == room || p->type == 256)
                    && p->floorList != 0) {
                float height = moveFindFloorHeight(p->floorList, 0, position, &currentFlags);
                if (height > highest) {
                    highest = height;
                    bestFlags = currentFlags;
                    bestProp = p;
                }
            }
        }
    }
    if (flags != 0) {
        *flags = bestFlags;
    }
    if (floorProp != 0) {
        *floorProp = bestProp;
    }
    return highest;
}
int bgPortalCrossed(float *start, float *direction, int room, int previous, int flags);
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int max);
void bgGlassSwipeTestRoom(int room, Prop *p, const float *origin, const float *a, const float *b);
int bgLineTest(int room, const float *origin, const float *direction, int type,
        float *distance, float *normal, int index, int flags, int arg8, int arg9);

int propSwipeTest(Prop *p, float *pos, float *a, float *b, float *hitPos, float *hitNormal) {
    float bb[2][3];
    int rooms[24];
    float hit[3];
    float normal[3];
    float delta[3];
    float start[3];
    float direction[3];
    int room = p->room;
    int previous = 0;
    int newRoom = 0;
    int count;
    int result;
    int i;
    unsigned char *source = *(unsigned char **)((unsigned char *)p + 356);

    if (source != 0) {
        start[0] = *(float *)(source + 152);
        start[1] = *(float *)(source + 156);
        start[2] = *(float *)(source + 160);
    } else {
        unsigned char *chr = (unsigned char *)p->door;

        start[0] = *(float *)(chr + 2808);
        start[1] = *(float *)(chr + 2812);
        start[2] = *(float *)(chr + 2816);
    }
    direction[0] = pos[0] - start[0];
    direction[1] = pos[1] - start[1];
    direction[2] = pos[2] - start[2];
    while (room != previous) {
        newRoom = bgPortalCrossed(start, direction, room, previous, 0);
        previous = room;
        room = newRoom;
    }
    for (i = 0; i < 3; i++) {
        if (pos[i] < a[i] && pos[i] < b[i]) {
            bb[0][i] = pos[i];
        } else if (a[i] < b[i]) {
            bb[0][i] = a[i];
        } else {
            bb[0][i] = b[i];
        }
        if (pos[i] > a[i] && pos[i] > b[i]) {
            bb[1][i] = pos[i];
        } else if (a[i] > b[i]) {
            bb[1][i] = a[i];
        } else {
            bb[1][i] = b[i];
        }
    }
    count = bgFloorBBIntersectionXZ(bb[0], rooms, 20);
    for (i = 0; i < count; i++) {
        bgGlassSwipeTestRoom(rooms[i], p, pos, a, b);
    }
    delta[0] = b[0] - pos[0];
    delta[1] = b[1] - pos[1];
    delta[2] = b[2] - pos[2];
    p->flags10 &= ~0x20;
    result = bgLineTest(newRoom, pos, delta, 0, hit, normal, 0, 0, 0, 0);
    p->flags10 |= 0x20;
    if (result) {
        if (hitPos) {
            hitPos[0] = hit[0];
            hitPos[1] = hit[1];
            hitPos[2] = hit[2];
        }
        if (hitNormal) {
            hitNormal[0] = normal[0];
            hitNormal[1] = normal[1];
            hitNormal[2] = normal[2];
        }
    }
    return result;
}
__asm__(".include \"asm/fn/propDamage.s\"");
extern const float propKillDamage[];

void propKill(Prop *p) {
    if (p->type == 8) {
        ((DestructibleData *)p->door)->damageState = 0;
        propDamage(p, propKillDamage[0], 0, p->pos, -1, 0, 0, 0, 2);
    }
}
int propInPropList(Prop *p) {
    int i;
    for (i = 0; i < num_props; i++) {
        if (&levelprops[i] == p) {
            return 1;
        }
    }
    return 0;
}
typedef struct {
    unsigned char pad0[12];
    float position[3];
    unsigned char pad18[4];
} PickupPad;

extern PickupPad *levelpads;
int padNumFromExtref(int extref);
Prop *propNewPickup(int id, int type, float height, int quantity, int flags,
        float x, float y, float z, float f4, float f5, float f6, float f7, int a4, int a5, int a6);

Prop *propNewPickupOnPadExtref(int id, int type, int quantity, int flags, int extref,
        int a5, int a6, int a7, float height, float f1, float f2, float f3, float f4) {
    int padIndex = padNumFromExtref(extref);
    unsigned int offset = padIndex * sizeof(PickupPad);
    PickupPad *pad = (PickupPad *)(offset + (unsigned int)levelpads);
    Prop *p = propNewPickup(id, type, height, quantity, flags,
            pad->position[0], pad->position[1], pad->position[2], f1, f2, f3, f4, a5, a6, a7);
    int *pickup = (int *)p->door;

    pickup[9] = padIndex;
    pickup[10] = padIndex;
    return p;
}
void pickupposPreload(void) {
    preloadAddTexName(pickupPositionTexture, 0);
}

void pickupposRestart(void) {
    PickupPreloadTexture *texture = preloadGetTexName(pickupPositionTexture);
    num_pickuppos = 0;
    pickuppos_texnum = texture->texnum;
}
void pickupposReset(void) {
    pickupposRestart();
}

__asm__(".include \"asm/fn/pickupposAdd.s\"");
__asm__(".include \"asm/fn/pickupposGfx.s\"");
extern const volatile float pickupHeightMode7, pickupHeightType8;
extern const float pickupHeightRaised, pickupHeightDefault;

static float pickupGetExtraHeight(int propNum, int pickupType) {
    if ((unsigned int)(propNum - 342) < 11 && curgameparms[18] == 7) {
        return pickupHeightMode7;
    }
#ifndef VERSION_US_1_1
    if (pickupType == 8) {
        return pickupHeightType8;
    }
#endif
    if (curgameparms[18] == 7) {
        return 0.0f;
    }
    if (pickupType == 2 && (unsigned int)(propNum - 342) >= 11) {
        if (
#ifndef VERSION_US_1_1
                propNum == 360 ||
#endif
                propNum == 381 || propNum == 364) {
            return pickupHeightRaised;
        }
        return pickupHeightDefault;
    }
    return 0.0f;
}
__asm__(".include \"asm/fn/propNewPickup.s\"");
void pickupPropDelete(Prop *p) {
    if (p == 0) {
        return;
    }
    if (p->door != 0 && ((int *)p->door)[23] != -1) {
        tmpPickupDataUsed[((int *)p->door)[23]] = 0;
    }
    propDelete(p);
}
typedef struct {
    float m[4][4];
} CorpseMtx;

typedef struct {
    unsigned char pad0[32];
    void *unk32[2];
    float unk40[2][3];
    float unk64[2][3];
    unsigned char pad88[8];
    CorpseMtx mtx96;
    CorpseMtx mtx160;
    float unk224[3];
    int unk236[2];
    unsigned char pad244[48];
    unsigned short unk292;
} CorpseOb;

typedef struct {
    int index;
    float unk4;
    float unk8;
    float unkc;
} CorpseData;

extern CorpseData corpseDataSlots[30] __asm__("corpseData");
void sceVu0CopyMatrix(void *dst, void *src);

#define CF(p, o) (*(float *)((unsigned char *)(p) + (o)))
#define CI(p, o) (*(int *)((unsigned char *)(p) + (o)))
#define CH(p, o) (*(unsigned short *)((unsigned char *)(p) + (o)))

Prop *propNewCorpse(Prop *old) {
#ifdef VERSION_US_1_1
    Prop *p = propNewAt(old->id, old->pos[0], old->pos[1], old->pos[2], old->yaw);
    unsigned char *chr = *(unsigned char **)((unsigned char *)old + 352);
#else
    unsigned char *chr = *(unsigned char **)((unsigned char *)old + 352);
    Prop *p = propNewAt(old->id, old->pos[0], old->pos[1], old->pos[2], old->yaw);
#endif
    CorpseOb *src;
    CorpseOb *dst;
    CorpseData *data;
    int index;
    int i;

    if (old->flags10 & 0x10000000) {
        p->flags10 |= 0x10000000;
    }
    CF(p, 36) = CF(old, 36);
    CF(p, 40) = CF(old, 40);
    CF(p, 44) = CF(old, 44);
    CF(p, 60) = CF(old, 60);
    CF(p, 64) = CF(old, 64);
    CF(p, 68) = CF(old, 68);
    CF(p, 72) = CF(old, 72);
    CF(p, 76) = CF(old, 76);
    CF(p, 88) = CF(old, 88);
    CF(p, 80) = CF(old, 80);
    CF(p, 84) = CF(old, 84);
    CF(p, 88) = CF(old, 88);
    CF(p, 92) = CF(old, 92);
    CF(p, 96) = CF(old, 96);
    CF(p, 100) = CF(old, 100);
    CF(p, 104) = CF(old, 104);
    CF(p, 108) = CF(old, 108);
    CF(p, 112) = CF(old, 112);
    CF(p, 116) = CF(old, 116);
    CF(p, 120) = CF(old, 120);
    CF(p, 124) = CF(old, 124);
    CF(p, 128) = CF(old, 128);
    CF(p, 132) = CF(old, 132);
    CI(p, 136) = CI(old, 136);
    CI(p, 140) = CI(old, 140);
    sceVu0CopyMatrix((unsigned char *)p + 208, (unsigned char *)old + 208);
    sceVu0CopyMatrix((unsigned char *)p + 272, (unsigned char *)old + 272);
    CI(p, 336) = CI(old, 336);
    CI(p, 340) = CI(old, 340);
    CI(p, 344) = CI(old, 344);
    CI(p, 348) = CI(old, 348);
    CI(p, 540) = CI(old, 540);
    CH(p, 544) = CH(old, 544);
    CH(p, 546) = CH(old, 546);
#ifndef VERSION_US_1_1
    CI(p, 548) = CI(old, 548);
    CF(p, 552) = CF(old, 552);
    CF(p, 556) = CF(old, 556);
    CF(p, 560) = CF(old, 560);
#endif
    ((CorpseOb *)p->ob)->mtx96 = ((CorpseOb *)old->ob)->mtx96;
    ((CorpseOb *)p->ob)->mtx160 = ((CorpseOb *)old->ob)->mtx160;
    src = (CorpseOb *)old->ob;
    dst = (CorpseOb *)p->ob;
    dst->unk292 = src->unk292;
    dst->unk224[0] = src->unk224[0];
    dst->unk224[1] = src->unk224[1];
    dst->unk224[2] = src->unk224[2];
    dst->unk236[0] = src->unk236[0];
    dst->unk236[1] = src->unk236[1];
    dst->unk32[0] = src->unk32[0];
    dst->unk32[1] = src->unk32[1];
    {
        int a;
        int b;

        for (a = 0; a < 2; a++) {
            for (b = 0; b < 3; b++) {
                dst->unk64[a][b - 6] = src->unk64[a][b - 6];
                dst->unk64[a][b] = src->unk64[a][b];
            }
        }
    }
    p->type = 4096;
    for (i = 0; i < 30; i++) {
        if (corpseDataUsed[i] == 0) {
            corpseDataUsed[i] = 1;
            index = i;
            p->door = (DoorData *)&corpseDataSlots[i];
            break;
        }
    }
    if (i == 30) {
        propDelete(p);
        return 0;
    }
    data = (CorpseData *)p->door;
    data->index = index;
    data->unk4 = CF(chr, 2968);
    data->unk8 = CF(chr, 2972);
    p->flags10 &= ~1;
    data->unkc = CF(chr, 2840);
    return p;
}
#undef CF
#undef CI
#undef CH

void propDeleteCorpse(Prop *p) {
    if (p == 0) {
        return;
    }
    if (p->door != 0 && ((int *)p->door)[0] != -1) {
        corpseDataUsed[((int *)p->door)[0]] = 0;
    }
    propDelete(p);
}
typedef struct {
    int unk0;
    unsigned char pad4[20];
    float pos[3];
    unsigned char pad24[56];
    int unk5c;
} PropPickupData;

void propMakeVisible(Prop *p) {
    PropPickupData *d = (PropPickupData *)p->door;
    p->flags10 |= 3;
    if (p->type == 64 && d->unk5c == -1) {
        int t = d->unk0;
        if (t == 1 || t == 2 || t == 4 || t == 8 || t == 32) {
            float pos[3];
            pos[0] = d->pos[0];
            pos[1] = d->pos[1];
            pos[2] = d->pos[2];
            if (t == 8) {
                pos[1] += 0.5f;
            }
#ifdef VERSION_US_1_1
            obInstSetOverrideStates(p->ob, 4, -1, -1, 0);
            specialfxNewSpawn(6, pos, newrnd() & 3, 0, p);
#else
            if (isRoomVisibleByAnyPlayer(p->room)) {
                obInstSetOverrideStates(p->ob, 3, -1, -1, 0);
                specialfxNewSpawn(6, pos, newrnd() & 3, 0, p);
            }
#endif
        }
    }
}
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
} AnimPlayer;

extern Prop *stageprop[4];
void matrixroll(AnimMtx *matrix, float *axis, float angle);

#define ANIM_VIEW_DIRECT(n)                                                 \
    if (p->flags10 & (0x1000000 << (n))) {                                  \
        sceVu0MulMatrix(view, ((AnimPlayer *)players)[n].mtx, matrix);      \
        for (j = 0; j < ob->model->unk4; j++) {                             \
            sceVu0MulMatrix(ob->view[n][j], view, ob->mtx[j]);              \
        }                                                                   \
    }

#define ANIM_VIEW_MODE(n)                                                   \
    if (p->flags10 & (0x1000000 << (n))) {                                  \
        if (((int *)p)[34] == 1) {                                          \
            sceVu0MulMatrix(view, ((AnimPlayer *)players)[n].mtx, matrix);  \
        } else {                                                            \
            sceVu0CopyMatrix(view, matrix);                                 \
        }                                                                   \
        for (j = 0; j < ob->model->unk4; j++) {                             \
            sceVu0MulMatrix(ob->view[n][j], view, ob->mtx[j]);              \
        }                                                                   \
    }

void animMtxTick(void) {
    AnimMtx matrix;
    AnimMtx view;
    Prop *p;
    AnimOb *ob;
    int i;
    int j;

    for (i = 0; i < num_props; i++) {
        p = &levelprops[i];
        if ((int)p->flags10 < 0) {
            continue;
        }
        ob = (AnimOb *)p->ob;
        if (ob->mtx == 0) {
            continue;
        }
        if (p->type == 8 || p == stageprop[0]) {
            matrixTransRotY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
            ANIM_VIEW_DIRECT(0)
            ANIM_VIEW_DIRECT(1)
            ANIM_VIEW_DIRECT(2)
            ANIM_VIEW_DIRECT(3)
            continue;
        }
        if (ob->model->unk4 <= 0) {
            continue;
        }
        if (p->attached != 0) {
            continue;
        }
        if (p->mode == 4) {
            continue;
        }
        switch (p->mode) {
        case 0:
            sceVu0UnitMatrix((float *)matrix);
            break;
        case 1:
            matrixTransRotY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
            break;
        case 2:
            matrixTransRotZXY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->pitch * 3.1415927f / 180.0f,
                    p->yaw * 3.1415927f / 180.0f, p->rollOffset * 3.1415927f / 180.0f);
            break;
        case 3:
            matrixTransRotY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
            break;
        case 4:
            matrixTransRotY((float *)matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * 3.1415927f / 180.0f);
            matrixroll(((AnimOb *)p->ob)->mtx, (float *)((char *)p + 100), p->unk5c);
            sceVu0MulMatrix(matrix, matrix, ((AnimOb *)p->ob)->mtx);
            break;
        }
        ANIM_VIEW_MODE(0)
        ANIM_VIEW_MODE(1)
        ANIM_VIEW_MODE(2)
        ANIM_VIEW_MODE(3)
    }
}
#undef ANIM_VIEW_DIRECT
#undef ANIM_VIEW_MODE
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/lit4.01d4_01e8.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/lit4.01dc_01f0.s\"");
#endif
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/rodata.58f4_5900.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/rodata.5824_5830.s\"");
#endif
extern int bgNumRooms;
int bgLineTest(int room, const float *origin, const float *direction, int type,
        float *distance, float *normal, int index, int flags, int arg8, int arg9);

int propMovingPropInRange(const float origin[3], int room, float radius) {
    register int i __asm__("$17") = bgNumRooms;
    register const float *position __asm__("$16") = origin;
    float radiusSquared = radius * radius;

    if (i < num_props) {
        register int stride __asm__("$2") = sizeof(*levelprops);
        register float heightOffset __asm__("$f21") = 1.0f;
        register int offset __asm__("$18");
        register unsigned int removedMask __asm__("$22");
        register int doorType __asm__("$21");
        register int objectType __asm__("$20");

        __asm__ ("" : "+r" (stride));
        offset = i * stride;
        /* Keep the initial loop offset ahead of the constant loads under ee-gcc. */
        __asm__ ("lui %0,%3\n\tli %1,%4\n\tli %2,%5"
                : "=r" (removedMask), "=r" (doorType), "=r" (objectType)
                : "i" (0x80000000u >> 16), "i" (8), "i" (256), "r" (offset));
        __asm__ ("" : "+f" (heightOffset), "+r" (removedMask), "+r" (doorType),
                "+r" (objectType), "+r" (offset));
        do {
            Prop *p = (Prop *)((unsigned char *)levelprops + offset);
            float delta[3];
            if (p->flags10 & removedMask) {
                goto next;
            }
            if (p->type == doorType) {
                int flags = *(const int *)((const unsigned char *)p->door + 2716);
                if ((flags & 0x2010) == 0 && flags != 0) {
                    goto testRange;
                }
            }
            if (p->type == objectType) {
testRange:
                {
                    float y = position[1];
                    float z = position[2];
                    delta[0] = p->pos[0] - position[0];
                    delta[1] = p->pos[1] + heightOffset - y;
                    delta[2] = p->pos[2] - z;
                    if (delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] < radiusSquared
                            && bgLineTest(room, position, delta, 0, 0, 0, 0, -3, 0, 0) == 0) {
                        return 1;
                    }
                }
            }
next:
            offset += sizeof(*levelprops);
        } while (++i < num_props);
    }
    return 0;
}
void allocateOverridePointers(Prop *p) {
    PropOb *ob = p->ob;
    int n = numgfxpointers;
    ob->overridePtrs = levelgfxpointers + n * 24;
    numgfxpointers = n + ob->model->numparts * 2;
    nullOverridePointers(p);
}
void nullOverridePointers(Prop *p) {
    register volatile PropOb *ob __asm__("$6") = p->ob;

    if (ob->model->numparts * 2 > 0) {
        register int i __asm__("$5") = 0;
        register int offset __asm__("$7") = 0;
        do {
            register PropObModel *model __asm__("$2") = ob->model;
            register PropOverride *entry __asm__("$3");
            register int limit __asm__("$4");
            i++;
            entry = (PropOverride *)((unsigned int)offset + (unsigned int)ob->overridePtrs);
            __asm__ ("" : "+r" (entry));
            limit = model->numparts * 2;
            entry->chunks[0] = 0;
            __asm__ ("" : "+r" (offset) : "m" (entry->chunks[1]));
            entry->chunks[1] = 0;
            offset += sizeof(*entry);
            entry->chunks[2] = 0;
            entry->chunks[3] = 0;
            entry->chunks[4] = 0;
            entry->chunks[5] = 0;
            if (i >= limit) {
                break;
            }
        } while (1);
    }
}
void *getOverrideChunk(Prop *p, int partIndex, int stream, int buffer, int *count) {
    PropOb *ob = p->ob;
    PropObModel *model = ob->model;
    const PropPart *parts = (const PropPart *)model - model->numparts;
    register unsigned int offset __asm__("$5") = partIndex * sizeof(*parts);
    register const PropPart *part __asm__("$5");
    register const PropGeometryRecord *record __asm__("$3");
    register const PropGeometryRecord *positions __asm__("$2");
    register int attributeStream __asm__("$2");
    register int total __asm__("$3");

    __asm__ ("" : "+r" (offset));
    offset = (unsigned int)parts + offset;
    if (count == 0) {
        return 0;
    }
    __asm__ ("" : "+r" (offset));
    part = (const PropPart *)offset;
    if (stream != 0) {
        goto attributes;
    }
    positions = part->positions;
    __asm__ ("" : "+r" (positions));
    if (positions != 0) {
        record = positions;
        __asm__ ("" : "+r" (record));
        if (record->marker >= 0) {
            while (record[1].marker >= 0) {
                record++;
            }
        }
        total = record->count + record->start;
        __asm__ ("" : "+r" (total));
        *count = total;
        switch (buffer) {
        case 1:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2].chunks[1];
        case 4:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2].chunks[3];
        case 2:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2].chunks[2];
        }
    }
attributes:
    attributeStream = 1;
    __asm__ ("" : "+r" (attributeStream));
    if (stream == attributeStream && (record = part->attributes) != 0) {
        if (record->marker >= 0) {
            while (record[1].marker >= 0) {
                record++;
            }
        }
        total = record->count + record->start;
        __asm__ ("" : "+r" (total));
        *count = total;
        switch (buffer) {
        case 1:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2 + 1].chunks[1];
        case 4:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2 + 1].chunks[3];
        case 2:
            return ((PropOverride *)ob->overridePtrs)[partIndex * 2 + 1].chunks[2];
        }
    }
    *count = 0;
    return 0;
}
char *memdbAlloc(int size);

void allocateOverrideChunk(Prop *p, int partIndex, int stream, int buffers) {
    PropObModel *model = p->ob->model;
    const PropPart *part = (const PropPart *)model - model->numparts + partIndex;
    register const PropGeometryRecord *record __asm__("$5");
    int count;

    if (stream == 0) {
        register const PropGeometryRecord *positions __asm__("$2") = part->positions;
        __asm__ ("" : "+r" (positions));
        if (positions == 0) {
            goto attributes;
        }
        record = positions;
        __asm__ ("" : "+r" (record));
        if (record->marker >= 0) {
            while (record[1].marker >= 0) {
                record++;
            }
        }
        count = record->count + record->start;
        if (count != 0) {
            if (buffers & 1) {
                void *chunk = memdbAlloc((count * 12 + 15) & 0xfffffff0UL);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2].chunks[1] = chunk;
            }
            if (buffers & 4) {
                void *chunk = memdbAlloc((count * 4 + 15) & 0xfffffff0UL);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2].chunks[3] = chunk;
            }
            if (buffers & 2) {
                void *chunk = memdbAlloc(count * 16);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2].chunks[2] = chunk;
            }
        }
        return;
    }
attributes:
    if (stream == 1) {
        register const PropGeometryRecord *attributes __asm__("$3") = part->attributes;
        __asm__ ("" : "+r" (attributes));
        if (attributes == 0) {
            return;
        }
        record = attributes;
        __asm__ ("" : "+r" (record));
        if (record->marker >= 0) {
            while (record[1].marker >= 0) {
                record++;
            }
        }
        count = record->count + record->start;
        if (count != 0) {
            if (buffers & 1) {
                void *chunk = memdbAlloc((count * 12 + 15) & 0xfffffff0UL);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2 + 1].chunks[1] = chunk;
            }
            if (buffers & 4) {
                void *chunk = memdbAlloc((count * 4 + 15) & 0xfffffff0UL);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2 + 1].chunks[3] = chunk;
            }
            if (buffers & 2) {
                void *chunk = memdbAlloc(count * 16);
                ((PropOverride *)p->ob->overridePtrs)[partIndex * 2 + 1].chunks[2] = chunk;
            }
        }
    }
}
void particleNewExplosion(int room, int kind, const float *position, int hitPart,
        const float *direction, const float *normal, Prop *source, Prop *target);
void particleNewBurst(int room, int kind, const float *position, int mode, float angle);
void decalRemoveDecalsFromProp(Prop *p);

void drumDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    if (p->health > 1.0f && (p->ob->flags & 4)) {
        float center[3];
        center[0] = p->boundsCenter[0] + p->pos[0];
        center[1] = p->boundsCenter[1] + p->pos[1];
        center[2] = p->boundsCenter[2] + p->pos[2];
        particleNewExplosion(0, 0, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, 0.0f);
        p->ob->flags = (p->ob->flags & ~4) | 8;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 6 + 98, center);
    }
}
void crateDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    if (p->health > 1.0f && (p->ob->flags & 2)) {
        float center[3];
        center[0] = p->boundsCenter[0] + p->pos[0];
        center[1] = p->boundsCenter[1] + p->pos[1];
        center[2] = p->boundsCenter[2] + p->pos[2];
        particleNewExplosion(0, 0, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, 0.0f);
        p->ob->flags = (p->ob->flags & ~2) | 4;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 6 + 98, center);
    }
    if (p->health > 2.0f && (p->ob->flags & 4)) {
        float center[3];
        center[0] = p->boundsCenter[0] + p->pos[0];
        center[1] = p->boundsCenter[1] + p->pos[1];
        center[2] = p->boundsCenter[2] + p->pos[2];
        particleNewExplosion(0, 0, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, 0.0f);
        p->flags10 &= ~0x20;
        p->ob->flags = (p->ob->flags & ~4) | 8;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 6 + 98, center);
    }
}
void metalcrateDamage(void) {
}

extern const volatile float baseDamageFirstThreshold, baseDamageThirdThreshold;
int soundDelayStartEx(int snd, float *pos, int vol, int delay);

void baseDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    float health = p->health;
    register int burstHitPart __asm__("$18") = hitPart;
    register PropOb *ob __asm__("$5");
    register Prop *damaged __asm__("$4");
    register unsigned short nextFlags __asm__("$2");
    register int changed __asm__("$4");
    unsigned short flags;
    float center[3];

    __asm__ ("" : "+r" (burstHitPart));
    changed = 0;
    if (health > 1.0f) {
        p->health = 1.0f;
        p->flags10 &= ~0x20;
        health = 1.0f;
    }
    __asm__ ("" : "+r" (changed));
    if (health > baseDamageFirstThreshold && ((flags = (ob = p->ob)->flags) & 2)) {
        damaged = p;
        __asm__ ("" : "+r" (damaged));
        nextFlags = (flags & ~2) | 4;
    } else if (health > 0.5f && ((flags = (ob = p->ob)->flags) & 4)) {
        damaged = p;
        __asm__ ("" : "+r" (damaged));
        nextFlags = (flags & ~4) | 8;
    } else if (health > baseDamageThirdThreshold && ((flags = (ob = p->ob)->flags) & 8)) {
        damaged = p;
        __asm__ ("" : "+r" (damaged));
        nextFlags = (flags & ~8) | 0x10;
    } else if (health >= 1.0f && ((flags = (ob = p->ob)->flags) & 0x10)) {
        damaged = p;
        __asm__ ("" : "+r" (damaged));
        nextFlags = (flags & ~0x10) | 0x20;
    } else {
        goto effects;
    }
    __asm__ ("" : "+r" (ob), "+r" (nextFlags));
    ob->flags = nextFlags;
    decalRemoveDecalsFromProp(damaged);
    changed = 1;
    __asm__ ("" : "+r" (changed));
effects:
    if (!changed) {
        return;
    }
    center[0] = p->boundsCenter[0] + p->pos[0];
    center[1] = p->boundsCenter[1] + p->pos[1];
    center[2] = p->boundsCenter[2] + p->pos[2];
    if (p->id == 201) {
        register int gameMode __asm__("$2");
        soundStart(24, 0);
        soundDelayStartEx(25, 0, 10, 0);
        particleNewExplosion(0, 2, center, burstHitPart, direction, normal, source, 0);
        gameMode = curgameparms[18];
        __asm__ ("" : "+r" (gameMode));
        if (gameMode == 6) {
            particleNewBurst(0, 19, center, 1, p->pos[1]);
        }
    } else if (p->id == 202) {
        register int gameMode __asm__("$2");
        soundStart((unsigned int)newrnd() % 6 + 98, center);
        particleNewExplosion(0, 5, center, burstHitPart, direction, normal, source, 0);
        gameMode = curgameparms[18];
        __asm__ ("" : "+r" (gameMode));
        if (gameMode == 6) {
            particleNewBurst(0, 18, center, 1, p->pos[1]);
        }
    }
}
extern const float autogunDamagePi, deergunDamagePi, deergunBlastOffset;
void matrixRotZXY(float *matrix, float x, float y, float z);
void matrixVecMul(float *matrix, float *vector);

void autogunDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    if (p->health > 1.0f) {
        float matrix[16];
        float center[3];
        float zero;
        float zAngle;
        GunData *data;

        center[0] = 1.0f;
        center[1] = -0.5f;
        center[2] = 0.0f;
        zero = center[2];
        /* Preserve the reused zero and the rotation argument schedule under ee-gcc. */
        __asm__ ("" : "+f" (zero));
        zAngle = zero;
        __asm__ ("" : "+f" (zAngle) : "m" (center[0]));
        matrixRotZXY(matrix, zero, p->yaw * autogunDamagePi / 180.0f, zAngle);
        matrixVecMul(matrix, center);
        center[0] += p->pos[0];
        center[1] += p->pos[1];
        center[2] += p->pos[2];
        particleNewExplosion(0, 1, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, zero);
        data = p->gunData;
        p->flags10 &= ~0x21;
        data->flags |= 0x21;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 5 + 98, center);
    }
}
void deergunDamage(Prop *p, float damage, Prop *source, const float *position, int hitPart,
        const float *direction, const float *normal) {
    if (p->health > 1.0f) {
        float matrix[16];
        float center[3];
        float zero;
        float zAngle;
        GunData *data;

        center[0] = deergunBlastOffset;
        center[1] = 0.0f;
        center[2] = 0.0f;
        zero = center[1];
        /* Preserve the reused zero and the rotation argument schedule under ee-gcc. */
        __asm__ ("" : "+f" (zero));
        zAngle = zero;
        __asm__ ("" : "+f" (zAngle) : "m" (center[0]));
        matrixRotZXY(matrix, zero, p->yaw * deergunDamagePi / 180.0f, zAngle);
        matrixVecMul(matrix, center);
        center[0] += p->pos[0];
        center[1] += p->pos[1];
        center[2] += p->pos[2];
        particleNewExplosion(0, 0, center, hitPart, direction, normal, source, 0);
        particleNewBurst(0, 15, center, 0, zero);
        data = p->gunData;
        p->flags10 &= ~0x21;
        data->flags |= 0x21;
        decalRemoveDecalsFromProp(p);
        soundStart((unsigned int)newrnd() % 6 + 98, center);
    }
}
void controlActivate(Prop *p) {
    if (!controlPanelActivated) {
        controlPanelActivated = 1;
        soundStart(9, p->pos);
        p->ob->flags = (p->ob->flags & ~4) | 8;
    }
}
#ifdef VERSION_EU
#define EXPLOSION_FPS 50.0f
#define EXPLOSION_PERIOD 25
#define EXPLOSION_OFFSET 20
#define EXPLOSION_MINES 15
#else
#define EXPLOSION_FPS 60.0f
#define EXPLOSION_PERIOD 30
#define EXPLOSION_OFFSET 24
#define EXPLOSION_MINES 18
#endif
extern int updateframesi;
float sqrtf(float x);
void bulletExplodeMines(float *pos, float radius);

/* The R5900 square root encoding differs from the MIPS IV one GNU as writes. */
__asm__(".macro sqrt.s destination, source\n"
        ".ifc \\destination\\source,$f0$f20\n.word 0x46140004\n.else\n.error \"unexpected sqrt.s operands\"\n.endif\n"
        ".endm");
void explosionDamage(int unused, float *pos, int hitPart, int hitType, int unused2, Prop *source, float time) {
    int frame = (int)(time * EXPLOSION_FPS);
    int phase = frame / EXPLOSION_PERIOD;
    int tick = (frame + EXPLOSION_OFFSET) % EXPLOSION_PERIOD;
    float scale = 0.0f;
    int flags = 0;
    float damage;
    float radius;
    float radiusSquared;
    float factor;
    int list;
    int count;
    Prop **props;
    int i;

    switch (hitPart) {
    case 8:
    case 9:
        damage = 2.3f;
        radius = 3.0f;
        break;
    case 10:
    case 11:
    case 12:
        damage = 2.3f;
        radius = 4.0f;
        break;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    default:
        damage = 2.3f;
        radius = 5.0f;
        break;
    }
    radiusSquared = radius * radius;
    if (frame >= EXPLOSION_MINES && frame < updateframesi + EXPLOSION_MINES) {
        bulletExplodeMines(pos, 4.5f);
    }
    if (tick >= updateframesi) {
        return;
    }
    switch (phase) {
    case 0:
        scale = 2.3f;
        flags = 1;
        break;
    case 1:
        scale = damage * 0.15f;
        break;
    case 2:
        scale = damage * 0.05f;
        break;
    case 3:
        scale = 0.0f;
        break;
    }
    scale *= (float)(unsigned int)newrnd() * 2.3283064e-10f * 0.2f + 0.8f;
    if (scale <= 0.0f) {
        return;
    }
    factor = 0.95f;
    for (list = 0; list < 2; list++) {
        if (list == 0) {
            count = s_NumPropsDoCollisionsCanNotPush;
            props = s_PropsDoCollisionsCanNotPush;
        } else {
            count = s_NumPropsDoCollisionsCanPush;
            props = s_PropsDoCollisionsCanPush;
        }
        for (i = 0; i < count; i++) {
            Prop *p = props[i];
            float amount;
            int hit;
            float delta[3];
            float target[3];
            float direction[3];
            float distanceSquared;
            float distance;

            if (p == 0) {
                continue;
            }
#ifdef VERSION_US_2_0
            if ((*(long long *)&p->flags10 & 0x30) != 0x30) {
                continue;
            }
#else
            if (!(p->flags10 & 0x20)) {
                continue;
            }
#endif
            amount = scale;
            hit = 0;
            if (p->type == 8) {
                int state = *(int *)(*(unsigned char **)((unsigned char *)p + 352) + 2716);

                if (!(state & 0x2010) && state != 0) {
                    hit = 1;
                    target[1] = p->pos[1] + 1.5f;
                }
            } else if (p->id == 420 || p->id == 423) {
                hit = 1;
                target[1] = p->pos[1] + *(float *)((unsigned char *)p + 512);
                amount *= 2.3f;
            } else {
                hit = 1;
                target[1] = p->pos[1] + *(float *)((unsigned char *)p + 512);
                amount *= 0.5f;
            }
            if (!hit) {
                continue;
            }
            target[0] = p->pos[0];
            target[2] = p->pos[2];
            delta[0] = pos[0] - target[0];
            delta[1] = pos[1] - target[1];
            delta[2] = pos[2] - target[2];
            distanceSquared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
            if (!(distanceSquared < radiusSquared)) {
                continue;
            }
            delta[0] *= factor;
            delta[1] *= factor;
            delta[2] *= factor;
            if (bgLineTest(p->room, target, delta, 0, 0, 0, 0, -3, 0, 0)) {
                continue;
            }
            distance = sqrtf(distanceSquared);
            __asm__ volatile ("");
            direction[0] = -delta[0];
            direction[1] = -delta[1];
            direction[2] = -delta[2];
            propDamage(p, amount * (1.0f - distance / radius), source, p->pos, hitPart, hitType,
                    direction, 0, flags);
        }
    }
}
__asm__(".purgem sqrt.s");
int propNumBallelsNotBlownUp(void) {
    int i;
    int count = 0;
    for (i = 0; i < num_props; i++) {
        if (levelprops[i].id == 202 && levelprops[i].health < 1.0f) {
            count++;
        }
    }
    return count;
}
int propAllBallelsBlownUp(void) {
    return propNumBallelsNotBlownUp() == 0;
}
