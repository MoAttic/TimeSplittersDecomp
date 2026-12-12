/* TimeSplitters (USA) v2.00, move/move.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[292];
    u16 numfloors;
} RoomDef;

typedef struct {
    u8 pad0[32];
    RoomDef *def;
} BgRoom;

extern BgRoom **roomprops;

int bgGetFloors(int room);
typedef struct {
    float x, y, z;
} FloorVert;

typedef struct {
    unsigned int nverts;
    u16 mask;
    u16 flags;
    FloorVert verts[1];
} Floor;

float moveFindFloorHeight(Floor **floors, int mask, float *pos, Floor **pfloor);
float propFindFloorHeightRoom(int room, float *pos, int *pflags, void **pprop);
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int maxrooms);

__asm__(".include \"asm/data/move/move.c.0/lit4.s\"");

extern float lastfloorheight[4];
__asm__(".include \"asm/data/move/move.c.0/sdata.s\"");

u32 s_HitNormFrac[2] __attribute__((section(".sbss")));

float calcfloorheight(float *a, float *b, float *c, float x, float z) {
    float ab[3];
    float bc[3];
    float ax = a[0];
    float ay = a[1];
    float az = a[2];
    float nx, ny, nz;
    int i;

    for (i = 0; i < 3; i++) {
        ab[i] = b[i] - a[i];
        bc[i] = c[i] - b[i];
    }
    nx = ab[1] * bc[2] - bc[1] * ab[2];
    ny = ab[2] * bc[0] - bc[2] * ab[0];
    nz = ab[0] * bc[1] - bc[0] * ab[1];
    return (nx * ax + ny * ay + nz * az - nx * x - nz * z) / ny;
}

__asm__(".set moveFloorMin, lastfloorheight - 4");
extern float moveFloorMin[];

static inline int moveInsideFloor(Floor *f, float *pos, float z) {
    unsigned int n = f->nverts;
    int inside = 0;
    FloorVert *prev = &f->verts[n - 1];
    int prevAbove = z <= prev->z;
    unsigned int j;
    for (j = 0; j < n; j++) {
        FloorVert *cur = &f->verts[j];
        int curAbove = pos[2] <= cur->z;
        if (prevAbove != curAbove) {
            if (((prev->x - cur->x) * (cur->z - pos[2]) >= (cur->x - pos[0]) * (prev->z - cur->z)) == curAbove) {
                inside = 1 - inside;
            }
        }
        prev = cur;
        prevAbove = curAbove;
    }
    return inside;
}

float moveFindFloorHeight(Floor **floors, int mask, float *pos, Floor **pfloor) {
    float best = moveFloorMin[0];
    Floor *bestfloor = 0;
    Floor *f;
    int i;
    for (i = 0; (f = floors[i]) != 0; i++) {
        if (f->mask != 0 && !(f->mask & mask)) {
            continue;
        }
        if ((f->flags & 0x10) && !(f->verts[0].y < pos[1])) {
            continue;
        }
        if (moveInsideFloor(f, pos, pos[2])) {
            float h;
            if (f->flags & 0x10) {
                h = f->verts[0].y;
            } else {
                h = calcfloorheight(&f->verts[0].x, &f->verts[1].x, &f->verts[2].x, pos[0], pos[2]);
            }
            if (h > best && h < pos[1]) {
                best = h;
                bestfloor = f;
            }
        }
    }
    if (pfloor) {
        *pfloor = bestfloor;
    }
    return best;
}

float moveFindFloorRoom(int room, float *pos, int *pflags, void **pprop) {
    int flags;
    int pflags2;
    void *prop;
    int floors = bgGetFloors(room);
    float h;
    float ph;
    flags = 0;
    h = moveFindFloorHeight((Floor **)floors, roomprops[room]->def->numfloors, pos, (Floor **)&flags);
    ph = propFindFloorHeightRoom(room, pos, &pflags2, &prop);
    if (h < ph) {
        h = ph;
        flags = pflags2;
        if (pprop) {
            *pprop = prop;
        }
    } else if (pprop) {
        *pprop = 0;
    }
    if (pflags) {
        *pflags = flags;
    }
    return h;
}

__asm__(".set moveFloorConsts, lastfloorheight + 4");
extern float moveFloorConsts[3];
extern float lastfloorheight_s __asm__("lastfloorheight");
int bgPortalCrossed(float *pos, float *dir, int room, int prev, int flags);

int moveFindRoom(float *pos, float height, float rad) {
    float testpos[3];
    float bb[6];
    int rooms[24];
    float dir[3];
    float p[3];
    int i;
    int n;
    int room = 0;
    float best = moveFloorConsts[0];
    testpos[0] = pos[0];
    testpos[1] = pos[1] + height;
    testpos[2] = pos[2];
    bb[1] = pos[1];
    bb[0] = pos[0] - rad;
    bb[2] = pos[2] - rad;
    bb[3] = pos[0] + rad;
    bb[4] = pos[1] + height;
    bb[5] = pos[2] + rad;
    n = bgFloorBBIntersectionXZ(bb, rooms, 20);
    for (i = 0; i < n; i++) {
        float h = moveFindFloorRoom(rooms[i], testpos, 0, 0);
        if (h > best) {
            room = rooms[i];
            best = h;
        }
    }
    if (best != moveFloorConsts[0]) {
        int cur = room;
        int prev = 0;
        int next = 0;
        p[0] = pos[0];
        p[1] = best;
        p[2] = pos[2];
        dir[0] = pos[0] - p[0];
        dir[1] = pos[1] - p[1];
        dir[2] = pos[2] - p[2];
        if (cur) {
            do {
                next = bgPortalCrossed(p, dir, cur, prev, 0);
                prev = cur;
                cur = next;
            } while (next != prev);
        }
        room = next;
    }
    if (room > 0) {
        lastfloorheight_s = best;
    }
    return room;
}

float moveFindFloor(float *pos, int *pflags, void **pprop, float yoff, float rad) {
    float testpos[3];
    float bb[6];
    int rooms[24];
    int i;
    int bestflags = 0;
    void *bestprop = 0;
    float best = lastfloorheight[2];
    int n;
    bb[0] = pos[0] - rad;
    bb[3] = pos[0] + rad;
    bb[1] = pos[1];
    bb[4] = pos[1] + yoff;
    bb[2] = pos[2] - rad;
    bb[5] = pos[2] + rad;
    n = bgFloorBBIntersectionXZ(bb, rooms, 20);
    testpos[0] = pos[0];
    testpos[1] = pos[1] + yoff;
    testpos[2] = pos[2];
    for (i = 0; i < n; i++) {
        int fl = 0;
        void *pr = 0;
        float h = moveFindFloorRoom(rooms[i], testpos, &fl, &pr);
        if (h > best) {
            best = h;
            bestflags = fl;
            bestprop = pr;
        }
    }
    if (pflags) *pflags = bestflags;
    if (pprop) *pprop = bestprop;
    return bestflags ? best : -1.0f;
}

__asm__(".include \"asm/fn/DistFromWallSq.s\"");
__asm__(".include \"asm/fn/MoveTestWall.s\"");
__asm__(".include \"asm/fn/moveTest.s\"");
__asm__(".include \"asm/fn/moveTestDoSlide.s\"");
__asm__(".include \"asm/fn/moveCylGfx.s\"");
__asm__(
    "\t.pushsection .text,\"ax\",@progbits\n"
    "\t.p2align 3\n"
    "\t.popsection\n"
);
