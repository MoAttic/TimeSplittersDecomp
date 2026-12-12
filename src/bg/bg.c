/* TimeSplitters (USA) v2.00, bg/bg.c. */

typedef struct {
    float hp;
    int tex;
} BgGlass;

typedef struct {
    void *ob;
    int *portals;
    void *floors;
    void *walls;
    BgGlass **glass;
    float bbmin[3];
    float bbmax[3];
} BgRoom;

typedef struct {
    int count;
    int pad4;
    float verts[1][3];
} BgFloorList;

typedef struct {
    int flags;
    float v1[3];
    float h1;
    float v2[3];
    float h2;
} BgWall;

typedef struct {
    unsigned char pad0[12];
    int count;
    unsigned char items[1][40];
} BgGlassList;

typedef struct {
    int r1;
    int r2;
    float normal[3];
    short numverts;
    unsigned short flags;
    float verts[1][3];
} BgPortal;

typedef struct {
    int id;
    int room;
    unsigned char pad8[36];
} BgTileVolume;

typedef struct {
    int r1;
    int r2;
} BgTilePortal;

typedef struct {
    int id;
    unsigned char pad4[4];
    float pos[3];
    float dir[3];
    unsigned char pad20[4];
    float ang;
    unsigned char pad28[4];
} BgVolume;

typedef struct {
    unsigned char pad0[8];
    float y;
    unsigned char padc[4];
    int rot;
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
    unsigned char pad8[4];
    BgTileVolume *volumes;
    int numrooms;
    int numportals;
    unsigned char pad18[4];
    int numvolumes;
    int roombase;
    int portalbase;
    int texbase;
    unsigned char pad2c[8];
    unsigned short seal;
} BgTile;

typedef struct {
    unsigned char pad0[292];
    unsigned short flags;
} BgRoomOb;

typedef struct {
    unsigned char pad0[12];
    int room;
    unsigned char pad10[16];
    BgRoomOb *ob;
    unsigned char pad24[100];
    int unk88;
    int unk8c;
} BgRoomProp;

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
/* bgGlassSwipeTestRoom supplies the tint at the end of this section. */
#if defined(VERSION_US_2_0)
__asm__(".include \"asm/data/bg/bg.c.0/rodata.0000_00b0.s\"");
#else
__asm__(".include \"asm/data/bg/bg.c.0/rodata.0000_00d0.s\"");
#endif
/* bgGlassMoveTestRoom and bgProcessGlasshits supply the last three .lit4 words. */
__asm__(".include \"asm/data/bg/bg.c.0/lit4.0000_001c.s\"");
void *portaldata __attribute__((section(".sdata"))) = 0;
BgRoomBB *roombb __attribute__((section(".sdata"))) = 0;
int bgGetRoomsFirstTick __attribute__((section(".sdata"))) = 0;
void *leveltextures __attribute__((section(".sdata"))) = 0;
BgRoom *levelrooms __attribute__((section(".sdata"))) = 0;
BgPortal **levelportals __attribute__((section(".sdata"))) = 0;
BgVolume *levelvolumes __attribute__((section(".sdata"))) = 0;
__asm__(".include \"asm/data/bg/bg.c.0/sbss.s\"");
__asm__(".include \"asm/data/bg/bg.c.0/bss.s\"");

__asm__(".include \"asm/fn/bgLoad.s\"");
int isroomvisible(int room) {
    if (roomdata[*currentplayer][room].maxx >= 0 && roomdata[*currentplayer][room].minx < 640 &&
        roomdata[*currentplayer][room].minx < roomdata[*currentplayer][room].maxx) {
        return 1;
    }
    return 0;
}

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
void bgCalcRoomArray(int *rooms, float minx, float maxx, float miny, float maxy, float minz, float maxz) {
    int i;
    for (i = 0; i < bgNumRooms; i++) {
        BgRoom *r = &levelrooms[i + 1];
        rooms[i] = !(maxx < r->bbmin[0] || r->bbmax[0] < minx ||
                     maxy < r->bbmin[1] || r->bbmax[1] < miny ||
                     maxz < r->bbmin[2] || r->bbmax[2] < minz);
    }
}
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
void bgVolumeTransform(BgVolume *v, BgTransformTile *t, void *m) {
    matrixVecMul(m, v->pos);
    matrixVecRot(m, v->dir);
    v->ang += tilerotang[t->rot];
    if (v->ang >= 360.0f) {
        v->ang -= 360.0f;
    }
}
void bgFloorTransform(BgFloorList *f, void *m) {
    unsigned int i;
    for (i = 0; i < (unsigned int)f->count; i++) {
        matrixVecMul(m, f->verts[i]);
    }
}

void bgWallTransform(BgWall *w, BgTransformTile *t, void *m) {
    matrixVecMul(m, w->v1);
    matrixVecMul(m, w->v2);
    w->h1 += t->y;
    w->h2 += t->y;
}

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

void bgRoombbTransform(float *bounds, const BgRoomTransform *tile) {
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

void bgPortalTransform(BgPortal *p, void *m) {
    int i;
    for (i = 0; i < p->numverts; i++) {
        matrixVecMul(m, p->verts[i]);
    }
    matrixVecRot(m, p->normal);
}
__asm__(".include \"asm/fn/bgTileLoad.s\"");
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
__asm__(".include \"asm/fn/bgTileLoadLevel.s\"");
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
            if (w->v1[0] < bb->wallbbmin[0]) {
                bb->wallbbmin[0] = w->v1[0];
            }
            if (w->v1[0] > bb->wallbbmax[0]) {
                bb->wallbbmax[0] = w->v1[0];
            }
            if (w->v2[0] < bb->wallbbmin[0]) {
                bb->wallbbmin[0] = w->v2[0];
            }
            if (w->v2[0] > bb->wallbbmax[0]) {
                bb->wallbbmax[0] = w->v2[0];
            }
            if (w->v1[1] < bb->wallbbmin[1]) {
                bb->wallbbmin[1] = w->v1[1];
            }
            if (w->h1 > bb->wallbbmax[1]) {
                bb->wallbbmax[1] = w->h1;
            }
            if (w->v2[1] < bb->wallbbmin[1]) {
                bb->wallbbmin[1] = w->v2[1];
            }
            if (w->h2 > bb->wallbbmax[1]) {
                bb->wallbbmax[1] = w->h2;
            }
            if (w->v1[2] < bb->wallbbmin[2]) {
                bb->wallbbmin[2] = w->v1[2];
            }
            if (w->v1[2] > bb->wallbbmax[2]) {
                bb->wallbbmax[2] = w->v1[2];
            }
            if (w->v2[2] < bb->wallbbmin[2]) {
                bb->wallbbmin[2] = w->v2[2];
            }
            if (w->v2[2] > bb->wallbbmax[2]) {
                bb->wallbbmax[2] = w->v2[2];
            }
        }
    }
}
extern int bgNumPortals;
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
typedef struct {
    int type;
    int size;
} BgChunk;
extern unsigned char *mmtempbuffer;
extern int numeachtile[21];
extern int tilepaddata[21];
extern char tilefilenames[21][64];
extern char tilepadfilenames[21][64];
extern char bgfilename[] __asm__("bgfilename.168");
extern char bgTileObFormat[];
extern char bgTilePadFormat[];
extern int lvlevelnum;
extern const char bgLevelFileFormat[];
__asm__(".set bgTileObFormat, bgLevelFileFormat - 72\n.set bgTilePadFormat, bgLevelFileFormat - 32");
int sprintf(char *dst, const char *format, ...);
void *memset(void *dst, int c, unsigned int n);
char *vafmt(char *fmt, ...);
char *strcpy(char *dst, const char *src);
int fileSize(const char *name);
void preloadAddOb(char *name, int arg);
void preloadAddFile(char *name, int arg);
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
typedef struct Preload {
    int type;
    struct Preload *next;
    int sector;
    void *name;
    void *arg;
    int loaded;
} Preload;

typedef struct {
    int number;
    int data[3];
} BgTextureRef;

extern int lvlevelnum;
extern const char bgLevelFileFormat[];
int sprintf(char *dst, const char *format, ...);
Preload *preloadGetFile(void *name);
void preloadPass2AddTexNum(int texnum, int arg1, int arg2);

__asm__(".pushsection .rodata\n"
        ".set bgLevelFileFormat, . - 48\n"
        ".popsection");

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
typedef struct {
    float hp;
    unsigned char pad4[172];
    int marks[4];
} BgRoomGlassState;

extern int lvlevelnum;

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
__asm__(".include \"asm/fn/bgReset.s\"");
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
__asm__(".include \"asm/fn/bgGfx.s\"");
__asm__(".include \"asm/fn/bgGetRoomsTick.s\"");
int bgRoomGetLevel(int room) {
    return roomdata[*currentplayer][room].level;
}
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
typedef struct {
    float min[3];
    float max[3];
    int pad[6];
} BgPortalBounds;

extern int bgNumPortals;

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
void *bgGetFloors(int room) {
    return levelrooms[room].floors;
}

void *bgGetWalls(int room) {
    return levelrooms[room].walls;
}

void *bgGetGlass(int room) {
    return levelrooms[room].glass;
}

BgVolume *bgGetVolume(int id) {
    int i;
    for (i = 0; i < bgNumVolumes; i++) {
        if (levelvolumes[i].id == id) {
            return &levelvolumes[i];
        }
    }
    return 0;
}

typedef struct {
    int pad[6];
    int left;
    int top;
    int right;
    int bottom;
    int needsClip;
    int unk2c;
} BgPortalClip;

extern int maxlevel[];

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

void bgPortalDisable(int portal) {
    levelportals[portal]->flags |= 1;
}

void bgPortalEnable(int portal) {
    levelportals[portal]->flags &= ~1;
}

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
void bgPortalDisableFromRooms(int r1, int r2) {
    bgPortalDisable(bgGetPortalFromRooms(r1, r2));
}

void bgPortalEnableFromRooms(int r1, int r2) {
    bgPortalEnable(bgGetPortalFromRooms(r1, r2));
}
__asm__(".set push\n.set arch=r5900");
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

typedef struct {
    int pad[10];
    int needsClip;
    int unk2c;
} BgPortalBackFaceState;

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
__asm__(".include \"asm/fn/bgRoomCalcClip.s\"");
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

void bgPortalPlaneClip(const BgClipPolygon *input, BgClipPolygon *output,
                       int axis, int mask, float axisScale, float wScale) {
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

__asm__(".include \"asm/fn/bgPortalCalcPos.s\"");

typedef float BgPortalMatrix[4][4];

typedef struct {
    unsigned char pad00[896];
    int viewRoom;
    int fallbackRoom;
    unsigned char pad388[856];
    BgPortalMatrix *viewMatrix;
    BgPortalMatrix *projectionMatrix;
} BgPortalView;

void sceVu0MulMatrix(BgPortalMatrix out, const BgPortalMatrix first, const BgPortalMatrix second);
void bgPortalCalcRoomDepth(int room, int depth);
void bgRoomCalcClip(int room);
void bgPortalCalcPos(int room, BgPortalMatrix matrix);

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

void bgPortalGfx(void) {
}

void bgPortalGfxRoom(void) {
}

void bgPortalRectGfx(void) {
}

void bgPortalRectGfxRoom(void) {
}

void bgVolumeGfx(void) {
}

void bgFloorGfx(void) {
}

void bgFloorGfxRoom(void) {
}

void bgWallGfx(void) {
}

void bgWallGfxRoom(void) {
}

__asm__(".include \"asm/fn/bgGlassGfxRoom.s\"");
int bgPortalBackFaceTest(int room, const float pos[3], const BgPortal *portal);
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
__asm__(".include \"asm/fn/bgLineTest.s\"");
__asm__(".include \"asm/fn/bgHittestDistGlass.s\"");

typedef struct {
    float position[3];
    unsigned char pad0c[28];
} BgSmashVertex;

typedef struct {
    float hp;
    int texture;
    int material;
    int pad0c;
    BgSmashVertex vertices[4];
    unsigned char padb0[16];
    unsigned int flags;
} BgSmashPane;

unsigned int newrnd(void);
int soundStart(int sound, float *position);
void particleNewGlass(int mode, unsigned int flags, int texture, int material,
                      const BgSmashVertex *first, const BgSmashVertex *second,
                      const BgSmashVertex *third, const BgSmashVertex *fourth,
                      const float uv[2], const float direction[3], const float tint[3],
                      const float normal[3], float intensity);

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

typedef struct {
    unsigned char pad00[8];
    int type;
    int room;
    unsigned int flags;
    unsigned char pad14[332];
    int *character;
} BgSwipeProp;

int bgHittestDistGlass(const float origin[3], const float delta[3], float lengthSquared,
                      const float a[3], const float b[3], const float c[3], const float d[3],
                      float hit[3], float normal[3]);
int bgLineTest(int room, const float origin[3], const float delta[3], int type,
               float *hit, float *normal, int flags, int mask, void *a8, void *a9);
void StatsAdd(int stat, int chr, float amount);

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

typedef struct {
    unsigned char pad00[32];
    int *hit;
} BgMoveDamage;
typedef struct {
    int *parts;
    unsigned char pad04[88];
    BgMoveDamage *damage;
} BgMoveChr;
typedef struct {
    unsigned char pad00[32];
    BgMoveChr *chr;
} BgMoveProp;
typedef struct {
    unsigned char pad0000[3020];
    BgMoveProp *prop;
    unsigned char pad0bd0[1600];
} BgMoveChrInfo;
extern BgMoveChrInfo *chrinfo;
extern float updateframesf;
float sqrtf(float x);
void chrSetLastHitPart(int part);
void propDamage(void *p, float damage, void *source, const float *pos, int hitPart, int a5, int a6, int a7,
                int a8);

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
typedef struct {
    unsigned char pad0[176];
    int decals[4];
} GlassPaneD;
int decalNewGlassDecal(void *prop, int room, float *position, float *normal, float (*verts)[3], int count);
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
int bgAllGlassBroken(void) {
    return bgAmountGlassLeft() == 0;
}

typedef struct {
    unsigned char pad00[72];
    int gametype;
    int pad4c;
    unsigned int flags;
} BgGameParms;

extern BgGameParms curgameparms;
extern float updateframesf;
void decalRemoveDecal(int decal);
void decalSetAlphaScale(int decal, float alpha);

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
