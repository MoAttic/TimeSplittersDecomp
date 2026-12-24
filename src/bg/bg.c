#include "../../include/ps2regs.h"
#include "../../include/bg_layout.h"
#include "../../include/bg.h"
#include "../../include/bg_globals.h"
/* TimeSplitters (USA) v2.00, bg/bg.c. */
#include "../../include/boss.h"
#include "../../include/lv.h"
#include "../../include/prop_layout.h"
#include "../../include/gun_layout.h"
#include "../../include/timer.h"





int bgAmountGlassLeft(void);
int bgGetPortalFromRooms(int r1, int r2);
BgRoomProp *propNew(int id, float x, float y, float z, float rot);
void propSetOb(int id, void *ob);
void obSetTexList(void *ob, void *texs, int base);
void matrixVecMul(void *m, float *v);
void matrixVecRot(void *m, float *v);

/** Room clip and level records of each player. */
RoomData *roomdata[4] __attribute__((section(".data"))) = { 0 };
/** Room of the deepest level reached by each player's portal walk, -1 when none. */
int maxlevel[4] __attribute__((section(".data"))) = { -1, -1, -1, -1 };
/** VIF tag words that unpack a matrix into VU1 memory. */
static GWord vif_load_mmtx[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c048004 };
/** VIF tag words that call the VU1 matrix load entry. */
static GWord vif_entry_loadm[4] __attribute__((section(".data"))) = { 0x140007a8, 0, 0, 0x11000000 };
void *portaldata __attribute__((section(".sdata"))) = 0;
BgRoomBB *roombb __attribute__((section(".sdata"))) = 0;
int bgGetRoomsFirstTick __attribute__((section(".sdata"))) = 0;
void *leveltextures __attribute__((section(".sdata"))) = 0;
BgRoom *levelrooms __attribute__((section(".sdata"))) = 0;
BgPortal **levelportals __attribute__((section(".sdata"))) = 0;
BgVolume *levelvolumes __attribute__((section(".sdata"))) = 0;
/** Scratch order of rooms used by the portal walk. */
void *roomstack __attribute__((section(".sbss"))) = 0;
/** Left, right, top and bottom of the clip window as fractions of the screen. */
float leftfrac __attribute__((section(".sbss"))) = 0;
float rightfrac __attribute__((section(".sbss"))) = 0;
float topfrac __attribute__((section(".sbss"))) = 0;
float bottomfrac __attribute__((section(".sbss"))) = 0;
/** Vertex pool of the portal being clipped. */
BgClipVertex *tpd __attribute__((section(".sbss"))) = 0;
/** Next free entry of the vertex pool. */
int freepointindex __attribute__((section(".sbss"))) = 0;

/** Name of the background file being loaded. */
char bgfilename[64] __attribute__((section(".bss"))) = { 0 };
/** Glass panes hit since they were last processed. */
BgGlassHit glasshits[224 / sizeof(BgGlassHit)] __attribute__((section(".bss"))) = { { { 0 } } };
/** Seal flags of each room of a tile level. */
unsigned short roomseals[200] __attribute__((section(".bss"))) = { 0 };
/** Remaining placements of each tile id. */
int numeachtile[21] __attribute__((section(".bss"))) = { 0 };
/** Room count of each portal walk level. */
int port_numrooms[26] __attribute__((section(".bss"))) = { 0 };
/** Rooms of each portal walk level. */
unsigned char port_levelrooms[25][200] __attribute__((section(".bss"))) = { { 0 } };

Preload *preloadGetFile(void *name);
void obRelocate(void *, int);
void obCalcBounds(void *, void *);
void obPrecalcGfxData(void *);
void *memAlloc(int, int);
void bgRoomInitBB(void);
void bgPortalInitBB(void);
/**
 * Loads the prebuilt background of a level and prepares its visibility data.
 *
 * @behavior Turns the file offsets of the rooms, portals, floors, walls, glass and volumes into
 *     pointers, flags floors whose first three vertices share a height (0x10), registers each room
 *     object as prop object 512 plus room, counts rooms and portals, allocates the bounding box,
 *     room data, room stack, portal data and room prop buffers and computes the bounds.
 * @param filename name of a background file that was preloaded.
 * @hazard The level tables point into the preloaded file, which MUST stay resident and MUST NOT be
 *     loaded twice. A file without volumes leaves `bgNumVolumes` at its old value.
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
            levelrooms[i].ob->loaded = 1;
            obRelocate(levelrooms[i].ob, (int)base);
            obCalcBounds(levelrooms[i].ob, 0);
        }
        levelrooms[i].ob->model.textures = leveltextures;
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
 * Tells whether the current player can see a room after the portal walk.
 *
 * @behavior Tests the room's screen clip rectangle for being on screen and non empty.
 * @param room room number, 1 to `bgNumRooms`.
 * @return 1 if visible, otherwise 0.
 */
int isroomvisible(int room) {
    if (roomdata[*currentplayer][room].maxx >= 0 && roomdata[*currentplayer][room].minx < 640 &&
        roomdata[*currentplayer][room].minx < roomdata[*currentplayer][room].maxx) {
        return 1;
    }
    return 0;
}

/**
 * Tells whether any local player can see a room, for work that must run when it is on any screen.
 *
 * @behavior Tests the clip rectangle of the room for each of `lvnumplayers` players.
 * @param room room number, 1 to `bgNumRooms`.
 * @return 1 if some player sees it, otherwise 0.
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
 * Counts the rooms a box touches.
 *
 * @behavior Compares the box with each room's `bbmin` and `bbmax`. Touching counts.
 * @param bb box as minimum x, y, z then maximum x, y, z.
 * @return number of overlapping rooms.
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
 * Marks which rooms a box touches, for later visibility queries.
 *
 * @behavior Writes one flag per room.
 * @param[out] rooms `bgNumRooms` entries, indexed by room number minus one, set to 1 or 0.
 * @param minx box minimum x.
 * @param maxx box maximum x.
 * @param miny box minimum y.
 * @param maxy box maximum y.
 * @param minz box minimum z.
 * @param maxz box maximum z.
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
 * Tells whether a player can see any room of a marked set.
 *
 * @behavior Tests the clip rectangles of the flagged rooms.
 * @param rooms flags as written by `bgCalcRoomArray`.
 * @param player player index.
 * @return 1 if one flagged room is on screen, otherwise 0.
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
 * Moves a trigger volume from tile space into level space.
 *
 * @behavior Transforms the position, rotates the direction and adds the tile rotation to the angle.
 * @param v volume, updated in place.
 * @param t tile placement that gives the rotation index.
 * @param m tile transform matrix.
 * @note The angle is wrapped by a single subtraction of 360 degrees.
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
 * Moves a floor polygon from tile space into level space.
 *
 * @behavior Transforms every vertex in place.
 * @param f floor polygon.
 * @param m tile transform matrix.
 */
void bgFloorTransform(BgFloorList *f, void *m) {
    unsigned int i;
    for (i = 0; i < (unsigned int)f->count; i++) {
        matrixVecMul(m, f->verts[i]);
    }
}

/**
 * Moves a wall from tile space into level space.
 *
 * @behavior Transforms both end points and adds the tile y to both heights.
 * @param w wall, updated in place.
 * @param t tile placement that gives the height offset.
 * @param m tile transform matrix.
 */
void bgWallTransform(BgWall *w, BgTransformTile *t, void *m) {
    matrixVecMul(m, w->vert1);
    matrixVecMul(m, w->vert2);
    w->h1 += t->y;
    w->h2 += t->y;
}

/**
 * Moves the points of a tile's glass record into level space.
 *
 * @behavior Transforms every item in place.
 * @param g glass record with its item count.
 * @param m tile transform matrix.
 */
void bgGlassTransform(BgGlassList *g, void *m) {
    unsigned int i;
    for (i = 0; i < (unsigned int)g->count; i++) {
        matrixVecMul(m, (float *)g->items[i]);
    }
}

/**
 * Moves a room bounding box from tile space into level space.
 *
 * @behavior Rotates the x and z extents in quarter turns, keeping minimum below maximum, and
 *     offsets the box by the tile position.
 * @param[in,out] bounds minimum x, y, z then maximum x, y, z.
 * @param tile placement with position and rotation 0 to 3. Other rotations leave the box unchanged.
 * @param matrix unused.
 */
void bgRoombbTransform(float *bounds, const BgRoomTransform *tile, void *matrix) {
    float original[6];

    original[0] = bounds[0];
    original[2] = bounds[2];
    original[3] = bounds[3];
    original[5] = bounds[5];

    switch (tile->rot) {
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
 * Moves a portal from tile space into level space.
 *
 * @behavior Transforms every vertex and rotates the normal in place.
 * @param p portal.
 * @param m tile transform matrix.
 */
void bgPortalTransform(BgPortal *p, void *m) {
    int i;
    for (i = 0; i < p->numverts; i++) {
        matrixVecMul(m, p->verts[i]);
    }
    matrixVecRot(m, p->normal);
}
Preload *preloadGetOb(void *);
void *memcpy(void *, const void *, unsigned int);
void sceVu0CopyMatrix(void *, void *);
void matrixSetTrans(void *, float, float, float);
void obTransform(void *, void *);
void obColour(void *, int);
void emLoadTextureNum(int, unsigned char *, int *);
void padAddTilePads(void *, void *, BgTransformTile *);

/**
 * Instantiates one map maker tile at its place in the level.
 *
 * @behavior Fills the tile record from the preloaded object file, copying it when more copies of
 *     the tile remain to be placed. It transforms rooms, floors, walls, glass, portals and volumes
 *     into level space, applies the tile colour, loads textures, builds graphics data and adds the
 *     tile pads.
 * @param[out] input tile record to fill.
 * @param tile placement: tile id, position, rotation, grid cell, seal and colour.
 * @param tileset unused.
 * @hazard It consumes `numeachtile`, so `bgPreload` MUST have run for this level load.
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
    int *padptr = tilepaddata;
    int off = idx << 2;
    int *counts = numeachtile;
    int value;
    padptr = (int *)((int)padptr + off);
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
        int shift = idx << 2;
        int *num;
        float(*rot)[16];
        __asm__("" : : "r"(shift));
        num = numeachtile;
        shift += (int)num;
        __asm__("" : : "r"(shift));
        rot = tilerotmtx;
        {
            int n = *(int *)shift;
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
        t->rooms[i].ob->model.textures = t->textures;
        if (t->rooms[i].portals)
            t->rooms[i].portals = (void *)((int)t->rooms[i].portals + (int)base);
        if (t->rooms[i].floors) {
            BgFloorList **floors = t->rooms[i].floors = (void *)((int)t->rooms[i].floors + (int)base);
            int off;
            register int step __asm__("$2");
            BgFloorList **slot;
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
            int off;
            register int step __asm__("$2");
            BgWall **slot;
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
        bgRoombbTransform(t->rooms[i].bbmin, tile, m);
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
        t->rooms[i].ob->loaded = 1;
        obPrecalcGfxData(t->rooms[i].ob);
    }
    t->seal = tile->seal;
    __asm__("" : : : "memory");
    if (pads->arg)
        padAddTilePads(pads->arg, m, tile);
}

/**
 * Renumbers a tile's room references to level wide room numbers.
 *
 * @behavior Adds `roombase` to portal and volume rooms, registers each room object as a prop object
 *     and records the tile seal for each room.
 * @param t tile record with `roombase` set.
 * @hazard `roomseals` is cleared for 200 entries only and the index is not checked.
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
 * Renumbers a tile's portal references to level wide portal numbers.
 *
 * @behavior Adds `portalbase` to every entry of each room's portal list.
 * @param t tile record with `portalbase` set.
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
 * Renumbers a tile's textures into the level wide texture list.
 *
 * @behavior Points each room object at `leveltextures` with `texbase` as offset and adds `texbase`
 *     to every glass texture.
 * @param t tile record with `texbase` set.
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


void *memset(void *, int, unsigned int);
void memFree(void *);




#ifdef VERSION_US_2_0
/* US 2.0 places these two constants in the 32 bytes before this unit's .rodata. */
__asm__(".pushsection .rodata\n"
        ".set bgMinStart, . - 32\n"
        ".set bgMaxStart, . - 16\n"
        ".popsection");
#else
/** Start value of a portal minimum search: every axis at the largest float. */
const BgPoint bgMinStart = { { 3.402823466e38f, 3.402823466e38f, 3.402823466e38f } };
/** Start value of a portal maximum search: every axis at the most negative float. */
const BgPoint bgMaxStart = { { -3.402823466e38f, -3.402823466e38f, -3.402823466e38f } };
#endif

/**
 * Assembles a map maker level from the tile layout in `mmtempbuffer`.
 *
 * @behavior Loads every tile, merges their rooms, portals and textures into level tables, joins
 *     open portals of neighbouring tiles that coincide and face each other, removes portals still
 *     open from the room lists, allocates the room buffers and sets the initial light of each room.
 * @note Portals coincide when centre, minimum and maximum agree within a squared distance of
 *     0.0001. The room light mode and speed come from the tile's grid column.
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
                int idx;
                for (idx = 0; idx < n; idx++) {
                    if (rp[idx + 1] == i + 1) {
                        for (; idx < n - 1; idx++) {
                            rp[idx + 1] = rp[idx + 2];
                        }
                        rp[0] = n - 1;
                        break;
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

/** Path of a tile set room model, given the tile set and tile numbers twice. */
char bgTileObFormat[] __attribute__((section(".rodata"))) = "host0:ob/tile%d_%d/tile%d_%d.raw";
/** Path of a tile set pad file, given the tile set and tile numbers. */
char bgTilePadFormat[] __attribute__((section(".rodata"))) = "host0:pad/data/tile%d_%d.raw";
/** Path of a level background file, given the level number twice. */
const char bgLevelFileFormat[] = "host0:bg/level%d/level%d.raw";
/** The straight up unit vector that `bgLineTest` starts its hit normal from. */
const BgLineVector bgLineUp[1] = { { 0.0f, 1.0f, 0.0f } };

/**
 * Precomputes the floor and wall extents of each room for fast box queries.
 *
 * @behavior Writes `roombb`. Wall extents take their top from the wall heights and their bottom
 *     from the vertex y.
 * @hazard Every room MUST have floor and wall lists, as null lists are not checked.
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
/**
 * Precomputes the extents of each portal for box queries.
 *
 * @behavior Writes the bounding box of every portal into `portaldata`.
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




int sprintf(char *dst, const char *format, ...);
char *vafmt(char *fmt, ...);
char *strcpy(char *dst, const char *src);
int fileSize(const char *name);
void preloadAddOb(char *name, int arg);
void preloadAddFile(char *name, int arg);
/**
 * Queues the files that the level background needs.
 *
 * @behavior On map maker level 100 it counts the tiles in `mmtempbuffer` and queues each used tile
 *     object and pad file, taking the pad of tile set 1 when the chosen set has none. On other
 *     levels it queues the level background file.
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



int sprintf(char *dst, const char *format, ...);
void preloadPass2AddTexNum(int texnum, int, int);


/**
 * Queues the textures of the level background for the second preload pass.
 *
 * @behavior Reads the texture list of the preloaded level file, sets `leveltextures` and queues
 *     each texture. Does nothing for levels 100 to 105.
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
 * Gives every room the prop that draws and line tests it.
 *
 * @behavior Creates one prop per room at the origin and stores it in `roomprops` by room number.
 *     Entry 0 is cleared.
 */
void bgCreateRoomProps(void) {
    int i;
    ((BgRoomProp **)roomprops)[0] = 0;
    for (i = 0; i < bgNumRooms; i++) {
        BgRoomProp *p = propNew(i + 513, 0.0f, 0.0f, 0.0f, 0.0f);
        ((BgRoomProp **)roomprops)[i + 1] = p;
        p->room = i + 1;
        p->mode = 0;
        p->previousMode = 0;
    }
}
/**
 * Creates the room props of a map maker level, carrying over the room seals.
 *
 * @behavior As `bgCreateRoomProps`, then sets each object's flags from `roomseals`.
 */
void bgTileSetCreateRoomProps(void) {
    int i;
    ((BgRoomProp **)roomprops)[0] = 0;
    for (i = 0; i < bgNumRooms; i++) {
        BgRoomProp *p = propNew(i + 513, 0.0f, 0.0f, 0.0f, 0.0f);
        ((BgRoomProp **)roomprops)[i + 1] = p;
        p->room = i + 1;
        p->mode = 0;
        p->previousMode = 0;
        p->ob->flags = roomseals[i];
    }
}



/**
 * Restores the background to its start of level state.
 *
 * @behavior Recreates the room props and resets the hit points and crack decal slots of glass
 *     panes.
 * @bug The glass loop runs over rooms 0 to `bgNumRooms - 1`, so the panes of the last room are not
 *     reset.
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
                BgSmashPane *glass = (BgSmashPane *)list[i];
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

void bgTileLoadLevel(void);

/**
 * Loads the background of the level being started.
 *
 * @behavior Clears the background pointers and depth maxima, loads the tile level (100) or the
 *     level file and then calls `bgRestart`.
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
 * Drops the background buffer pointers when the level ends.
 *
 * @behavior Nulls them unless `restart` is set. Nothing is freed here.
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
 * Draws the level around the current player.
 *
 * @behavior Groups rooms by portal depth and draws the visible ones from deepest to nearest, each
 *     with an opaque and a translucent pass plus decals and glass, along with a few fixed prop
 *     rooms. Restores the depth mode.
 * @note The depth is capped at 24. A debug string of drawn rooms is built and never used.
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

int bgGetNeighbours(int room, int *neighbours, int max);

/**
 * Rebuilds each player's list of rooms that matter this frame.
 *
 * @behavior Lists the visible rooms from deepest to nearest, then adds the portal neighbours of the
 *     player's own room that are missing.
 * @note A list holds at most 212 rooms and at most 20 portals of the own room are read.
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
        if (!players[p].prop->room)
            players[p].prop->room = players[p].room;
        n = bgGetNeighbours(players[p].prop->room, neighbours, 20);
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
 * Gets how many portals away a room is for the current player.
 *
 * @behavior Reads the result of the last portal walk.
 * @param room room number.
 * @return portal depth, or -1 when the walk did not reach it.
 */
int bgRoomGetLevel(int room) {
    return roomdata[*currentplayer][room].level;
}
/**
 * Collects the rooms whose geometry bounds touch a box.
 *
 * @behavior Stops once `max` rooms are stored.
 * @param bb box as minimum x, y, z then maximum x, y, z.
 * @param[out] rooms room numbers.
 * @param max capacity of `rooms`. It MUST be positive.
 * @return number of rooms stored.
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
 * Collects the rooms whose floor bounds cover a box.
 *
 * @behavior Stops once `max` rooms are stored.
 * @param bb box as minimum x, y, z then maximum x, y, z.
 * @param[out] rooms room numbers.
 * @param max capacity of `rooms`. It MUST be positive.
 * @return number of rooms stored.
 * @bug The upper floor bound is compared with the box maximum y, so a room whose floors end inside
 *     the box height is missed.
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
 * Collects the rooms whose floors lie under a box, for queries from above.
 *
 * @behavior Overlap on x and z. On y a room is rejected only when its lowest floor is above the
 *     box. Stops at `max`.
 * @param bb box as minimum x, y, z then maximum x, y, z.
 * @param[out] rooms room numbers.
 * @param max capacity of `rooms`. It MUST be positive.
 * @return number of rooms stored.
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
 * Collects the rooms whose wall bounds touch a box.
 *
 * @behavior Stops once `max` rooms are stored.
 * @param bb box as minimum x, y, z then maximum x, y, z.
 * @param[out] rooms room numbers.
 * @param max capacity of `rooms`. It MUST be positive.
 * @return number of rooms stored.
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


/**
 * Collects the rooms joined by the portals that a box touches.
 *
 * @behavior Adds both rooms of each touching portal, without repeats, up to `max`.
 * @param bb box as minimum x, y, z then maximum x, y, z.
 * @param[out] rooms room numbers.
 * @param max capacity of `rooms`.
 * @return number of rooms stored.
 */
int bgPortalBBIntersection(float *bb, int *rooms, int max) {
    int i, count = 0;
    for (i = 0; i < bgNumPortals; i++) {
        BgPortalRecord *portalBounds = &((BgPortalRecord *)portaldata)[i + 1];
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
 * Lists the rooms directly joined to a room.
 *
 * @behavior Follows the room's portals and drops repeats.
 * @param room room number.
 * @param[out] neighbours room numbers, with space for `max` entries.
 * @param max most portals to read.
 * @return number of neighbours stored.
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
 * Gives the floors of a room.
 *
 * @behavior Reads the level room table.
 * @param room room number.
 * @return null terminated floor pointer list.
 */
void *bgGetFloors(int room) {
    return levelrooms[room].floors;
}

/**
 * Gives the walls of a room.
 *
 * @behavior Reads the level room table.
 * @param room room number.
 * @return null terminated wall pointer list.
 */
void *bgGetWalls(int room) {
    return levelrooms[room].walls;
}

/**
 * Gives the glass panes of a room.
 *
 * @behavior Reads the level room table.
 * @param room room number.
 * @return null terminated pane pointer list, or null when the room has none.
 */
void *bgGetGlass(int room) {
    return levelrooms[room].glass;
}

/**
 * Finds a level trigger volume by its id.
 *
 * @behavior Linear search of `levelvolumes`.
 * @param id volume id.
 * @return the first match, or null.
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



/**
 * Clears the current player's visibility state ahead of a portal walk.
 *
 * @behavior Empties every portal clip rectangle, sets every room to depth -1, clears the room stack
 *     and resets the deepest level.
 * @note The empty rectangle starts at top 256 on EU and 224 elsewhere.
 */
void bgPortalCalcInit(void) {
    int i;
    for (i = 0; i < bgNumPortals; i++) {
        BgPortalRecord *clip = &((BgPortalRecord *)portaldata)[i] + 1;
        clip->traversed = 0;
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
 * Closes a portal so visibility no longer passes through it, as for a shut door.
 *
 * @behavior Sets portal flag bit 0.
 * @param portal portal number, 1 based. It MUST be valid.
 */
void bgPortalDisable(int portal) {
    levelportals[portal]->flags |= 1;
}

/**
 * Reopens a closed portal.
 *
 * @behavior Clears portal flag bit 0.
 * @param portal portal number, 1 based. It MUST be valid.
 */
void bgPortalEnable(int portal) {
    levelportals[portal]->flags &= ~1;
}

/**
 * Finds the portal that joins two rooms.
 *
 * @behavior Searches the portals of `r1`.
 * @param r1 first room.
 * @param r2 second room.
 * @return portal number, or -1 when they are not joined.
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
 * Closes the portal between two rooms.
 *
 * @behavior Looks the portal up and passes it to `bgPortalDisable`.
 * @param r1 first room.
 * @param r2 second room. The rooms MUST share a portal.
 * @hazard Unjoined rooms pass -1 on and write through an invalid portal entry.
 */
void bgPortalDisableFromRooms(int r1, int r2) {
    bgPortalDisable(bgGetPortalFromRooms(r1, r2));
}

/**
 * Reopens the portal between two rooms.
 *
 * @behavior Looks the portal up and passes it to `bgPortalEnable`.
 * @param r1 first room.
 * @param r2 second room. The rooms MUST share a portal.
 * @hazard Unjoined rooms pass -1 on and write through an invalid portal entry.
 */
void bgPortalEnableFromRooms(int r1, int r2) {
    bgPortalEnable(bgGetPortalFromRooms(r1, r2));
}
/**
 * Tells whether a portal faces the wrong way to be looked through from a room.
 *
 * @behavior Takes the signed distance of the point from the portal plane and reads its sign
 *     according to which side `room` is.
 * @param room room the viewer is in, one of the two the portal joins.
 * @param pos viewer position, three floats.
 * @param portal portal to test.
 * @return 1 when back facing (distance above 0 for `r1`, below 0 otherwise), else 0.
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

/**
 * Flags the portals that the current player could possibly look through.
 *
 * @behavior Walks rooms from `room` across enabled, front facing portals and clears `needsClip` on
 *     each.
 * @param room room to start from.
 * @note `roomstack` serves as the visited flags and MUST be zeroed first.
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
        BgPortalRecord *state = &((BgPortalRecord *)portaldata)[index];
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


/**
 * Assigns portal depths so rooms can be clipped and drawn in order.
 *
 * @behavior Depth first walk over flagged, front facing portals. A room takes the depth when it
 *     exceeds the stored one and `maxlevel` follows. The start room keeps depth 0.
 * @param room room to visit.
 * @param depth its distance in portals along the current path.
 * @note The greatest depth of any path wins. `roomstack` holds the current path to stop loops.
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
            BgPortalRecord *clip = &((BgPortalRecord *)portaldata)[portals[i + 1]];
            if (clip->needsClip == 0 &&
                !bgPortalBackFaceTest(room, (const float *)(currentplayer + 221), portal)) {
                bgPortalCalcRoomDepth(portal->r1 == room ? portal->r2 : portal->r1, depth + 1);
            }
        }
    }
}
/**
 * Sets the screen rectangle through which a room can be seen.
 *
 * @behavior The start room gets the whole window. Others get the union of the rectangles of live
 *     portals to shallower rooms. With none, its portals to equal or deeper rooms are marked dead.
 * @param room room number with a depth assigned.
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
            BgPortalRecord *clip = &((BgPortalRecord *)portaldata)[list[i + 1]];
            if (!clip->traversed) {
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
                BgPortalRecord *clip = &((BgPortalRecord *)portaldata)[list[i + 1]];
                if (!clip->traversed) {
                    int other = portal->r1 == room ? portal->r2 : portal->r1;
                    if (roomdata[*currentplayer][other].level >=
                        roomdata[*currentplayer][room].level)
                        clip->traversed = 1;
                }
            }
        }
    }
    roomdata[*currentplayer][room].minx = min[0];
    roomdata[*currentplayer][room].minY = min[1];
    roomdata[*currentplayer][room].maxx = max[0];
    roomdata[*currentplayer][room].maxY = max[1];
}





unsigned long long fptodp(float value);
int dpcmp(unsigned long long lhs, unsigned long long rhs);

/**
 * Classifies a clip space vertex against the sides of the current clip window.
 *
 * @behavior Sets `code` from the four fraction globals: 1 top, 2 bottom, 4 left, 8 right, 16 behind
 *     the eye.
 * @param v vertex whose code is written.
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




/**
 * Clips a portal polygon against one plane of the view volume.
 *
 * @behavior Keeps vertices whose outcode lacks `mask` and adds interpolated crossing vertices from
 *     the pool `tpd`, then closes the output polygon.
 * @param input polygon whose vertex after the last repeats the first.
 * @param[out] output clipped polygon.
 * @param axisScale multiplier of the chosen coordinate in the plane distance.
 * @param wScale multiplier of w in the plane distance.
 * @param axis float index of the coordinate, 0 x, 1 y, 3 w.
 * @param mask outcode bit of this plane.
 * @hazard An empty `input` leaves `output` untouched, keeping whatever it held before.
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
 * Projects the portals leading onward from a room and clips them to what that room shows.
 *
 * @behavior For each portal to an equal or deeper room, clips it against the room rectangle and
 *     stores its screen bounds, or marks it dead when nothing remains.
 * @param room room number. Does nothing when its rectangle is empty.
 * @param matrix view and projection matrix.
 * @return number of portals that stay visible.
 * @note Clip vertices live in the scratchpad.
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
    min[1] = roomdata[*currentplayer][room].minY - 1;
    topfrac = ((float)min[1] - window[7]) / window[9];
    max[0] = roomdata[*currentplayer][room].maxx + 1;
    rightfrac = ((float)max[0] - window[2]) / window[4];
    max[1] = roomdata[*currentplayer][room].maxY + 1;
    bottomfrac = ((float)max[1] - window[7]) / window[9];

    for (i = 0; i < count; i++) {
        int index = list[i + 1];
        BgPortal *p = levelportals[index];
        BgPortalRecord *clip = &((BgPortalRecord *)portaldata)[index];
        int other = p->r1 == room ? p->r2 : p->r1;
        int mask;
        register int test __asm__("$2");
        int index2;
        int player;
        RoomData **table;
        RoomData *records;
        BgClipVertex *scratch;
        int n;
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
            clip->traversed = 1;
            continue;
        }
        bgPortalPlaneClip(&input, &output, -1.0f, 0.0f, 3, 16);
        bgPortalPlaneClip(&output, &input, -1.0f, leftfrac, 0, 4);
        bgPortalPlaneClip(&input, &output, -1.0f, rightfrac, 0, 8);
        bgPortalPlaneClip(&output, &input, 1.0f, topfrac, 1, 1);
        bgPortalPlaneClip(&input, &output, 1.0f, bottomfrac, 1, 2);
        if (!output.count) {
            clip->traversed = 1;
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
            clip->traversed = 1;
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
 * Runs the portal visibility walk of the current player for this frame.
 *
 * @behavior Starting at the view room, or the fallback room when that is 0, flags facing portals,
 *     assigns depths and then computes room rectangles and portal bounds in depth order.
 */
void bgPortalTick(void) {
    BgPortalMatrix matrix;
    RoomPlayer *view = (RoomPlayer *)currentplayer;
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
 * Portal debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgPortalGfx(void) {
}

/**
 * Per room portal debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgPortalGfxRoom(void) {
}

/**
 * Portal rectangle debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgPortalRectGfx(void) {
}

/**
 * Per room portal rectangle debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgPortalRectGfxRoom(void) {
}

/**
 * Volume debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgVolumeGfx(void) {
}

/**
 * Floor debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgFloorGfx(void) {
}

/**
 * Per room floor debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgFloorGfxRoom(void) {
}

/**
 * Wall debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgWallGfx(void) {
}

/**
 * Per room wall debug drawing hook.
 *
 * @behavior Does nothing.
 */
void bgWallGfxRoom(void) {
}

void *memdbAlloc(int);
unsigned int fptoui(float);
/**
 * Draws the glass of a room, fading reforming panes back in.
 *
 * @behavior Appends vector unit packets for each pane with hit points of -2 or more. Alpha rises
 *     from 0 at -2 to full at 0.
 * @param room room number.
 * @note US 1.1 takes per vertex colours. The other builds use plain white.
 * @hazard The pane list is not checked for null, and a material other than 0 or 1 leaves the
 *     program choice unset.
 */
void bgGlassGfxRoom(int room) {
    int colours[4];
    int i = 0;
    /* The two pane materials select VU programs 0 and 2. */
    int material;
    void *matrix = memdbAlloc(64);
    BgSmashPane **list;
    sceVu0CopyMatrix(matrix, (void *)currentplayer[441]);
    list = bgGetGlass(room);
    for (; list[i]; i++) {
        BgSmashPane *pane = list[i];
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
                colours[0] = ((int)(pane->vertices[0].colour[0] * 127.0f) << 0) +
                             ((int)(pane->vertices[0].colour[1] * 127.0f) << 8) +
                             ((int)(pane->vertices[0].colour[2] * 127.0f) << 16) +
                             ((int)(pane->vertices[0].colour[3] * 127.0f) << 24);
                colours[1] = ((int)(pane->vertices[1].colour[0] * 127.0f) << 0) +
                             ((int)(pane->vertices[1].colour[1] * 127.0f) << 8) +
                             ((int)(pane->vertices[1].colour[2] * 127.0f) << 16) +
                             ((int)(pane->vertices[1].colour[3] * 127.0f) << 24);
                colours[2] = ((int)(pane->vertices[2].colour[0] * 127.0f) << 0) +
                             ((int)(pane->vertices[2].colour[1] * 127.0f) << 8) +
                             ((int)(pane->vertices[2].colour[2] * 127.0f) << 16) +
                             ((int)(pane->vertices[2].colour[3] * 127.0f) << 24);
                colours[3] = ((int)(pane->vertices[3].colour[0] * 127.0f) << 0) +
                             ((int)(pane->vertices[3].colour[1] * 127.0f) << 8) +
                             ((int)(pane->vertices[3].colour[2] * 127.0f) << 16) +
                             ((int)(pane->vertices[3].colour[3] * 127.0f) << 24);

            } else {
                float alpha = (pane->hp + 2.0f) * 0.5f * 127.0f;
                colours[0] = ((int)(pane->vertices[0].colour[0] * 127.0f) << 0) +
                             ((int)(pane->vertices[0].colour[1] * 127.0f) << 8) +
                             ((int)(pane->vertices[0].colour[2] * 127.0f) << 16) +
                             ((int)(pane->vertices[0].colour[3] * alpha) << 24);
                colours[1] = ((int)(pane->vertices[1].colour[0] * 127.0f) << 0) +
                             ((int)(pane->vertices[1].colour[1] * 127.0f) << 8) +
                             ((int)(pane->vertices[1].colour[2] * 127.0f) << 16) +
                             ((int)(pane->vertices[1].colour[3] * alpha) << 24);
                colours[2] = ((int)(pane->vertices[2].colour[0] * 127.0f) << 0) +
                             ((int)(pane->vertices[2].colour[1] * 127.0f) << 8) +
                             ((int)(pane->vertices[2].colour[2] * 127.0f) << 16) +
                             ((int)(pane->vertices[2].colour[3] * alpha) << 24);
                colours[3] = ((int)(pane->vertices[3].colour[0] * 127.0f) << 0) +
                             ((int)(pane->vertices[3].colour[1] * 127.0f) << 8) +
                             ((int)(pane->vertices[3].colour[2] * 127.0f) << 16) +
                             ((int)(pane->vertices[3].colour[3] * alpha) << 24);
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
            *(float *)p++ = pane->vertices[1].position[0];
            *(float *)p++ = pane->vertices[1].position[1];
            *(float *)p++ = pane->vertices[1].position[2];
            *(float *)p++ = pane->vertices[0].position[0];
            *(float *)p++ = pane->vertices[0].position[1];
            *(float *)p++ = pane->vertices[0].position[2];
            *(float *)p++ = pane->vertices[2].position[0];
            *(float *)p++ = pane->vertices[2].position[1];
            *(float *)p++ = pane->vertices[2].position[2];
            *(float *)p++ = pane->vertices[3].position[0];
            *(float *)p++ = pane->vertices[3].position[1];
            *(float *)p++ = pane->vertices[3].position[2];
            *p++ = 0x68048000 | ucode_loadst[material];
            *(float *)p++ = pane->vertices[1].st[0];
            *(float *)p++ = pane->vertices[1].st[1];
            *(float *)p++ = pane->vertices[1].st[2];
            *(float *)p++ = pane->vertices[0].st[0];
            *(float *)p++ = pane->vertices[0].st[1];
            *(float *)p++ = pane->vertices[0].st[2];
            *(float *)p++ = pane->vertices[2].st[0];
            *(float *)p++ = pane->vertices[2].st[1];
            *(float *)p++ = pane->vertices[2].st[2];
            *(float *)p++ = pane->vertices[3].st[0];
            *(float *)p++ = pane->vertices[3].st[1];
            *(float *)p++ = pane->vertices[3].st[2];
            *p++ = 0x6e048000 | ucode_loadrgba[material];
            *p++ = colours[0];
            *p++ = colours[1];
            *p++ = colours[2];
            *p++ = colours[3];
            tex = ((int(*)[4])leveltextures)[pane->texture][0];
            if (tex < 0)
                tex = 0;
            packet = thistexbuf->texs[tex].commands;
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
 * Finds the room a moving point enters, to keep room numbers current.
 *
 * @behavior Returns the far room of the first front facing portal whose polygon the vector passes
 *     through.
 * @param from start point, three floats.
 * @param dir movement vector, three floats.
 * @param room room of the start point.
 * @param fromroom room just left, never returned through a portal.
 * @param allowfar nonzero also accepts crossings beyond the end of the vector.
 * @return the room entered, or `room` when none is crossed.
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



__asm__(".set bgLineLimit, bgSdataFltMax");
int propLineTestRoom(int, const float *, const float *, int, float *, float *, int, void *);
void bgGlassLineTestRoom(int, const float *, const float *, int *);
float sqrtf(float x);
/**
 * Finds the first thing a line hits, following it from room to room.
 *
 * @behavior Tests the props of each room, records crossed glass and moves through portals until
 *     something is hit or no portal is crossed. Clears `glasshitreverse` first.
 * @param start room of the line start. 0 searches nothing.
 * @param origin start point.
 * @param delta line vector.
 * @param mode 0 for the segment, nonzero for an unbounded ray.
 * @param[out] hit hit point. It MAY be null and is written only on a hit.
 * @param[out] normal unit normal at the hit. It MAY be null and is written only on a hit.
 * @param[out] last room where the walk ended. It MAY be null.
 * @param mask prop filter passed to `propLineTestRoom`.
 * @param ignore prop to skip.
 * @param[out] panes number of glass records stored in `glasshits`, at most 5. It MAY be null.
 * @return the object hit, or 0.
 * @note Glass does not stop the line, and panes behind the hit in a searched room are recorded too.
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
 * Tests a line against one four cornered glass pane.
 *
 * @behavior Intersects the line with the plane of the first three corners and checks that the point
 *     lies inside the quad and within range.
 * @param origin line start.
 * @param delta line vector.
 * @param lengthSquared hits at this squared distance or farther are rejected.
 * @param a first corner.
 * @param b second corner.
 * @param c third corner.
 * @param d fourth corner.
 * @param[out] hit hit point. It MAY be null.
 * @param[out] normal unit plane normal. It MAY be null.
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
                      const GlassVertex *first, const GlassVertex *second,
                      const GlassVertex *third, const GlassVertex *fourth,
                      const float uv[2], const float direction[3], const float tint[3],
                      const float normal[3], float intensity);

/**
 * Shatters a pane.
 *
 * @behavior Spawns glass shards from the hit position, sets hit points to -60 and plays one of
 *     sounds 201 to 204 at the first corner.
 * @param pane pane to break.
 * @param position hit point.
 * @param normal surface normal.
 * @param direction direction of the blow.
 * @param tint shard colour.
 * @param intensity strength of the shard burst.
 * @note Hit points climb back to 0 in `bgTick`, which restores the pane.
 */
void bgSmashGlass(BgSmashPane *pane, const float position[3], const float normal[3],
                  const float direction[3], const float tint[3], float intensity) {
    int sound = newrnd() & 3;
    GlassVertex *corner = &pane->vertices[0];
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

void statsAdd(int stat, int chr, float amount);

/**
 * Lets a melee swing break the glass it reaches.
 *
 * @behavior Smashes each intact pane crossed by the line from `origin` to `end` when no wall blocks
 *     the way. A prop of type 8 gains statistic 32.
 * @param room room to test.
 * @param prop prop swinging.
 * @param origin start of the swipe.
 * @param middle unused.
 * @param end end of the swipe.
 * @note Flag 0x20 of the prop is cleared for the wall test and then always set.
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
            prop->flags10 &= ~0x20;
            if (!(*bgLineTest)(prop->room, origin, approach, 0, 0, 0, 0, 0, 0, 0)) {
                float tint[3] = {1.0f, 1.0f, 1.0f};
                if (prop->type == 8) {
                    statsAdd(32, ((struct GunChr *)prop->door)->index, 1.0f);
                }
                bgSmashGlass(pane, hit, normal, delta, tint, 0.25f);
            }
            prop->flags10 |= 0x20;
        }
    }
}


void chrSetLastHitPart(int part);
void propDamage(void *p, float damage, void *source, const float *pos, int hitPart, int a5, int a6, int a7,
                int a8);

/**
 * Breaks the glass a moving character runs into and hurts that character.
 *
 * @behavior Smashes each intact pane in reach, counts statistic 32, marks the first unhit body part
 *     and applies damage of speed plus 0.1.
 * @param chrnum index into `chrinfo`.
 * @param room room to test.
 * @param pos position before the move.
 * @param dest position after the move.
 * @param height test height above `pos`.
 * @param radius body radius that widens the reach.
 * @hazard Speed divides by `updateframesf`, which MUST be nonzero.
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
            int n = chrinfo[chrnum].prop->ob->model->numparts;
            int j;
            statsAdd(32, chrnum, 1.0f);
            bgSmashGlass(pane, hit, normal, delta, tint, speed * 10.0f);
            for (j = 0; j < n; j++) {
                if (((PropPartTypes *)((PropObAnim *)chrinfo[chrnum].prop->ob)->partTypes)->partTypes[j] == 0) {
                    chrSetLastHitPart(j);
                    break;
                }
            }
            propDamage(chrinfo[chrnum].prop, speed + 0.1f, 0, hit, -1, 0, 0, 0, 0);
        }
    }
}



/**
 * Records the intact panes of a room that a line segment crosses.
 *
 * @behavior Appends each to `glasshits`, at most 5, and sets `glasshitreverse` when a crossed pane
 *     has flag 0x100.
 * @param room room to test.
 * @param origin line start.
 * @param delta line vector.
 * @param[in,out] count number of records stored so far.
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
 * Applies weapon damage to the panes recorded by the last line test.
 *
 * @behavior Adds the damage to each pane's hit points. Below the crack threshold it adds a crack
 *     decal if one of 4 slots is free, otherwise it smashes the pane.
 * @param prop value handed to `decalNewGlassDecal`. Bullet callers pass the bullet type.
 * @param numhits number of entries of `glasshits` to process.
 * @param tint shard colour.
 * @param damage damage to add.
 * @note The crack threshold is 0.5 less a random amount up to 0.1.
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
                if (((BgSmashPane *)list[idx])->marks[j] == -1) {
                    slot = j;
                    break;
                }
            }
            if (slot >= 0) {
                ((BgSmashPane *)list[idx])->marks[slot] =
                    decalNewGlassDecal(prop, glasshits[i].room, glasshits[i].position, glasshits[i].normal, verts, 4);
            }
        } else {
            ((void (*)(BgSmashPane *, const float *, const float *, const float *, float, float *))bgSmashGlass)(list[idx], glasshits[i].position, glasshits[i].normal, glasshits[i].delta, damage, tint);
        }
    }
}
/**
 * Counts the panes still standing in the level.
 *
 * @behavior Scans all rooms for panes with hit points of 0 or more.
 * @return number of unbroken panes.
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
 * Tells whether the level has no glass standing.
 *
 * @behavior Uses `bgAmountGlassLeft`.
 * @return 1 when none remain, otherwise 0.
 */
int bgAllGlassBroken(void) {
    return bgAmountGlassLeft() == 0;
}


void decalRemoveDecal(int decal);
void decalSetAlphaScale(int decal, float alpha);

/**
 * Ages broken glass so it can reform and clears away its cracks.
 *
 * @behavior Adds the elapsed seconds to the hit points of each broken pane up to 0, fades its crack
 *     decals over the first half second and then removes them.
 * @note After that half second, game type 7 or flag 0x40 keeps the pane broken. EU counts 50 frames
 *     per second.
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
            BgSmashPane *state = (BgSmashPane *)glass[i];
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
                    int decal = ((BgSmashPane *)glass[i])->marks[mark];
                    if (decal != -1) {
                        if (age >= 0.5f) {
                            decalRemoveDecal(decal);
                            ((BgSmashPane *)glass[i])->marks[mark] = -1;
                        } else {
                            decalSetAlphaScale(decal, 1.0f - (age + age));
                        }
                    }
                }
            }
        }
    }
}
