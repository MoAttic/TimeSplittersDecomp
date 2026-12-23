/* TimeSplitters (USA) v2.00, prop/prop.c. */

#include "../../include/prop_layout.h"


typedef struct {
    void *chunks[6];
} PropOverride;












































typedef struct WallMem {
    struct WallMem *next;
    int used;
} WallMem;



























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

Prop *propNew(int id, float x, float y, float z, float yaw);

void pickupposRestart(void);
void preloadAddTexName(const char *name, void *arg);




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
void obInstSetOverrideStates(void *ob, int, int, int, int);
int newrnd(void);
void specialfxNewSpawn(int type, float *pos, int rnd, int, Prop *p);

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

/**
 * Returns whether a control panel has been activated.
 *
 * @return Nonzero once activated.
 */
int propControlPanelActivated(void) {
    return controlPanelActivated;
}

/**
 * Marks every wall memory block as empty without freeing it.
 */
void propRestartWallMem(void) {
    WallMem *w = (WallMem *)s_PropWallMem;
    while (w != 0) {
        w->used = 0;
        w = w->next;
    }
}
/**
 * Clears the wall memory chain and then empties it.
 */
void propResetWallMem(void) {
    s_PropWallMem[0] = 0;
    propRestartWallMem();
}
/**
 * Allocates wall memory from the 4096 byte blocks.
 *
 * @param size Bytes needed.
 * @return Pointer to the memory, or 0 when size exceeds a block.
 */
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
/**
 * Returns the original wall list and part counts for a prop type.
 *
 * @param propNum Prop type.
 * @param walls Receives the wall list.
 * @param parts Receives the wall part counts.
 */
void propGetOriginalWalls(int propNum, PropWall ***walls, int **parts) {
    PropWall **originalWalls = PropWallsFloors[propNum].walls;
    int *originalParts = PropWallsFloors[propNum].wallParts;
    *walls = originalWalls;
    *parts = originalParts;
}

/**
 * Returns the original floor list and part counts for a prop type.
 *
 * @param propNum Prop type.
 * @param floors Receives the floor list.
 * @param parts Receives the floor part counts.
 */
void propGetOriginalFloors(int propNum, PropFloor ***floors, int **parts) {
    PropFloor **originalFloors = PropWallsFloors[propNum].floors;
    int *originalParts = PropWallsFloors[propNum].floorParts;
    *parts = originalParts;
    *floors = originalFloors;
}

/**
 * Debug scan over an array of props. Only classifies each prop type.
 *
 * @param props First prop.
 * @param count Number of props.
 * @note Quirk: an asm barrier keeps the type check as in the original.
 */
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

/**
 * Clears the prop counters and collision lists for a level restart.
 */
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

/**
 * Allocates the level prop tables and initializes wall and floor data when a level loads.
 *
 * @note Quirk: pins registers to match the original.
 */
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
    relocated += sizeof(headrelocated) - 1;
    i = sizeof(headrelocated) - 1;
    do {
        *(unsigned char *)relocated = 0;
        i--;
        relocated--;
    } while (i >= 0);
}
/**
 * Releases the level prop tables unless the level is restarting.
 */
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
/**
 * Returns the name of a prop type.
 *
 * @param type Prop type.
 * @return Name string.
 */
char *propGetName(int type) {
    return proptable[type].name;
}

/**
 * Sets the object used by a prop type.
 *
 * @param type Prop type.
 * @param ob Object pointer.
 */
void propSetOb(int type, void *ob) {
    proptable[type].ob = ob;
}

/**
 * Sets a handler slot on a prop.
 *
 * @param p Prop.
 * @param idx Handler slot.
 * @param fn Handler function.
 * @param data Handler data.
 */
void propSetHandler(Prop *p, int idx, void *fn, void *data) {
    p->handlers[idx].data = data;
    p->handlers[idx].fn = fn;
}

/**
 * Returns the kind of a prop type from the table.
 *
 * @param type Prop type.
 * @return Kind value.
 */
int getPropType(int type) {
    return proptable[type].type;
}

/**
 * Queues the object of a prop type for preloading.
 *
 * @param type Prop type.
 */
void propAddPreLoad(int type) {
    PropDef *def = &proptable[type];
    preloadAddOb(def->obnum, 0);
}














extern AimPlayer *currentplayer;
int hittestLineBox(float *origin, float *direction, float *min, float *max);

/**
 * Finds the prop the player is aiming at using a small box test around each prop.
 *
 * @return The aimed prop, or 0.
 */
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

/**
 * Builds the world space walls of a prop from its original walls.
 *
 * @param p Prop.
 * @param animated Nonzero when the prop moves.
 * @note Quirk: uses pinned registers.
 */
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
struct PropFloor {
    unsigned int count;
    unsigned short type, flags;
    float vertices[0][3];
};

__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set propFloorsPi, pivotPi - 8\n"
        ".popsection");
extern float propFloorsPi;
void matrixVecMul(float *matrix, float *vector);

/**
 * Builds the world space floors of a prop from its original floors.
 *
 * @param p Prop.
 * @param animated Nonzero when the prop moves.
 * @note Quirk: line number sensitive, so keep this file's line numbers.
 */
void propCalculateFloors(Prop *p, int animated) {
    float matrix[16];
    PropFloor **floors;
    int *parts;
    PropFloor *source;
    int i;

    if (!p->floorList) {
        return;
    }
    propGetOriginalFloors(p->id, &floors, &parts);
    matrixTransRotY(matrix, p->pos[0], p->pos[1], p->pos[2], p->yaw * propFloorsPi / 180.0f);
    for (i = 0; (source = floors[i]) != 0; i++) {
        PropFloor *floor = ((PropFloor **)p->floorList)[i];
        unsigned int j;

        floor->type = source->type;
        floor->count = source->count;
        floor->flags = source->flags;
        for (j = 0; j < floor->count; j++) {
            unsigned int offset;
            unsigned int destX;
            offset = j * 12;
            __asm__("addiu %0,%1,8" : "=&r" (destX) : "r" (floor), "r" (floor));
            *(float *)(offset + (char *)destX) = source->vertices[j][0];
            floor->vertices[j][1] = source->vertices[j][1];
            floor->vertices[j][2] = source->vertices[j][2];
            if (animated) {
                matrixVecMul((float *)((char *)p->ob->mtx + parts[i] * 64), floor->vertices[j]);
            }
            matrixVecMul(matrix, floor->vertices[j]);
        }
    }
}









#define PROP_OB_ANIM(p) ((PropObAnim *)(p)->ob)














/* Character props keep their own record where doors keep a door, and two matrices in the bytes after the id. */
#define PROP_CHR_DATA(p) ((ChrData *)(p)->door)
#define PROP_MATRIX_A(p) ((float *)&(p)->padc8[8])
#define PROP_MATRIX_B(p) ((float *)&(p)->padf8[24])
#define PROP_GUN(p) ((struct Prop *)(p)->gunData)
#define PROP_SOURCE(p) ((unsigned char *)(p)->handlerFlags)










__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set propOriginalMin, propBoundsMin - 8\n"
        ".set propOriginalMax, propBoundsMax - 8\n"
        ".popsection");
extern const float propOriginalMin[], propOriginalMax[];

/**
 * Computes the original wall and floor data and bounds of a prop model.
 *
 * @param type Prop type.
 * @param id Prop id.
 */
void propCalculateWallsFloorsOriginal(int type, int id) {
    float min[3], max[3];
    int count;
    PropObModel *model = proptable[id].ob;
    int numParts = model->numparts;
    CentrePart *parts = (CentrePart *)model - numParts;
    PropOrigBounds *bounds = (PropOrigBounds *)(id * sizeof(PropOrigBounds) + (unsigned int)PropWallsFloors);
    int i, numWalls;
    char *data;

    switch (type) {
    case 1:
    case 128:
    case 512:
        count = 1;
        break;
    case 256:
        if (id != 310) {
            if (id != 311) return;
            count = 1;
            break;
        }
        count = 2;
        break;
    case 4:
        count = numParts;
        break;
    default:
        return;
    }
    {
        int total = count;
        numWalls = total * 4;
        {
            int wallParts = numWalls * 4;
            int floorParts = total * 4;
            int wallList = (numWalls + 1) * 4;
            int floorList = (total + 1) * 4;
            data = memAlloc(((wallList + (wallParts + total * (4 * sizeof(PropWallData))))
                    + (floorParts + floorList + total * 56) + 15) & ~15U, 1);
            bounds->walls = (PropWall **)data;
            data += wallList;
            bounds->wallParts = (int *)data;
            data += wallParts;
            bounds->floors = (PropFloor **)data;
            data += floorList;
            bounds->floorParts = (int *)data;
            data += floorParts;
        }
    }
    for (i = 0; i < count; i++) {
        PropWallData **w = &((PropWallData **)bounds->walls)[i * 4];
        PropFloor **f = &bounds->floors[i];
        int n, partIndex;

        w[0] = (PropWallData *)data;
        data += sizeof(PropWallData);
        w[1] = (PropWallData *)data;
        data += sizeof(PropWallData);
        w[2] = (PropWallData *)data;
        data += sizeof(PropWallData);
        w[3] = (PropWallData *)data;
        data += sizeof(PropWallData);
        *f = (PropFloor *)data;
        data += sizeof(PropFloor) + 4 * sizeof(float[3]);
        switch (type) {
        case 512:
            goto resetParts;
        case 4:
            bounds->floorParts[0] = bounds->wallParts[3] = bounds->wallParts[2] =
                    bounds->wallParts[1] = bounds->wallParts[0] = model->numparts == 1 ? 0 : i - 1;
            break;
        case 256:
            if (id == 310) goto splitParts;
            if (id != 311) break;
        case 1:
        case 128:
resetParts:
            bounds->floorParts[0] = bounds->wallParts[3] = bounds->wallParts[2] =
                    bounds->wallParts[1] = bounds->wallParts[0] = 0;
            break;
splitParts:
            if (i == 0) {
                bounds->floorParts[0] = bounds->wallParts[3] = bounds->wallParts[2] =
                        bounds->wallParts[1] = bounds->wallParts[0] = 1;
            } else {
                bounds->floorParts[1] = bounds->wallParts[7] = bounds->wallParts[6] =
                        bounds->wallParts[5] = bounds->wallParts[4] = 6;
            }
        }
        min[0] = min[1] = min[2] = propOriginalMin[0];
        max[0] = max[1] = max[2] = propOriginalMax[0];
        n = model->numparts;
        for (partIndex = 0; partIndex < n; partIndex++) {
            int include = 0;
            switch (type) {
            case 512:
                goto usePart;
            case 4:
                include = partIndex == i;
                break;
            case 256:
                if (id != 310) {
                    include = id == 311;
                } else {
                    if (partIndex < 6) {
                        if (!i) goto usePart;
                    } else {
                        if (i == 1) {
                            __asm__("");
                            include = 1;
                        }
                    }
                }
                break;
            case 1:
            case 128:
usePart:
                include = 1;
                break;
            }
            if (include) {
                CentrePart *part = &parts[partIndex];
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
        }
        w[0]->type = w[1]->type = w[2]->type = w[3]->type = 0;
        w[0]->v[1] = w[1]->v[1] = w[2]->v[1] = w[3]->v[1] = min[1];
        w[0]->v[5] = w[1]->v[5] = w[2]->v[5] = w[3]->v[5] = min[1];
        w[0]->v[3] = w[1]->v[3] = w[2]->v[3] = w[3]->v[3] = max[1];
        w[0]->v[7] = w[1]->v[7] = w[2]->v[7] = w[3]->v[7] = max[1];
        w[0]->v[4] = w[1]->v[0] = min[0];
        w[0]->v[6] = w[1]->v[2] = min[2];
        w[1]->v[4] = w[2]->v[0] = max[0];
        w[1]->v[6] = w[2]->v[2] = min[2];
        w[2]->v[4] = w[3]->v[0] = max[0];
        w[2]->v[6] = w[3]->v[2] = max[2];
        w[3]->v[4] = w[0]->v[0] = min[0];
        w[3]->v[6] = w[0]->v[2] = max[2];
        (*f)->count = 4;
        (*f)->flags = 16;
        (*f)->type = 0;
        (*f)->vertices[0][0] = min[0];
        (*f)->vertices[0][1] = max[1];
        (*f)->vertices[0][2] = min[2];
        (*f)->vertices[1][0] = min[0];
        (*f)->vertices[1][1] = max[1];
        (*f)->vertices[1][2] = max[2];
        (*f)->vertices[2][0] = max[0];
        (*f)->vertices[2][1] = max[1];
        (*f)->vertices[2][2] = max[2];
        (*f)->vertices[3][0] = max[0];
        (*f)->vertices[3][1] = max[1];
        (*f)->vertices[3][2] = min[2];
    }
    bounds->walls[count * 4] = 0;
    bounds->floors[count] = 0;
}

extern const float propBoundsMin[], propBoundsMax[];
extern float s_PropCentrePos[][3];
void matrixRotY(float matrix[4][4], float angle);

/**
 * Computes the centre position of a prop from its model part bounds.
 *
 * @param p Prop.
 */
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
/**
 * Allocates the wall and floor lists of a prop from its original bounds.
 *
 * @param p Prop.
 */
void propAllocateWallsFloors(Prop *p) {
    PropOrigBounds *bounds = &PropWallsFloors[p->id];
    int numWalls, numFloors, i;
    PropFloor *source;
    unsigned int vertices = 0;
    char *data;

    if (!bounds->walls || !bounds->floors) {
        p->wallList = 0;
        p->floorList = 0;
        return;
    }
    for (numWalls = 0; bounds->walls[numWalls]; numWalls++) {
    }
    for (numFloors = 0; (source = bounds->floors[numFloors]) != 0; numFloors++) {
        vertices += source->count;
    }
    {
        int extra;
        __asm__("addiu %0,%1,2" : "=r" (extra) : "r" (numFloors));
        data = propAllocWallMem((numWalls + extra) * sizeof(void *)
                + numWalls * sizeof(PropWallData) + numFloors * sizeof(PropFloor) + vertices * sizeof(float[3]));
    }
    p->wallList = (int *)data;
    data += (numWalls + 1) * sizeof(void *);
    p->floorList = (int)data;
    data += (numFloors + 1) * sizeof(void *);
    for (i = 0; i < numWalls; i++) {
        ((PropWall **)p->wallList)[i] = (PropWall *)data;
        data += sizeof(PropWallData);
    }
    ((PropWall **)p->wallList)[numWalls] = 0;
    for (i = 0; i < numFloors; i++) {
        register PropFloor **to __asm__("$2") = (PropFloor **)(i * 4 + p->floorList);
        register PropFloor **from __asm__("$3") = (PropFloor **)(i * 4 + (int)bounds->floors);
        register PropFloor *floor __asm__("$4");
        __asm__("lw %0,0(%2)\n\tsw %3,0(%4)"
                : "=r" (floor), "=m" (*to) : "r" (from), "r" (data), "r" (to), "m" (*from));
        __asm__("" : "+r" (floor));
        data += sizeof(PropFloor) + floor->count * sizeof(float[3]);
    }
    ((PropFloor **)p->floorList)[numFloors] = 0;
}
/**
 * Tells whether a prop type needs walls or floors calculated.
 *
 * @param type Prop type.
 * @return Nonzero if flags 6 are set.
 */
int propNeedsWallsFloorsCalculating(int type) {
    return proptable[type].flags & 6;
}

/**
 * Tells whether a prop type needs bounds calculated.
 *
 * @param type Prop type.
 * @return Nonzero if flag 1 is set.
 */
int propNeedsBoundsCalculating(int type) {
    return proptable[type].flags & 1;
}

/**
 * Tells whether a prop type does collisions but cannot push.
 *
 * @param type Prop type.
 * @return Nonzero if flag 0x10 is set.
 */
int propDoCollisionsCanNotPush(int type) {
    return proptable[type].flags & 0x10;
}

/**
 * Tells whether a prop type does collisions and can push.
 *
 * @param type Prop type.
 * @return Nonzero if flag 8 is set.
 */
int propDoCollisionsCanPush(int type) {
    return proptable[type].flags & 8;
}
/**
 * Adds a prop to the matching collision list, reusing a deleted slot when one exists.
 *
 * @param p Prop.
 */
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
/**
 * Takes a free head slot from the head pool.
 *
 * @return The head, or 0 if all 15 are used.
 */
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

/**
 * Returns a head to the pool.
 *
 * @param head Head to free.
 */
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
void obLoadSetClip(int clip);
void *obLoad(int id);
void obCalcBounds(void *model, int mode);
PropOb *obInstNew(Prop *p, PropDef *def);
void propCalculateWallsFloorsOriginal(int type, int id);
int getPropViewportDrawFlags(void);
void propCalcRooms(Prop *p);
void initDamagedProps(Prop *p);



__asm__(".pushsection .rodata,\"a\",@progbits\n"
        ".set propPartCases, . - 0x140\n"
        ".popsection");
extern void *propPartCases[];

/**
 * Creates a prop of a type at a position, reusing a deleted slot when possible.
 *
 * @param propId Prop type.
 * @param xArg X position.
 * @param yArg Y position.
 * @param zArg Z position.
 * @param yaw Yaw angle.
 * @return The new prop.
 * @note Quirk: pins registers.
 */
Prop *propNew(int propId, float xArg, float yArg, float zArg, float yaw) {
    register int id __asm__("$16") = propId;
    Prop *p = 0;
    register float x __asm__("$f22") = xArg;
    register float y __asm__("$f23") = yArg;
    register float z __asm__("$f21") = zArg;
    PropDef *def;
    int i;

    if (!num_deleted_props) {
        p = &levelprops[num_props++];
    } else {
        for (i = 0; !p && i < num_props; i++) {
            Prop *candidate = (Prop *)(i * sizeof(Prop) + (unsigned int)levelprops);
            if (candidate->flags10 & 0x80000000) {
                p = candidate;
            }
        }
        if (!p) {
            p = &levelprops[num_props++];
            num_deleted_props = 0;
        } else {
            num_deleted_props--;
            p->flags10 = 0;
        }
    }
    {
        int size = sizeof(PropDef);
        unsigned base = (unsigned)proptable;

        size *= id;
        __asm__("" : "+r" (size));
        def = (PropDef *)(size + base);
    }
    if (!def->ob) {
        if (def->type == 16) {
            obLoadSetClip(0);
        }
        def->ob = obLoad(def->obnum);
        if (def->type == 16) {
            obLoadSetClip(1);
        }
        if (propNeedsBoundsCalculating(id)) {
            if (id == 201) {
                obCalcBounds(def->ob, 1);
            } else {
                obCalcBounds(def->ob, 0);
            }
        }
        if (propNeedsWallsFloorsCalculating(id)) {
            propCalculateWallsFloorsOriginal(def->type, id);
        }
        def->unk10[1] = 0;
    }
    p->id = id;
    p->extref = -1;
    p->type = def->type;
    p->ob = obInstNew(p, def);
    propPutPropInCollisionList(p);
    if (p->type == 2) {
        p->flags10 = 33;
    } else {
        p->flags10 = 289;
    }
    p->flags10 |= getPropViewportDrawFlags();
    p->flags10 = (def->flags & 32) ? p->flags10 | 0x800 : p->flags10;
    p->extraFlags = 0;
    p->flags = 0;
    p->unk1e8 = 0;
    p->basePos[0] = x;
    p->basePos[1] = y;
    p->basePos[2] = z;
    p->pos[0] = x;
    p->pos[1] = y;
    p->pos[2] = z;
    p->previousPos[0] = x;
    p->previousPos[1] = y;
    p->previousPos[2] = z;
    p->previousMode = 1;
    p->mode = 1;
    p->pitch = 0.0f;
    p->yaw = yaw;
    p->yawMax = yaw;
    p->yawMin = yaw;
    p->previousYaw = yaw;
    p->rollOffset = 0.0f;
    p->previousPitch = 0.0f;
    p->previousRollOffset = 0.0f;
    p->unk5c = 0.0f;
    p->roll = 0.0f;
    p->health = 0.0f;
    p->gunData = 0;
    p->poolIndex = -1;
    p->numRooms = 0;
    p->attached = 0;
    p->attachUnk1 = -1;
    p->attachUnk2 = 0;
    sceVu0UnitMatrix(PROP_MATRIX_A(p));
    sceVu0UnitMatrix(PROP_MATRIX_B(p));
    p->parentIndex = -1;
    p->childIndex = -1;
    p->previousTimer = p->timer = def->unk10[0] == 1 ? 20 : 0;
    p->scale = 1.0f;
    p->handlerFlags = 0;
    p->partIndex = -1;
    p->textureIndex = -1;
    p->colour = ~0U;
#ifndef VERSION_US_1_1
    p->previousColour = ~0U;
#endif
    propSetHandler(p, 0, 0, 0);
    propSetHandler(p, 1, 0, 0);
    propSetHandler(p, 2, 0, 0);
    propSetHandler(p, 3, 0, 0);
    propSetHandler(p, 4, 0, 0);
    propSetHandler(p, 5, 0, 0);
    propSetHandler(p, 6, 0, 0);
    propSetHandler(p, 7, 0, 0);
    propSetHandler(p, 8, 0, 0);
    propSetHandler(p, 9, 0, 0);
    p->door = 0;
    {
        int type = p->type;

        switch (type) {
        case 8:
            break;
        case 16:
            break;
        case 32:
            break;
        case 64:
            break;
        case 128:
            break;
        case 1024:
            break;
        case 4096:
            break;
        case 4:
            p->door = &((DoorData *)leveldoors)[numdoors++];
            break;
        case 256:
            p->door = (DoorData *)((char *)levelcars + numcars++ * 112);
            break;
        case 512: {
            int num = numremotes;
            PropRemoteSlot *slot = &((PropRemoteSlot *)levelremotes)[num];
            slot->link = (char *)levelchrremotes + num * 108;
            numremotes++;
            p->door = (DoorData *)slot;
            break;
        }
        case (-2147483647 - 1) ... 2:
            if (type >= 1) {
                goto allocated;
            }
            __asm__("");
            break;
        case 2048:
            p->door = (DoorData *)getfreehead();
            break;
        }
    }
allocated:
    propAllocateWallsFloors(p);
    propCalculateWalls(p, 0);
    propCalculateFloors(p, 0);
    propCalculateCentrePos(p);
    if ((unsigned int)lvlevelnum - 102 < 2u) {
        p->room = 0;
    } else {
        propCalcRooms(p);
        if (p->type != 2) p->room = p->rooms[0];
        else p->room = p->id - 512;
        __asm__("" : : "m" (p->room));
        if (!p->room) {
            p->room = p->rooms[0];
        }
    }
    if (p->type == 8) {
        register PropOb *ob __asm__("$4") = p->ob;
        PropObModel *model = ob->model;
        int count = model->numparts;
        PropPart *parts = (PropPart *)model - count;
        register int j __asm__("$5");
        for (j = 0; j < count; j++) {
            PropPartTypes *types = ((PropObAnim *)ob)->partTypes;
            unsigned int type = types->partTypes[j] - 8;
            __asm__("" : : "i" (&&marked), "i" (&&other));
            if (type < 7) {
                goto *propPartCases[type];
            }
            goto other;
marked:
            __asm__("" : : : "$2");
            {
                register int size __asm__("$3") = sizeof(PropPart);
                register PropPart *part __asm__("$3");

                __asm__("" : "+r" (size));
                part = (PropPart *)(j * size + (unsigned int)parts);
                __asm__("" : "+r" (part));
                part->partFlags |= 0x8000;
            }
            continue;
other:
            __asm__("" : : : "$2");
            {
                register int size __asm__("$3") = sizeof(PropPart);
                register PropPart *part __asm__("$3");

                __asm__("" : "+r" (size));
                part = (PropPart *)(j * size + (unsigned int)parts);
                __asm__("" : "+r" (part));
                part->partFlags |= 0x4000;
            }
        }
    }
    initDamagedProps(p);
    return p;
}
typedef void PropDamageHandler(Prop *, float, Prop *, const float *, int, const float *, const float *);
PropDamageHandler drumDamage, crateDamage, baseDamage, autogunDamage, deergunDamage;
void metalcrateDamage(void);
void controlActivate(Prop *p);

/**
 * Sets up damage handlers and gun links for a prop based on its object flags.
 *
 * @param p Prop.
 */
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
        gun = propNew(weapon, x, y, z, p->yaw);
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
/**
 * Builds the viewport draw mask for the current player count.
 *
 * @return Mask with one bit per player.
 */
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

/**
 * Writes the prop key file for the editor into a large buffer, keeping a backup copy.
 */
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

/**
 * Saves the edited props of the current level to a file named from the level number.
 */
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
/**
 * Finds an unused external reference id.
 *
 * @return One more than the highest used id, starting above 1000.
 */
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
/**
 * Deletes a prop, frees its object and head, and removes it from collision lists.
 *
 * @param p Prop.
 * @note Quirk: pins registers to keep store order.
 */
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
/**
 * Removes a prop from the push collision list and counts the freed slot.
 *
 * @param p Prop.
 */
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
/**
 * Returns the pivot offset of a remote prop part.
 *
 * @param p Remote prop.
 * @return Pointer to the offset, passed as an int.
 */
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

/**
 * Computes the world position of a remote pivot.
 *
 * @param p Remote prop.
 * @param result Receives the position.
 */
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
    int unk104;
    float useYaw;
    float usePitch;
    int timer;
    int room;
    float recoil[4];
} RTRemote;

extern AimPlayer *players;
void obInstSetAnim(void *ob, int anim, float speed);
int moveFindRoom(float *position, float horizontalMargin, float verticalMargin);
float sqrtf(float x);
float asinf(float x);
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set remoteMargin, pivotPi + 4\n"
        ".set remotePi, pivotPi + 8\n"
        ".popsection");
extern float remoteMargin, remotePi;

/**
 * Creates a remote controlled prop such as a turret with its limits and owner.
 *
 * @param id Prop type.
 * @param positionArg Position.
 * @param yaw Yaw angle.
 * @param originArg Origin.
 * @param flagsArg Flags.
 * @param range Range.
 * @param yawMinArg Minimum yaw.
 * @param yawMax Maximum yaw.
 * @param angle Angle.
 * @param velocity Velocity.
 * @param ownerArg Owner.
 * @param teamArg Team.
 * @return The new prop.
 */
Prop *remotePropNew(int id, float *positionArg, float yaw, float *originArg, int flagsArg,
        float range, float yawMinArg, float yawMax, float angle, float velocity, int ownerArg, int teamArg) {
    float offset[3];
    float matrix[4][4];
    float pivot[3];
    register AimPlayer *player __asm__("$3");
    register Prop *target __asm__("$6");
    register float yawMin __asm__("$f22") = yawMinArg;
    register int team __asm__("$22") = teamArg;
    register int owner __asm__("$23") = ownerArg;
    register int flags __asm__("$21") = flagsArg;
    register float *origin __asm__("$19") = originArg;
    register float *position __asm__("$20") = positionArg;
    register Prop *p __asm__("$18") = propNew(id, position[0], position[1], position[2], yaw);
    register RTRemote *r __asm__("$17") = (RTRemote *)p->door;
    PropObModel *model = p->ob->model;
    register PropPart *part __asm__("$30") = (PropPart *)model - model->numparts;

    p->rollOffset = 0.0f;
    p->mode = 2;
    obInstSetAnim(p->ob, 1, p->rollOffset);
    if (flags & 32) {
        r->state = 4;
    } else {
        r->state = 1;
    }
    r->yawVel = velocity;
    r->yawMin = yawMin;
    r->yawMax = yawMax;
    r->pitchVel = 0.0f;
    r->rollVel = 0.0f;
    r->pitchMin = 0.0f;
    r->pitchMax = 360.0f;
    r->rollMin = 0.0f;
    r->rollMax = 360.0f;
    r->yaw = angle;
    r->roll = 0.0f;
    r->origin[0] = origin[0];
    r->flags = flags;
    r->origin[1] = origin[1];
    r->team = team;
    player = players;
    target = player->prop;
    r->target = target;
    r->origin[2] = origin[2];
    r->link->owner = owner;
    r->link->timer = 0;
    __asm__("swc1 %2,%0\n\tsw $0,%1"
            : "=m" (r->range), "=m" (r->unk104)
            : "f" (range), "m" (r->origin[1]), "m" (r->flags));
    r->link->active = 0;
    remoteGetPivotePos(p, pivot);
    r->room = moveFindRoom(pivot, remoteMargin, remoteMargin);
    r->recoil[0] = 0.0f;
    r->recoil[1] = 0.0f;
    r->recoil[2] = 0.0f;
    r->recoil[3] = 0.0f;
    if (part->unk7 > 0) {
        register float pi __asm__("$f22");
        float *v;

        float dx, dy, dz;

        __asm__ volatile("");
        pi = remotePi;
        v = (float *)remoteGetPivoteOffset(p);
        offset[0] = v[0];
        offset[1] = v[1];
        offset[2] = v[2];
        matrixRotY(matrix, p->yaw * pi / 180.0f);
        matrixVecRotAligned(matrix, offset);
        dx = position[0] + offset[0] - r->origin[0];
        dy = position[1] + offset[1] - r->origin[1];
        dz = position[2] + offset[2] - r->origin[2];
        r->pitchTarget = r->pitch = asinf(dy / sqrtf(dx * dx + dy * dy + dz * dz)) * 180.0f / pi;
        r->yawTarget = r->yaw;
    } else {
        r->state = 0;
    }
    return p;
}

DoorVolume *bgGetVolume(int id);
Prop *doorNew(int id, float x, float y, float z, int direction);
/**
 * Creates a door placed and rotated from a level volume.
 *
 * @param id Prop type.
 * @param volumeId Volume id.
 * @param direction Door direction.
 * @return The door prop.
 */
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
/**
 * Handler that flags a door as activated.
 *
 * @param p Door prop.
 */
void doorActivate(Prop *p) {
    p->flags |= 1;
}
void obInstSetAnim(void *ob, int anim, float speed);
extern Prop *doors[];
extern const float doorTravel280, doorTravel170, doorTravel171, doorTravel172;

/**
 * Creates a door prop and sets its travel, origin and handler.
 *
 * @param id Prop type.
 * @param x X position.
 * @param y Y position.
 * @param z Z position.
 * @param index Door direction.
 * @return The door prop.
 */
Prop *doorNew(int id, float x, float y, float z, int index) {
    Prop *p = propNew(id, x, y, z, 0.0f);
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
/**
 * Creates a gun prop.
 *
 * @param id Prop type.
 * @param x X position.
 * @param y Y position.
 * @param z Z position.
 * @param yaw Yaw angle.
 * @return The new prop.
 */
Prop *gunNew(int id, float x, float y, float z, float yaw) {
    return propNew(id, x, y, z, yaw);
}
extern const float roomSearchMargin;
int moveFindRoom(float *position, float horizontalMargin, float verticalMargin);
int bgRoomBBIntersection(float *bounds, int *rooms, int max);

/**
 * Finds the rooms a prop touches from its bounds.
 *
 * @param p Prop.
 */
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
/**
 * Chooses the main room of a prop from its touched rooms.
 *
 * @param p Prop.
 */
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
/**
 * Rebuilds the position and rotation of a prop and its walls and floors.
 *
 * @param p Prop.
 * @note Quirk: pins float registers.
 */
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
/**
 * Updates the room of every prop that is not attached.
 */
void propUpdateRooms(void) {
    int i;
    for (i = 0; i < num_props; i++) {
        Prop *p = &levelprops[i];
        if (!(*(unsigned long long *)&p->flags10 & 0x00000000c0000000ULL)) {
            propSetRoom(p);
        }
    }
}
/**
 * Tells whether a character can pick up a bag.
 *
 * @param chr Character.
 * @param bag Bag prop.
 * @return 1 if allowed, else 0.
 */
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


extern int gameframe;
extern float g_SinTable[];
void obInstSetAnim(void *ob, int anim, float speed);
void matrixTrans(void *m, float x, float y, float z);
void matrixRotZXY(float *matrix, float x, float y, float z);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void sceVu0CopyMatrix(void *m0, void *m1);

/**
 * Animates a lobster prop claw and parts each frame.
 *
 * @param p Lobster prop.
 */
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







#define PICKUP_F(p, off, type) (*(type *)((char *)(p) + (off)))
#ifdef VERSION_US_1_1
#define PICKUP_HOLD 548
#else
#define PICKUP_HOLD 564
#endif
#ifdef VERSION_EU
#define PICKUP_FADE 75.0f
#else
#define PICKUP_FADE 90.0f
#endif

extern int updateframesi;
extern float updateframesf;
extern int cur_language;
extern const char **languages[];
extern PickupTickPad *pickupLevelPads __asm__("levelpads");
extern PickupChr *pickupChrs __asm__("chrinfo");
extern PickupPlayer *pickupPlayers __asm__("players");
extern int pickupNumActiveChars __asm__("numactivechars");
extern PickupEscort pickupEscort __asm__("escort");
extern PickupGun pickupGuns[] __asm__("guns");
extern PickupCombo pickupCombos[] __asm__("guncombos");
#ifndef VERSION_US_1_1
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set pickupGotFormat, propKeyEntryFormat + 0x10\n"
        ".popsection");
extern const char pickupGotFormat[];
#endif

void pickupPropDelete(Prop *p);
void lobsterPropTick(Prop *p);
void matrixScaleSet(float *m, float x, float y, float z);
static float pickupGetExtraHeight(int propNum, int pickupType);
float sqrtf(float x);
void pickupPlayerMessage(void *player, const char *message) __asm__("playerMessage");
void propSetAttached(Prop *p, Prop *parent, int, int);
void updateTeamFlags(Prop *chr, Prop *bag, int add);
void hudMessage(int player, const char *message);
void StatsAddGun(int stat, int character, int gun, float value);
void bagSecuredMessage(BagChr *character);
void propMakeVisible(Prop *p);
int lvIsValidGunCombo(int gun);
void gunAddAmmo(void *chr, int type, int amount);
int gunShouldSwitchToOnPickup(void *chr, int gun);
char *vafmt(const char *format, ...);
void gunPickedUpAmmo(void *chr, int type, int old);
void timerNew(int, void *arg, void (*fn)(Prop *), float time);
void propDropBagOnDrop(void *character, void *pad, Prop *p);

__asm__(".macro sqrt.s destination, source\n"
        ".ifnc \\source,$f12\n.error \"unexpected sqrt.s source\"\n.endif\n"
        ".irp n,0,1,2,3,4,5,6,7,8,9,10,11\n.ifc \\destination,$f\\n\n.word 0x460c0004 + (\\n << 6)\n.endif\n.endr\n"
        ".endm");
/**
 * Runs one frame of a pickup prop, including fade out and respawn.
 *
 * @param p Pickup prop.
 */
void pickupPropTick(Prop *p) {
    PickupData *data = (PickupData *)p->door;
    int i;

    if (p->unk1e8) {
        p->unk1ec -= updateframesi;
        if ((float)p->unk1ec <= PICKUP_FADE) {
#ifdef VERSION_US_1_1
            obInstSetOverrideStates(p->ob, 4, -1, -1, (unsigned char)((float)p->unk1ec * 127.0f / PICKUP_FADE));
#else
            obInstSetOverrideStates(p->ob, 3, -1, -1, (unsigned char)((float)p->unk1ec * 127.0f / PICKUP_FADE));
#endif
            if (data->type == 2) {
                pickupLevelPads[data->pad].flags &= ~0x10000;
            }
        }
        if (p->unk1ec <= 0) {
            pickupPropDelete(p);
            return;
        }
    }
    if (data->unk92 == -1) {
        if (curgameparms[18] != 7 || data->type == 1) {
            if (p->id == 325) {
                lobsterPropTick(p);
            } else {
                p->yaw += updateframesf * 2.0f;
                if (p->yaw >= 360.0f) {
                    p->yaw -= 360.0f;
                }
            }
            if (data->unk96 != -1) {
                if (data->type == 2 && !(p->id >= 342 && p->id <= 352)) {
                    p->pos[1] = data->home[1] + g_SinTable[(int)(((float)gameframe * 0.035f
                            + data->phase * 6.283185307179586) * 325.94931f + 0.5f) & 2047] * 0.075f;
                }
                if ((p->flags10 & 1) && data->scale != 1.0f) {
                    int k;

                    for (k = 0; k < p->ob->model->unk4; k++) {
                        matrixScaleSet((float *)((char *)p->ob->mtx + k * 64), data->scale, data->scale, data->scale);
                    }
                }
            }
        }
    }
    for (i = 0; i < lvnumplayers + pickupNumActiveChars; i++) {
        PickupChr *chr = &pickupChrs[i];
        Prop *cprop;
        float y, dx, dz, yoff, h, r;
        int ok, give;

        cprop = chr->prop;
        if (chr->state & 0x10) {
            continue;
        }
        if (chr->state == 0) {
            continue;
        }
        if ((*(long long *)&cprop->flags10 & 0x80000001) != 1) {
            continue;
        }
        if (chr->type == 2 || chr->type == 3) {
            continue;
        }
        if (!(cprop->flags10 & 0x0f000000) && i >= lvnumplayers) {
            y = cprop->pos[1] - 0.35f;
        } else {
            y = cprop->pos[1];
        }
        dx = p->pos[0] - cprop->pos[0];
        yoff = ((PickupData *)p->door)->yoff;
        dz = p->pos[2] - cprop->pos[2];
        if (data->unk96 == -1) {
            h = p->pos[1] + PICKUP_F(p, 512, float) - yoff;
        } else {
            h = data->home[1] + PICKUP_F(p, 512, float) - yoff;
        }
        if (data->unk92 == -1) {
            h -= pickupGetExtraHeight(p->id, data->type);
        }
        r = PICKUP_F(p, 524, float) + 0.4f;
        if (!(h - r <= y)) {
            continue;
        }
        if (!(y <= h + r)) {
            continue;
        }
        {
            float dist = sqrtf(dx * dx + dz * dz);

            if (!(dist < 1.0f)) {
                continue;
            }
        }
        ok = 1;
        if (chr->unk2708 == 32) {
            continue;
        }
        give = 0;
        switch (data->type) {
        case 4:
            if (PICKUP_F(cprop, 520, float) >= 1.0f) {
                ok = 0;
            }
            if (curgameparms[18] == 7 && chr->number >= lvnumplayers) {
                ok = 0;
            }
            break;
        case 8:
            if (chr->health >= 1.0f) {
                ok = 0;
            }
            break;
        case 16:
            ok = 0;
            give = 1;
            break;
        case 1:
            ok = 1;
            give = 0;
            break;
        case 2:
            break;
        }
        if (i >= lvnumplayers && (curgameparms[18] == 6 || curgameparms[18] == 7)) {
            ok = 0;
            give = 0;
        } else if (curgameparms[18] == 4 && cprop == pickupEscort.prop) {
            ok = 0;
            give = 0;
        }
        if (curgameparms[18] == 1) {
            give = 0;
        }
        if (ok) {
            if (data->pad >= 0) {
                pickupLevelPads[data->pad].flags &= ~0x10000;
                data->pad = -1;
            }
            if (data->type != 1 && data->unk92 == -1 && p->unk1e8 == 0) {
                p->flags10 &= ~1;
                p->flags10 &= ~2;
                if (curgameparms[18] != 7) {
                    timerNew(0, p, propMakeVisible, 15.0f);
                }
            }
            switch (data->type) {
            case 1:
                if (propChrCanPickupBag((BagChr *)chr, (BagProp *)p)) {
                    if (curgameparms[18] == 2 && !(p->flags10 & 0x40)) {
                        int k;
#ifdef VERSION_US_1_1
                        const char *message = "Your bag has been stolen!";
#else
                        const char *message = languages[cur_language][1142];
#endif

                        for (k = 0; k < lvnumplayers; k++) {
                            if (pickupChrs[k].team == data->team) {
                                pickupPlayerMessage(&pickupPlayers[k], message);
                            }
                        }
                    }
                    p->flags10 |= 0x40;
                    data->state = 4;
                    p->flags10 &= ~2;
                    chr->bag = p;
                    propSetAttached(p, (Prop *)cprop->ob, PICKUP_F(PICKUP_F(cprop->ob, 92, char *), 24, int), 2);
                    if (curgameparms[18] == 7) {
                        switch (lvlevelnum) {
                        case 23:
                            soundStart(223, cprop->pos);
                            break;
                        case 21:
                            soundStart(224, cprop->pos);
                            break;
                        case 14:
                            soundStart(225, cprop->pos);
                            break;
                        case 2:
                            soundStart(226, cprop->pos);
                            break;
                        case 5:
                            soundStart(227, cprop->pos);
                            break;
                        case 9:
                            soundStart(228, cprop->pos);
                            break;
                        case 8:
                            soundStart(229, cprop->pos);
                            break;
                        case 24:
                            soundStart(230, cprop->pos);
                            break;
                        case 27:
                            soundStart(231, cprop->pos);
                            break;
                        }
                    } else {
                        soundStart(232, cprop->pos);
                    }
                    updateTeamFlags(cprop, chr->bag, 1);
                    PICKUP_F(p, PICKUP_HOLD, float) = chr->prop->pos[0];
                    PICKUP_F(p, PICKUP_HOLD + 4, float) = chr->prop->pos[1];
                    PICKUP_F(p, PICKUP_HOLD + 8, float) = chr->prop->pos[2];
                    if (PICKUP_F(cprop, 356, int *)) {
                        if (curgameparms[18] == 2 || curgameparms[18] == 5) {
#ifdef VERSION_US_1_1
                            hudMessage(*PICKUP_F(cprop, 356, int *), "Got the bag!");
#else
                            hudMessage(*PICKUP_F(cprop, 356, int *), languages[cur_language][1143]);
#endif
                        }
                    }
                    StatsAdd(37, chr->number, 1.0f);
                    return;
                }
                if (curgameparms[18] != 2) {
                    return;
                }
                if (data->state == 4) {
                    return;
                }
                if (chr->team != data->team) {
                    return;
                }
                if (!(p->flags10 & 0x40)) {
                    return;
                }
                soundStart(232, p->pos);
                p->pos[0] = data->home[0];
                data->unk36 = data->unk40;
                p->pos[1] = data->home[1];
                p->flags10 &= ~0x40;
                p->flags10 |= 1;
                p->pos[2] = data->home[2];
                data->state = 1;
                p->previousPos[0] = data->home[0];
                p->previousPos[1] = data->home[1];
                p->previousPos[2] = data->home[2];
                p->pitch = 0.0f;
                p->yaw = 0.0f;
                p->rollOffset = 0.0f;
                bagSecuredMessage((BagChr *)chr);
                propMakeVisible(p);
                return;
            case 2:
                if (!(data->gun >= 1 && data->gun <= 32 && lvIsValidGunCombo(data->gun))) {
                    return;
                }
                if (data->gun >= 1 && data->gun <= 32 && lvIsValidGunCombo(data->gun)) {
                    gunAddAmmo(chr, data->ammoA, data->ammoB);
                    if ((chr->type == 1 && (pickupGuns[data->gun].flags & 2)) || chr->type == 0) {
                        int had = chr->hasGun[data->gun];

                        chr->hasGun[data->gun] = 1;
                        if (gunShouldSwitchToOnPickup(chr, data->gun)) {
                            chr->gun = data->gun;
                        }
                        if (PICKUP_F(cprop, 356, int *)) {
                            if (!had) {
#ifdef VERSION_US_1_1
                                pickupPlayerMessage(PICKUP_F(cprop, 356, int *),
                                        vafmt("Got the %s", pickupCombos[data->gun].name));
#else
                                pickupPlayerMessage(PICKUP_F(cprop, 356, int *),
                                        vafmt(pickupGotFormat, languages[cur_language][1144],
                                                languages[cur_language][pickupCombos[data->gun].text]));
#endif
                            }
                            switch (chr->gun) {
                            case 7:
                            case 8:
                            case 9:
                            case 10:
                            case 17:
                                soundStart(134, cprop->pos);
                                break;
                            case 18:
                            case 19:
                            case 20:
                                soundStart(183, cprop->pos);
                                break;
                            case 32:
                                soundStart(135, cprop->pos);
                                break;
                            default:
                                soundStart(133, cprop->pos);
                                break;
                            }
                        }
                        StatsAddGun(4, chr->number, chr->gun, 1.0f);
                    }
                }
                if (data->unk92 != -1) {
                    pickupPropDelete(p);
                }
                return;
            case 4:
                PICKUP_F(cprop, 520, float) += data->amount;
                if (PICKUP_F(cprop, 520, float) > 1.0f) {
                    PICKUP_F(cprop, 520, float) = 1.0f;
                }
                if (PICKUP_F(cprop, 356, int *)) {
                    soundStart(184, cprop->pos);
                }
                StatsAdd(33, chr->number, 1.0f);
                return;
            case 8:
                chr->health += data->amount;
                if (chr->health > 1.0f) {
                    chr->health = 1.0f;
                }
                if (PICKUP_F(cprop, 356, int *)) {
                    soundStart(185, cprop->pos);
                }
                StatsAdd(34, chr->number, 1.0f);
                return;
            case 32: {
                int old = chr->ammo[data->team];

                gunAddAmmo(chr, data->team, data->gun);
                if (PICKUP_F(cprop, 356, int *)) {
                    soundStart(183, cprop->pos);
                }
                StatsAdd(35, chr->number, 1.0f);
                gunPickedUpAmmo(chr, data->team, old);
                return;
            }
            }
        }
        if (give) {
            Prop *bag = chr->bag;

            if (bag && chr->team == data->team) {
                BagData *bagData = (BagData *)bag->door;
                int k;

                propDropBagOnDrop(chr, p, bag);
                bag->pitch = 0.0f;
                bag->attached = 0;
                bag->attachUnk2 = 0;
                bag->yaw = 0.0f;
                bag->rollOffset = 0.0f;
                bag->attachUnk1 = -1;
                bag->mode = 2;
                bag->flags10 &= ~0x80;
                bag->flags10 &= ~0x40000000;
                bag->ob->flags = 0;
                obInstSetAnim(bag->ob, 0, bag->pitch);
                for (k = 0; k < bag->ob->model->unk4; k++) {
                    sceVu0UnitMatrix((float *)((char *)bag->ob->mtx + k * 64));
                }
                chr->bag = 0;
                bagData->state = 1;
                updateTeamFlags(cprop, bag, 0);
            }
        }
    }
}
__asm__(".purgem sqrt.s");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/rodata.5718_5778.s\"");
#endif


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

/**
 * Drops a bag at a drop pad and handles securing it.
 *
 * @param character Character dropping the bag.
 * @param pad Drop pad prop.
 * @param p Bag prop.
 */
void propDropBagOnDrop(void *character, void *pad, Prop *p) {
    DropChr *chr = character;
    Prop *chrProp = chr->prop;
    DropBag *padBag;
    DropBag *bag;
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

/**
 * Shows the bag secured message to the team.
 *
 * @param character Character who secured the bag.
 */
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




extern float updateframesf;
void transformHead(PropOb *ob, void *parts, void *matrices);
int soundDelayStartEx(int snd, float *pos, int vol, int delay);

/**
 * Creates a flying head prop from a source prop.
 *
 * @param source Source prop.
 * @param velocity Starting velocity.
 * @return The head prop.
 */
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
    head = propNew(((HeadSourceData *)source->door)->headId, source->pos[0], source->pos[1], source->pos[2], 0.0f);
    relocated = (signed char *)headrelocated;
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
typedef union {
    float f[16];
    void *v;
    PropOb *o;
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

extern float updateframesf;
extern int headtick;
float sqrtf(float x);

#ifdef VERSION_EU
#define HEAD_FPS 50.0f
#define HEAD_GRAVITY -0.01f
#else
#define HEAD_FPS 60.0f
#define HEAD_GRAVITY -0.0083333338f
#endif
#ifdef VERSION_US_1_1
#define HEAD_FADE_STATE 4
#else
#define HEAD_FADE_STATE 3
#endif
void propSetAttached(Prop *p, Prop *parent, int, int);
void obInstSetAnim(void *ob, int anim, float speed);
void sceVu0CopyMatrix(void *m0, void *m1);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void matrixRotZXY(float *matrix, float x, float y, float z);
int bgLineTest(int room, const float *origin, const float *direction, int type,
        float *distance, float *normal, int index, int flags, int, int);

#define HEAD_SKEL(ob, off) (*(int *)(*(char **)((char *)(ob) + 92) + (off)))

__asm__(".macro sqrt.s destination, source\n"
        ".ifnc \\source,$f12\n.error \"unexpected sqrt.s source\"\n.endif\n"
        ".irp n,0,1,2,3,4,5,6,7,8,9,10,11\n.ifc \\destination,$f\\n\n.word 0x460c0004 + (\\n << 6)\n.endif\n.endr\n"
        ".endm");
/**
 * Moves a head prop each frame with bounce and collision.
 *
 * @param p Head prop.
 */
void headPropTick(Prop *p) {
    HeadTickData *data;
    float inv;
    float m[4][4];
    float move[3];
    float hit[4];
    float normal[4];
    float dir[3];
    float bounce[3];
    float start[3];

    data = (HeadTickData *)p->door;
    data->timer -= updateframesf / HEAD_FPS;
    p->flags10 |= 0x40000000;
    if (data->timer < 1.0f) {
        int alpha = data->timer * 127.0f;

        if (alpha >= 0) {
            obInstSetOverrideStates(p->ob, HEAD_FADE_STATE, -1, -1, alpha & 0xff);
        }
    }
    switch (data->state) {
    case 0:
#ifdef VERSION_US_1_1
        p->flags10 |= 1;
#endif
        propSetAttached(p, (Prop *)data->owner->ob, HEAD_SKEL(data->owner->ob, 20), 0);
        data->state = 1;
        break;
    case 1: {
        Prop *owner;

        data->state = 2;
        sceVu0CopyMatrix(data, p->ob->mtx);
        owner = data->owner;
        p->pitch = owner->pitch;
        owner->flags10 |= 0x10000000;
        p->yaw = owner->yaw;
        p->rollOffset = owner->rollOffset;
        p->pos[0] = owner->pos[0];
        p->pos[1] = owner->pos[1];
        p->pos[2] = owner->pos[2];
        obInstSetAnim(p->ob, 1, 0.0f);
#ifndef VERSION_US_1_1
        p->flags |= 4;
#endif
        break;
    }
    case 2: {
        float scale;

#ifdef VERSION_US_1_1
        p->flags |= 4;
        sceVu0CopyMatrix(p->ob->mtx, data);
        p->fpos[0] = data->vel[0];
        p->fpos[1] = data->vel[1] + 0.5f;
#else
        p->flags10 |= 1;
        sceVu0CopyMatrix(p->ob->mtx, data);
        p->fpos[0] = data->vel[0];
        if (updateframesf != 0.0f) {
            p->fpos[1] = data->vel[1] + 0.5f / updateframesf;
        } else {
            p->fpos[1] = data->vel[1] + 0.5f;
        }
#endif
        p->fpos[2] = data->vel[2];
        inv = sqrtf(p->fpos[0] * p->fpos[0] + p->fpos[1] * p->fpos[1] + p->fpos[2] * p->fpos[2]);
        inv = 1.0f / inv;
        data->state = 3;
        p->mode = 2;
        headtick = 0;
        scale = inv * 12.0f / HEAD_FPS;
        p->fpos[0] *= scale;
        p->fpos[1] *= scale;
        p->fpos[2] *= scale;
        data->rot[0] = 15.0f;
        data->rot[1] = 0.0f;
        data->rot[2] = 0.0f;
        break;
    }
    case 3: {
        unsigned int saved;
        int result;
        float *mtx;

        sceVu0CopyMatrix(p->ob->mtx, data);
        if (data->timer < 0.0f) {
            data->state = 4;
        }
        move[0] = p->fpos[0] * updateframesf;
        move[1] = p->fpos[1] * updateframesf;
        move[2] = p->fpos[2] * updateframesf;
        mtx = (float *)p->ob->mtx;
        start[0] = p->pos[0] + ((HeadMtx *)mtx)->f[12];
        start[1] = p->pos[1] + ((HeadMtx *)mtx)->f[13];
        start[2] = p->pos[2] + ((HeadMtx *)mtx)->f[14];
        saved = data->owner->flags10;
        data->owner->flags10 = saved & 0xffffffdf;
        result = bgLineTest(p->room, start, move, 0, hit, normal, (int)&p->room, 48, 0, 0);
        data->owner->flags10 = saved;
        if (result) {
            float len, d;

            data->rot[0] *= 0.8f;
            data->rot[1] *= 0.8f;
            data->rot[2] *= 0.8f;
            len = sqrtf(move[0] * move[0]) + move[1] * move[1] + move[2] * move[2];
            inv = 1.0f / len;
            dir[0] = move[0] * inv;
            dir[1] = move[1] * inv;
            dir[2] = move[2] * inv;
            d = dir[0] * normal[0] + dir[1] * normal[1] + dir[2] * normal[2];
            d = d + d;
            bounce[0] = dir[0] - d * normal[0];
            bounce[1] = dir[1] - d * normal[1];
            bounce[2] = dir[2] - d * normal[2];
            if (len < 0.001f) {
#ifdef VERSION_US_1_1
                len = 0.0f;
                data->rot[0] = len;
                data->rot[1] = len;
                data->rot[2] = len;
#else
                data->rot[0] = 0.0f;
                len = 0.0f;
                data->rot[1] = 0.0f;
                data->rot[2] = 0.0f;
#endif
            }
#ifdef VERSION_US_1_1
            p->fpos[0] = bounce[0] * len * 0.6f;
            p->fpos[1] = bounce[1] * len * 0.6f;
            p->fpos[2] = bounce[2] * len * 0.6f;
#else
            {
                register float vx __asm__("$f1");
                register float vy __asm__("$f2");
                register float vz __asm__("$f3");

                if (updateframesf != 0.0f) {
                    vx = bounce[0] * len * 0.6f / updateframesf;
                    vy = bounce[1] * len * 0.6f / updateframesf;
                    vz = bounce[2] * len * 0.6f / updateframesf;
                    __asm__ volatile("");
                } else {
                    vx = bounce[0] * len * 0.6f;
                    vy = bounce[1] * len * 0.6f;
                    vz = bounce[2] * len * 0.6f;
                }
                p->fpos[0] = vx;
                p->fpos[1] = vy;
                p->fpos[2] = vz;
            }
#endif
        } else {
            float vy = p->fpos[1] + updateframesf * HEAD_GRAVITY;

            p->pos[0] += move[0];
            p->pos[1] += move[1];
            p->pos[2] += move[2];
            p->fpos[0] *= 0.98f;
            p->fpos[1] = vy * 0.98f;
            p->fpos[2] *= 0.98f;
            data->ang[0] += data->rot[0] * updateframesf;
            if (data->ang[0] > 360.0f) {
                data->ang[0] -= 360.0f;
            }
            if (data->ang[0] < 0.0f) {
                data->ang[0] += 360.0f;
            }
            data->ang[1] += data->rot[1] * updateframesf;
            if (data->ang[1] > 360.0f) {
                data->ang[1] -= 360.0f;
            }
            if (data->ang[1] < 0.0f) {
                data->ang[1] += 360.0f;
            }
            data->ang[2] += data->rot[2] * updateframesf;
            if (data->ang[2] > 360.0f) {
                data->ang[2] -= 360.0f;
            }
            if (data->ang[2] < 0.0f) {
                data->ang[2] += 360.0f;
            }
        }
        {
            register float sx __asm__("$f20");
            register float sy __asm__("$f21");
            register float sz __asm__("$f22");

            sx = ((HeadMtx *)p->ob->mtx)->f[12];
            sy = ((HeadMtx *)p->ob->mtx)->f[13];
            sz = ((HeadMtx *)p->ob->mtx)->f[14];
            ((HeadMtx *)p->ob->mtx)->f[12] = -p->boundsCenter[0];
            ((HeadMtx *)p->ob->mtx)->f[13] = -p->boundsCenter[1];
            ((HeadMtx *)p->ob->mtx)->f[14] = -p->boundsCenter[2];
            {
                float rx = data->ang[0] * 3.1415927f / 180.0f;
                float ry = data->ang[1] * 3.1415927f / 180.0f;
                float rz = data->ang[2] * 3.1415927f / 180.0f;

                __asm__ volatile("" : : "f" (rx), "f" (ry), "f" (rz));
                matrixRotZXY((float *)m, rx, ry, rz);
            }
            sceVu0MulMatrix(p->ob->mtx, p->ob->mtx, m);
            ((HeadMtx *)p->ob->mtx)->f[12] = sx;
            ((HeadMtx *)p->ob->mtx)->f[13] = sy;
            ((HeadMtx *)p->ob->mtx)->f[14] = sz;
        }
        break;
    }
    case 4:
        propDelete(p);
        break;
    }
}
__asm__(".purgem sqrt.s");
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
/**
 * Runs one frame of a door, moving it between open and closed.
 *
 * @param p Door prop.
 */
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
/**
 * Locks a door.
 *
 * @param idx Door index.
 */
void doorLock(int idx) {
    doors[idx]->door->locked = 1;
}

/**
 * Unlocks a door.
 *
 * @param idx Door index.
 */
void doorUnlock(int idx) {
    doors[idx]->door->locked = 0;
}

/**
 * Opens a door.
 *
 * @param idx Door index.
 */
void doorOpen(int idx) {
    doors[idx]->door->open = 1;
}

/**
 * Closes a door.
 *
 * @param idx Door index.
 */
void doorClose(int idx) {
    doors[idx]->door->open = 0;
}
/**
 * Computes where a player stands to use a remote prop.
 *
 * @param p Remote prop.
 * @param yaw Yaw angle.
 * @param position Receives the position.
 */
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

/**
 * Computes the angle toward a remote prop from a position.
 *
 * @param p Remote prop.
 * @param position Position.
 * @return The angle.
 */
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
#ifdef VERSION_EU
#define RT_FPS 50.0f
#define RT_FIREMOD 83
#define RT_FIREWIN 26
#define RT_RECHECK 250
#else
#define RT_FPS 60.0f
#define RT_FIREMOD 100
#define RT_FIREWIN 31
#define RT_RECHECK 300
#endif
#define RT_PI 3.1415927f
#define RT_MTX(i) ((float *)((char *)p->ob->mtx + (i) * 64))
#define RT_PLAYER(pp) (*(RTPlayer **)((char *)(pp) + 356))
/* matrixTrans(m, 0, 0, -src mul) with the original argument setup order. */
#define RT_TRANSZ(src, mul) \
    { \
        float tz_ = (src); \
        float *mp_; \
        register float a12_ __asm__("$f12"); \
        register float a13_ __asm__("$f13"); \
        __asm__ volatile("addiu %0,$sp,16" : "=r"(mp_) : "f"(tz_)); \
        a12_ = zero; \
        a13_ = zero; \
        __asm__ volatile("" : : "f"(a12_), "f"(a13_)); \
        matrixTrans(mp_, a12_, a13_, -tz_ mul); \
    }
/* The barrier keeps the matrix address load in the call delay slot. */
#define RT_ROTATE() \
    { \
        float rx = r->pitch * RT_PI / 180.0f; \
        float ry = r->yaw * RT_PI / 180.0f; \
        float rz = r->roll * RT_PI / 180.0f; \
        __asm__ volatile("" : : "f"(rx), "f"(ry), "f"(rz)); \
        matrixRotZXY((float *)m, rx, ry, rz); \
    }
#define RT_RAND()((float)(unsigned int)newrnd() * 2.3283064e-10f)







extern RTPlayerSlot *rtPlayers __asm__("players");
extern char *rtChrinfo __asm__("chrinfo");
extern RTFront *rtFront __asm__("front");
extern int updateframesi;
extern float updateframesf;
float tanf(float x);
float anglediff(float a, float b);
int ilinkGetNumLocalPlayers(void);
void gunSetPlayerZoom(void *chr, int id);
void gunRemoteFire(Prop *p, RTLink *link, int, int, int, int);
int joyGetShockLeft(int player);
int joyGetShockRight(int player);
void joySetShock(int player, int left, int right);
int bgLineTest(int room, const float *origin, const float *direction, int type,
        float *distance, float *normal, int index, int flags, int, int);

/* R5900 sqrt.s takes its source in the ft field. */
__asm__(".macro sqrt.s fd, fs\n"
        ".irp n,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31\n"
        ".ifc \\fs,$f\\n\n.set rtick_fs, \\n\n.endif\n"
        ".ifc \\fd,$f\\n\n.set rtick_fd, \\n\n.endif\n"
        ".endr\n"
        ".word 0x46000004 | (rtick_fs << 16) | (rtick_fd << 6)\n"
        ".endm");
/* Keep the zero load hazard-free as in the original. */
__asm__(".macro mtc1 rs, fs\n"
        ".irp n,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31\n"
        ".ifc \\rs,$\\n\n.set rtick_rs, \\n\n.endif\n"
        ".ifc \\fs,$f\\n\n.set rtick_ft, \\n\n.endif\n"
        ".endr\n"
        ".word 0x44800000 | (rtick_rs << 16) | (rtick_ft << 11)\n"
        ".endm");
/**
 * Runs one frame of a remote controlled prop.
 *
 * @param p Remote prop.
 */
void remotePropTick(Prop *p) {
    float m[4][4];
    float dir[3];
    float offset[3];
    float dir2[3];
    float from[3];
    float from2[3];
    PropOb *ob;
    RTRemote *r;
    PropPart *part;
    int mode;
    float *pivot;
    int fire = 0;
    int i;
    float dx, dy;

    ob = p->ob;
    r = (RTRemote *)p->door;
    ob->flags &= 0xfffc;
    if (r->state == 0 || !(p->flags10 & 1)) {
        for (i = 0; i < p->ob->model->unk4; i++) {
            sceVu0UnitMatrix(RT_MTX(i));
        }
        return;
    }
    r->link->timer += updateframesi;
    part = (PropPart *)ob->model - ob->model->numparts;
    if (p->id == 425) {
        mode = 3;
    } else if (part->unk7 == 1) {
        mode = 2;
    } else {
        mode = 1;
    }
    pivot = (float *)remoteGetPivoteOffset(p);
    if (r->state == 1) {
        r->pitch += r->pitchVel * updateframesf;
        if (r->pitch < r->pitchMin) {
            r->pitch = r->pitchMin;
            r->pitchVel = -r->pitchVel;
        }
        if (r->pitch > r->pitchMax) {
            r->pitch = r->pitchMax;
            r->pitchVel = -r->pitchVel;
        }
        r->yaw += r->yawVel * updateframesf;
        if (r->yaw < r->yawMin) {
            r->yaw = r->yawMin;
            r->yawVel = -r->yawVel;
        }
        if (r->yaw > r->yawMax) {
            r->yaw = r->yawMax;
            r->yawVel = -r->yawVel;
        }
        r->roll += r->rollVel * updateframesf;
        if (r->roll < r->rollMin) {
            r->roll = r->rollMin;
            r->rollVel = -r->rollVel;
        }
        if (r->roll > r->rollMax) {
            r->roll = r->rollMax;
            r->rollVel = -r->rollVel;
        }
        r->pitchTarget = r->pitch;
        r->yawTarget = r->yaw;
        i = 0;
        offset[0] = pivot[0];
        offset[1] = pivot[1];
        offset[2] = pivot[2];
        matrixRotY(m, p->yaw * RT_PI / 180.0f);
        matrixVecRotAligned(m, offset);
        dy = p->pos[1] + offset[0] - r->origin[1];
        dx = dy / tanf(r->pitch * RT_PI / 180.0f);
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 1.0f;
        {
            float a = (r->yaw + p->yaw) * RT_PI / 180.0f;

            __asm__ volatile("" : : "f"(a));
            matrixRotY(m, a);
        }
        matrixVecRotAligned(m, dir);
        dir[0] *= dx;
        dir[1] *= dx;
        dir[2] *= dx;
        r->aim[0] = p->pos[0] + offset[0] + dir[0];
        r->aim[1] = r->origin[1];
        r->aim[2] = p->pos[2] + offset[2] + dir[2];
        if (lvnumplayers > 0) {
            do {
                Prop *pp = rtPlayers[i].prop;
                RTChr *chr = (RTChr *)pp->door;
                float dz;

                if (chr->flags & 0x20) {
                    goto next;
                }
                dx = r->aim[0] - pp->pos[0];
                dy = r->aim[1] - pp->pos[1];
                dz = r->aim[2] - pp->pos[2];
                if (dx * dx + dy * dy + dz * dz < r->range * r->range) {
                    if (r->team == 0 || r->team != chr->team) {
                        remoteGetPivotePos(p, from);
                        dir2[0] = pp->pos[0] - from[0];
                        dir2[1] = pp->pos[1] + 1.0f - from[1];
                        dir2[2] = pp->pos[2] - from[2];
                        if (!bgLineTest(r->room, from, dir2, 0, 0, 0, 0, -3, 0, 0)) {
                            r->timer = 0;
                            r->state = 2;
                            r->target = pp;
                        }
                    }
                }
            next:
                i++;
            } while (i < lvnumplayers);
        }
    } else if (r->state == 2) {
        Prop *t;
        float inv;
        float pitch;
        float yaw;
        int ok;
        double d;

        offset[0] = pivot[0];
        offset[1] = pivot[1];
        offset[2] = pivot[2];
        matrixRotY(m, p->yaw * RT_PI / 180.0f);
        matrixVecRotAligned(m, offset);
        t = r->target;
        dir[0] = t->pos[0] - (p->pos[0] + offset[0]);
        dir[1] = t->pos[1] + 1.0f - (p->pos[1] + offset[1]);
        dir[2] = t->pos[2] - (p->pos[2] + offset[2]);
        inv = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        dir[0] *= inv;
        dir[1] *= inv;
        dir[2] *= inv;
        matrixRotY(m, -(p->yaw * RT_PI / 180.0f));
        matrixVecRotAligned(m, dir);
        if (part->unk7 == 1) {
            pitch = r->pitch;
            ok = 0;
        } else {
            pitch = -(atan2f(dir[1], sqrtf(dir[0] * dir[0] + dir[2] * dir[2])) * 180.0f / RT_PI);
            if (pitch < 0.0f) {
                pitch += 360.0f;
            }
            ok = 1;
        }
        yaw = atan2f(dir[0], dir[2]) * 180.0f / RT_PI;
        if (yaw < -90.0f) {
            yaw += 360.0f;
        }
        if (pitch > r->pitchMax) {
            pitch = r->pitchMax;
            ok = 0;
        }
        if (pitch < r->pitchMin) {
            pitch = r->pitchMin;
            ok = 0;
        }
        if (yaw > r->yawMax) {
            yaw = r->yawMax;
            ok = 0;
        }
        if (yaw < r->yawMin) {
            yaw = r->yawMin;
            ok = 0;
        }
        d = anglediff(yaw, r->yaw);
        if (d < 0.0) {
            d = -d;
        }
        if (d < 5.0) {
            if (r->pitch < pitch) {
                r->pitch += 4.0f;
                if (pitch < r->pitch) {
                    r->pitch = pitch;
                }
            } else {
                r->pitch -= 4.0f;
                if (r->pitch < pitch) {
                    r->pitch = pitch;
                }
            }
        }
        if (r->yaw < yaw) {
            r->yaw += 4.0f;
            if (yaw < r->yaw) {
                r->yaw = yaw;
            }
        } else {
            r->yaw -= 4.0f;
            if (r->yaw < yaw) {
                r->yaw = yaw;
            }
        }
        if (ok) {
            if (r->timer % RT_FIREMOD >= RT_FIREWIN) {
                ok = 0;
            }
            if (ok && yaw == r->yaw && pitch == r->pitch) {
                fire = 1;
            }
        }
        r->timer += updateframesi;
        if (r->timer >= RT_RECHECK) {
            RTChr *tc = (RTChr *)r->target->door;

            remoteGetPivotePos(p, from2);
            dir2[0] = r->target->pos[0] - from2[0];
            dir2[1] = r->target->pos[1] + 1.0f - from2[1];
            dir2[2] = r->target->pos[2] - from2[2];
            if ((tc->flags & 0x20) || bgLineTest(r->room, from2, dir2, 0, 0, 0, 0, -3, 0, 0)) {
                r->state = 3;
            } else {
                r->timer = 0;
            }
        }
    } else if (r->state == 3) {
        if (r->yawTarget == r->yaw) {
            if (r->pitchTarget > r->pitch) {
                r->pitch += 2.0f;
                if (r->pitchTarget < r->pitch) {
                    r->pitch = r->pitchTarget;
                }
            } else {
                r->pitch -= 2.0f;
                if (r->pitch < r->pitchTarget) {
                    r->pitch = r->pitchTarget;
                }
            }
        }
        if (r->yaw < r->yawTarget) {
            r->yaw += 2.0f;
            if (r->yawTarget < r->yaw) {
                r->yaw = r->yawTarget;
            }
        } else {
            r->yaw -= 2.0f;
            if (r->yaw < r->yawTarget) {
                r->yaw = r->yawTarget;
            }
        }
        if (r->pitch == r->pitchTarget && r->yaw == r->yawTarget) {
            r->state = 1;
        }
    } else if (r->state == 4) {
        for (i = 0; i < ilinkGetNumLocalPlayers(); i++) {
            RTChr *ci = (RTChr *)(rtChrinfo + i * 4624);
            Prop *pp = ci->prop;
            RTPlayer *pl = RT_PLAYER(pp);
            int btn;
            float dx, dy, dz;

            if (!rtFront->paused) {
                btn = joyNewBut(pl->joy);
            } else {
                btn = 0;
            }
            if (!(btn & pl->useMask) || pl->mode || updateframesi <= 0) {
                continue;
            }
            dx = pp->pos[0] - p->pos[0];
            dy = pp->pos[1] - p->pos[1];
            dz = pp->pos[2] - p->pos[2];
            if (dx * dx + dy * dy + dz * dz < 0.7225f) {
                float a;

                remoteGetPivotePos(p, dir2);
                soundStart(218, pl->pos);
                r->state = 5;
                r->target = pp;
                pl->mode = 6;
                a = atan2f(dir2[0] - pl->pos[0], dir2[2] - pl->pos[2]) * 180.0f / RT_PI;
                ci->remote = p;
                r->useYaw = a;
                if (a < 0.0f) {
                    r->useYaw = a + 360.0f;
                }
                r->usePitch = -pl->pitch;
                if (r->usePitch < -10.0f) {
                    r->usePitch = -10.0f;
                } else if (r->usePitch > 30.0f) {
                    r->usePitch = 30.0f;
                }
                if (ci->unk260 == ci->unk264) {
                    ci->unk264 = ci->unk260;
                }
                ci->unk260 = 0;
                gunSetPlayerZoom(pl, r->link->owner);
            }
        }
    } else if (r->state == 5) {
        Prop *pp = r->target;
        RTPlayer *pl = RT_PLAYER(pp);
        RTChr *chr = (RTChr *)pp->door;
        int btn;

        if (!rtFront->paused) {
            btn = joyNewBut(pl->joy);
        } else {
            btn = 0;
        }
        if (chr->remote == 0 || (chr->flags & 0x20)) {
            r->state = 4;
        } else if (btn & pl->useMask) {
            chr->remote = 0;
            r->state = 4;
            pl->mode = 0;
            if (chr->unk264) {
                chr->unk260 = chr->unk264;
            }
            chr->unk264 = 0;
        } else {
            int yawDone = 0;
            int pitchDone = 0;
            int inPos = 0;
            float step = updateframesf * 4.0f;
            float diff;

            diff = anglediff(r->useYaw, r->yaw + p->yaw);
            remoteGetStandPos(p, r->useYaw, dir2);
            if (pp->pos[0] == dir2[0] && pp->pos[1] == dir2[1] && pp->pos[2] == dir2[2]
                    && pl->yaw == r->useYaw && pl->pitch == -r->usePitch) {
                inPos = 1;
            }
            if ((diff >= 0.0f ? diff : -diff) < step) {
                yawDone = 1;
                r->yaw = r->useYaw - p->yaw;
            } else {
                r->yaw += diff < 0.0f ? step : -step;
            }
            diff = anglediff(r->usePitch, r->pitch);
            if ((diff >= 0.0f ? diff : -diff) < step) {
                pitchDone = 1;
                r->pitch = r->usePitch;
            } else {
                r->pitch += diff < 0.0f ? step : -step;
            }
            if (yawDone && pitchDone && inPos) {
                r->state = 6;
                pl->mode = 7;
            }
        }
    } else if (r->state == 6) {
        Prop *pp = r->target;
        RTChr *chr = (RTChr *)pp->door;
        RTPlayer *pl = RT_PLAYER(pp);
        int btn;

        if (!rtFront->paused) {
            btn = joyNewBut(pl->joy);
        } else {
            btn = 0;
        }
        if (chr->remote == 0 || (chr->flags & 0x20)) {
            r->state = 4;
        } else if (btn & pl->useMask) {
            chr->remote = 0;
            r->state = 4;
            pl->mode = 0;
            if (chr->unk264) {
                chr->unk260 = chr->unk264;
            }
            chr->unk264 = 0;
            soundStart(219, pl->pos);
        } else {
            r->yaw = chr->unk2972 - p->yaw;
            r->pitch = -chr->unk2968;
        }
        StatsAdd(63, pl->joy, updateframesf * (1.0f / RT_FPS));
    }
    for (i = 0; i < p->ob->model->unk4; i++) {
        sceVu0UnitMatrix(RT_MTX(i));
    }
    matrixTrans(m, pivot[0], pivot[1], pivot[2]);
    sceVu0MulMatrix(RT_MTX(mode), RT_MTX(mode), m);
    RT_ROTATE();
    sceVu0MulMatrix(RT_MTX(mode), RT_MTX(mode), m);
    matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
    sceVu0MulMatrix(RT_MTX(mode), RT_MTX(mode), m);
    if (p->id == 425) {
        float *q = pivot;
        int j;
        register float zero __asm__("$f23");
        register float k17 __asm__("$f22");

        for (j = 0; j < updateframesi; j++) {
            r->recoil[0] *= 0.75f;
            r->recoil[1] *= 0.75f;
            r->recoil[2] *= 0.8f;
            r->recoil[3] *= 0.771f;
        }
        if (r->recoil[3] > 0.1f && updateframesi && r->target) {
            RTPlayer *pl = RT_PLAYER(r->target);

            if (pl) {
                int k = pl->joy;

                if ((rtPlayers[k].pad->flags & 0x50) == 0x50) {
                    int left = joyGetShockLeft(k);

                    joySetShock(k, left, joyGetShockRight(k) + (int)(r->recoil[3] * 128.0f));
                }
            }
        }
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        zero = 0.0f;
        k17 = 0.17f;
        sceVu0MulMatrix(RT_MTX(4), RT_MTX(4), m);
        sceVu0MulMatrix(RT_MTX(5), RT_MTX(5), m);
        sceVu0MulMatrix(RT_MTX(6), RT_MTX(6), m);
        sceVu0MulMatrix(RT_MTX(7), RT_MTX(7), m);
        sceVu0MulMatrix(RT_MTX(8), RT_MTX(8), m);
        RT_ROTATE();
        sceVu0MulMatrix(RT_MTX(4), RT_MTX(4), m);
        sceVu0MulMatrix(RT_MTX(5), RT_MTX(5), m);
        sceVu0MulMatrix(RT_MTX(6), RT_MTX(6), m);
        sceVu0MulMatrix(RT_MTX(7), RT_MTX(7), m);
        sceVu0MulMatrix(RT_MTX(8), RT_MTX(8), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(4), RT_MTX(4), m);
        sceVu0MulMatrix(RT_MTX(5), RT_MTX(5), m);
        sceVu0MulMatrix(RT_MTX(6), RT_MTX(6), m);
        sceVu0MulMatrix(RT_MTX(7), RT_MTX(7), m);
        sceVu0MulMatrix(RT_MTX(8), RT_MTX(8), m);
        RT_TRANSZ(r->recoil[2], );
        sceVu0MulMatrix(RT_MTX(4), RT_MTX(4), m);
        RT_TRANSZ(r->recoil[1], );
        sceVu0MulMatrix(RT_MTX(5), RT_MTX(5), m);
        RT_TRANSZ(r->recoil[0], );
        sceVu0MulMatrix(RT_MTX(6), RT_MTX(6), m);
        RT_TRANSZ(r->recoil[0], * k17);
        sceVu0MulMatrix(RT_MTX(7), RT_MTX(7), m);
        RT_TRANSZ(r->recoil[1], * k17);
        sceVu0MulMatrix(RT_MTX(8), RT_MTX(8), m);
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        RT_ROTATE();
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        pivot = (float *)(part->offset + 12);
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        {
            float z0_;
            register float r1_ __asm__("$f14") = RT_RAND();

            __asm__("mtc1 $0,%0" : "=f"(z0_) : "f"(r1_));
            matrixRotZXY((float *)m, zero, z0_, r1_ * 360.0f);
        }
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(1), RT_MTX(1), m);
        matrixTrans(m, q[0], q[1], q[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        RT_ROTATE();
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixTrans(m, -q[0], -q[1], -q[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        pivot = (float *)(part->offset + 24);
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixRotZXY((float *)m, 0.0f, 0.0f, RT_RAND() * 360.0f);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
    } else if (mode == 1) {
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        RT_ROTATE();
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        pivot = (float *)part->offset;
        matrixTrans(m, pivot[0], pivot[1], pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixRotZXY((float *)m, 0.0f, 0.0f, RT_RAND() * 360.0f * RT_PI / 180.0f);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
        matrixTrans(m, -pivot[0], -pivot[1], -pivot[2]);
        sceVu0MulMatrix(RT_MTX(2), RT_MTX(2), m);
    }
    if (fire) {
        gunRemoteFire(p, r->link, 0, 0, 3, 0);
    }
}
__asm__(".purgem sqrt.s");
__asm__(".purgem mtc1");
#ifdef VERSION_EU
#define CHRTICK_FPS 50.0f
#else
#define CHRTICK_FPS 60.0f
#endif
#define CHRI(o) (*(int *)((char *)chr + (o)))
#define CHRF(o) (*(float *)((char *)chr + (o)))
#define OBI(o) (*(int *)((char *)ob + (o)))
#define PANIM (p->timer)
#define PPREV (p->previousTimer)
#define CHRRAND() ((float)(unsigned int)newrnd() * 2.3283064e-10f)



extern ChrTickGun chrTickGuns[] __asm__("guns");
extern int chrTickNumActiveChars __asm__("numactivechars");
extern int lvnumplayers;
void obInstSetOverrideCol(void *ob, float alpha, int r, int g, int b);
int gunIsPunching(void *chr);
int gameGetRankTeam(int team);
void enemyTick(Prop *p);
void setAnim(Prop *p, int anim, float speed, float frame);

/* R5900 sqrt.s takes its source in the ft field. */
__asm__(".macro sqrt.s fd, fs\n"
        ".irp n,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31\n"
        ".ifc \\fs,$f\\n\n.set chrtick_fs, \\n\n.endif\n"
        ".ifc \\fd,$f\\n\n.set chrtick_fd, \\n\n.endif\n"
        ".endr\n"
        ".word 0x46000004 | (chrtick_fs << 16) | (chrtick_fd << 6)\n"
        ".endm");
/**
 * Runs one frame of a character prop.
 *
 * @param p Character prop.
 * @note Quirk: reads fields through fixed byte offsets.
 */
void chrPropTick(Prop *p) {
    char *chr = (char *)p->door;
    int rank;
    float r;

    if (CHRF(2900) > 0.0f) {
        CHRF(2900) -= updateframesf / CHRTICK_FPS;
    }
    if (CHRI(4520) == 0) {
        float level = CHRF(2900) / 2.5f;

        if (level > 1.0f) {
            level = 1.0f;
        }
        if (level > 0.0f) {
            float pulse = (g_SinTable[(int)((float)gameframe * 6.0f / CHRTICK_FPS * 325.94931f + 0.5f) & 2047]
                    + 1.0f) * 0.5f * 0.5f + 0.5f;
            float alpha = pulse * sqrtf(level);
            ChrTickTeam *t = *(ChrTickTeam **)(chr + 4516);

            if (t != 0) {
                int team = t->team;
                int r, g, b;

#ifndef VERSION_US_1_1
                if (team >= 0)
#endif
                {
                    switch (team) {
                    case 0:
                        r = 255;
                        g = 64;
                        b = 64;
                        break;
                    case 1:
                        r = 255;
                        g = 255;
                        b = 64;
                        break;
                    case 2:
                        r = 64;
                        g = 64;
                        b = 255;
                        break;
                    case 3:
                        r = 64;
                        g = 255;
                        b = 255;
                        break;
                    default:
                        r = 64;
                        g = 64;
                        b = 255;
                        break;
                    }
                    obInstSetOverrideCol(p->ob, alpha, r, g, b);
                }
            } else {
                PropOb *ob = p->ob;

                obInstSetOverrideCol(ob, alpha, OBI(316), OBI(320), OBI(324));
            }
        } else {
            obInstSetOverrideCol(p->ob, 0.0f, 0, 0, 0);
        }
    }
    if (CHRI(260) != 0 || gunIsPunching(chr)) {
        StatsAddGun(3, CHRI(0), CHRI(260), updateframesf * (1.0f / CHRTICK_FPS));
    }
    if (CHRI(484) != 0) {
        StatsAdd(36, CHRI(0), updateframesf * (1.0f / CHRTICK_FPS));
    }
    rank = gameGetRankTeam(CHRI(24));
    if (rank == 0) {
        StatsAdd(40, CHRI(0), updateframesf * (1.0f / CHRTICK_FPS));
    } else if (rank == lvnumplayers + chrTickNumActiveChars - 1) {
        StatsAdd(41, CHRI(0), updateframesf * (1.0f / CHRTICK_FPS));
    }
    if (lvlevelnum == 102) {
        PANIM = 0;
        return;
    }
    if (CHRI(8) != 0) {
        enemyTick(p);
        return;
    }
    {
    int players = lvnumplayers;

    PPREV = PANIM;
    if (CHRI(0) < players) {
        if (CHRI(484) != 0) {
            if (CHRI(440) != 0) {
                int flags = chrTickGuns[CHRI(376)].flags;

                if (flags & 2) {
                    if ((flags & 4) || (CHRI(2708) & 0x10)) {
                        PANIM = 9;
                    } else {
                        PANIM = 7;
                    }
                } else if (CHRI(2708) & 0x10) {
                    PANIM = 8;
                } else {
                    PANIM = 7;
                }
            } else {
                PANIM = 7;
            }
        } else if (CHRI(332) != 0 && CHRI(440) != 0) {
            int flags = chrTickGuns[CHRI(376)].flags;

            if (flags & 2) {
                if ((flags & 4) || (CHRI(2708) & 0x10)) {
                    PANIM = 6;
                } else {
                    PANIM = 0;
                }
            } else if (CHRI(2708) & 0x10) {
                PANIM = 5;
            } else {
                PANIM = 0;
            }
        } else if (CHRI(332) != 0 || CHRI(440) != 0) {
            if (chrTickGuns[CHRI(376)].flags & 2) {
                if (CHRI(2708) & 0x10) {
                    PANIM = 4;
                } else {
                    PANIM = 3;
                }
            } else if (CHRI(2708) & 0x10) {
                PANIM = 2;
            } else {
                PANIM = 1;
            }
        } else {
            PANIM = 0;
        }
        if (PROP_OB_ANIM(p)->anims[3] == 1) {
            PANIM += 20;
        }
        return;
    }
    }
    if (PANIM >= 20) {
        PANIM -= 20;
    }
    if (CHRI(484) != 0) {
        if (CHRI(440) != 0) {
            int flags = chrTickGuns[CHRI(376)].flags;

            if (flags & 2) {
                if (CHRI(2708) & 0x10) {
                    if (PANIM != 8 && PANIM != 9) {
                        if (0.5f < CHRRAND()) {
                            PANIM = 8;
                        } else {
                            PANIM = 9;
                        }
                    }
                } else if (PANIM < 7) {
                    r = CHRRAND();

                    if (r < 0.33f) {
                        PANIM = 7;
                    } else if (r < 0.66f) {
                        PANIM = 8;
                    } else {
                        PANIM = 9;
                    }
                }
            } else if (CHRI(2708) & 0x10) {
                PANIM = 8;
            } else if (PANIM != 7 && PANIM != 8) {
                if (0.5f < CHRRAND()) {
                    PANIM = 7;
                } else {
                    PANIM = 8;
                }
            }
        } else {
            PANIM = 7;
        }
    } else if (CHRI(332) != 0 && CHRI(440) != 0) {
        int flags = chrTickGuns[CHRI(376)].flags;

        if (flags & 2) {
            if (CHRI(2708) & 0x10) {
                if (flags & 4) {
                    PANIM = 6;
                } else if (PANIM != 6 && PANIM != 9 && PANIM != 5) {
                    r = CHRRAND();

                    if (r < 0.33f) {
                        PANIM = 6;
                    } else if (r < 0.66f) {
                        PANIM = 9;
                    } else {
                        PANIM = 5;
                    }
                }
            } else if (flags & 4) {
                PANIM = 6;
            } else if (PANIM != 0 && PANIM != 1 && PANIM != 6 && PANIM != 9) {
                r = CHRRAND();

                if (r < 0.25f) {
                    PANIM = 0;
                } else if (r < 0.5f) {
                    PANIM = 1;
                } else if (r < 0.75f) {
                    PANIM = 6;
                } else {
                    PANIM = 9;
                }
            }
        } else if (CHRI(2708) & 0x10) {
            if (PANIM != 2 && PANIM != 5) {
                if (0.9f < CHRRAND()) {
                    PANIM = 2;
                } else {
                    PANIM = 5;
                }
            }
        } else if (PANIM >= 2) {
            if (0.5f < CHRRAND()) {
                PANIM = 0;
            } else {
                PANIM = 1;
            }
        }
    } else if (CHRI(332) != 0 || CHRI(440) != 0) {
        int flags = chrTickGuns[CHRI(376)].flags;

        if (flags & 2) {
            if (CHRI(2708) & 0x10) {
                if (flags & 4) {
                    PANIM = 4;
                } else if (PANIM != 2 && PANIM != 4) {
                    if (CHRI(2716) == 0x100000) {
                        PANIM = 4;
                    } else {
                        if (0.5f < CHRRAND()) {
                            PANIM = 2;
                        } else {
                            PANIM = 4;
                        }
                    }
                }
            } else if (flags & 4) {
                PANIM = 3;
            } else if (PANIM != 1 && PANIM != 3) {
                r = CHRRAND();

                if (r < 0.5f) {
                    PANIM = 1;
                } else {
                    PANIM = 3;
                }
            }
        } else if (CHRI(2708) & 0x10) {
            PANIM = 2;
        } else if (PANIM != 0 && PANIM != 1) {
            if (0.5f < CHRRAND()) {
                PANIM = 0;
            } else {
                PANIM = 1;
            }
        }
    } else {
        PANIM = 0;
    }
    {
        PropOb *ob = p->ob;
        int *anims = PROP_OB_ANIM(p)->anims;

        if (anims != 0 && anims[3] == 1) {
            PANIM += 20;
        }
        if (PANIM != PPREV) {
            int n = PROP_OB_ANIM(p)->animNumber;

            if (n >= 3 && n < 443) {
                setAnim(p, (n - 3) % 11 + 3, 0.3f, PROP_OB_ANIM(p)->animFrame);
            }
        }
    }
    enemyTick(p);
}
__asm__(".purgem sqrt.s");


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
/**
 * Runs the character prop work that follows the main tick, such as gun placement.
 *
 * @param p Character prop.
 */
void chrPropTickAfter(Prop *p) {
    Prop *gun = PROP_GUN(p);
    ChrData *data;
    ChrAfterOb *ob;

    if (gun != 0) {
        float offset[3] = {-0.05f, 0.0f, 0.17f};
        float matrix[4][4];
        float y;
        float height;

        if ((p->flags10 & 0x0f000000) && !(*(long long *)&p->flags10 & 0x80000180)) {
            matrixRotY(matrix, p->yawMin * 3.14159265f / 180.0f);
            matrixVecMul((float *)matrix, offset);
            gun = PROP_GUN(p);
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
    data = PROP_CHR_DATA(p);
    if (data->state == 2) {
        ob = (ChrAfterOb *)p->ob;
        if (ob->anim == 553 && 0.0f <= ob->frame && ob->frame < 3.5f) {
            float first[4][4];
            float second[4][4];
            float base[4][4];
            float unused[8];
            int *fx;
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
/**
 * Updates corpse flags each frame.
 *
 * @param p Corpse prop.
 */
void corpsePropTick(Prop *p) {
    if (!(p->flags10 & 0x100)) {
        p->flags10 |= 1;
    } else {
        p->flags10 &= ~1;
    }
}
/**
 * Tick for gun props. Does nothing.
 */
void gunPropTick(void) {
}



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

/**
 * Runs one frame of a pickup that is being dropped.
 *
 * @param p Pickup prop.
 */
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
        float x, float y, float z, float, float, float, float, int, int, int);

/**
 * Drops a prop from a character and places it.
 *
 * @param p Prop.
 * @param chrArg Character.
 * @param thrown Receives whether it was thrown.
 */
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
/**
 * Detaches a prop from its owner and resets its matrices.
 *
 * @param p Prop.
 */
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

/**
 * Runs the pre tick for every prop each frame.
 */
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
/**
 * Updates the object lighting of a prop.
 *
 * @param p Prop.
 * @param attached Nonzero if attached.
 */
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

/**
 * Runs the post tick for every prop each frame.
 *
 * @note Quirk: pins registers.
 */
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

/**
 * Handles player use of props, such as pressing the action button near a prop.
 */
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
/**
 * Builds the per room prop lists before drawing.
 */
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

/**
 * Draws the props of a room.
 *
 * @param room Room index.
 * @param renderPass Render pass.
 */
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

void sceVu0CopyMatrix(void *m0, void *m1);
void sceVu0MulMatrix(void *m0, void *m1, void *m2);
void matrixTrans(void *m, float x, float y, float z);
void matrixRotZXY(float *matrix, float x, float y, float z);
void matrixTransRotZXY(float *matrix, float x, float y, float z, float rx, float ry, float rz);

#define ATTACH_POS(p) (((AttachProp *)(p))->pos)
#define ATT(p) ((PropOb *)(p)->attached)
#define OWNER(p) ((Prop *)ATT(p)->definition)

/**
 * Updates the matrices of an attached prop from its owner.
 *
 * @param p Prop.
 */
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
/**
 * Attaches a prop to a parent.
 *
 * @param p Prop.
 * @param parent Parent prop.
 * @param param2 Attach value.
 * @param param3 Attach value.
 */
void propSetAttached(Prop *p, Prop *parent, int param2, int param3) {
    p->flags10 = (p->flags10 & ~0x20) | 0x40000000;
    p->mode = 3;
    p->attachUnk1 = param2;
    p->attachUnk2 = param3;
    p->attached = parent;
    p->room = parent->chr->room;
}
/**
 * Sets the roll and position used for a prop matrix.
 *
 * @param p Prop.
 * @param ob Object.
 * @param pos Position.
 * @param roll Roll.
 * @param yaw Yaw.
 */
void propSetMtxRoll(Prop *p, PropOb *ob, const float pos[3], float roll, float yaw) {
    p->roll = roll;
    p->unk5c = 0.0f;
    p->fpos[0] = pos[0];
    p->mode = 4;
    p->ob->model->unk4 = 1;
    p->fpos[1] = pos[1];
    p->fpos[2] = pos[2];
}
/**
 * Finds the next prop of a type after a given prop, wrapping the list.
 *
 * @param p Start prop or 0.
 * @param type Prop type.
 * @return The next prop, or 0.
 */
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

/**
 * Finds a prop by id.
 *
 * @param id Prop id.
 * @return The prop, or 0.
 */
Prop *propGetNum(int id) {
    int n = num_props;
    Prop *p = levelprops;
    while (n > 0 && p->id != id) {
        p++;
        n--;
    }
    return n ? p : 0;
}
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set propLineFar, noPropFloor - 8\n"
        ".popsection");
extern float propLineFar[];
extern Prop **roomprops;
float sqrtf(float x);
int obInstLineTest(PropOb *ob, float *start, float *dir, int mode, float *pos, float *normal);
int chrLineTestChr(Prop *p, float *start, float *dir, float *end, int mode, float *pos, float *normal, int flags);
void obConfirmLastHitInst(void);
void chrConfirmLastHitPart(void);

__asm__(".macro sqrt.s destination, source\n"
        ".ifc \\destination,$f0\n.word 0x460c0004\n.endif\n"
        ".endm");
/**
 * Tests a line against the props in a room.
 *
 * @param room Room.
 * @param start Start.
 * @param dir Direction.
 * @param mode Mode.
 * @param outPos Hit position.
 * @param outNormal Hit normal.
 * @param mask Mask.
 * @param flags Flags.
 * @return The prop hit, or 0.
 */
Prop *propLineTestRoom(int room, float *start, float *dir, int mode, float *outPos, float *outNormal, int mask,
                       int flags) {
    float hitPos[3];
    float hitNormal[3];
    float unit[3];
    float end[3];
    float pos[3];
    float normal[3];
    float delta[3];
    float delta2[3];
    Prop *hit = 0;
    float best;
    float scale;
    int pass;

    memset(hitPos, 0, 12);
    memset(hitNormal, 0, 12);
    unit[0] = dir[0];
    unit[1] = dir[1];
    unit[2] = dir[2];
    end[0] = start[0] + dir[0];
    end[1] = start[1] + dir[1];
    end[2] = start[2] + dir[2];
    best = propLineFar[0];
    scale = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    unit[0] *= scale;
    unit[1] *= scale;
    unit[2] *= scale;
    if (mode == 0) {
        best = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
    }
    {
        Prop *p = roomprops[room];

        if ((p->flags10 & 0x20) && !(p->type & mask)) {
            if (obInstLineTest(p->ob, start, dir, mode, pos, normal)) {
                float dist;

                delta[0] = pos[0] - start[0];
                delta[1] = pos[1] - start[1];
                delta[2] = pos[2] - start[2];
                dist = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
                if (dist < best) {
                    obConfirmLastHitInst();
                    best = dist;
                    hitPos[0] = pos[0];
                    hitPos[1] = pos[1];
                    hitPos[2] = pos[2];
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitNormal[2] = normal[2];
                    hit = p;
                }
            }
        }
    }
    mask |= 0x70;
    for (pass = 0; pass < 2; pass++) {
        Prop **list;
        int count;
        int j;

        if (pass == 0) {
            count = s_NumPropsDoCollisionsCanNotPush;
            list = s_PropsDoCollisionsCanNotPush;
        } else {
            count = s_NumPropsDoCollisionsCanPush;
            list = s_PropsDoCollisionsCanPush;
        }
        for (j = 0; j < count; j++) {
            Prop *p = list[j];
            Prop *candidate;
            int inRoom;
            register int t __asm__("$8");
            int type;

            if (p == 0) {
                continue;
            }
            t = p->type;
            type = t;
            if (t == 256 || t == 4) {
                int k;

                inRoom = 0;
                for (k = 0; k < p->numRooms; k++) {
                    if (p->rooms[k] == room) {
                        inRoom = 1;
                        break;
                    }
                }
            } else {
                inRoom = p->room == room;
            }
            if (!(p->flags10 & 0x20) || !inRoom || (type & mask)) {
                continue;
            }
            candidate = 0;
            if (t == 8) {
                if ((flags & 4) && (PROP_CHR_DATA(p)->flags2708 & 0x20)) {
                } else if (!(p->flags10 & 0x80)) {
                    if (chrLineTestChr(p, start, unit, end, mode, pos, normal, flags)) {
                        candidate = p;
                    }
                }
            } else if (obInstLineTest(p->ob, start, dir, mode, pos, normal)) {
                candidate = p;
            }
            if (candidate) {
                float dist;

                delta2[0] = pos[0] - start[0];
                delta2[1] = pos[1] - start[1];
                delta2[2] = pos[2] - start[2];
                dist = delta2[0] * delta2[0] + delta2[1] * delta2[1] + delta2[2] * delta2[2];
                if (dist < best) {
                    if (candidate->type == 8) {
                        chrConfirmLastHitPart();
                    } else {
                        obConfirmLastHitInst();
                    }
                    best = dist;
                    hitPos[0] = pos[0];
                    hitPos[1] = pos[1];
                    hitPos[2] = pos[2];
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitNormal[2] = normal[2];
                    hit = candidate;
                }
            }
        }
    }
    if (hit) {
        if (outPos) {
            outPos[0] = hitPos[0];
            outPos[1] = hitPos[1];
            outPos[2] = hitPos[2];
        }
        if (outNormal) {
            outNormal[0] = hitNormal[0];
            outNormal[1] = hitNormal[1];
            outNormal[2] = hitNormal[2];
        }
    }
    return hit;
}
__asm__(".purgem sqrt.s");
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set propWallFar, noPropFloor - 4\n"
        ".popsection");
extern float propWallFar[];
float sqrtf(float x);
int moveTest(int, float *from, float *to, float height, float radius, int, int, int);
int MoveTestWall(int *walls, int, float *box, float *pos, float radius, float height, float *dir, float *frac,
                 float *normal, float *out, float *hitNormal);

__asm__(".macro sqrt.s destination, source\n"
        ".ifc \\destination,$f0\n.word 0x460c0004\n.endif\n"
        ".ifc \\destination,$f3\n.word 0x460c00c4\n.endif\n"
        ".endm");
/**
 * Tests a moving circle against prop walls.
 *
 * @param param0 Test mode.
 * @param p Prop.
 * @param box Bounds.
 * @param pos Position.
 * @param radius Radius.
 * @param height Height.
 * @param dir Direction.
 * @param normal Hit normal.
 * @param out Output.
 * @return Fraction of the move allowed.
 */
float MoveTestPropWalls(int param0, Prop *p, float *box, float *pos, float radius, float height, float *dir,
                        float *normal, float *out) {
    float wallNormal[2];
    float v[3];
    float delta[2];
    float hitNormal[2];
    float frac;
    int front = 0;
    int behind = 0;
    PropWallData *w;
    int i;

    *out = radius;
    if (propDoCollisionsCanPush(p->id)) {
        for (i = 0; (w = ((PropWallData **)p->wallList)[i]) != 0; i++) {
            int a, b;

            if (!(w->v[1] < pos[1] + height)) {
                continue;
            }
            if (!(pos[1] < w->v[3] - 0.0001f)) {
                continue;
            }
            a = w->v[2] >= pos[2];
            b = w->v[6] >= pos[2];
            if (a == b) {
                continue;
            }
            {
                register float dz __asm__("$f4") = w->v[6] - pos[2];
                float dx;

                dz = (w->v[0] - w->v[4]) * dz;
                dx = w->v[4] - pos[0];
                if ((dx * (w->v[2] - w->v[6]) <= dz) != b) {
                    continue;
                }
                if ((w->v[6] - w->v[2]) * dx + dz > 0.0f) {
                    front++;
                } else {
                    behind++;
                }
            }
        }
    }
    if (behind < front) {
        float best = propWallFar[0];

        for (i = 0; (w = ((PropWallData **)p->wallList)[i]) != 0; i++) {
            float len, dist;

            if (!(w->v[1] < pos[1] + height)) {
                continue;
            }
            if (!(pos[1] < w->v[3])) {
                continue;
            }
            v[0] = w->v[6] - w->v[2];
            v[1] = w->v[0] - w->v[4];
            len = sqrtf(v[0] * v[0] + v[1] * v[1]);
            v[0] /= len;
            v[1] /= len;
            delta[0] = w->v[0] - pos[0];
            delta[1] = w->v[2] - pos[2];
            dist = v[0] * delta[0] + v[1] * delta[1];
            if (dist > 0.0f && dist < best) {
                wallNormal[0] = v[0];
                best = dist;
                wallNormal[1] = v[1];
            }
        }
        if (best < propWallFar[0]) {
            register float n1 __asm__("$f1") = wallNormal[1];
            float push = best + 0.02f;
            float len;
            register float x __asm__("$f3") = pos[0];
            register float y __asm__("$f4") = pos[1];
            register float n0 __asm__("$f5") = wallNormal[0];

            v[0] = x + push * n0;
            v[2] = pos[2] + push * n1;
            p->flags10 &= ~0x20;
            v[1] = y;
            i = moveTest(param0, pos, v, height, radius, 0, 0, 0);
            p->flags10 |= 0x20;
            if (!(i & 2)) {
                pos[0] = v[0];
                pos[1] = v[1];
                pos[2] = v[2];
                normal[0] = pos[0] - p->pos[0];
                normal[1] = pos[2] - p->pos[2];
                len = sqrtf(normal[0] * normal[0] + normal[1] * normal[1]);
                normal[0] /= len;
                normal[1] /= len;
                *out = radius * 0.1f;
                return 0.0f;
            }
        }
        return 1.0f;
    }
    __asm__("" : : "r" (box), "r" (out));
    frac = 1.0f;
    MoveTestWall(p->wallList, 0, box, pos, radius, height, dir, &frac, wallNormal, out, hitNormal);
    if (normal) {
        if (frac < 1.0f) {
            normal[0] = wallNormal[0];
            normal[1] = wallNormal[1];
        } else {
            normal[0] = hitNormal[0];
            normal[1] = hitNormal[1];
        }
    }
    return frac;
}
__asm__(".purgem sqrt.s");
float hittestMoveCircleToCircle(float x, float y, float radius, float dx, float dy, float otherX, float otherY,
                                float otherRadius, float *normal);
float MoveTestPropWalls(int, Prop *p, float *box, float *pos, float radius, float height, float *dir,
                        float *normal, float *out);

__asm__(".macro sqrt.s destination, source\n"
        ".ifc \\destination,$f1\n.word 0x460c0044\n.endif\n"
        ".endm\n"
        ".macro mtc1 source, destination\n"
        ".ifc \\source\\destination,$0$f0\n.word 0x44800000\n.endif\n"
        ".ifc \\source\\destination,$0$f1\n.word 0x44800800\n.endif\n"
        ".ifc \\source\\destination,$2$f1\n.word 0x44820800\n.endif\n"
        ".endm");
/**
 * Tests a character move against the props in a room.
 *
 * @param chrnum Character number.
 * @param room Room.
 * @param box Bounds.
 * @param pos Position.
 * @param radius Radius.
 * @param height Height.
 * @param dir Move.
 * @param outFrac Fraction allowed.
 * @param outNormal Hit normal.
 * @param outRadius Hit radius.
 * @param outRadiusNormal Radius normal.
 * @param canPush Nonzero if pushing is allowed.
 * @return Id of the prop hit, or -1.
 */
int propMoveTestRoom(int chrnum, int room, float *box, float *pos, float radius, float height, float *dir,
                     float *outFrac, float *outNormal, float *outRadius, float *outRadiusNormal, int canPush) {
    float hitNormal[2];
    float radiusNormal[2];
    float normal[2];
    float pivot[3];
    float wallRadius;
    float best = 1.0f;
    float near = radius;
    int hitId = -1;
    Prop **list;
    unsigned int savedFlags = 0;
    Prop *self = *(Prop **)(chrinfo + chrnum * 4624 + 3020);
    int count;
    int j;

    if (canPush) {
        count = s_NumPropsDoCollisionsCanPush;
        list = s_PropsDoCollisionsCanPush;
    } else {
        count = s_NumPropsDoCollisionsCanNotPush;
        list = s_PropsDoCollisionsCanNotPush;
    }
    {
        Prop *other = *(Prop **)(chrinfo + chrnum * 4624 + 4532);

        if (other) {
            savedFlags = other->flags10;
            other->flags10 = savedFlags & ~0x20;
        }
    }
    for (j = 0; j < count; j++) {
        Prop *p = list[j];
        int inRoom;
        int type;
        register int t __asm__("$8");

        __asm__("" : : "r" (hitId));
        if (p == 0) {
            continue;
        }
        t = p->type;
        type = t;
        if (t == 256 || t == 4) {
            int k;

            inRoom = 0;
            for (k = 0; k < p->numRooms; k++) {
                if (p->rooms[k] == room) {
                    inRoom = 1;
                    break;
                }
            }
        } else {
            inRoom = p->room == room;
        }
        if (!(p->flags10 & 0x20) || !inRoom) {
            continue;
        }
        if (type == 8) {
            float scale;
            float dx, dz, distance;

            if (!(box[4] > p->pos[1])) {
                continue;
            }
            if (!(box[1] < p->pos[1] + height)) {
                continue;
            }
            if (self == p) {
                continue;
            }
            if (self->handlerFlags != 0 || p->handlerFlags != 0) {
                scale = 1.0f;
            } else {
                scale = 0.5f;
            }
            dx = pos[0] - p->pos[0];
            dz = pos[2] - p->pos[2];
            distance = (dx * dx + dz * dz) / (scale * scale);
            if (distance < (near + radius) * (near + radius)) {
                distance = sqrtf(distance);
                near = distance - radius;
                if (!(distance > 0.0f)) {
                    goto random;
                }
                if (dx != 0.0f) {
                    goto unit;
                }
                if (dz == 0.0f) {
                    goto random;
                }
unit:
                __asm__ volatile("");
                radiusNormal[0] = dx / distance;
                radiusNormal[1] = dz / distance;
                goto normalDone;
random:
                {
                    float x, z, inverse;

                    x = (float)(unsigned int)newrnd() * 2.3283064e-10f * 2.0f - 1.0f;
                    radiusNormal[0] = x;
                    z = (float)(unsigned int)newrnd() * 2.3283064e-10f * 2.0f - 1.0f;
                    inverse = 1.0f / (radiusNormal[0] * radiusNormal[0] + z * z);
                    radiusNormal[0] = radiusNormal[0] * inverse;
                    radiusNormal[1] = z * inverse;
                }
normalDone:
                ;
            }
            if (dir[0] == 0.0f && dir[1] == 0.0f) {
                continue;
            }
            {
                float r = radius * scale;
                float frac = hittestMoveCircleToCircle(pos[0], pos[2], r, dir[0], dir[1], p->pos[0], p->pos[2], r,
                                                       normal);

                if (frac < best) {
                    best = frac;
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitId = *(int *)p->door;
                }
            }
        } else if (p->id == 425) {
            float pivotRadius;
            float dx, dz, distance;

            if (!(box[4] > p->pos[1])) {
                continue;
            }
            if (!(box[1] < p->pos[1] + 1.4f)) {
                continue;
            }
            remoteGetPivotePos(p, pivot);
            pivotRadius = 0.22f;
            dx = pivot[0] - pos[0];
            dz = pivot[2] - pos[2];
            distance = dx * dx + dz * dz;
            if (distance < (near + pivotRadius) * (near + pivotRadius)) {
                distance = sqrtf(distance);
                near = distance - pivotRadius;
                if (distance > 0.0f) {
                    radiusNormal[0] = dx / distance;
                    radiusNormal[1] = dz / distance;
                } else {
                    radiusNormal[1] = 0.0f;
                    radiusNormal[0] = 0.0f;
                }
            }
            if (dir[0] == 0.0f && dir[1] == 0.0f) {
                continue;
            }
            {
                float frac = hittestMoveCircleToCircle(pos[0], pos[2], radius, dir[0], dir[1], pivot[0], pivot[2],
                                                       0.22f, normal);

                if (frac < best) {
                    best = frac;
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitId = -1;
                }
            }
        } else {
            if (t == 4) {
                propCalculateWalls(p, 1);
            }
            if (p->wallList) {
                float frac = MoveTestPropWalls(chrnum, p, box, pos, radius, height, dir, normal, &wallRadius);

                if (wallRadius < near) {
                    near = wallRadius;
                    radiusNormal[0] = normal[0];
                    radiusNormal[1] = normal[1];
                }
                if (frac < best) {
                    best = frac;
                    hitNormal[0] = normal[0];
                    hitNormal[1] = normal[1];
                    hitId = -1;
                }
            }
        }
    }
    {
        Prop *other = *(Prop **)(chrinfo + chrnum * 4624 + 4532);

        if (other) {
            other->flags10 = savedFlags;
        }
    }
    if (outFrac) {
        *outFrac = best;
    }
    if (outNormal) {
        outNormal[0] = hitNormal[0];
        outNormal[1] = hitNormal[1];
    }
    if (outRadius) {
        *outRadius = near;
    }
    if (outRadiusNormal) {
        outRadiusNormal[0] = radiusNormal[0];
        outRadiusNormal[1] = radiusNormal[1];
    }
    return hitId;
}
__asm__(".purgem sqrt.s\n.purgem mtc1");
extern const float noPropFloor[3];
float moveFindFloorHeight(int floors, int numFloors, float *position, int *flags);

/**
 * Finds the highest prop floor under a position in a room.
 *
 * @param room Room.
 * @param position Position.
 * @param flags Receives floor flags.
 * @param floorProp Receives the floor prop.
 * @return Floor height.
 */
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
        float *distance, float *normal, int index, int flags, int, int);

/**
 * Tests a swipe segment against a prop.
 *
 * @param p Prop.
 * @param pos Position.
 * @param a Swipe start.
 * @param b Swipe end.
 * @param hitPos Receives the hit position.
 * @param hitNormal Receives the hit normal.
 * @return Nonzero on a hit.
 */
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
    unsigned char *source = PROP_SOURCE(p);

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
#define PD_I(b, o) (*(int *)((char *)(b) + (o)))
#define PD_F(b, o) (*(float *)((char *)(b) + (o)))
#define PD_S(b, o) (*(short *)((char *)(b) + (o)))
#define PD_P(b, o) (*(char **)((char *)(b) + (o)))
#define PD_CHR(p) PD_P(p, 352)
#define PD_PLAYER(p) PD_P(p, 356)





typedef struct {
#ifdef VERSION_US_1_1
    const char *name;
#else
    short text;
    short pad2;
#endif
    int unk4;
} PdTeam;

#ifndef VERSION_US_1_1
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set propDamageLastKillFormat, propKeyEntryFormat + 0x30\n"
        ".popsection");
extern const char propDamageLastKillFormat[];
#endif

extern int updateframesi;
extern int invincible;
extern int gameframe;
extern float pdDefaultDirection[] __asm__("bd.363");
extern float pdHandicapMods[] __asm__("handicapmods.364");
extern PdChrDef pdChrDefs[] __asm__("chrs");
extern PdHud pdHudParms[] __asm__("hudparms");
extern float pdRumble[][2] __asm__("dualshockbulletdamage");
extern Prop *pdEscort[] __asm__("escort");
__asm__(".set propDamageTeams, teamdata - 8");
extern PdTeam pdTeams[] __asm__("propDamageTeams");

PdChallengeSetup *challengeGetSetup(void);
void StatsAddChar(int stat, int character, int other, float value);
float StatsGet(int stat, int character);
void StatsKillMade(char *attacker, char *victim);
void StatsBodyPartHit(char *attacker, char *victim, int part);
void animHitReact(Prop *p);
int chrGetLastHitPart(void);
int bulletTypeExplosive(int type);
int teamGetScore(int team);
void playerDie(char *player, Prop *source, int type, int hitType, const float *hitDir, int hitResult, int flags);
void enemyDie(Prop *p, Prop *source, int type, int hitType, const float *hitDir, int hitResult, int flags);
void enemyInformHit(Prop *p, Prop *source);
void hudShowScore(int player, int value);
void hudMessage(int player, const char *message);
char *vafmt(const char *format, ...);
int soundDelayStartEx(int snd, float *pos, int vol, int delay);
Prop *headPropNew(Prop *source, float *velocity);

/* The R5900 compares right after a zero move with no nop between. */
__asm__(".macro mtc1 source, destination\n"
        ".ifc \\source,$0\n"
        ".irp f,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24\n"
        ".ifc \\destination,$f\\f\n.word 0x44800000 | (\\f << 11)\n.endif\n"
        ".endr\n"
        ".else\nmtc1 \\source, \\destination\n.endif\n.endm");
/**
 * Applies damage to a prop and calls its damage handler.
 *
 * @param p Prop.
 * @param damage Damage.
 * @param source Source prop.
 * @param pos Hit position.
 * @param type Damage type.
 * @param hitType Hit type.
 * @param hitDir Hit direction.
 * @param extra Extra value.
 * @param flags Flags.
 */
void propDamage(Prop *p, float damage, Prop *source, const float *pos, int type,
                int hitType, const float *hitDir, int extra, int flags) {
    float original = damage;
    register char *player __asm__("$20");
    register char *chr __asm__("$21");
    char *attacker;
    int part;
    int hitResult;
    float mult;
    float vec[3];
    int frame;

    if (updateframesi == 0) {
        return;
    }
    if (p != 0 && p->type == 8 && PD_S(PD_CHR(p), 4) == 31 && PD_I(PD_CHR(p), 2716) == 0x2000000
        && PD_I(PD_CHR(p), 2728) == 0) {
        return;
    }
    if (source != 0 && source->type == 8) {
        char *sc = PD_CHR(source);

        PD_F(sc, 2932) = pos[0];
        PD_F(sc, 2936) = pos[1];
        PD_F(sc, 2940) = pos[2];
        if (type >= 0) {
            PD_I(sc, 2944) = type;
        }
    }
    if (!(p->flags10 & 0x10) && !(flags & 2)) {
        return;
    }
    if (p->type == 8) {
        mult = 1.0f;
        attacker = 0;
        player = PD_PLAYER(p);
        chr = PD_CHR(p);
        if (source != 0 && source->type == 8) {
            attacker = PD_CHR(source);
        }
        if ((curgameparms[20] & 0x20) && curgameparms[18] != 6) {
            damage *= challengeGetSetup()->mods[PD_I(chr, 0)].victim;
            if (attacker != 0) {
                damage *= challengeGetSetup()->mods[PD_I(attacker, 0)].attacker;
            }
        }
        if (attacker != 0 && (extra != 0 || type == 1)) {
            if (type == 1) {
                StatsAdd(14, PD_I(attacker, 0), 1.0f);
                StatsAdd(28, PD_I(chr, 0), 1.0f);
            } else {
                StatsAddGun(2, PD_I(attacker, 0), PD_I(attacker, 260), 1.0f);
                StatsAddChar(3, PD_I(chr, 0), PD_I(attacker, 0), 1.0f);
                if (StatsGet(9, PD_I(attacker, 0)) < StatsGet(8, PD_I(attacker, 0))) {
                    StatsAdd(9, PD_I(attacker, 0), 1.0f);
                }
                StatsAddChar(2, PD_I(attacker, 0), PD_I(chr, 0), 1.0f);
            }
            if (extra != 0 && PD_I(extra, 156) != 0) {
                StatsAdd(61, PD_I(attacker, 0), 1.0f);
            }
        }
        StatsAdd(26, PD_I(chr, 0), 1.0f);
        if (PD_F(chr, 2900) > 0.0f && (unsigned int)(curgameparms[18] - 6) >= 2 && !(flags & 2)) {
            soundStart(217, p->pos);
            return;
        }
        if (player != 0 && PD_I(player, 296) != 4) {
            PD_P(chr, 256) = (char *)source;
        }
        if (type < 8) {
            animHitReact(p);
        }
        hitResult = 0;
        if ((unsigned int)(type - 1) < 7) {
            part = ((int *)PD_P(PD_P(p->ob, 92), 32))[chrGetLastHitPart()];
            if ((curgameparms[20] & 0x20) && curgameparms[17] == 1 && source != 0
                && PD_PLAYER(source) != 0 && player == 0 && PD_I(PD_CHR(p), 8) == 1
                && attacker != 0 && PD_I(attacker, 260) == 0) {
                if (part == 2 || part == 3 || part == 7 || part == 0) {
                    part = 11;
                }
            }
            if ((unsigned int)(part - 1) < 17) {
                switch (part) {
                case 0:
                case 1:
                case 2:
                    hitResult = 1;
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                    mult = 0.4f;
                    hitResult = 3;
                    break;
                case 7:
                case 8:
                case 9:
                case 10:
                    mult = 0.4f;
                    hitResult = 4;
                    break;
                case 11: {
                    Prop *head = 0;

                    hitResult = 2;
                    if (hitDir == 0) {
                        hitDir = pdDefaultDirection;
                    }
                    mult = 5.0f;
                    if (source != 0 && PD_PLAYER(source) != 0 && player == 0) {
                        head = headPropNew(p, (float *)hitDir);
                    }
                    if (head != 0) {
                        if (PD_I(PD_CHR(p), 8) == 1) {
                            PD_F(p, 520) = 0.0f;
                            if (attacker != 0) {
                                StatsKillMade(attacker, PD_CHR(p));
                                if (curgameparms[18] == 6 && source != 0 && source->type == 8) {
                                    PD_I(PD_CHR(source), 248) += 10;
                                }
                            }
                        }
                        if (attacker != 0) {
                            StatsAdd(23, PD_I(attacker, 0), 1.0f);
                            if (PD_I(attacker, 260) == 0) {
                                StatsAdd(24, PD_I(attacker, 0), 1.0f);
                            }
                        }
                        StatsAdd(29, PD_I(chr, 0), 1.0f);
                        if (attacker != 0 && PD_I(attacker, 260) == 0) {
                            StatsAdd(30, PD_I(chr, 0), 1.0f);
                        }
                    }
                    break;
                }
                case 12:
                case 13:
                case 14:
                    mult = 0.4f;
                    hitResult = 5;
                    break;
                case 15:
                case 16:
                case 17:
                    mult = 0.4f;
                    hitResult = 6;
                    break;
                }
                if (extra != 0 && attacker != 0 && type != 1) {
                    StatsBodyPartHit(attacker, chr, part);
                }
            }
        }
        if (PD_F(p, 520) <= 0.0f && PD_I(PD_CHR(p), 8) != 1) {
            if (extra != 0 && attacker != 0 && PD_I(attacker, 260) != 0) {
                StatsAdd(12, PD_I(attacker, 0), 1.0f);
            }
            return;
        }
        if (player != 0 && (curgameparms[20] & 0x10000) && hitResult != 2 && !bulletTypeExplosive(type)) {
            damage *= pdHandicapMods[PD_I(PD_P(player, 24), 92)];
        }
        if (invincible && player != 0) {
            damage = 0.0f;
        }
        if (curgameparms[18] == 7) {
            float scale = 1.0f;
            float level = 1.0f;
            float health = 1.0f;

            if (player != 0) {
                if (curgameparms[19] == 0) {
                    level = 0.4f;
                }
                if (curgameparms[19] == 1) {
                    level = 0.6f;
                }
                if (curgameparms[19] == 2) {
                    level = 0.9f;
                }
                health = PD_F(p, 520) / 5.0f;
                __asm__ volatile ("");
                if (curgameparms[19] == 0 && health < 0.04f) {
                    health = 0.04f;
                }
                if (curgameparms[19] == 1 && health < 0.06f) {
                    health = 0.06f;
                }
                if (curgameparms[19] == 2 && health < 0.08f) {
                    health = 0.08f;
                }
                if (source != 0 && PD_PLAYER(source) == 0) {
                    float dist;

                    vec[0] = source->pos[0] - p->pos[0];
                    vec[1] = source->pos[1] - p->pos[1];
                    vec[2] = source->pos[2] - p->pos[2];
                    dist = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
                    if (dist < 100.0f) {
                        scale += (100.0f - dist) * 2.0f / (level * 100.0f);
                    }
                }
            }
            if (player == 0 && source != 0 && PD_PLAYER(source) != 0) {
                if (curgameparms[19] == 0) {
                    level = 5.0f;
                }
                if (curgameparms[19] == 1) {
                    level = 3.0f;
                }
                if (curgameparms[19] == 2) {
                    level = 1.75f;
                }
            }
            damage *= level * health * scale;
        }
        damage *= mult;
        if (player != 0 && curgameparms[18] == 7) {
            float cap = 1.0f;
            if (curgameparms[19] == 0) {
                cap = 0.1f;
            }
            if (curgameparms[19] == 1) {
                cap = 0.2f;
            }
            if (curgameparms[19] == 2) {
                cap = 0.4f;
            }
            if (cap < damage) {
                damage = cap;
            }
        }
        if (attacker != 0 && attacker != chr && (curgameparms[20] & 1)
            && PD_I(attacker, 24) == PD_I(chr, 24)) {
            if (!(curgameparms[20] & 8)) {
                damage = 0.0f;
            }
            StatsAdd(25, PD_I(attacker, 0), 1.0f);
            StatsAdd(31, PD_I(chr, 0), 1.0f);
        }
        if (PD_F(chr, 12) > 0.0f) {
            float armor = PD_F(chr, 12);
            float take = damage;

            if (armor < damage) {
                take = armor;
            }
            PD_F(chr, 12) = armor - take;
            damage -= take;
        }
        if (damage > 0.0f && source != 0 && source->type == 8 && (curgameparms[20] & 4)) {
            damage = PD_F(p, 520);
        }
        if (curgameparms[18] == 4 && p == pdEscort[0]) {
            damage *= 0.1f;
        }
        PD_F(p, 520) -= damage;
        if (PD_I(PD_CHR(p), 8) == 1 && curgameparms[18] == 7 && curgameparms[19] == 0) {
            PD_F(p, 520) = 0.0f;
        }
        if (PD_F(p, 520) < 0.0f) {
            PD_F(p, 520) = 0.0f;
        }
        if (player != 0) {
            register PdHud *hud __asm__("$5") = pdHudParms;

#ifdef VERSION_EU
            hud[PD_I(player, 0)].flash += (int)(damage * 500.0f);
            if (hud[PD_I(player, 0)].flash > 500) {
                hud[PD_I(player, 0)].flash = 500;
            }
#else
            hud[PD_I(player, 0)].flash += (int)(damage * 600.0f);
            if (hud[PD_I(player, 0)].flash > 600) {
                hud[PD_I(player, 0)].flash = 600;
            }
#endif
            if (type == -1) {
                PD_F(player, 1776) = original < 0.25f ? original * 4.0f : 1.0f;
                PD_F(player, 1780) = 0.7f;
            } else if (bulletTypeExplosive(type)) {
                PD_F(player, 1776) = original * 5.0f;
                PD_F(player, 1780) = 0.95f;
            } else {
                PD_F(player, 1776) = pdRumble[type][0];
                PD_F(player, 1780) = pdRumble[type][1];
            }
        }
        if (type == 1) {
            soundStart(207 + (newrnd() & 3), (float *)pos);
        }
        if (PD_F(p, 520) > 0.0f) {
#ifdef VERSION_EU
            if (gameframe - lastreactionframenum > 50) {
#else
            if (gameframe - lastreactionframenum > 60) {
#endif
                short *sounds;
                int n;

                sounds = pdChrDefs[PD_S(chr, 4)].sounds;
                lastreactionframenum = gameframe;
                for (n = 0; sounds[n] != 0 && n < 18; n++) {
                }
                if (n > 0) {
                    {
                        short *soundPtr = sounds + (unsigned int)newrnd() % n;

                        soundDelayStartEx(*soundPtr, (float *)pos, 20, 0);
                    }
                }
            }
        } else {
            short *sounds;
            int n;

            sounds = pdChrDefs[PD_S(chr, 4)].sounds;
            lastreactionframenum = gameframe;
            n = 0;
            if (sounds[18] != 0) {
                short *death = sounds + 18;

                __asm__("" : "+r" (death));
                __asm__("" : "+r" (n));
                n++;
                while (1) {
                    int off = n * 2;

                    __asm__("" : "+r" (off));
                    if (*(short *)((char *)death + off) == 0) {
                        break;
                    }
                    if (n >= 6) {
                        break;
                    }
                    n++;
                }
            }
            if (n > 0) {
                {
                    short *soundPtr = sounds + (unsigned int)newrnd() % n;

                    soundDelayStartEx(soundPtr[18], (float *)pos, 20, 0);
                }
            }
        }
        if (PD_F(p, 520) == 0.0f) {
            if (source != 0 && source->type == 8) {
                char *sc = PD_CHR(source);
                char *scorer;

                {
                    unsigned short *k = (unsigned short *)(sc + 32);

                    {
                    unsigned short *kp = k + PD_I(chr, 0);

                    (*kp)++;
                }
                }
                scorer = PD_PLAYER(source);
                if (scorer != 0) {
                    if (curgameparms[18] == 3) {
#ifdef VERSION_EU
                        hudShowScore(PD_I(scorer, 0), 164);
#else
                        hudShowScore(PD_I(scorer, 0), 184);
#endif
                        scorer = PD_PLAYER(source);
                    }
                    if (scorer != 0 && (PD_I(scorer, 20) & 2)) {
                        StatsAdd(68, source->id, 1.0f);
                    }
                }
                if (curgameparms[18] == 3 && (curgameparms[20] & 0x8000)
                    && teamGetScore(PD_I(sc, 24)) == curgameparms[23] - 1) {
                    char *message;
                    int i;

                    if (curgameparms[20] & 1) {
#ifdef VERSION_US_1_1
                        message = vafmt("%s Team\nis going for the last kill!", pdTeams[PD_I(sc, 24)].name);
#else
                        message = vafmt("%s %s\n%s", languages[cur_language][pdTeams[PD_I(sc, 24)].text],
                                languages[cur_language][1153], languages[cur_language][1154]);
#endif
                    } else {
#ifdef VERSION_US_1_1
                        message = vafmt("%s\nis going for the last kill!", PD_P(sc, 16));
#else
                        message = vafmt(propDamageLastKillFormat, PD_P(sc, 16), languages[cur_language][1155]);
#endif
                    }
                    for (i = 0; i < lvnumplayers; i++) {
                        hudMessage(i, message);
                    }
                    soundStart(200, 0);
                }
            }
            if (source == 0 || source->type != 8) {
                register unsigned short *k __asm__("$4") = (unsigned short *)(chr + 32);

                {
                    unsigned short *kp = k + PD_I(chr, 0);

                    (*kp)++;
                }
            }
            if (player != 0) {
                playerDie(player, source, type, hitType, hitDir, hitResult, flags);
                return;
            }
            enemyDie(p, source, type, hitType, hitDir, hitResult, flags);
            return;
        }
        if (PD_I(chr, 0) < lvnumplayers) {
            return;
        }
        if (source == 0) {
            return;
        }
        if (PD_I(PD_CHR(p), 8) == 1 && PD_F(p, 520) < 0.4f) {
            enemyDie(p, source, type, hitType, hitDir, hitResult, flags);
            return;
        }
        enemyInformHit(p, source);
        return;
    }
    {
        PropHandler *h = &p->handlers[3];

        if ((unsigned int)(p->id - 201) < 2) {
            PD_F(p, 532) += damage * 0.055f;
        } else {
            PD_F(p, 532) += damage;
        }
        if (h->damage != 0) {
            ((void (*)(Prop *, Prop *, const float *, float, int, int, const float *))h->damage)(
                p, source, pos, damage, type, hitType, hitDir);
        }
    }
}
__asm__(".purgem mtc1");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/rodata.5848_5880.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/rodata.5778_57b0.s\"");
#endif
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
        float x, float y, float z, float, float, float, float, int, int, int);

Prop *propNewPickupOnPadExtref(int id, int type, int quantity, int flags, int extref,
        int param5, int param6, int param7, float height, float fparam1, float fparam2, float fparam3, float fparam4) {
    int padIndex = padNumFromExtref(extref);
    unsigned int offset = padIndex * sizeof(PickupPad);
    PickupPad *pad = (PickupPad *)(offset + (unsigned int)levelpads);
    Prop *p = propNewPickup(id, type, height, quantity, flags,
            pad->position[0], pad->position[1], pad->position[2], fparam1, fparam2, fparam3, fparam4, param5, param6, param7);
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

extern float pickuppos_xyz[][4][3];
extern float pickuppos_st[][4][3];
extern unsigned int pickuppos_rgba[][4];

int pickupposAdd(float *pos) {
    int n = num_pickuppos;

    if (n < 100) {
        pickuppos_xyz[n][0][0] = pos[0] - 0.7f;
        pickuppos_xyz[n][0][1] = pos[1] + 0.1f;
        pickuppos_xyz[n][0][2] = pos[2] - 0.7f;
        pickuppos_xyz[n][1][0] = pos[0] + 0.7f;
        pickuppos_xyz[n][1][1] = pos[1] + 0.1f;
        pickuppos_xyz[n][1][2] = pos[2] - 0.7f;
        pickuppos_xyz[n][2][0] = pos[0] - 0.7f;
        pickuppos_xyz[n][2][1] = pos[1] + 0.1f;
        pickuppos_xyz[n][2][2] = pos[2] + 0.7f;
        pickuppos_xyz[n][3][0] = pos[0] + 0.7f;
        pickuppos_xyz[n][3][1] = pos[1] + 0.1f;
        pickuppos_xyz[n][3][2] = pos[2] + 0.7f;
        pickuppos_st[n][0][0] = 0.0f;
        pickuppos_st[n][0][1] = 0.0f;
        pickuppos_st[n][0][2] = 1.0f;
        pickuppos_st[n][1][0] = 1.0f;
        pickuppos_st[n][1][1] = 0.0f;
        pickuppos_st[n][1][2] = 1.0f;
        pickuppos_st[n][2][0] = 0.0f;
        pickuppos_st[n][2][1] = 1.0f;
        pickuppos_st[n][2][2] = 1.0f;
        pickuppos_st[n][3][0] = 1.0f;
        pickuppos_st[n][3][1] = 1.0f;
        pickuppos_st[n][3][2] = 1.0f;
        {
        unsigned int c = 0x177f7f7f;
        pickuppos_rgba[n][0] = c;
        pickuppos_rgba[n][1] = c;
        pickuppos_rgba[n][2] = c;
        pickuppos_rgba[n][3] = c;
        }
        n++;
        num_pickuppos = n;
    }
    return n - 1;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/prop.c.0/lit4.01a8_01b4.s\"");
#else
__asm__(".include \"asm/data/prop/prop.c.0/lit4.01ac_01bc.s\"");
#endif
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 qwc;
    u8 pad2;
    u8 id;
    u32 next;
    u32 pad8[2];
} DmaTag;

typedef struct {
    u32 pad[8];
    void *kick;
    u32 pad24;
} TexBufEntry;

typedef struct {
    u32 pad0;
    TexBufEntry *entries;
} TexBuf;

extern DmaTag *gfxtag;
extern TexBuf *thistexbuf;
char *memdbAlloc(int size);
int dlSetZB(int mode);
int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);

void pickupposGfx(void) {
    int first = 0;
    register int zb __asm__("$22") = dlSetZB(2);
#ifdef VERSION_US_1_1
    register int blend __asm__("$21") = dlSetBlend(3);
#else
    register int blend __asm__("$21") = dlSetBlend(2);
#endif

    dlSetDitherMatrix(2);
    while (first < num_pickuppos) {
        int count = num_pickuppos - first;
        u32 *packet;
        register int i __asm__("$7");
        int texture;
        void *kick;

        if (count > 16) {
            count = 16;
        }
        packet = (u32 *)memdbAlloc((count + 5) * 16);
        texture = pickuppos_texnum;
        if (texture < 0) {
            texture = 0;
        }
        kick = thistexbuf->entries[texture].kick;
        {
            register DmaTag *tag __asm__("$2");
            gfxtag->id = 48;
            tag = gfxtag;
            tag->next = (u32)(kick);
            tag->qwc = 8;
            gfxtag = tag + 1;
        }
        {
            register DmaTag *tag __asm__("$2");
            gfxtag->id = 48;
            tag = gfxtag;
            *packet = 0;
            tag->next = (u32)(packet);
            tag->qwc = 1;
            gfxtag = tag + 1;
        }
        packet++;
        *packet++ = 0;
        *packet++ = 0;
        *packet++ = 0x6c008000 | (count << 16);
        {
            register DmaTag *tag __asm__("$2");
            gfxtag->id = 48;
            tag = gfxtag;
            tag->next = (u32)(packet);
            tag->qwc = count;
            gfxtag = tag + 1;
        }
        for (i = 0; i < count; i++) {
            *packet++ = i == count - 1 ? 0x8004 : 4;
            *packet++ = 0x302e4000;
            *packet++ = 1042;
            *packet++ = 0;
        }
        {
            register int stride __asm__("$6");
            {
                register DmaTag *tag __asm__("$2");
                gfxtag->id = 48;
                stride = 48;
                tag = gfxtag;
                *packet = 0;
                tag->next = (u32)(packet);
                tag->qwc = 1;
                gfxtag = tag + 1;
            }
            packet++;
            *packet++ = 0;
            *packet++ = 0;
            *packet++ = 0x68008018 | (count << 18);
            {
                register DmaTag *tag __asm__("$2");
                {
                    register int id __asm__("$6") = stride;
                    gfxtag->id = id;
                }
                tag = gfxtag;
                {
                    register u32 addr __asm__("$4");
                    register u32 base __asm__("$7") = (u32)pickuppos_xyz;
                    addr = first * stride;
                    addr += base;
                    tag->next = addr;
                }
                tag->qwc = count * 3;
                gfxtag = tag + 1;
            }
            {
                register DmaTag *tag __asm__("$2");
                {
                    register int id __asm__("$6") = stride;
                    gfxtag->id = id;
                }
                tag = gfxtag;
                *packet = 0;
                tag->next = (u32)(packet);
                tag->qwc = 1;
                gfxtag = tag + 1;
            }
            packet++;
            *packet++ = 0;
            *packet++ = 0;
            {
                register u32 cmd __asm__("$5") = 0x68008098 | (count << 18);
                *packet++ = cmd;
            }
            {
                register DmaTag *tag __asm__("$2");
                {
                    register int id __asm__("$6") = stride;
                    gfxtag->id = id;
                }
                tag = gfxtag;
                {
                    register u32 addr __asm__("$8");
                    u32 base = (u32)pickuppos_st;
                    __asm__("mult\t%0,%1,%2" : "=r"(addr) : "r"(first), "r"(stride));
                    addr += base;
                    tag->next = addr;
                }
                tag->qwc = count * 3;
                gfxtag = tag + 1;
            }
            {
                register DmaTag *tag __asm__("$2");
                {
                    register int id __asm__("$6") = stride;
                    gfxtag->id = id;
                }
                tag = gfxtag;
                gfxtag = tag + 1;
                tag->qwc = 1;
                tag->next = (u32)(packet);
            }
            *packet++ = 0;
            *packet++ = 0;
            *packet++ = 0;
            {
                register u32 cmd __asm__("$7") = 0x6e008058 | (count << 18);
                *packet++ = cmd;
            }
            {
                register DmaTag *tag __asm__("$2");
                {
                    register int id __asm__("$6") = stride;
                    gfxtag->id = id;
                }
                tag = gfxtag;
                {
                    register u32 addr __asm__("$3") = (u32)pickuppos_rgba + first * 16;
                    tag->next = addr;
                }
                tag->qwc = count;
                gfxtag = tag + 1;
            }
            {
                register DmaTag *tag __asm__("$2");
                {
                    register int id __asm__("$6") = stride;
                    gfxtag->id = id;
                }
                tag = gfxtag;
                *packet = 0x14000000;
                tag->next = (u32)(packet);
                tag->qwc = 1;
                gfxtag = tag + 1;
            }
            packet++;
            *packet++ = 0;
            *packet++ = 0;
            *packet++ = 0;
        }
        first += count;
    }
    dlSetZB(zb);
    dlSetBlend(blend);
}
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
typedef struct {
    int type;
    int unk4;
    float height;
    int quantity;
    int flags;
    float yOffset;
    float pos[3];
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    unsigned char pad34[12];
    int unk40;
    int unk44;
    unsigned char pad48[20];
    int slot;
    int posIndex;
    float scale;
    float random;
    unsigned char pad6c[12];
} NewPickupData;

int pickupposAdd(float *pos);
void pickupPropDelete(Prop *p);

Prop *propNewPickup(int id, int type, float height, int quantity, int flags,
        float xArg, float y, float zArg, float pitch, float yaw, float roll, float yOffset, int a4, int a5, int temporary) {
    float x = xArg;
    float z = zArg;
    Prop *p;
    NewPickupData *data;
    int slot;
    float pos[3];

    p = propNew(id, x, y + yOffset + pickupGetExtraHeight(id, type), z, 0.0f);
    if (temporary != 0) {
        int count = 0;
        int i;

        for (i = 0; i < 20; i++) {
            if (tmpPickupDataUsed[i] == 0) {
                count++;
            }
        }
        if (count == 0) {
            int oldest = gameframe;
            int index = 0;

            for (i = 0; i < 20; i++) {
                if (tmpPickupDataFramenum[i] < oldest) {
                    oldest = tmpPickupDataFramenum[i];
                    index = i;
                }
            }
            pickupPropDelete((Prop *)tmpPickupDataProp[index]);
            count = 1;
        }
        for (i = 0; i < 20; i++) {
            if (tmpPickupDataUsed[i] == 0) {
                slot = i;
                tmpPickupDataUsed[i] = 1;
                p->door = (DoorData *)&((NewPickupData *)tmpPickupData)[slot];
                ((Prop **)tmpPickupDataProp)[i] = p;
                tmpPickupDataFramenum[i] = gameframe;
                count--;
                break;
            }
        }
        if (count < 3) {
            int j;

            for (j = 0; j < count + 1; j++) {
                int oldest = gameframe;
                int index = 0;
                Prop *q;

                for (i = 0; i < 20; i++) {
                    if (tmpPickupDataUsed[i] != 0 && tmpPickupDataFramenum[i] < oldest) {
                        oldest = tmpPickupDataFramenum[i];
                        index = i;
                    }
                }
                q = (Prop *)tmpPickupDataProp[index];
                if (q->unk1e8 == 0) {
                    q->unk1e8 = 1;
#ifdef VERSION_EU
                    q->unk1ec = 3750;
#else
                    q->unk1ec = 5400;
#endif
                }
            }
        }
    } else {
        if (numpickups >= 120) {
            propDelete(p);
            return 0;
        }
        slot = -1;
        p->door = (DoorData *)&((NewPickupData *)levelpickups)[numpickups++];
    }
    data = (NewPickupData *)p->door;
    data->slot = slot;
    p->type = 64;
    p->mode = 2;
    data->scale = 1.0f;
    data->random = (float)(unsigned int)newrnd() * 2.3283064e-10f;
    data->posIndex = -1;
    if (curgameparms[18] != 7 && type != 16) {
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
        roll = 0.0f;
        if ((unsigned int)(id - 360) < 30 && data->slot == -1) {
            data->posIndex = pickupposAdd(pos);
            switch (id) {
            case 360:
                data->scale = 2.0f;
                break;
            case 365:
                data->scale = 1.3f;
                break;
            case 369:
                data->scale = 2.0f;
                break;
            case 378:
                data->scale = 1.4f;
                break;
            case 383:
                data->scale = 2.0f;
                break;
            case 364:
            case 381:
                data->scale = 1.6f;
                break;
            }
            if (data->scale != 1.0f) {
                obInstSetAnim(p->ob, 1, 0.0f);
            }
        } else if (type == 8 || type == 4) {
            data->posIndex = pickupposAdd(pos);
        }
    } else if ((unsigned int)(id - 342) < 11) {
        roll = 0.0f;
    }
    p->pitch = pitch;
    p->yaw = yaw;
    p->rollOffset = roll;
    data->yOffset = yOffset;
    data->height = height;
    p->flags10 |= 2;
    data->pos[0] = x;
    {
        float py = p->pos[1];

        data->pos[2] = z;
        data->quantity = quantity;
        data->flags = flags;
        data->pos[1] = py;
    }
    data->unk2c = a4;
    data->unk30 = a5;
    data->unk44 = 1;
    data->type = type;
    data->unk4 = 0;
    data->unk24 = -1;
    data->unk28 = -1;
    data->unk40 = -1;
    if (type == 16) {
        p->flags10 &= ~1;
    }
    return p;
}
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
    Prop *p = propNew(old->id, old->pos[0], old->pos[1], old->pos[2], old->yaw);
    unsigned char *chr = (unsigned char *)PROP_CHR_DATA(old);
#else
    unsigned char *chr = (unsigned char *)PROP_CHR_DATA(old);
    Prop *p = propNew(old->id, old->pos[0], old->pos[1], old->pos[2], old->yaw);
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
    sceVu0CopyMatrix(PROP_MATRIX_A(p), PROP_MATRIX_A(old));
    sceVu0CopyMatrix(PROP_MATRIX_B(p), PROP_MATRIX_B(old));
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
            matrixroll(((AnimOb *)p->ob)->mtx, (float *)p->pad64, p->unk5c);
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
        float *distance, float *normal, int index, int flags, int, int);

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
                int flags = PROP_CHR_DATA(p)->flags2716;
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
    const PropGeometryRecord *record;
    int count;

    if (stream == 0) {
        const PropGeometryRecord *positions = part->positions;
        if (positions == 0) {
            goto attributes;
        }
        record = positions;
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
        const PropGeometryRecord *attributes = part->attributes;
        if (attributes == 0) {
            return;
        }
        record = attributes;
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
        zAngle = zero;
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
        zAngle = zero;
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
                int state = PROP_CHR_DATA(p)->flags2716;

                if (!(state & 0x2010) && state != 0) {
                    hit = 1;
                    target[1] = p->pos[1] + 1.5f;
                }
            } else if (p->id == 420 || p->id == 423) {
                hit = 1;
                target[1] = p->pos[1] + p->boundsCenter[1];
                amount *= 2.3f;
            } else {
                hit = 1;
                target[1] = p->pos[1] + p->boundsCenter[1];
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
