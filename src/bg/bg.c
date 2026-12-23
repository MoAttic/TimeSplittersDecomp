#include "../../include/ps2regs.h"
#include "../../include/bg_layout.h"
/* TimeSplitters (USA) v2.00, bg/bg.c. */

typedef struct {
    float hp;
    int tex;
} BgGlass;

typedef struct {
    struct BgLoadOb *ob;
    int *portals;
    struct BgFloorList **floors;
    struct BgWall **walls;
    BgGlass **glass;
    float bbmin[3];
    float bbmax[3];
} BgRoom;

typedef struct BgFloorList {
    int count;
    unsigned short pad4;
    unsigned short flags;
    float verts[3][3];
} BgFloorList;

typedef struct BgWall {
    int flags;
    float vert1[3];
    float h1;
    float vert2[3];
    float h2;
} BgWall;

typedef struct {
    int r1;
    int r2;
    float normal[3];
    short numverts;
    unsigned short flags;
    float verts[1][3];
} BgPortal;

typedef struct {
    int r1;
    int r2;
} BgTilePortal;

typedef struct {
    int id; float x,y,z; int rot; unsigned short seal; int colour, gridx, gridz;
} BgTransformTile;

typedef struct {
    int level;
    int minx;
    int unk8;
    int maxx;
    int unk10;
} RoomData;

typedef struct {
    BgRoom *rooms;
    BgTilePortal **portals;
    int (*textures)[4];
    BgTileVolume *volumes;
    int numrooms;
    int numportals;
    int numtextures;
    int numvolumes;
    int roombase;
    int portalbase;
    int texbase;
    int x,z;
    unsigned short seal;
    int colour;
} BgTile;

typedef struct {
    int count;
    BgRoomProp *props[1];
} BgRoomProps;

typedef struct {
    float bbmin[3];
    float bbmax[3];
    float wallbbmin[3];
    float wallbbmax[3];
} BgRoomBB;

extern int restart;
extern int lvnumplayers;
extern int bgNumRooms;
extern BgRoomBB *roombb;
extern void *portaldata;
extern BgRoomProps *roomprops;
extern void *roomstack;

extern RoomData *roomdata[];
extern void *leveltextures;
extern int *currentplayer;
extern BgRoom *levelrooms;
extern BgPortal **levelportals;
extern BgVolume *levelvolumes;
extern int bgNumVolumes;
extern float tilerotang[];
extern unsigned short roomseals[];

int bgAmountGlassLeft(void);
int bgGetPortalFromRooms(int r1, int r2);
BgRoomProp *propNew(int id, float x, float y, float z, float rot);
void propSetOb(int id, void *ob);
void obSetTexList(void *ob, void *texs, int base);
void matrixVecMul(void *m, float *v);
void matrixVecRot(void *m, float *v);

__asm__(".include \"asm/data/bg/bg.c.0/data.s\"");
void *portaldata __attribute__((section(".sdata"))) = 0;
BgRoomBB *roombb __attribute__((section(".sdata"))) = 0;
int bgGetRoomsFirstTick __attribute__((section(".sdata"))) = 0;
void *leveltextures __attribute__((section(".sdata"))) = 0;
BgRoom *levelrooms __attribute__((section(".sdata"))) = 0;
BgPortal **levelportals __attribute__((section(".sdata"))) = 0;
BgVolume *levelvolumes __attribute__((section(".sdata"))) = 0;
__asm__(".include \"asm/data/bg/bg.c.0/sbss.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/bss.s\"");

typedef struct Preload {
    int type;
    struct Preload *next;
    int sector;
    void *name;
    void *arg;
    int loaded;
} Preload;
Preload *preloadGetFile(void *name);
void obRelocate(void *, int);
void obCalcBounds(void *, void *);
void obPrecalcGfxData(void *);
void *memAlloc(int, int);
void bgRoomInitBB(void);
void bgPortalInitBB(void);
extern int bgNumPortals;
/**
 * Loads a prebuilt level background file. Relocates the room, portal, floor, wall, glass and
 * volume tables from file offsets to pointers, then allocates the per level bounding box and room
 * tracking buffers.
 *
 * @param filename Name of the preloaded background file.
 * @note Quirk: the bounding box size is held in the lo register to keep the generated multiply.
 */
void bgLoad(char *filename) {
    int *base = preloadGetFile(filename)->arg;
    int i;
    levelrooms = (BgRoom *)(base[1] + (int)base);
    levelportals = (BgPortal **)(base[2] + (int)base);
    if (base[3]) {
        int *v = (int *)(base[3] + (int)base);
        bgNumVolumes = *v;
        levelvolumes = (BgVolume *)(v + 1);
    }
    bgNumRooms = 0;
    for (i = 1; levelrooms[i].ob; i++) {
        if (levelrooms[i].ob) {
            levelrooms[i].ob = (void *)((int)levelrooms[i].ob + (int)base);
            levelrooms[i].ob->unk24 = 1;
            obRelocate(levelrooms[i].ob, (int)base);
            obCalcBounds(levelrooms[i].ob, 0);
        }
        levelrooms[i].ob->textures = leveltextures;
        propSetOb(i + 512, levelrooms[i].ob);
        if (levelrooms[i].portals)
            levelrooms[i].portals = (int *)((int)levelrooms[i].portals + (int)base);
        if (levelrooms[i].floors) {
            BgFloorList **floors = levelrooms[i].floors =
                (void *)((int)levelrooms[i].floors + (int)base);
            {
                int j;
                for (j = 0; floors[j]; j++) {
                    BgFloorList *f = floors[j] = (BgFloorList *)((int)floors[j] + (int)base);
                    if (f->verts[0][1] == f->verts[1][1] && f->verts[0][1] == f->verts[2][1])
                        f->flags |= 16;
                }
            }
        }
        if (levelrooms[i].walls) {
            BgWall **walls = levelrooms[i].walls = (void *)((int)levelrooms[i].walls + (int)base);
            {
                int j;
                for (j = 0; walls[j]; j++)
                    walls[j] = (void *)((int)walls[j] + (int)base);
            }
        }
        if (levelrooms[i].glass) {
            BgGlass **glass = levelrooms[i].glass = (BgGlass **)((int)levelrooms[i].glass + (int)base);
            {
                int j;
                for (j = 0; glass[j]; j++)
                    glass[j] = (BgGlass *)((int)glass[j] + (int)base);
            }
        }
        obPrecalcGfxData(levelrooms[i].ob);
        bgNumRooms++;
    }
    bgNumPortals = 0;
    for (i = 1; levelportals[i]; i++) {
        levelportals[i] = (BgPortal *)((int)levelportals[i] + (int)base);
        bgNumPortals++;
    }
    {
        register int size __asm__("lo") = (bgNumRooms + 1) * sizeof(BgRoomBB);
        roombb = memAlloc(size, 1);
    }
    roomdata[0] = memAlloc(((bgNumRooms + 1) * (int)sizeof(RoomData) + 15) & ~15, 1);
    roomdata[1] = memAlloc(((bgNumRooms + 1) * (int)sizeof(RoomData) + 15) & ~15, 1);
    roomdata[2] = memAlloc(((bgNumRooms + 1) * (int)sizeof(RoomData) + 15) & ~15, 1);
    roomdata[3] = memAlloc(((bgNumRooms + 1) * (int)sizeof(RoomData) + 15) & ~15, 1);
    roomstack = memAlloc((((bgNumRooms + 1) * 4 + 15) & ~15), 1);
    portaldata = memAlloc(((bgNumPortals + 1) * 48 + 15) & ~15, 1);
    roomprops = memAlloc((((bgNumRooms + 1) * 4 + 15) & ~15), 1);
    bgRoomInitBB();
    bgPortalInitBB();
}

/**
 * Tells whether a room has a visible screen rectangle for the current player.
 *
 * @param room Room number.
 * @return 1 if the clip rectangle is on screen and not empty, otherwise 0.
 */
int isroomvisible(int room) {
    if (roomdata[*currentplayer][room].maxx >= 0 && roomdata[*currentplayer][room].minx < 640 &&
        roomdata[*currentplayer][room].minx < roomdata[*currentplayer][room].maxx) {
        return 1;
    }
    return 0;
}

/**
 * Tells whether any local player can see a room.
 *
 * @param room Room number.
 * @return 1 if some player has a non empty on screen clip rectangle for the room, otherwise 0.
 */
int isRoomVisibleByAnyPlayer(int room) {
    int i;
    for (i = 0; i < lvnumplayers; i++) {
        if (roomdata[i][room].maxx >= 0 && roomdata[i][room].minx < 640 &&
            roomdata[i][room].minx < roomdata[i][room].maxx) {
            return 1;
        }
    }
    return 0;
}
/**
 * Counts the rooms whose bounding boxes overlap a box.
 *
 * @param bb Box as min x, y, z followed by max x, y, z.
 * @return Number of overlapping rooms.
 */
int bgRoomBBIntersectionNumRooms(float *bb) {
    int i;
    int count = 0;
    for (i = 0; i < bgNumRooms; i++) {
        BgRoom *r = &levelrooms[i + 1];
        if (bb[3] < r->bbmin[0] || r->bbmax[0] < bb[0] ||
            r->bbmin[1] > bb[4] || r->bbmax[1] < bb[1] ||
            r->bbmin[2] > bb[5] || r->bbmax[2] < bb[2]) {
            continue;
        }
        count++;
    }
    return count;
}
/**
 * Fills a flag array marking each room whose bounding box overlaps a box.
 *
 * @param rooms Output array indexed by room number minus one, set to 1 or 0.
 * @param minx Box minimum x.
 * @param maxx Box maximum x.
 * @param miny Box minimum y.
 * @param maxy Box maximum y.
 * @param minz Box minimum z.
 * @param maxz Box maximum z.
 */
void bgCalcRoomArray(int *rooms, float minx, float maxx, float miny, float maxy, float minz, float maxz) {
    int i;
    for (i = 0; i < bgNumRooms; i++) {
        BgRoom *r = &levelrooms[i + 1];
        rooms[i] = !(maxx < r->bbmin[0] || r->bbmax[0] < minx ||
                     maxy < r->bbmin[1] || r->bbmax[1] < miny ||
                     maxz < r->bbmin[2] || r->bbmax[2] < minz);
    }
}
/**
 * Tells whether any flagged room is visible to a player.
 *
 * @param rooms Flag array indexed by room number minus one.
 * @param player Player index.
 * @return 1 if a flagged room has a non empty on screen clip rectangle, otherwise 0.
 */
int bgIsAnyRoomsVisibleByPlayer(int *rooms, int player) {
    int i;
    for (i = 0; i < bgNumRooms; i++) {
        if (rooms[i] && roomdata[player][i + 1].maxx >= 0 &&
            roomdata[player][i + 1].minx < 640 &&
            roomdata[player][i + 1].minx < roomdata[player][i + 1].maxx) {
            return 1;
        }
    }
    return 0;
}
/**
 * Moves a trigger volume of a tile into level space. Transforms the position and direction and
 * adds the tile rotation to the volume angle.
 *
 * @param v Volume to transform.
 * @param t Tile placement holding the rotation index.
 * @param m Tile transform matrix.
 * @note Quirk: the angle wraps by one subtraction of 360 degrees.
 */
void bgVolumeTransform(BgVolume *v, BgTransformTile *t, void *m) {
    matrixVecMul(m, v->pos);
    matrixVecRot(m, v->dir);
    v->ang += tilerotang[t->rot];
    if (v->ang >= 360.0f) {
        v->ang -= 360.0f;
    }
}
/**
 * Transforms every vertex of a floor polygon by a matrix.
 *
 * @param f Floor polygon.
 * @param m Transform matrix.
 */
void bgFloorTransform(BgFloorList *f, void *m) {
    unsigned int i;
    for (i = 0; i < (unsigned int)f->count; i++) {
        matrixVecMul(m, f->verts[i]);
    }
}

/**
 * Transforms both end points of a wall and raises its heights by the tile height.
 *
 * @param w Wall to transform.
 * @param t Tile placement supplying the y offset.
 * @param m Transform matrix.
 */
void bgWallTransform(BgWall *w, BgTransformTile *t, void *m) {
    matrixVecMul(m, w->vert1);
    matrixVecMul(m, w->vert2);
    w->h1 += t->y;
    w->h2 += t->y;
}

/**
 * Transforms every vertex of a glass pane list by a matrix.
 *
 * @param g Glass list.
 * @param m Transform matrix.
 */
void bgGlassTransform(BgGlassList *g, void *m) {
    unsigned int i;
    for (i = 0; i < (unsigned int)g->count; i++) {
        matrixVecMul(m, (float *)g->items[i]);
    }
}
typedef struct {
    int pad;
    float x;
    float y;
    float z;
    int rotation;
} BgRoomTransform;

/**
 * Moves a room bounding box into level space for a tile. Applies the tile rotation to the x and z
 * extents and offsets the box by the tile position.
 *
 * @param bounds Box as min x, y, z followed by max x, y, z, updated in place.
 * @param tile Tile placement with position and rotation 0 to 3.
 * @param matrix Transform matrix, unused.
 * @note Quirk: y is only offset, since tiles rotate about the vertical axis.
 */
void bgRoombbTransform(float *bounds, const BgRoomTransform *tile, void *matrix) {
    float original[6];

    original[0] = bounds[0];
    original[2] = bounds[2];
    original[3] = bounds[3];
    original[5] = bounds[5];

    switch (tile->rotation) {
    case 0:
        bounds[0] = original[0] + tile->x;
        bounds[1] += tile->y;
        bounds[2] = original[2] + tile->z;
        bounds[3] = original[3] + tile->x;
        bounds[4] += tile->y;
        bounds[5] = original[5] + tile->z;
        break;
    case 1:
        bounds[0] = -original[5] + tile->x;
        bounds[1] += tile->y;
        bounds[2] = original[0] + tile->z;
        bounds[3] = -original[2] + tile->x;
        bounds[4] += tile->y;
        bounds[5] = original[3] + tile->z;
        break;
    case 2:
        bounds[0] = -original[3] + tile->x;
        bounds[1] += tile->y;
        bounds[2] = -original[5] + tile->z;
        bounds[3] = -original[0] + tile->x;
        bounds[4] += tile->y;
        bounds[5] = -original[2] + tile->z;
        break;
    case 3:
        bounds[0] = original[2] + tile->x;
        bounds[1] += tile->y;
        bounds[2] = -original[3] + tile->z;
        bounds[3] = original[5] + tile->x;
        bounds[4] += tile->y;
        bounds[5] = -original[0] + tile->z;
        break;
    }
}

/**
 * Transforms a portal polygon and its normal into level space.
 *
 * @param p Portal to transform.
 * @param m Transform matrix.
 * @note Quirk: the normal is rotated only and not translated.
 */
void bgPortalTransform(BgPortal *p, void *m) {
    int i;
    for (i = 0; i < p->numverts; i++) {
        matrixVecMul(m, p->verts[i]);
    }
    matrixVecRot(m, p->normal);
}
extern int numeachtile[21], tilepaddata[21];
extern char tilefilenames[21][64], tilepadfilenames[21][64];
extern float tilerotmtx[4][16];
Preload *preloadGetOb(void *);
void *memcpy(void *, const void *, unsigned int);
void sceVu0CopyMatrix(void *, void *);
void matrixSetTrans(void *, float, float, float);
void obTransform(void *, void *);
void obColour(void *, int);
void emLoadTextureNum(int, unsigned char *, int *);
void padAddTilePads(void *, void *, BgTransformTile *);

/**
 * Loads one map maker tile into a tile record. Takes the tile object and pad data, copies the
 * object when several copies of the tile are used, and transforms rooms, floors, walls, glass,
 * portals and volumes into level space. Then loads textures, builds graphics data and registers
 * the tile pads.
 *
 * @param input Tile record to fill.
 * @param tile Placement with id, position, rotation, grid cell, seal and colour.
 * @param tileset Tile set number plus one, unused.
 * @note Quirk: the tile object is copied only while more copies of that tile id remain to be
 *     loaded. The register pins and empty asm statements keep the generated code order.
 */
void bgTileLoad(BgTile *input, BgTransformTile *tile, int tileset) {
    float m[16];
    register BgTile *t __asm__("$17") = input;
    Preload *file = preloadGetOb(tilefilenames[tile->id]);
    Preload *pads = preloadGetFile(tilepadfilenames[tile->id]);
    int *base;
    register int size __asm__("$16");
    int i, k;
    int j;
    int idx = tile->id;
    register int *padptr __asm__("$4") = tilepaddata;
    register int off __asm__("$3") = idx << 2;
    register int *counts __asm__("$2") = numeachtile;
    register int value __asm__("$5");
    padptr = (int *)((int)padptr + off);
    __asm__("" : "+r"(padptr) : "r"(off), "r"(counts));
    value = (int)pads->arg;
    off += (int)counts;
    __asm__("" : "+r"(off) : "r"(value) : "memory");
    *padptr = value;
    size = file->loaded;
    if (*(int *)off > 1) {
        size = (size + 15) & ~15u;
        base = memAlloc(size, 1);
        memcpy(base, file->arg, size);
        idx = tile->id;
    } else {
        base = file->arg;
    }
    __asm__("" : "+r"(idx));
    {
        register int shift __asm__("$3") = idx << 2;
        int *num;
        register float(*rot)[16] __asm__("$6");
        __asm__("" : : "r"(shift));
        num = numeachtile;
        shift += (int)num;
        __asm__("" : : "r"(shift));
        rot = tilerotmtx;
        {
            register int n __asm__("$2") = *(int *)shift;
            __asm__("" : "+r"(n) : "r"(rot));
            *(int *)shift = n - 1;
        }
        sceVu0CopyMatrix(m, rot[tile->rot]);
    }
    matrixSetTrans(m, tile->x, tile->y, tile->z);
    t->textures = (void *)(base[0] + (int)base);
    t->rooms = (void *)(base[1] + (int)base);
    t->portals = (void *)(base[2] + (int)base);
    if (base[3]) {
        int *v = (int *)(base[3] + (int)base);
        t->numvolumes = *v;
        t->volumes = (void *)(v + 1);
        for (k = 0; k < t->numvolumes; k++)
            bgVolumeTransform((BgVolume *)&t->volumes[k], tile, m);
    } else {
        t->numvolumes = 0;
        t->volumes = 0;
    }
    t->numrooms = 0;
    t->x = tile->gridx;
    t->z = 11 - tile->gridz;
    t->colour = tile->colour;
    for (i = 1; t->rooms[i].ob; i++) {
        t->rooms[i].ob = (void *)((int)t->rooms[i].ob + (int)base);
        obRelocate(t->rooms[i].ob, (int)base);
        obTransform(t->rooms[i].ob, m);
        obCalcBounds(t->rooms[i].ob, 0);
        if (tile->colour)
            obColour(t->rooms[i].ob, tile->colour);
        t->rooms[i].ob->textures = t->textures;
        if (t->rooms[i].portals)
            t->rooms[i].portals = (void *)((int)t->rooms[i].portals + (int)base);
        if (t->rooms[i].floors) {
            BgFloorList **floors = t->rooms[i].floors = (void *)((int)t->rooms[i].floors + (int)base);
            register int off __asm__("$4");
            register int step __asm__("$2");
            register BgFloorList **slot __asm__("$2");
            register BgFloorList **probe __asm__("$3");
            j = 0;
            if (floors[0]) {
                off = 0;
                do {
                    slot = (BgFloorList **)(off + (int)floors);
                    (*slot) = (void *)((int)(*slot) + (int)base);
                    bgFloorTransform((*slot), m);
                    j++;
                    step = j << 2;
                    __asm__("" : "+r"(step));
                    off = step;
                    probe = (BgFloorList **)(off + (int)floors);
                    __asm__("" : "+r"(probe), "+r"(off));
                } while (*probe);
            }
        }
        if (t->rooms[i].walls) {
            BgWall **walls = t->rooms[i].walls = (void *)((int)t->rooms[i].walls + (int)base);
            register int off __asm__("$4");
            register int step __asm__("$2");
            register BgWall **slot __asm__("$2");
            register BgWall **probe __asm__("$3");
            j = 0;
            if (walls[0]) {
                off = 0;
                do {
                    slot = (BgWall **)(off + (int)walls);
                    (*slot) = (void *)((int)(*slot) + (int)base);
                    bgWallTransform((*slot), tile, m);
                    j++;
                    step = j << 2;
                    __asm__("" : "+r"(step));
                    off = step;
                    probe = (BgWall **)(off + (int)walls);
                    __asm__("" : "+r"(probe), "+r"(off));
                } while (*probe);
            }
        }
        if (t->rooms[i].glass) {
            BgGlass **glass = t->rooms[i].glass = (void *)((int)t->rooms[i].glass + (int)base);
            for (j = 0; glass[j]; j++) {
                glass[j] = (void *)((int)glass[j] + (int)base);
                bgGlassTransform((BgGlassList *)glass[j], m);
            }
        }
        bgRoombbTransform(t->rooms[i].bbmin, (BgRoomTransform *)tile, m);
        t->numrooms++;
    }
    t->numportals = 0;
    for (i = 1; t->portals[i]; i++) {
        t->numportals++;
        t->portals[i] = (void *)((int)t->portals[i] + (int)base);
        bgPortalTransform((BgPortal *)t->portals[i], m);
    }
    t->numtextures = 0;
    for (i = 0; t->textures[i][0] >= 0; i++) {
        emLoadTextureNum(t->textures[i][0], (unsigned char *)t->textures[i], t->textures[i]);
        t->numtextures++;
    }
    for (i = 1; t->rooms[i].ob; i++) {
        t->rooms[i].ob->unk24 = 1;
        obPrecalcGfxData(t->rooms[i].ob);
    }
    t->seal = tile->seal;
    __asm__("" : : : "memory");
    if (pads->arg)
        padAddTilePads(pads->arg, m, tile);
}

/**
 * Rebases a tile's room numbers to level wide numbers. Adjusts portal rooms and volume rooms by
 * the room base, registers each room object as a prop object and stores the room seal.
 *
 * @param t Tile record with roombase set.
 */
void bgTileSetRoomNums(BgTile *t) {
    int i;
    for (i = 0; i < t->numportals; i++) {
        BgTilePortal *p = t->portals[i + 1];
        if (p->r1 >= 0) {
            p->r1 += t->roombase;
        }
        if (p->r2 >= 0) {
            p->r2 += t->roombase;
        }
    }
    for (i = 0; i < t->numvolumes; i++) {
        t->volumes[i].room += t->roombase;
    }
    for (i = 0; i < t->numrooms; i++) {
        int id = i + 513;
        propSetOb(t->roombase + id, t->rooms[i + 1].ob);
        roomseals[t->roombase + i] = t->seal;
    }
}
/**
 * Rebases the portal indices in each room of a tile by the tile portal base.
 *
 * @param t Tile record with portalbase set.
 */
void bgTileSetPortalNums(BgTile *t) {
    int i, j;
    for (i = 0; i < t->numrooms; i++) {
        int *rp = t->rooms[i + 1].portals;
        int n = rp[0];
        for (j = 0; j < n; j++) {
            rp[j + 1] += t->portalbase;
        }
    }
}
/**
 * Rebases texture numbers of a tile by the tile texture base. Points each room object at the level
 * texture list and offsets glass pane textures.
 *
 * @param t Tile record with texbase set.
 */
void bgTileSetTextureNums(BgTile *t) {
    int i, j;
    for (i = 0; i < t->numrooms; i++) {
        BgRoom *r = &t->rooms[i + 1];
        obSetTexList(r->ob, leveltextures, t->texbase);
        if (r->glass != 0) {
            for (j = 0; r->glass[j] != 0; j++) {
                r->glass[j]->tex += t->texbase;
            }
        }
    }
}
typedef struct {
    int type;
    int size;
} BgChunk;
extern unsigned char *mmtempbuffer;

void *memset(void *, int, unsigned int);
void memFree(void *);
typedef struct {
    int mode;
    float speed, phase;
    unsigned int mask, base, colour;
} BgInitialLight;
extern BgInitialLight *roomlightinitial;
typedef struct {
    float v[3];
} BgPoint;
extern const BgPoint bgMinStart, bgMaxStart;

__asm__(".pushsection .rodata\n"
#ifndef VERSION_US_2_0
        ".float 3.402823466e38, 3.402823466e38, 3.402823466e38, 0\n"
        ".float -3.402823466e38, -3.402823466e38, -3.402823466e38, 0\n"
#endif
        ".set bgMinStart, . - 32\n"
        ".set bgMaxStart, . - 16\n"
        ".popsection");

/**
 * Builds a whole level from map maker tiles. Parses the tile chunks, loads each tile, then merges
 * rooms, portals and textures into level wide tables. Joins matching border portals of adjacent
 * tiles, drops portals left open and sets up the bounding boxes, room buffers and initial room
 * light settings.
 *
 * @note Quirk: portals match when their normals oppose and their centre and extents coincide. Room
 *     light mode and speed come from the tile column.
 */
void bgTileLoadLevel(void) {
    BgTile *tiles = 0;
    int numtextures = 0;
    int tileset = -1;
    int numtiles;
    int i, j, k, l, m;
    register int next __asm__("$11");
    int done;
    unsigned char *p;

    bgNumRooms = 0;
    bgNumPortals = 0;
    bgNumVolumes = 0;
    memset(roomseals, 0, 400);
    numtiles = -1;
    p = mmtempbuffer + 8;
    while (p < mmtempbuffer + 8188) {
        BgChunk *hdr = (BgChunk *)p;
        p += 8;
        if (hdr->type == 0x1324629) {
            break;
        }
        switch (hdr->type) {
        case 0x1324627:
            p[43] = 0;
            tileset = *(unsigned short *)(p + 8);
            numtiles = ((int *)p)[1];
            break;
        case 0x1324628: {
            unsigned char *q = p;
            tiles = memAlloc((numtiles * sizeof(BgTile) + 15) & ~15, 0);
            for (i = 0; i < numtiles; i++) {
                BgTransformTile tile;
                int n = *(unsigned short *)(q + 10);
                tile.id = *(int *)q;
                tile.x = (signed char)q[4] * 5.0f;
                tile.y = (signed char)q[5] * 4.0f;
                tile.z = (signed char)q[6] * 5.0f;
                tile.rot = q[7];
                tile.seal = *(unsigned short *)(q + 8);
                tile.colour = *(int *)(q + 12);
                tile.gridx = q[16];
                tile.gridz = q[17];
                bgTileLoad(&tiles[i], &tile, tileset + 1);
                q += 36;
                q += n * 4;
            }
            break;
        }
        }
        p += hdr->size;
    }
    for (i = 0; i < numtiles; i++) {
        tiles[i].roombase = bgNumRooms;
        tiles[i].portalbase = bgNumPortals;
        tiles[i].texbase = numtextures;
        bgNumRooms += tiles[i].numrooms;
        bgNumPortals += tiles[i].numportals;
        numtextures += tiles[i].numtextures;
        bgNumVolumes += tiles[i].numvolumes;
    }
    levelrooms = memAlloc(((bgNumRooms + 1) * sizeof(BgRoom) + 15) & ~15, 1);
    levelportals = memAlloc(((bgNumPortals + 1) * sizeof(BgPortal *) + 15) & ~15, 1);
    leveltextures = memAlloc(((numtextures + 1) * sizeof(int[4]) + 15) & ~15, 1);
    for (i = 0; i < numtiles; i++) {
        bgTileSetRoomNums(&tiles[i]);
        bgTileSetPortalNums(&tiles[i]);
        bgTileSetTextureNums(&tiles[i]);
    }
    for (i = numtiles - 1; i >= 0; i--) {
        memcpy(&levelrooms[tiles[i].roombase], tiles[i].rooms, (tiles[i].numrooms + 1) * 44);
        memcpy(&levelportals[tiles[i].portalbase], tiles[i].portals, (tiles[i].numportals + 1) * 4);
    }
    for (i = 0; i < numtiles; i++) {
        memcpy((char *)leveltextures + tiles[i].texbase * 16, tiles[i].textures, (tiles[i].numtextures + 1) * 16);
    }
    done = 0;
    while (!done) {
        done = 1;
        for (i = 0; i < bgNumPortals - 1; i++) {
            BgPortal *a = levelportals[i + 1];
            if (a->r1 < 0 || a->r2 < 0) {
                for (j = i + 1; j < bgNumPortals; j = next) {
                    BgPortal *b = levelportals[j + 1];
                    if (b->r1 < 0 || b->r2 < 0) {
                        if (a->normal[0]*b->normal[0] + a->normal[1]*b->normal[1] + a->normal[2]*b->normal[2] < -0.99f) {
                            BgPoint ca, mina, maxa, cb, minb, maxb;
                            BgPoint centre, low, high;
                            float dc, dmin, dmax;
                            memset(&ca, 0, 12);
                            mina = bgMinStart;
                            maxa = bgMaxStart;
                            memset(&cb, 0, 12);
                            minb = bgMinStart;
                            maxb = bgMaxStart;
                            for (k = 0; k < a->numverts; k++) {
                                ca.v[0] += a->verts[k][0];
                                ca.v[1] += a->verts[k][1];
                                ca.v[2] += a->verts[k][2];
                                if (a->verts[k][0] > maxa.v[0]) {
                                    maxa.v[0] = a->verts[k][0];
                                }
                                if (a->verts[k][1] > maxa.v[1]) {
                                    maxa.v[1] = a->verts[k][1];
                                }
                                if (a->verts[k][2] > maxa.v[2]) {
                                    maxa.v[2] = a->verts[k][2];
                                }
                                if (a->verts[k][0] < mina.v[0]) {
                                    mina.v[0] = a->verts[k][0];
                                }
                                if (a->verts[k][1] < mina.v[1]) {
                                    mina.v[1] = a->verts[k][1];
                                }
                                if (a->verts[k][2] < mina.v[2]) {
                                    mina.v[2] = a->verts[k][2];
                                }
                            }
                            ca.v[0] /= a->numverts;
                            ca.v[1] /= a->numverts;
                            ca.v[2] /= a->numverts;
                            for (k = 0; k < b->numverts; k++) {
                                cb.v[0] += b->verts[k][0];
                                cb.v[1] += b->verts[k][1];
                                cb.v[2] += b->verts[k][2];
                                if (b->verts[k][0] > maxb.v[0]) {
                                    maxb.v[0] = b->verts[k][0];
                                }
                                if (b->verts[k][1] > maxb.v[1]) {
                                    maxb.v[1] = b->verts[k][1];
                                }
                                if (b->verts[k][2] > maxb.v[2]) {
                                    maxb.v[2] = b->verts[k][2];
                                }
                                if (b->verts[k][0] < minb.v[0]) {
                                    minb.v[0] = b->verts[k][0];
                                }
                                if (b->verts[k][1] < minb.v[1]) {
                                    minb.v[1] = b->verts[k][1];
                                }
                                if (b->verts[k][2] < minb.v[2]) {
                                    minb.v[2] = b->verts[k][2];
                                }
                            }
                            cb.v[0] /= b->numverts;
                            cb.v[1] /= b->numverts;
                            cb.v[2] /= b->numverts;
                            centre.v[0] = cb.v[0] - ca.v[0];
                            centre.v[1] = cb.v[1] - ca.v[1];
                            centre.v[2] = cb.v[2] - ca.v[2];
                            dc = centre.v[0] * centre.v[0] + centre.v[1] * centre.v[1] + centre.v[2] * centre.v[2];
                            low.v[0] = minb.v[0] - mina.v[0];
                            low.v[1] = minb.v[1] - mina.v[1];
                            low.v[2] = minb.v[2] - mina.v[2];
                            dmin = low.v[0] * low.v[0] + low.v[1] * low.v[1] + low.v[2] * low.v[2];
                            high.v[0] = maxb.v[0] - maxa.v[0];
                            high.v[1] = maxb.v[1] - maxa.v[1];
                            high.v[2] = maxb.v[2] - maxa.v[2];
                            dmax = high.v[0] * high.v[0] + high.v[1] * high.v[1] + high.v[2] * high.v[2];
                            if (dc <= 0.0001f && dmin <= 0.0001f && dmax <= 0.0001f) {
                                int r1 = a->r1 >= 0 ? a->r1 : a->r2;
                                int r2 = b->r1 >= 0 ? b->r1 : b->r2;
                                if (a->r1 < 0) {
                                    a->r1 = r2;
                                } else {
                                    a->r2 = r2;
                                }
                                if (b->r1 < 0) {
                                    b->r1 = r1;
                                } else {
                                    b->r2 = r1;
                                }
                                for (m = 0; m < bgNumRooms; m++) {
                                    int *rp = levelrooms[m + 1].portals;
                                    int n = rp[0];
                                    for (l = 0; l < n; l++) {
                                        if (rp[l + 1] == j + 1) {
                                            rp[l + 1] = i + 1;
                                        }
                                    }
                                }
                                done = 0;
                            }
                            next = j + 1;
                            continue;
                        }
                    }
                    next = j + 1;
                }
            }
        }
    }
    for (i = 0; i < bgNumPortals; i++) {
        BgPortal *portal = levelportals[i + 1];
        if (portal->r1 < 0 || portal->r2 < 0) {
            for (m = 0; m < bgNumRooms; m++) {
                int *rp = levelrooms[m + 1].portals;
                int n = rp[0];
                int idx = 0;
                __asm__("" : : "r"(idx) : "$5");
                again:
                if (idx < n) {
                    if (rp[idx + 1] == i + 1) {
                        for (; idx < n - 1; idx++) {
                            rp[idx + 1] = rp[idx + 2];
                        }
                        rp[0] = n - 1;
                    } else {
                        idx++;
                        goto again;
                    }
                }
            }
        }
    }
    {
        register int size __asm__("lo") = (bgNumRooms + 1) * sizeof(BgRoomBB);
        roombb = memAlloc(size, 1);
    }
    roomdata[0] = memAlloc(((bgNumRooms + 1) * (int)sizeof(RoomData) + 15) & ~15, 1);
    roomdata[1] = memAlloc(((bgNumRooms + 1) * (int)sizeof(RoomData) + 15) & ~15, 1);
    roomdata[2] = memAlloc(((bgNumRooms + 1) * (int)sizeof(RoomData) + 15) & ~15, 1);
    roomdata[3] = memAlloc(((bgNumRooms + 1) * (int)sizeof(RoomData) + 15) & ~15, 1);
    roomstack = memAlloc((((bgNumRooms + 1) * 4 + 15) & ~15), 1);
    portaldata = memAlloc(((bgNumPortals + 1) * 48 + 15) & ~15, 1);
    bgRoomInitBB();
    bgPortalInitBB();
    roomprops = memAlloc((((bgNumRooms + 1) * 4 + 15) & ~15), 1);
    roomlightinitial = memAlloc((bgNumRooms * 24 + 15) & ~15, 1);
    for (i = 0; i < numtiles; i++) {
        for (j = tiles[i].roombase; j < tiles[i].roombase + tiles[i].numrooms; j++) {
            BgInitialLight *light = &roomlightinitial[j];
            if (!tiles[i].x) {
                light->mode = 0;
                light->speed = 0.5f;
                light->phase = 1.0f;
                light->mask = 0xff101010;
                light->base = 0xffffffff;
                light->colour = tiles[i].colour;
            } else {
                switch (tiles[i].x) {
                case 1:
                    light->mode = 0;
                    light->speed = 0.5f;
                    light->phase = 0.0f;
                    break;
                case 6:
                    light->mode = 3;
                    light->speed = 3.0f;
                    light->phase = 0.7f;
                    break;
                case 5:
                    light->mode = 3;
                    light->speed = 1.0f;
                    light->phase = 0.2f;
                    break;
                case 4:
                    light->mode = 3;
                    light->speed = 0.33f;
                    light->phase = 0.04f;
                    break;
                case 10:
                    light->mode = 2;
                    light->speed = 3.0f;
                    light->phase = tiles[i].z / 12.0f;
                    break;
                case 9:
                    light->mode = 2;
                    light->speed = 1.0f;
                    light->phase = tiles[i].z / 12.0f;
                    break;
                case 8:
                    light->mode = 2;
                    light->speed = 0.33f;
                    light->phase = tiles[i].z / 12.0f;
                    break;
                case 14:
                    light->mode = 1;
                    light->speed = 3.0f;
                    light->phase = tiles[i].z / 12.0f;
                    break;
                case 13:
                    light->mode = 1;
                    light->speed = 1.0f;
                    light->phase = tiles[i].z / 12.0f;
                    break;
                case 12:
                    light->mode = 1;
                    light->speed = 0.33f;
                    light->phase = tiles[i].z / 12.0f;
                    break;
                default:
                    light->mode = 0;
                    light->speed = 0.5f;
                    light->phase = 1.0f;
                    break;
                }
                light->mask = 0xff101010;
                light->base = 0xffffffff;
                light->colour = tiles[i].colour;
            }
        }
    }
    if (tiles) {
        memFree(tiles);
    }
}

__asm__(".pushsection .rodata\n"
        ".asciz \"host0:ob/tile%d_%d/tile%d_%d.raw\"\n"
        ".balign 8\n"
        ".asciz \"host0:pad/data/tile%d_%d.raw\"\n"
        ".balign 8\n"
        ".asciz \"host0:bg/level%d/level%d.raw\"\n"
        ".balign 8\n"
        ".float 0, 1, 0, 0\n"
        ".popsection");

/**
 * Computes the floor and wall bounding box of every room from its floor vertices and wall end
 * points.
 *
 * @note Quirk: wall height uses the wall height fields for the upper bound and the vertex y for
 *     the lower bound.
 */
void bgRoomInitBB(void) {
    int i;
    int j;
    for (i = 0; i < bgNumRooms; i++) {
        BgRoom *r = &levelrooms[i + 1];
        BgRoomBB *bb = &roombb[i + 1];
        BgFloorList **floors = (BgFloorList **)r->floors;
        BgWall **walls = (BgWall **)r->walls;
        for (j = 0; j < 3; j++) {
            bb->bbmin[j] = 3.40282347e38f;
            bb->bbmax[j] = -3.40282347e38f;
            bb->wallbbmin[j] = 3.40282347e38f;
            bb->wallbbmax[j] = -3.40282347e38f;
        }
        for (j = 0; floors[j]; j++) {
            unsigned int k;
            for (k = 0; k < floors[j]->count; k++) {
                float *v = floors[j]->verts[k];
                if (v[0] < bb->bbmin[0]) {
                    bb->bbmin[0] = v[0];
                }
                if (v[0] > bb->bbmax[0]) {
                    bb->bbmax[0] = v[0];
                }
                if (v[1] < bb->bbmin[1]) {
                    bb->bbmin[1] = v[1];
                }
                if (v[1] > bb->bbmax[1]) {
                    bb->bbmax[1] = v[1];
                }
                if (v[2] < bb->bbmin[2]) {
                    bb->bbmin[2] = v[2];
                }
                if (v[2] > bb->bbmax[2]) {
                    bb->bbmax[2] = v[2];
                }
            }
        }
        for (j = 0; walls[j]; j++) {
            BgWall *w = walls[j];
            if (w->vert1[0] < bb->wallbbmin[0]) {
                bb->wallbbmin[0] = w->vert1[0];
            }
            if (w->vert1[0] > bb->wallbbmax[0]) {
                bb->wallbbmax[0] = w->vert1[0];
            }
            if (w->vert2[0] < bb->wallbbmin[0]) {
                bb->wallbbmin[0] = w->vert2[0];
            }
            if (w->vert2[0] > bb->wallbbmax[0]) {
                bb->wallbbmax[0] = w->vert2[0];
            }
            if (w->vert1[1] < bb->wallbbmin[1]) {
                bb->wallbbmin[1] = w->vert1[1];
            }
            if (w->h1 > bb->wallbbmax[1]) {
                bb->wallbbmax[1] = w->h1;
            }
            if (w->vert2[1] < bb->wallbbmin[1]) {
                bb->wallbbmin[1] = w->vert2[1];
            }
            if (w->h2 > bb->wallbbmax[1]) {
                bb->wallbbmax[1] = w->h2;
            }
            if (w->vert1[2] < bb->wallbbmin[2]) {
                bb->wallbbmin[2] = w->vert1[2];
            }
            if (w->vert1[2] > bb->wallbbmax[2]) {
                bb->wallbbmax[2] = w->vert1[2];
            }
            if (w->vert2[2] < bb->wallbbmin[2]) {
                bb->wallbbmin[2] = w->vert2[2];
            }
            if (w->vert2[2] > bb->wallbbmax[2]) {
                bb->wallbbmax[2] = w->vert2[2];
            }
        }
    }
}
extern int bgNumPortals;
/**
 * Computes the bounding box of every portal from its vertices and stores it in the portal data
 * buffer.
 */
void bgPortalInitBB(void) {
    int i;
    int j;
    for (i = 0; i < bgNumPortals; i++) {
        BgPortal *portal = levelportals[i + 1];
        BgRoomBB *bb = &((BgRoomBB *)portaldata)[i + 1];
        for (j = 0; j < 3; j++) {
            bb->bbmin[j] = 3.40282347e38f;
            bb->bbmax[j] = -3.40282347e38f;
        }
        for (j = 0; j < portal->numverts; j++) {
            float *v = portal->verts[j];
            if (v[0] < bb->bbmin[0]) {
                bb->bbmin[0] = v[0];
            }
            if (v[0] > bb->bbmax[0]) {
                bb->bbmax[0] = v[0];
            }
            if (v[1] < bb->bbmin[1]) {
                bb->bbmin[1] = v[1];
            }
            if (v[1] > bb->bbmax[1]) {
                bb->bbmax[1] = v[1];
            }
            if (v[2] < bb->bbmin[2]) {
                bb->bbmin[2] = v[2];
            }
            if (v[2] > bb->bbmax[2]) {
                bb->bbmax[2] = v[2];
            }
        }
    }
}
/* The bounding box start value of a later function, then the rest of the .sdata variables. */
static float bgSdataFltMax __attribute__((section(".sdata"))) = 3.40282347e38f;
int glasshitreverse __attribute__((section(".sdata"))) = 0;
int bgNumRooms __attribute__((section(".sdata"))) = 0;
int bgNumPortals __attribute__((section(".sdata"))) = 0;
int bgNumVolumes __attribute__((section(".sdata"))) = 0;
BgRoomProps *roomprops __attribute__((section(".sdata"))) = 0;
#ifndef VERSION_US_1_1
static int bgSdataPad __attribute__((section(".sdata"))) = 0;
#endif
extern char bgfilename[] __asm__("bgfilename.168");
extern char bgTileObFormat[];
extern char bgTilePadFormat[];
extern int lvlevelnum;
extern const char bgLevelFileFormat[];
__asm__(".set bgTileObFormat, bgLevelFileFormat - 72\n.set bgTilePadFormat, bgLevelFileFormat - 32");
int sprintf(char *dst, const char *format, ...);
char *vafmt(char *fmt, ...);
char *strcpy(char *dst, const char *src);
int fileSize(const char *name);
void preloadAddOb(char *name, int arg);
void preloadAddFile(char *name, int arg);
/**
 * Queues the files the background needs. For the map maker level it counts the tiles used and
 * queues each tile object and pad file, falling back to the first tile set pad. Otherwise it
 * queues the level background file.
 *
 * @note Quirk: level 100 is the map maker level.
 */
void bgPreload(void) {
    if (lvlevelnum == 100) {
        unsigned char *p;
        int numtiles = 0;
        int tileset = 0;
        int i;
        p = mmtempbuffer + 8;
        memset(numeachtile, 0, 84);
        memset(tilepaddata, 0, 84);
        while (p < mmtempbuffer + 8188) {
            BgChunk *hdr = (BgChunk *)p;
            p += 8;
            if (hdr->type == 0x1324629) {
                break;
            }
            switch (hdr->type) {
            case 0x1324627:
                tileset = *(unsigned short *)(p + 8);
                numtiles = ((int *)p)[1];
                break;
            case 0x1324628: {
                unsigned char *q = p;
                for (i = 0; i < numtiles; i++) {
                    int n = *(unsigned short *)(q + 10);
                    numeachtile[*(int *)q]++;
                    q += 36;
                    q += n * 4;
                }
                break;
            }
            }
            p += hdr->size;
        }
        for (i = 0; i < 21; i++) {
            if (numeachtile[i]) {
                char *name = vafmt(bgTileObFormat, tileset + 1, i + 1, tileset + 1, i + 1);
                strcpy(tilefilenames[i], name);
                preloadAddOb(tilefilenames[i], 0);
                name = vafmt(bgTilePadFormat, tileset + 1, i + 1);
                if (fileSize(name) <= 0) {
                    name = vafmt(bgTilePadFormat, 1, i + 1);
                }
                strcpy(tilepadfilenames[i], name);
                preloadAddFile(tilepadfilenames[i], 0);
            }
        }
    } else {
        sprintf(bgfilename, bgLevelFileFormat, lvlevelnum, lvlevelnum);
        preloadAddFile(bgfilename, 0);
    }
}

typedef struct {
    int number;
    int data[3];
} BgTextureRef;

extern int lvlevelnum;
extern const char bgLevelFileFormat[];
int sprintf(char *dst, const char *format, ...);
void preloadPass2AddTexNum(int texnum, int, int);

__asm__(".pushsection .rodata\n"
        ".set bgLevelFileFormat, . - 48\n"
        ".popsection");

/**
 * Queues the textures of the loaded level background file for the second preload pass. Skips the
 * map maker levels 100 to 105.
 */
void bgPreloadTextures(void) {
    char filename[64];
    unsigned char *data;
    int i;
    register unsigned int offset;

    if (lvlevelnum >= 100 && lvlevelnum <= 105) {
        return;
    }
    sprintf(filename, bgLevelFileFormat, lvlevelnum, lvlevelnum);
    data = preloadGetFile(filename)->arg;
    leveltextures = (void *)(*(unsigned int *)data + (unsigned int)data);
    for (i = 0; ((BgTextureRef *)leveltextures)[i].number >= 0;) {
        BgTextureRef *ref;
        offset = i * sizeof(BgTextureRef);
        ref = (BgTextureRef *)(offset + (unsigned int)leveltextures);
        i++;
        preloadPass2AddTexNum(ref->number, (int)ref, (int)ref);
    }
}

/**
 * Creates one prop per room and stores them in the room prop table.
 */
void bgCreateRoomProps(void) {
    int i;
    ((BgRoomProp **)roomprops)[0] = 0;
    for (i = 0; i < bgNumRooms; i++) {
        BgRoomProp *p = propNew(i + 513, 0.0f, 0.0f, 0.0f, 0.0f);
        ((BgRoomProp **)roomprops)[i + 1] = p;
        p->room = i + 1;
        p->unk8c = 0;
        p->unk88 = 0;
    }
}
/**
 * Creates one prop per room for a tile level and sets each prop object flags from the room seal.
 */
void bgTileSetCreateRoomProps(void) {
    int i;
    ((BgRoomProp **)roomprops)[0] = 0;
    for (i = 0; i < bgNumRooms; i++) {
        BgRoomProp *p = propNew(i + 513, 0.0f, 0.0f, 0.0f, 0.0f);
        ((BgRoomProp **)roomprops)[i + 1] = p;
        p->room = i + 1;
        p->unk8c = 0;
        p->unk88 = 0;
        p->ob->flags = roomseals[i];
    }
}

extern int lvlevelnum;

/**
 * Restarts the background. Rebuilds the room props and resets the hit points and decal marks of
 * every glass pane.
 */
void bgRestart(void) {
    int room;
    if (lvlevelnum == 100) {
        bgTileSetCreateRoomProps();
    } else {
        bgCreateRoomProps();
    }
    for (room = 0; room < bgNumRooms; room++) {
        BgGlass **list = levelrooms[room].glass;
        int i;
        if (list) {
            for (i = 0; list[i]; i++) {
                BgRoomGlassState *glass = (BgRoomGlassState *)list[i];
                int mark = -1;
                int j;
                glass->hp = 0.0f;
                for (j = 3; j >= 0; j--) {
                    glass->marks[j] = mark;
                }
            }
        }
    }
}
extern int maxlevel[];
void bgTileLoadLevel(void);

/**
 * Resets the background at level start. Clears the room tables, loads either the tile level or the
 * level file and then restarts.
 */
void bgReset(void) {
    char filename[64];
    bgGetRoomsFirstTick = 0;
    roombb = 0;
    roomdata[0] = 0;
    roomdata[1] = 0;
    roomdata[2] = 0;
    roomdata[3] = 0;
    maxlevel[0] = -1;
    maxlevel[1] = -1;
    maxlevel[2] = -1;
    maxlevel[3] = -1;
    levelrooms = 0;
    levelportals = 0;
    levelvolumes = 0;
    roomlightinitial = 0;
    if (lvlevelnum == 100) {
        bgTileLoadLevel();
    } else {
        sprintf(filename, bgLevelFileFormat, lvlevelnum, lvlevelnum);
        bgLoad(filename);
    }
    bgRestart();
}
/**
 * Ends the background. Clears the room buffers unless the level is restarting.
 */
void bgEnd(void) {
    if (!restart) {
        roombb = 0;
        roomdata[0] = 0;
        roomdata[1] = 0;
        roomdata[2] = 0;
        roomdata[3] = 0;
        roomstack = 0;
        portaldata = 0;
        roomprops = 0;
    }
}

extern int port_numrooms[];
extern unsigned char port_levelrooms[][200];
extern int bgroomsdrawn, window[];
int dlSetZB(int);
int dlSetBlend(int);
void dlSetClip(int, int, int, int);
void propGfxRoom(int, int);
int dlSetDitherMatrix(int);
void decalGfx(int);
void decalGfxMoving(void);
int lvGetDitherForXLU(void);
void bgGlassGfxRoom(int);
/**
 * Draws the rooms for the current player. Sorts visible rooms by portal depth and draws them from
 * far to near with opaque then translucent passes, plus decals and glass.
 *
 * @note Quirk: the blend mode constants differ in the 1.1 version. The character display buffer is
 *     built but never used.
 */
void bgGfx(void) {
#ifdef VERSION_US_1_1
    enum { OPAQUE = 1, TRANSLUCENT = 2 };
#else
    enum { OPAQUE = 0, TRANSLUCENT = 1 };
#endif
    char display[1000];
    int r, level, i, count, depth;
    int saved = dlSetZB(0);
    if (maxlevel[*currentplayer] > 24)
        maxlevel[*currentplayer] = 24;
    for (level = 0; level <= maxlevel[*currentplayer]; level++)
        port_numrooms[level] = 0;
    if (!*currentplayer)
        bgroomsdrawn = 0;
    for (r = 1; r < bgNumRooms + 1; r++) {
        depth = roomdata[*currentplayer][r].level;
        if ((unsigned)depth < 25) {
            int index = port_numrooms[depth]++;
            port_levelrooms[depth][index] = r;
        }
        display[r - 1] = r % 10 == 9 ? ':' : '.';
    }
    dlSetBlend(OPAQUE);
    dlSetClip(window[0], window[5], window[1], window[6]);
    if (currentplayer[97])
        propGfxRoom(*currentplayer + 205, 0);
    dlSetBlend(TRANSLUCENT);
    dlSetZB(2);
    propGfxRoom(211, 1);
    dlSetZB(3);
    propGfxRoom(209, 0);
    propGfxRoom(209, 1);
    dlSetBlend(OPAQUE);
    dlSetZB(3);
    propGfxRoom(212, 0);
    dlSetBlend(TRANSLUCENT);
    dlSetZB(2);
    propGfxRoom(212, 1);
    for (level = maxlevel[*currentplayer]; level >= 0; level--) {
        count = port_numrooms[level];
        for (i = 0; i < count; i++) {
            r = port_levelrooms[level][i];
            if (roomdata[*currentplayer][r].maxx >= 0 && roomdata[*currentplayer][r].minx < 640 &&
                roomdata[*currentplayer][r].minx < roomdata[*currentplayer][r].maxx) {
                if (!*currentplayer)
                    bgroomsdrawn++;
                dlSetBlend(OPAQUE);
                dlSetZB(3);
                dlSetDitherMatrix(1);
                propGfxRoom(r, 0);
                decalGfx(r);
                dlSetBlend(TRANSLUCENT);
                dlSetZB(2);
                dlSetDitherMatrix(lvGetDitherForXLU());
                propGfxRoom(r, 1);
                bgGlassGfxRoom(r);
                display[r - 1] = '0' + r % 10;
            }
        }
    }
    decalGfxMoving();
    dlSetBlend(TRANSLUCENT);
    dlSetZB(3);
    propGfxRoom(210, 0);
    propGfxRoom(210, 1);
    dlSetZB(saved);
    display[bgNumRooms] = 0;
}

extern RoomPlayer *players;
int bgGetNeighbours(int room, int *neighbours, int max);

/**
 * Builds the visible room list of each player. Lists rooms by depth, then adds the neighbours of
 * the player room that are not already listed.
 *
 * @note Quirk: the list holds at most 212 rooms.
 */
void bgGetRoomsTick(void) {
    int depth, count, p, level, r, i, n;
    int neighbours[20];
    for (p = 0; p < lvnumplayers; p++) {
        players[p].count = 0;
        if (maxlevel[p] > 24)
            maxlevel[p] = 24;
        for (level = 0; level <= maxlevel[p]; level++)
            port_numrooms[level] = 0;
        for (r = 1; r < bgNumRooms + 1; r++) {
            depth = roomdata[p][r].level;
            if ((unsigned)depth < 25) {
                int index = port_numrooms[depth]++;
                port_levelrooms[depth][index] = r;
            }
        }
        for (level = maxlevel[p]; level >= 0; level--) {
            count = port_numrooms[level];
            for (i = 0; i < count; i++) {
                r = port_levelrooms[level][i];
                if (roomdata[p][r].maxx >= 0 && roomdata[p][r].minx < 640 &&
                    roomdata[p][r].minx < roomdata[p][r].maxx) {
                    players[p].rooms[players[p].count] = r;
                    players[p].count++;
                }
            }
        }
        if (!players[p].prop[3])
            players[p].prop[3] = players[p].fallback;
        n = bgGetNeighbours(players[p].prop[3], neighbours, 20);
        for (i = 0; i < n; i++) {
            int j, found = 0;
            for (j = 0; j < players[p].count; j++) {
                if (players[p].rooms[j] == neighbours[i]) {
                    found = 1;
                    break;
                }
            }
            if (!found && players[p].count < 212)
                players[p].rooms[players[p].count++] = neighbours[i];
        }
    }
}
/**
 * Gets the portal depth of a room for the current player.
 *
 * @param room Room number.
 * @return Depth level, or negative when not reached.
 */
int bgRoomGetLevel(int room) {
    return roomdata[*currentplayer][room].level;
}
/**
 * Collects rooms whose bounding box overlaps a box.
 *
 * @param bb Box as min x, y, z followed by max x, y, z.
 * @param rooms Output room numbers.
 * @param max Capacity of the output.
 * @return Number of rooms found.
 */
int bgRoomBBIntersection(float *bb, int *rooms, int max) {
    int count = 0;
    int done = 0;
    int i;
    for (i = 0; i < bgNumRooms && !done; i++) {
        BgRoom *r = &levelrooms[i + 1];
        if (bb[3] < r->bbmin[0] || r->bbmax[0] < bb[0] ||
            r->bbmin[1] > bb[4] || r->bbmax[1] < bb[1] ||
            r->bbmin[2] > bb[5] || r->bbmax[2] < bb[2]) {
            continue;
        }
        rooms[count++] = i + 1;
        if (count == max) {
            done = 1;
        }
    }
    return count;
}
/**
 * Collects rooms whose floor bounding box overlaps a box.
 *
 * @param bb Box as min x, y, z followed by max x, y, z.
 * @param rooms Output room numbers.
 * @param max Capacity of the output.
 * @return Number of rooms found.
 * @note Quirk: the y test compares the room maximum against the box maximum y and not the minimum.
 */
int bgFloorBBIntersection(float *bb, int *rooms, int max) {
    int count = 0;
    int done = 0;
    int i;
    for (i = 0; i < bgNumRooms && !done; i++) {
        BgRoomBB *r = &roombb[i + 1];
        if (bb[3] < r->bbmin[0] || r->bbmax[0] < bb[0] ||
            r->bbmin[1] > bb[4] || r->bbmax[1] < bb[4] ||
            r->bbmin[2] > bb[5] || r->bbmax[2] < bb[2]) {
            continue;
        }
        rooms[count++] = i + 1;
        if (count == max) {
            done = 1;
        }
    }
    return count;
}
/**
 * Collects rooms whose floor bounding box overlaps a box on the x and z axes.
 *
 * @param bb Box as min x, y, z followed by max x, y, z.
 * @param rooms Output room numbers.
 * @param max Capacity of the output.
 * @return Number of rooms found.
 * @note Quirk: y is only checked against the room minimum.
 */
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int max) {
    int count = 0;
    int done = 0;
    int i;
    for (i = 0; i < bgNumRooms && !done; i++) {
        BgRoomBB *r = &roombb[i + 1];
        if (bb[3] < r->bbmin[0] || r->bbmax[0] < bb[0] ||
            r->bbmin[1] > bb[4] || r->bbmin[2] > bb[5] || r->bbmax[2] < bb[2]) {
            continue;
        }
        rooms[count++] = i + 1;
        if (count == max) {
            done = 1;
        }
    }
    return count;
}
/**
 * Collects rooms whose wall bounding box overlaps a box.
 *
 * @param bb Box as min x, y, z followed by max x, y, z.
 * @param rooms Output room numbers.
 * @param max Capacity of the output.
 * @return Number of rooms found.
 */
int bgWallBBIntersection(float *bb, int *rooms, int max) {
    int count = 0;
    int done = 0;
    int i;
    for (i = 0; i < bgNumRooms && !done; i++) {
        BgRoomBB *r = &roombb[i + 1];
        if (bb[3] < r->wallbbmin[0] || r->wallbbmax[0] < bb[0] ||
            r->wallbbmin[1] > bb[4] || r->wallbbmax[1] < bb[1] ||
            r->wallbbmin[2] > bb[5] || r->wallbbmax[2] < bb[2]) {
            continue;
        }
        rooms[count++] = i + 1;
        if (count == max) {
            done = 1;
        }
    }
    return count;
}

extern int bgNumPortals;

/**
 * Collects the rooms on either side of portals whose bounding box overlaps a box. Each room is
 * added once.
 *
 * @param bb Box as min x, y, z followed by max x, y, z.
 * @param rooms Output room numbers.
 * @param max Capacity of the output.
 * @return Number of rooms stored.
 */
int bgPortalBBIntersection(float *bb, int *rooms, int max) {
    int i, count = 0;
    for (i = 0; i < bgNumPortals; i++) {
        BgPortalBounds *portalBounds = &((BgPortalBounds *)portaldata)[i + 1];
        int j, hasFirst, hasSecond;
        BgPortal *portal;
        int first, second;
        if (bb[3] < portalBounds->min[0] || portalBounds->max[0] < bb[0] ||
            portalBounds->min[1] > bb[4] || portalBounds->max[1] < bb[1] ||
            portalBounds->min[2] > bb[5] || portalBounds->max[2] < bb[2]) {
            continue;
        }
        portal = levelportals[i + 1];
        first = portal->r1;
        second = portal->r2;
        hasFirst = 0;
        hasSecond = 0;
        for (j = 0; j < count; j++) {
            if (rooms[j] == first) {
                hasFirst = 1;
            }
            if (rooms[j] == second) {
                hasSecond = 1;
            }
        }
        if (!hasFirst && count < max) {
            rooms[count++] = first;
        }
        if (!hasSecond && count < max) {
            rooms[count++] = second;
        }
    }
    return count;
}

/**
 * Lists the rooms joined to a room by portals, without repeats.
 *
 * @param room Room number.
 * @param neighbours Output room numbers.
 * @param max Largest number of portals to read.
 * @return Number of neighbours stored.
 */
int bgGetNeighbours(int room, int *neighbours, int max) {
    int *rp = levelrooms[room].portals;
    int n = rp[0];
    int count = 0;
    int i, j;
    if (max < n) {
        n = max;
    }
    for (i = 0; i < n; i++) {
        BgPortal *portal = levelportals[rp[i + 1]];
        int other = portal->r1;
        int found;
        if (other == room) {
            other = portal->r2;
        }
        found = 0;
        for (j = 0; j < count; j++) {
            if (neighbours[j] == other) {
                found = 1;
            }
        }
        if (!found) {
            neighbours[count++] = other;
        }
    }
    return count;
}
/**
 * Gets the floor polygon list of a room.
 *
 * @param room Room number.
 * @return Null terminated list of floors.
 */
void *bgGetFloors(int room) {
    return levelrooms[room].floors;
}

/**
 * Gets the wall list of a room.
 *
 * @param room Room number.
 * @return Null terminated list of walls.
 */
void *bgGetWalls(int room) {
    return levelrooms[room].walls;
}

/**
 * Gets the glass pane list of a room.
 *
 * @param room Room number.
 * @return Null terminated list of panes, or null.
 */
void *bgGetGlass(int room) {
    return levelrooms[room].glass;
}

/**
 * Finds a trigger volume by id.
 *
 * @param id Volume id.
 * @return The volume, or null when none matches.
 */
BgVolume *bgGetVolume(int id) {
    int i;
    for (i = 0; i < bgNumVolumes; i++) {
        if (levelvolumes[i].id == id) {
            return &levelvolumes[i];
        }
    }
    return 0;
}

extern int maxlevel[];

/**
 * Clears the portal clip rectangles and room depth data for the current player before a portal
 * walk.
 *
 * @note Quirk: the initial bottom edge is 256 on the EU version and 224 otherwise.
 */
void bgPortalCalcInit(void) {
    int i;
    for (i = 0; i < bgNumPortals; i++) {
        BgPortalClip *clip = &((BgPortalClip *)portaldata)[i] + 1;
        clip->unk2c = 0;
        clip->needsClip = 1;
        clip->left = 640;
#ifdef VERSION_EU
        clip->top = 256;
#else
        clip->top = 224;
#endif
        clip->right = -1;
        clip->bottom = -1;
    }
    for (i = 0; i < bgNumRooms; i++) {
        roomdata[*currentplayer][i + 1].level = -1;
        roomdata[*currentplayer][i + 1].maxx = -1;
        ((int *)roomstack)[i + 1] = 0;
    }
    maxlevel[*currentplayer] = -1;
}

/**
 * Disables a portal so it no longer joins rooms for visibility.
 *
 * @param portal Portal index.
 */
void bgPortalDisable(int portal) {
    levelportals[portal]->flags |= 1;
}

/**
 * Enables a portal that was disabled.
 *
 * @param portal Portal index.
 */
void bgPortalEnable(int portal) {
    levelportals[portal]->flags &= ~1;
}

/**
 * Finds the portal joining two rooms.
 *
 * @param r1 First room.
 * @param r2 Second room.
 * @return Portal index, or -1 when the rooms are not joined.
 */
int bgGetPortalFromRooms(int r1, int r2) {
    int *rp = levelrooms[r1].portals;
    int n = rp[0];
    int i;
    for (i = 0; i < n; i++) {
        int p = rp[i + 1];
        BgPortal *portal = levelportals[p];
        int other = portal->r1;
        if (other == r1) {
            other = portal->r2;
        }
        if (other == r2) {
            return p;
        }
    }
    return -1;
}
/**
 * Disables the portal between two rooms.
 *
 * @param r1 First room.
 * @param r2 Second room.
 * @note Quirk: a missing portal passes index -1 on.
 */
void bgPortalDisableFromRooms(int r1, int r2) {
    bgPortalDisable(bgGetPortalFromRooms(r1, r2));
}

/**
 * Enables the portal between two rooms.
 *
 * @param r1 First room.
 * @param r2 Second room.
 * @note Quirk: a missing portal passes index -1 on.
 */
void bgPortalEnableFromRooms(int r1, int r2) {
    bgPortalEnable(bgGetPortalFromRooms(r1, r2));
}
__asm__(".set push\n.set arch=r5900");
/**
 * Tells whether a portal faces away from a point as seen from a room.
 *
 * @param room Room the point is in.
 * @param pos Point to test.
 * @param portal Portal to test.
 * @return 1 when the point is behind the portal plane for that room, otherwise 0.
 * @note Quirk: the R5900 arch and noreorder directive keep the scheduled float compare.
 */
int bgPortalBackFaceTest(int room, const float pos[3], const BgPortal *portal) {
    float delta[3];
    float distance;

    delta[0] = pos[0] - portal->verts[0][0];
    delta[1] = pos[1] - portal->verts[0][1];
    delta[2] = pos[2] - portal->verts[0][2];
    distance = delta[0] * portal->normal[0]
        + delta[1] * portal->normal[1]
        + delta[2] * portal->normal[2];
    if (portal->r1 == room) {
        /* Retain the scheduled coprocessor comparison on R5900. */
        __asm__ volatile (".set noreorder");
        return distance > 0.0f;
    } else {
        return distance < 0.0f;
    }
}
__asm__(".set pop");

/**
 * Walks portals from a room and marks the ones the viewer faces as needing no clip.
 *
 * @param room Room to start from.
 * @note Quirk: the room stack buffer is used as a visited flag array here.
 */
void bgPortalCalcBackFace(int room) {
    int *portals = levelrooms[room].portals;
    int count = portals[0];
    int *visited = roomstack;
    int *entry;
    int remaining;
    if (visited[room]) {
        return;
    }
    visited[room] = 1;
    if (count <= 0) {
        return;
    }
    entry = portals + 1;
    remaining = count;
    do {
        int index = *entry;
        BgPortal *portal = levelportals[index];
        BgPortalBackFaceState *state = &((BgPortalBackFaceState *)portaldata)[index];
        int other = portal->r1;
        if (room == other) {
            other = portal->r2;
        }
        if (!bgPortalBackFaceTest(room, (const float *)(currentplayer + 221), portal) &&
            !(portal->flags & 1)) {
            bgPortalCalcBackFace(other);
            state->needsClip = 0;
        }
    } while (entry++, --remaining != 0);
}

extern int maxlevel[];
/**
 * Assigns the portal depth of each room reachable from a room by facing portals. Keeps the lowest
 * depth and tracks the deepest level.
 *
 * @param room Room to visit.
 * @param depth Depth of this room.
 * @note Quirk: a room already on the current path stops the walk to avoid loops.
 */
void bgPortalCalcRoomDepth(int room, int depth) {
    int *portals = levelrooms[room].portals;
    int n = portals[0];
    int i;
    for (i = 0; i < depth; i++) {
        if (((int *)roomstack)[i] == room) {
            return;
        }
    }
    ((int *)roomstack)[depth] = room;
    if (roomdata[*currentplayer][room].level != 0 && roomdata[*currentplayer][room].level < depth) {
        roomdata[*currentplayer][room].level = depth;
        if (maxlevel[*currentplayer] < depth) {
            maxlevel[*currentplayer] = depth;
        }
        for (i = 0; i < n; i++) {
            BgPortal *portal = levelportals[portals[i + 1]];
            BgPortalClip *clip = &((BgPortalClip *)portaldata)[portals[i + 1]];
            if (clip->needsClip == 0 &&
                !bgPortalBackFaceTest(room, (const float *)(currentplayer + 221), portal)) {
                bgPortalCalcRoomDepth(portal->r1 == room ? portal->r2 : portal->r1, depth + 1);
            }
        }
    }
}
/**
 * Computes the screen clip rectangle of a room as the union of the rectangles of the nearer
 * portals. Discards portals that lead to equal or deeper rooms when no nearer portal is visible.
 *
 * @param room Room number.
 * @note Quirk: the room the viewer is in uses the whole window.
 */
void bgRoomCalcClip(int room) {
    int min[4], max[4];
    int *list = levelrooms[room].portals;
    int count = list[0];
    int i;
    if (!roomdata[*currentplayer][room].level) {
        min[0] = window[0];
        min[1] = window[5];
        max[0] = window[1];
        max[1] = window[6];
    } else {
        min[1] = min[0] = 10000;
        max[1] = max[0] = -1;
        for (i = 0; i < count; i++) {
            BgPortal *portal = levelportals[list[i + 1]];
            BgPortalClip *clip = &((BgPortalClip *)portaldata)[list[i + 1]];
            if (!clip->unk2c) {
                int other = portal->r1 == room ? portal->r2 : portal->r1;
                if (roomdata[*currentplayer][other].level < roomdata[*currentplayer][room].level) {
                    if (clip->left < min[0])
                        min[0] = clip->left;
                    if (clip->top < min[1])
                        min[1] = clip->top;
                    if (clip->right > max[0])
                        max[0] = clip->right;
                    if (clip->bottom > max[1])
                        max[1] = clip->bottom;
                }
            }
        }
        if (max[0] < 0) {
            for (i = 0; i < count; i++) {
                BgPortal *portal = levelportals[list[i + 1]];
                BgPortalClip *clip = &((BgPortalClip *)portaldata)[list[i + 1]];
                if (!clip->unk2c) {
                    int other = portal->r1 == room ? portal->r2 : portal->r1;
                    if (roomdata[*currentplayer][other].level >=
                        roomdata[*currentplayer][room].level)
                        clip->unk2c = 1;
                }
            }
        }
    }
    roomdata[*currentplayer][room].minx = min[0];
    roomdata[*currentplayer][room].unk8 = min[1];
    roomdata[*currentplayer][room].maxx = max[0];
    roomdata[*currentplayer][room].unk10 = max[1];
}
typedef struct {
    float x;
    float y;
    float z;
    float w;
    int code;
} BgClipVertex;

extern float leftfrac;
extern float rightfrac;
extern float topfrac;
extern float bottomfrac;
unsigned long long fptodp(float value);
int dpcmp(unsigned long long lhs, unsigned long long rhs);

/**
 * Computes the clip outcode of a vertex against the view frustum sides.
 *
 * @param v Vertex whose code is set. Bits 1 and 2 are top and bottom, 4 and 8 are left and right,
 *     16 is behind the eye.
 * @note Quirk: the w sign test uses double compare helpers.
 */
void bgPortalCalcOutCode(BgClipVertex *v) {
    v->code = 0;
    if (dpcmp(fptodp(v->w), 0) < 0) {
        v->code |= 16;
    }
    if (v->x < v->w * leftfrac) {
        v->code |= 4;
    }
    if (v->x > v->w * rightfrac) {
        v->code |= 8;
    }
    if (-v->y < v->w * topfrac) {
        v->code |= 1;
    }
    if (-v->y > v->w * bottomfrac) {
        v->code |= 2;
    }
}

typedef struct {
    BgClipVertex *vertices[20];
    int count;
} BgClipPolygon;

extern BgClipVertex *tpd;
extern int freepointindex;

/**
 * Clips a polygon against one frustum plane and writes the result. New crossing points are taken
 * from the scratch vertex pool.
 *
 * @param input Source polygon.
 * @param output Result polygon.
 * @param axisScale Scale for the chosen axis term.
 * @param wScale Scale for the w term.
 * @param axis Vertex float index to use, 0 for x, 1 for y, 3 for w.
 * @param mask Outcode bit tested for this plane.
 */
void bgPortalPlaneClip(const BgClipPolygon *input, BgClipPolygon *output,
                       float axisScale, float wScale, int axis, int mask) {
    int i;

    if (input->count > 0) {
        output->count = 0;
        i = 0;
        if (i < input->count) {
            unsigned int axisOffset = axis * sizeof(float);
            do {
                BgClipVertex *first = input->vertices[i];
                BgClipVertex *second = input->vertices[i + 1];

                if ((first->code & mask) != (second->code & mask)) {
                    float firstSide = axisScale * *(float *)((unsigned int)first + axisOffset) + first->w * wScale;
                    float secondSide = axisScale * *(float *)((unsigned int)second + axisOffset) + second->w * wScale;
                    BgClipVertex *crossing = &tpd[freepointindex++];
                    float part;

                    output->vertices[output->count++] = crossing;
                    part = firstSide / (firstSide - secondSide);
                    crossing->x = first->x + part * (second->x - first->x);
                    crossing->y = first->y + part * (second->y - first->y);
                    crossing->z = first->z + part * (second->z - first->z);
                    crossing->w = first->w + part * (second->w - first->w);
                    bgPortalCalcOutCode(crossing);
                }
                if (!(second->code & mask)) {
                    output->vertices[output->count++] = second;
                }
            } while (++i < input->count);
        }
        output->vertices[output->count] = output->vertices[0];
    }
}

void matrixVec3Mul4(BgPortalMatrix matrix, float *v, BgClipVertex *dest);

/**
 * Projects the portals of a room to the screen and clips them. Stores the visible screen rectangle
 * of each portal that leads to a shallower room.
 *
 * @param room Room number.
 * @param matrix View and projection matrix.
 * @return Number of portals that stay visible.
 * @note Quirk: the clip vertex pool lives in the scratchpad.
 */
int bgPortalCalcPos(int room, BgPortalMatrix matrix) {
    int min[2], max[2];
    BgClipPolygon input, output;
    int screen[20][2];
    int *list = levelrooms[room].portals;
    int count = list[0];
    int visible = 0;
    int i, j;

    if (roomdata[*currentplayer][room].maxx < 0)
        return 0;
    min[0] = roomdata[*currentplayer][room].minx - 1;
    leftfrac = ((float)min[0] - window[2]) / window[4];
    min[1] = roomdata[*currentplayer][room].unk8 - 1;
    topfrac = ((float)min[1] - window[7]) / window[9];
    max[0] = roomdata[*currentplayer][room].maxx + 1;
    rightfrac = ((float)max[0] - window[2]) / window[4];
    max[1] = roomdata[*currentplayer][room].unk10 + 1;
    bottomfrac = ((float)max[1] - window[7]) / window[9];

    for (i = 0; i < count; i++) {
        int index = list[i + 1];
        BgPortal *p = levelportals[index];
        BgPortalClip *clip = &((BgPortalClip *)portaldata)[index];
        int other = p->r1 == room ? p->r2 : p->r1;
        int mask;
        register int test __asm__("$2");
        register int index2 __asm__("$5");
        register int player __asm__("$2");
        RoomData **table;
        register RoomData *records __asm__("$4");
        register BgClipVertex *scratch __asm__("$3");
        register int n __asm__("$5");
        register int lo __asm__("$3");
        register int hi __asm__("$4");
        player = *currentplayer;

        index2 = other * sizeof(RoomData);
        table = roomdata;

        scratch = (BgClipVertex *)EE_SCRATCHPAD;

        tpd = scratch;
        records = table[player];
        freepointindex = 20;
        if (((RoomData *)(index2 + (int)records))->level < records[room].level)
            continue;
        test = p->numverts;
        lo = 10000;
        hi = -1;
        clip->left = lo;
        clip->right = hi;
        mask = -1;
        n = p->numverts;
        clip->top = lo;
        clip->bottom = hi;
        for (j = 0; j < p->numverts; j++) {
            BgClipVertex *v = &tpd[j];
            v->code = 0;
            matrixVec3Mul4(matrix, p->verts[j], v);
            bgPortalCalcOutCode(v);
            input.vertices[j] = v;
            mask &= v->code;
        }
        input.count = p->numverts;
        input.vertices[input.count] = input.vertices[0];
        if (mask) {
            clip->unk2c = 1;
            continue;
        }
        bgPortalPlaneClip(&input, &output, -1.0f, 0.0f, 3, 16);
        bgPortalPlaneClip(&output, &input, -1.0f, leftfrac, 0, 4);
        bgPortalPlaneClip(&input, &output, -1.0f, rightfrac, 0, 8);
        bgPortalPlaneClip(&output, &input, 1.0f, topfrac, 1, 1);
        bgPortalPlaneClip(&input, &output, 1.0f, bottomfrac, 1, 2);
        if (!output.count) {
            clip->unk2c = 1;
            continue;
        }
        for (j = 0; j < output.count; j++) {
            BgClipVertex *v = output.vertices[j];
            screen[j][0] = window[2] + window[4] * (v->x / v->w);
            screen[j][1] = window[7] - window[9] * (v->y / v->w);
            if (screen[j][0] < clip->left)
                clip->left = screen[j][0];
            if (screen[j][1] < clip->top)
                clip->top = screen[j][1];
            if (screen[j][0] > clip->right)
                clip->right = screen[j][0];
            if (screen[j][1] > clip->bottom)
                clip->bottom = screen[j][1];
        }
        if (clip->right < 0)
            continue;
        if (clip->right < min[0] || clip->bottom < min[1] || clip->left > max[0] || clip->top > max[1]) {
            clip->unk2c = 1;
            continue;
        }
        if (clip->left < min[0])
            clip->left = min[0];
        if (clip->top < min[1])
            clip->top = min[1];
        if (clip->right > max[0])
            clip->right = max[0];
        if (clip->bottom > max[1])
            clip->bottom = max[1];
        visible++;
    }
    return visible;
}

void sceVu0MulMatrix(BgPortalMatrix out, const BgPortalMatrix first, const BgPortalMatrix second);
void bgPortalCalcRoomDepth(int room, int depth);

/**
 * Runs the per frame portal visibility walk for the current player. Computes depths and clip
 * rectangles room by room.
 */
void bgPortalTick(void) {
    BgPortalMatrix matrix;
    BgPortalView *view = (BgPortalView *)currentplayer;
    int startRoom = view->viewRoom;
    int clear;
    int depth;

    if (startRoom == 0) {
        startRoom = view->fallbackRoom;
    }
    sceVu0MulMatrix(matrix, *view->viewMatrix, *view->projectionMatrix);
    bgPortalCalcInit();
    bgPortalCalcBackFace(startRoom);
    for (clear = 0; clear < bgNumRooms; clear++) {
        ((int *)roomstack)[clear + 1] = 0;
    }
    bgPortalCalcRoomDepth(startRoom, 0);

    for (depth = 0; depth <= maxlevel[*currentplayer]; depth++) {
        int room;
        for (room = 1; room < bgNumRooms + 1; room++) {
            if (roomdata[*currentplayer][room].level == depth) {
                bgRoomCalcClip(room);
                bgPortalCalcPos(room, matrix);
            }
        }
    }
}

/**
 * Empty. The portal debug drawing was removed.
 */
void bgPortalGfx(void) {
}

/**
 * Empty. The portal debug drawing was removed.
 */
void bgPortalGfxRoom(void) {
}

/**
 * Empty. The portal rectangle debug drawing was removed.
 */
void bgPortalRectGfx(void) {
}

/**
 * Empty. The portal rectangle debug drawing was removed.
 */
void bgPortalRectGfxRoom(void) {
}

/**
 * Empty. The volume debug drawing was removed.
 */
void bgVolumeGfx(void) {
}

/**
 * Empty. The floor debug drawing was removed.
 */
void bgFloorGfx(void) {
}

/**
 * Empty. The floor debug drawing was removed.
 */
void bgFloorGfxRoom(void) {
}

/**
 * Empty. The wall debug drawing was removed.
 */
void bgWallGfx(void) {
}

/**
 * Empty. The wall debug drawing was removed.
 */
void bgWallGfxRoom(void) {
}

typedef unsigned int GWord;
typedef struct {
    float position[3], st[3], colour[4];
} GlassVertex;
typedef struct {
    float hp;
    int texture, material, pad;
    GlassVertex v[4];
} GlassPanel;
typedef struct {
    unsigned short qwc;
    unsigned char pad, id;
    void *next;
    int reserved[2];
} GlassTag;
typedef struct {
    void *entries;
    GlassTexture *texs;
} GlassTextureBuffer;
extern GlassTextureBuffer *thistexbuf;
extern GlassTag *gfxtag;
extern GWord startucode[6][8], ucode_loadrgba[6], ucode_loadxyzw[6], ucode_loadst[6];
extern GWord vif_load_mmtx[4], vif_entry_loadm[4];
__asm__(".set vif_load_mmtx, tilerotang - 32\n.set vif_entry_loadm, tilerotang - 16");
void *memdbAlloc(int);
unsigned int fptoui(float);
/**
 * Queues the glass panes of a room for drawing. Builds vertex colours that fade out as a pane
 * breaks and adds the vector unit packets.
 *
 * @param room Room number.
 * @note Quirk: panes below minus 2 hit points are skipped. The 1.1 version builds per vertex
 *     colours and the other versions use one white colour.
 */
void bgGlassGfxRoom(int room) {
    int colours[4];
    int i = 0;
    /* The two pane materials select VU programs 0 and 2. */
    int material;
    void *matrix = memdbAlloc(64);
    GlassPanel **list;
    sceVu0CopyMatrix(matrix, (void *)currentplayer[441]);
    list = bgGetGlass(room);
    for (; list[i]; i++) {
        GlassPanel *pane = list[i];
        if (pane->hp >= -2.0f) {
            GWord *p = memdbAlloc(144);
            int tex;
            void *packet;
            if (pane->material) {
                if (pane->material == 1)
                    material = 2;
            } else
                material = 0;
#ifdef VERSION_US_1_1
            if (pane->hp >= 0.0f) {
                colours[0] = ((int)(pane->v[0].colour[0] * 127.0f) << 0) +
                             ((int)(pane->v[0].colour[1] * 127.0f) << 8) +
                             ((int)(pane->v[0].colour[2] * 127.0f) << 16) +
                             ((int)(pane->v[0].colour[3] * 127.0f) << 24);
                colours[1] = ((int)(pane->v[1].colour[0] * 127.0f) << 0) +
                             ((int)(pane->v[1].colour[1] * 127.0f) << 8) +
                             ((int)(pane->v[1].colour[2] * 127.0f) << 16) +
                             ((int)(pane->v[1].colour[3] * 127.0f) << 24);
                colours[2] = ((int)(pane->v[2].colour[0] * 127.0f) << 0) +
                             ((int)(pane->v[2].colour[1] * 127.0f) << 8) +
                             ((int)(pane->v[2].colour[2] * 127.0f) << 16) +
                             ((int)(pane->v[2].colour[3] * 127.0f) << 24);
                colours[3] = ((int)(pane->v[3].colour[0] * 127.0f) << 0) +
                             ((int)(pane->v[3].colour[1] * 127.0f) << 8) +
                             ((int)(pane->v[3].colour[2] * 127.0f) << 16) +
                             ((int)(pane->v[3].colour[3] * 127.0f) << 24);

            } else {
                float alpha = (pane->hp + 2.0f) * 0.5f * 127.0f;
                colours[0] = ((int)(pane->v[0].colour[0] * 127.0f) << 0) +
                             ((int)(pane->v[0].colour[1] * 127.0f) << 8) +
                             ((int)(pane->v[0].colour[2] * 127.0f) << 16) +
                             ((int)(pane->v[0].colour[3] * alpha) << 24);
                colours[1] = ((int)(pane->v[1].colour[0] * 127.0f) << 0) +
                             ((int)(pane->v[1].colour[1] * 127.0f) << 8) +
                             ((int)(pane->v[1].colour[2] * 127.0f) << 16) +
                             ((int)(pane->v[1].colour[3] * alpha) << 24);
                colours[2] = ((int)(pane->v[2].colour[0] * 127.0f) << 0) +
                             ((int)(pane->v[2].colour[1] * 127.0f) << 8) +
                             ((int)(pane->v[2].colour[2] * 127.0f) << 16) +
                             ((int)(pane->v[2].colour[3] * alpha) << 24);
                colours[3] = ((int)(pane->v[3].colour[0] * 127.0f) << 0) +
                             ((int)(pane->v[3].colour[1] * 127.0f) << 8) +
                             ((int)(pane->v[3].colour[2] * 127.0f) << 16) +
                             ((int)(pane->v[3].colour[3] * alpha) << 24);
            }
#else
            if (pane->hp >= 0.0f)
                colours[3] = colours[2] = colours[1] = colours[0] = 0x7f7f7f7f;
            else
                colours[3] = colours[2] = colours[1] = colours[0] =
                    (fptoui((pane->hp + 2.0f) * 0.5f * 127.0f) << 24) | 0x7f7f7f;
#endif
            gfxtag->id = 48;
            gfxtag->next = vif_load_mmtx;
            gfxtag->qwc = 1;
            gfxtag++;
            gfxtag->id = 48;
            gfxtag->next = matrix;
            gfxtag->qwc = 4;
            gfxtag++;
            gfxtag->id = 48;
            gfxtag->next = vif_entry_loadm;
            gfxtag->qwc = 1;
            gfxtag++;
            gfxtag->id = 48;
            *p = 0x6c018000;
            gfxtag->next = p;
            p++;
            gfxtag->qwc = 9;
            gfxtag++;
            *p++ = 0x8004;
            *p++ = 0x302e4000;
            *p++ = 1042;
            *p++ = 0;
            *p++ = 0x68048000 | ucode_loadxyzw[material];
            *(float *)p++ = pane->v[1].position[0];
            *(float *)p++ = pane->v[1].position[1];
            *(float *)p++ = pane->v[1].position[2];
            *(float *)p++ = pane->v[0].position[0];
            *(float *)p++ = pane->v[0].position[1];
            *(float *)p++ = pane->v[0].position[2];
            *(float *)p++ = pane->v[2].position[0];
            *(float *)p++ = pane->v[2].position[1];
            *(float *)p++ = pane->v[2].position[2];
            *(float *)p++ = pane->v[3].position[0];
            *(float *)p++ = pane->v[3].position[1];
            *(float *)p++ = pane->v[3].position[2];
            *p++ = 0x68048000 | ucode_loadst[material];
            *(float *)p++ = pane->v[1].st[0];
            *(float *)p++ = pane->v[1].st[1];
            *(float *)p++ = pane->v[1].st[2];
            *(float *)p++ = pane->v[0].st[0];
            *(float *)p++ = pane->v[0].st[1];
            *(float *)p++ = pane->v[0].st[2];
            *(float *)p++ = pane->v[2].st[0];
            *(float *)p++ = pane->v[2].st[1];
            *(float *)p++ = pane->v[2].st[2];
            *(float *)p++ = pane->v[3].st[0];
            *(float *)p++ = pane->v[3].st[1];
            *(float *)p++ = pane->v[3].st[2];
            *p++ = 0x6e048000 | ucode_loadrgba[material];
            *p++ = colours[0];
            *p++ = colours[1];
            *p++ = colours[2];
            *p++ = colours[3];
            tex = ((int(*)[4])leveltextures)[pane->texture][0];
            if (tex < 0)
                tex = 0;
            packet = thistexbuf->texs[tex].packet;
            gfxtag->id = 48;
            gfxtag->next = packet;
            gfxtag->qwc = 8;
            gfxtag++;
            gfxtag->id = 48;
            gfxtag->next = startucode[material];
            gfxtag->qwc = 1;
            gfxtag++;
        }
    }
}

int bgPortalBackFaceTest(int room, const float pos[3], const BgPortal *portal);
/**
 * Finds which room a moving point passes into through a portal.
 *
 * @param from Start point.
 * @param dir Movement vector.
 * @param room Room the point starts in.
 * @param fromroom Room just left, ignored as a target.
 * @param allowfar Nonzero lets the crossing be beyond the end of the vector.
 * @return The room entered, or room when no portal is crossed.
 */
int bgPortalCrossed(float *from, float *dir, int room, int fromroom, int allowfar) {
    float last[3];
    float hit[3];
    float e[3];
    float w[3];
    float c[3];
    int *portals = levelrooms[room].portals;
    int n;
    int i;
    if (dir[0] == 0.0f && dir[1] == 0.0f && dir[2] == 0.0f) {
        return room;
    }
    n = portals[0];
    for (i = 0; i < n; i++) {
        BgPortal *p = levelportals[portals[i + 1]];
        int other = p->r1;
        float denom;
        float d;
        float t;
        int outside;
        int j;
        float *prev;
        float *nrm;
        if (other == room) {
            other = p->r2;
        }
        if (other == fromroom) {
            continue;
        }
        if (bgPortalBackFaceTest(room, from, p)) {
            continue;
        }
        nrm = p->normal;
        d = nrm[0] * p->verts[0][0] + nrm[1] * p->verts[0][1] + nrm[2] * p->verts[0][2];
        denom = nrm[0] * dir[0] + nrm[1] * dir[1] + nrm[2] * dir[2];
        if (denom == 0.0f) {
            continue;
        }
        t = (d - (nrm[0] * from[0] + nrm[1] * from[1] + nrm[2] * from[2])) / denom;
        if (t <= 0.0f) {
            continue;
        }
        if (t > 1.0f && !allowfar) {
            continue;
        }
        hit[0] = from[0] + t * dir[0];
        hit[1] = from[1] + t * dir[1];
        hit[2] = from[2] + t * dir[2];
        outside = 0;
        prev = p->verts[p->numverts - 1];
        for (j = 0; j < p->numverts && !outside; j++) {
            float *cur = p->verts[j];
            e[0] = cur[0] - prev[0];
            e[1] = cur[1] - prev[1];
            e[2] = cur[2] - prev[2];
            w[0] = cur[0] - hit[0];
            w[1] = cur[1] - hit[1];
            w[2] = cur[2] - hit[2];
            c[0] = e[1] * w[2] - e[2] * w[1];
            c[1] = e[2] * w[0] - e[0] * w[2];
            c[2] = e[0] * w[1] - e[1] * w[0];
            if (j > 0 && last[0] * c[0] + last[1] * c[1] + last[2] * c[2] < 0.0f) {
                outside = 1;
            }
            last[0] = c[0];
            last[1] = c[1];
            last[2] = c[2];
            prev = cur;
        }
        if (!outside) {
            return other;
        }
    }
    return room;
}
typedef struct {
    float x, y, z;
} BgLineVector;
extern const float bgLineLimit[];
__asm__(".set bgLineLimit, bgSdataFltMax");
extern const BgLineVector bgLineUp[];
__asm__(".pushsection .rodata\n.set bgLineUp, . - 16\n.popsection");
int propLineTestRoom(int, const float *, const float *, int, float *, float *, int, void *);
void bgGlassLineTestRoom(int, const float *, const float *, int *);
float sqrtf(float x);
/**
 * Traces a line through the rooms and finds the nearest hit on props or world. Follows portals
 * room to room and records glass panes along the way.
 *
 * @param start Starting room.
 * @param origin Line start.
 * @param delta Line vector.
 * @param mode Zero for a segment, nonzero for a long ray.
 * @param hit Output hit position, or null.
 * @param normal Output unit surface normal, or null.
 * @param last Output final room, or null.
 * @param mask Prop filter mask.
 * @param ignore Prop to ignore.
 * @param panes Output count of glass panes hit, or null.
 * @return The object hit, or 0 for none.
 * @note Quirk: glass hits are stored in the shared glass hit list, at most 5.
 */
int bgLineTest(int start, const float origin[3], const float delta[3], int mode, float *hit,
               float *normal, int *last, int mask, void *ignore, int *panes) {
    int room;
    int type = mode;
    int result = 0;
    float pos[3] = {0, 0, 0};
    BgLineVector norm = *bgLineUp;
    float pt[3], n[3], diff[3];
    int count;
    int previous = 0;
    float limit = *bgLineLimit, best;
    room = start;
    count = 0;
    glasshitreverse = 0;
    if (!type)
        limit = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    best = limit;
    if (room) {
        do {
            int next;
            int obj = propLineTestRoom(room, origin, delta, type, pt, n, mask, ignore);
            if (obj) {
                float dist;
                diff[0] = pt[0] - origin[0];
                diff[1] = pt[1] - origin[1];
                diff[2] = pt[2] - origin[2];
                dist = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
                if (dist < best && dist < limit) {
                    best = dist;
                    result = obj;
                    pos[0] = pt[0];
                    pos[1] = pt[1];
                    pos[2] = pt[2];
                    norm.x = n[0];
                    norm.y = n[1];
                    norm.z = n[2];
                }
            }
            bgGlassLineTestRoom(room, origin, delta, &count);
            if (best == limit)
                next = bgPortalCrossed((float *)origin, (float *)delta, room, previous, type);
            else
                next = room;
            previous = room;
            room = next;
        } while (room != previous);
    }
    if (panes)
        *panes = count;
    if (last)
        *last = room;
    if (best < limit) {
        if (hit) {
            hit[0] = pos[0];
            hit[1] = pos[1];
            hit[2] = pos[2];
        }
        if (normal) {
            float scale = 1.0f / sqrtf(norm.x * norm.x + norm.y * norm.y + norm.z * norm.z);
            normal[0] = norm.x * scale;
            normal[1] = norm.y * scale;
            normal[2] = norm.z * scale;
        }
        return result;
    }
    return 0;
}

/**
 * Tests a line against a four corner glass pane. Finds where the line meets the pane plane and
 * checks the point is inside the quad.
 *
 * @param origin Line start.
 * @param delta Line vector.
 * @param lengthSquared Largest squared distance allowed from the start.
 * @param a First corner.
 * @param b Second corner.
 * @param c Third corner.
 * @param d Fourth corner.
 * @param hit Output hit point, or null.
 * @param normal Output unit normal, or null.
 * @return 1 on a hit, otherwise 0.
 */
int bgHittestDistGlass(const float origin[3], const float delta[3], float lengthSquared,
                       const float a[3], const float b[3], const float c[3], const float d[3],
                       float hit[3], float normal[3]) {
    float u[3], v[3], p[3], first[3], side[3], n[3];
    float denom, plane, t;
    u[0] = b[0] - a[0];
    u[1] = b[1] - a[1];
    u[2] = b[2] - a[2];
    v[0] = c[0] - a[0];
    v[1] = c[1] - a[1];
    v[2] = c[2] - a[2];
    n[0] = u[1] * v[2] - u[2] * v[1];
    n[1] = u[2] * v[0] - u[0] * v[2];
    n[2] = u[0] * v[1] - u[1] * v[0];
    denom = n[0] * delta[0] + n[1] * delta[1] + n[2] * delta[2];
    plane = n[0] * a[0] + n[1] * a[1] + n[2] * a[2];
    if (denom == 0.0f)
        return 0;
    t = (plane - (n[0] * origin[0] + n[1] * origin[1] + n[2] * origin[2])) / denom;
    if (t < 0.0f)
        return 0;
    p[0] = origin[0] + t * delta[0];
    p[1] = origin[1] + t * delta[1];
    p[2] = origin[2] + t * delta[2];
    v[0] = b[0] - p[0];
    v[1] = b[1] - p[1];
    v[2] = b[2] - p[2];
    first[0] = u[1] * v[2] - u[2] * v[1];
    first[1] = u[2] * v[0] - u[0] * v[2];
    first[2] = u[0] * v[1] - u[1] * v[0];
    u[0] = c[0] - b[0];
    u[1] = c[1] - b[1];
    u[2] = c[2] - b[2];
    v[0] = c[0] - p[0];
    v[1] = c[1] - p[1];
    v[2] = c[2] - p[2];
    side[0] = u[1] * v[2] - u[2] * v[1];
    side[1] = u[2] * v[0] - u[0] * v[2];
    side[2] = u[0] * v[1] - u[1] * v[0];
    if (first[0] * side[0] + first[1] * side[1] + first[2] * side[2] < 0.0f)
        return 0;
    u[0] = d[0] - c[0];
    u[1] = d[1] - c[1];
    u[2] = d[2] - c[2];
    v[0] = d[0] - p[0];
    v[1] = d[1] - p[1];
    v[2] = d[2] - p[2];
    side[0] = u[1] * v[2] - u[2] * v[1];
    side[1] = u[2] * v[0] - u[0] * v[2];
    side[2] = u[0] * v[1] - u[1] * v[0];
    if (first[0] * side[0] + first[1] * side[1] + first[2] * side[2] < 0.0f)
        return 0;
    u[0] = a[0] - d[0];
    u[1] = a[1] - d[1];
    u[2] = a[2] - d[2];
    v[0] = a[0] - p[0];
    v[1] = a[1] - p[1];
    v[2] = a[2] - p[2];
    side[0] = u[1] * v[2] - u[2] * v[1];
    side[1] = u[2] * v[0] - u[0] * v[2];
    side[2] = u[0] * v[1] - u[1] * v[0];
    if (first[0] * side[0] + first[1] * side[1] + first[2] * side[2] < 0.0f)
        return 0;
    u[0] = p[0] - origin[0];
    u[1] = p[1] - origin[1];
    u[2] = p[2] - origin[2];
    if (u[0] * u[0] + u[1] * u[1] + u[2] * u[2] >= lengthSquared)
        return 0;
    if (hit) {
        hit[0] = p[0];
        hit[1] = p[1];
        hit[2] = p[2];
    }
    if (normal) {
        float scale;
        normal[0] = n[0];
        normal[1] = n[1];
        normal[2] = n[2];
        scale = 1.0f / sqrtf(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
        normal[0] = normal[0] * scale;
        normal[1] = normal[1] * scale;
        normal[2] = normal[2] * scale;
    }
    return 1;
}

unsigned int newrnd(void);
int soundStart(int sound, float *position);
void particleNewGlass(int mode, unsigned int flags, int texture, int material,
                      const BgSmashVertex *first, const BgSmashVertex *second,
                      const BgSmashVertex *third, const BgSmashVertex *fourth,
                      const float uv[2], const float direction[3], const float tint[3],
                      const float normal[3], float intensity);

/**
 * Breaks a glass pane. Works out the hit position on the pane, spawns shard particles, marks the
 * pane as broken and plays one of four break sounds.
 *
 * @param pane Pane to break.
 * @param position Hit position.
 * @param normal Surface normal.
 * @param direction Direction of the hit.
 * @param tint Shard colour.
 * @param intensity Strength of the shard burst.
 * @note Quirk: broken panes get hit points of minus 60, which count up to zero in bgTick.
 */
void bgSmashGlass(BgSmashPane *pane, const float position[3], const float normal[3],
                  const float direction[3], const float tint[3], float intensity) {
    int sound = newrnd() & 3;
    BgSmashVertex *corner = &pane->vertices[0];
    float edgeA[3];
    float edgeB[3];
    float offset[3];
    float uv[2];

    edgeA[0] = pane->vertices[0].position[0] - pane->vertices[1].position[0];
    edgeA[1] = pane->vertices[0].position[1] - pane->vertices[1].position[1];
    edgeA[2] = pane->vertices[0].position[2] - pane->vertices[1].position[2];
    edgeB[0] = pane->vertices[2].position[0] - pane->vertices[1].position[0];
    edgeB[1] = pane->vertices[2].position[1] - pane->vertices[1].position[1];
    edgeB[2] = pane->vertices[2].position[2] - pane->vertices[1].position[2];
    offset[0] = position[0] - pane->vertices[1].position[0];
    offset[1] = position[1] - pane->vertices[1].position[1];
    offset[2] = position[2] - pane->vertices[1].position[2];
    uv[0] = (edgeA[0] * offset[0] + edgeA[1] * offset[1] + edgeA[2] * offset[2]) /
            (edgeA[0] * edgeA[0] + edgeA[1] * edgeA[1] + edgeA[2] * edgeA[2]);
    uv[1] = (edgeB[0] * offset[0] + edgeB[1] * offset[1] + edgeB[2] * offset[2]) /
            (edgeB[0] * edgeB[0] + edgeB[1] * edgeB[1] + edgeB[2] * edgeB[2]);
    particleNewGlass(0, pane->flags, ((int (*)[4])leveltextures)[pane->texture][0], pane->material,
                     &pane->vertices[1], corner, &pane->vertices[2], &pane->vertices[3],
                     uv, direction, tint, normal, intensity);
    pane->hp = -60.0f;
    switch (sound) {
    case 0:
        soundStart(201, corner->position);
        break;
    case 1:
        soundStart(202, corner->position);
        break;
    case 2:
        soundStart(203, corner->position);
        break;
    case 3:
        soundStart(204, corner->position);
        break;
    }
}

void StatsAdd(int stat, int chr, float amount);

/**
 * Tests a swing of a melee weapon against the glass of a room. Breaks any pane the segment
 * reaches, unless a wall blocks the way.
 *
 * @param room Room number.
 * @param prop Prop doing the swipe.
 * @param origin Start of the swipe.
 * @param middle Middle point, unused.
 * @param end End of the swipe.
 * @note Quirk: the prop is hidden from the line test by clearing flag 0x20 for a moment.
 */
void bgGlassSwipeTestRoom(int room, BgSwipeProp *prop, const float origin[3],
                         const float middle[3], const float end[3]) {
    BgGlass **panes = levelrooms[room].glass;
    float delta[3];
    float lengthSquared;
    int i;

    if (!panes) {
        return;
    }
    delta[0] = end[0] - origin[0];
    delta[1] = end[1] - origin[1];
    delta[2] = end[2] - origin[2];
    lengthSquared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    for (i = 0; panes[i]; i++) {
        BgSmashPane *pane = (BgSmashPane *)panes[i];
        float hit[3];
        float normal[3];
        if (pane->hp >= 0.0f &&
            (*bgHittestDistGlass)(origin, delta, lengthSquared, pane->vertices[0].position, pane->vertices[1].position,
                                  pane->vertices[2].position, pane->vertices[3].position, hit, normal)) {
            float approach[3];
            approach[0] = hit[0] - origin[0];
            approach[1] = hit[1] - origin[1];
            approach[2] = hit[2] - origin[2];
            prop->flags &= ~0x20;
            if (!(*bgLineTest)(prop->room, origin, approach, 0, 0, 0, 0, 0, 0, 0)) {
                float tint[3] = {1.0f, 1.0f, 1.0f};
                if (prop->type == 8) {
                    StatsAdd(32, prop->character[0], 1.0f);
                }
                bgSmashGlass(pane, hit, normal, delta, tint, 0.25f);
            }
            prop->flags |= 0x20;
        }
    }
}

extern BgMoveChrInfo *chrinfo;
extern float updateframesf;
void chrSetLastHitPart(int part);
void propDamage(void *p, float damage, void *source, const float *pos, int hitPart, int a5, int a6, int a7,
                int a8);

/**
 * Breaks glass panes a moving character runs into. Adds a smash, a stats count and damage to the
 * character.
 *
 * @param chrnum Character number.
 * @param room Room number.
 * @param pos Start position.
 * @param dest End position.
 * @param height Height above pos to test at.
 * @param radius Body radius.
 * @note Quirk: the squared reach is widened by the radius minus 0.03.
 */
void bgGlassMoveTestRoom(int chrnum, int room, const float pos[3], const float dest[3], float height,
                         float radius) {
    BgGlass **panes = levelrooms[room].glass;
    float delta[3];
    float origin[3];
    float lengthSquared;
    int i;

    if (!panes) {
        return;
    }
    delta[0] = dest[0] - pos[0];
    delta[1] = dest[1] - pos[1];
    delta[2] = dest[2] - pos[2];
    origin[0] = pos[0];
    origin[1] = pos[1] + height;
    origin[2] = pos[2];
    lengthSquared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] +
                    (radius - 0.03f) * (radius - 0.03f);
    for (i = 0; panes[i]; i++) {
        BgSmashPane *pane = (BgSmashPane *)panes[i];
        float hit[3];
        float normal[3];
        if (pane->hp >= 0.0f &&
            bgHittestDistGlass(origin, delta, lengthSquared, pane->vertices[0].position, pane->vertices[1].position,
                               pane->vertices[2].position, pane->vertices[3].position, hit, normal)) {
            float tint[3] = {1.0f, 1.0f, 1.0f};
            float speed = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]) / updateframesf;
            int n = chrinfo[chrnum].prop->chr->parts[0];
            int j;
            StatsAdd(32, chrnum, 1.0f);
            bgSmashGlass(pane, hit, normal, delta, tint, speed * 10.0f);
            for (j = 0; j < n; j++) {
                if (chrinfo[chrnum].prop->chr->damage->hit[j] == 0) {
                    chrSetLastHitPart(j);
                    break;
                }
            }
            propDamage(chrinfo[chrnum].prop, speed + 0.1f, 0, hit, -1, 0, 0, 0, 0);
        }
    }
}
typedef struct {
    float position[3];
    float delta[3];
    float normal[3];
    int room;
    int index;
} BgGlassHit;

extern BgGlassHit glasshits[];
extern int glasshitreverse;

/**
 * Records the glass panes of a room that a line crosses. Stores the hits in the shared hit list
 * and flags reversed hits.
 *
 * @param room Room number.
 * @param origin Line start.
 * @param delta Line vector.
 * @param count In and out count of stored hits.
 * @note Quirk: the list holds 5 hits. Panes with flag 0x100 set the reverse hit flag.
 */
void bgGlassLineTestRoom(int room, const float origin[3], const float delta[3], int *count) {
    BgGlass **panes = levelrooms[room].glass;
    float lengthSquared;
    int i;
    float hit[3];
    float normal[3];

    if (!panes) {
        return;
    }
    lengthSquared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    for (i = 0; panes[i]; i++) {
        BgSmashPane *pane = (BgSmashPane *)panes[i];
        if (pane->hp >= 0.0f &&
            bgHittestDistGlass(origin, delta, lengthSquared, pane->vertices[0].position, pane->vertices[1].position,
                               pane->vertices[2].position, pane->vertices[3].position, hit, normal)) {
            if (*count < 5) {
                int n;
                glasshits[*count].room = room;
                glasshits[*count].index = i;
                n = *count;
                *count = n + 1;
                glasshits[n].position[0] = hit[0];
                glasshits[n].position[1] = hit[1];
                glasshits[n].position[2] = hit[2];
                glasshits[n].delta[0] = delta[0];
                glasshits[n].delta[1] = delta[1];
                glasshits[n].delta[2] = delta[2];
                glasshits[n].normal[0] = normal[0];
                glasshits[n].normal[1] = normal[1];
                glasshits[n].normal[2] = normal[2];
            }
            if (((BgSmashPane *)panes[i])->flags & 0x100) {
                glasshitreverse = 1;
            }
        }
    }
}
int decalNewGlassDecal(void *prop, int room, float *position, float *normal, float (*verts)[3], int count);
/**
 * Applies damage to the glass panes recorded by the last line test. A weakened pane gets a crack
 * decal and a pane that is hurt more is smashed.
 *
 * @param prop Prop that caused the hits.
 * @param numhits Number of recorded hits.
 * @param tint Shard colour.
 * @param damage Damage to apply.
 * @note Quirk: the crack threshold has a small random jitter.
 */
void bgProcessGlasshits(void *prop, int numhits, float *tint, float damage) {
    int i;
    for (i = 0; i < numhits; i++) {
        BgSmashPane **list = (BgSmashPane **)levelrooms[glasshits[i].room].glass;
        int idx = glasshits[i].index;
        BgSmashPane *pane = list[idx];
        pane->hp += damage;
        if (pane->hp < 0.5f - newrnd() * (1.0f / 4294967296.0f) * 0.1f) {
            float verts[4][3];
            int slot = -1;
            int j;
            verts[0][0] = list[idx]->vertices[0].position[0];
            verts[0][1] = list[idx]->vertices[0].position[1];
            verts[0][2] = list[idx]->vertices[0].position[2];
            verts[1][0] = list[idx]->vertices[1].position[0];
            verts[1][1] = list[idx]->vertices[1].position[1];
            verts[1][2] = list[idx]->vertices[1].position[2];
            verts[2][0] = list[idx]->vertices[2].position[0];
            verts[2][1] = list[idx]->vertices[2].position[1];
            verts[2][2] = list[idx]->vertices[2].position[2];
            verts[3][0] = list[idx]->vertices[3].position[0];
            verts[3][1] = list[idx]->vertices[3].position[1];
            verts[3][2] = list[idx]->vertices[3].position[2];
            for (j = 0; j < 4; j++) {
                if (((GlassPaneD *)list[idx])->decals[j] == -1) {
                    slot = j;
                    break;
                }
            }
            if (slot >= 0) {
                ((GlassPaneD *)list[idx])->decals[slot] =
                    decalNewGlassDecal(prop, glasshits[i].room, glasshits[i].position, glasshits[i].normal, verts, 4);
            }
        } else {
            ((void (*)(BgSmashPane *, const float *, const float *, const float *, float, float *))bgSmashGlass)(list[idx], glasshits[i].position, glasshits[i].normal, glasshits[i].delta, damage, tint);
        }
    }
}
/**
 * Counts the glass panes that are not broken.
 *
 * @return Number of panes with hit points of zero or more.
 */
int bgAmountGlassLeft(void) {
    int i, j;
    int count = 0;
    for (i = 0; i < bgNumRooms; i++) {
        BgGlass **glass = levelrooms[i + 1].glass;
        if (glass != 0) {
            for (j = 0; glass[j] != 0; j++) {
                if (glass[j]->hp >= 0.0f) {
                    count++;
                }
            }
        }
    }
    return count;
}
/**
 * Tells whether every glass pane in the level is broken.
 *
 * @return 1 when none are left, otherwise 0.
 */
int bgAllGlassBroken(void) {
    return bgAmountGlassLeft() == 0;
}

extern BgGameParms curgameparms;
extern float updateframesf;
void decalRemoveDecal(int decal);
void decalSetAlphaScale(int decal, float alpha);

/**
 * Updates broken glass each frame. Counts the broken pane timers up to zero and fades or removes
 * their crack decals.
 *
 * @note Quirk: frame time divides by 50 on the EU version and 60 otherwise. Broken panes keep
 *     their timer in some game types.
 */
void bgTick(void) {
#ifdef VERSION_EU
    float elapsed = updateframesf / 50.0f;
#else
    float elapsed = updateframesf / 60.0f;
#endif
    int room;

    for (room = 0; room < bgNumRooms; room++) {
        BgGlass **glass = levelrooms[room + 1].glass;
        int i;

        if (!glass) {
            continue;
        }
        for (i = 0; glass[i]; i++) {
            BgRoomGlassState *state = (BgRoomGlassState *)glass[i];
            float hp = state->hp;
            if (hp < 0.0f) {
                float age = hp + 60.0f;
                int mark;
                if (age < 0.5f ||
                    (curgameparms.gametype != 7 && !(curgameparms.flags & 0x40))) {
                    state->hp = hp + elapsed;
                    if (state->hp > 0.0f) {
                        state->hp = 0.0f;
                    }
                }
                for (mark = 0; mark < 4; mark++) {
                    int decal = ((BgRoomGlassState *)glass[i])->marks[mark];
                    if (decal != -1) {
                        if (age >= 0.5f) {
                            decalRemoveDecal(decal);
                            ((BgRoomGlassState *)glass[i])->marks[mark] = -1;
                        } else {
                            decalSetAlphaScale(decal, 1.0f - (age + age));
                        }
                    }
                }
            }
        }
    }
}

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
