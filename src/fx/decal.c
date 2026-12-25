#include "../../include/decal_layout.h"
#include "../../include/decal.h"
/* TimeSplitters (USA) v2.00, fx/decal.c. */
#include "../../include/bg.h"
#include "../../include/boss.h"
#include "../../include/lv.h"
#include "../../include/preload.h"

/* Return type unconfirmed: decalRemoveDecal ends with a jal to this function and then returns, and this
   compiler makes that sequence only when the call's value is returned; otherwise it makes a tail call. */
int decalRemoveFromDrawList(Decal *d);
int dlSetZB(int zb);
int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);
void decalDraw(Decal *d, float alpha);
void decalRestart(void);
void *memAlloc(int size, int align);
#include "../../include/fx.h"


/** The twelve bullet mark textures: two plain holes, three burns, five glass cracks and two paint splats. */
DecalTex s_DecalTextures[12] __attribute__((section(".data"))) = {
    {-1, 0.12f, "host0:textures/misc/Bullethole_stone01.qpm"},
    {-1, 0.12f, "host0:textures/misc/Bullethole_stone03.qpm"},
    {-1, 0.5f, "host0:textures/misc/Burnmark01.qpm"},
    {-1, 0.5f, "host0:textures/misc/Burnmark02.qpm"},
    {-1, 0.5f, "host0:textures/misc/Burnmark03.qpm"},
    {-1, 0.075f, "host0:textures/misc/bullethole_glass01a.qpm"},
    {-1, 0.075f, "host0:textures/misc/bullethole_glass02a.qpm"},
    {-1, 0.075f, "host0:textures/misc/bullethole_glass03.qpm"},
    {-1, 0.075f, "host0:textures/misc/bullethole_glass04.qpm"},
    {-1, 0.075f, "host0:textures/misc/bullethole_glass05.qpm"},
    {-1, 0.3f, "host0:textures/misc/paintball_splat_white.qpm"},
    {-1, 0.3f, "host0:textures/misc/paintball_splat_white2.qpm"},
};

/** Read and write positions of the pending request ring s_DecalCreateList. */
int s_DecalCreateListRead __attribute__((section(".sdata"))) = 0;
int s_DecalCreateListWrite __attribute__((section(".sdata"))) = 0;
/** The mark pool, allocated by decalReset. */
Decal *s_Decals __attribute__((section(".sdata"))) = 0;
/** Pool slots owned by each group of 8 rooms. */
int s_DecalsToGroup __attribute__((section(".sdata"))) = 0;
/** Number of room groups in the current level. */
int s_NumGroups __attribute__((section(".sdata"))) = 0;
/** Pseudo room index used by marks on moving props; set to the room count. */
int s_MovingPropRoom __attribute__((section(".sdata"))) = 0;
#ifndef VERSION_US_1_1
/** Pool size for the current player count. */
int s_MaxNumDecals __attribute__((section(".sdata"))) = 500;
#endif

/** Ring of requests waiting for decalTick. */
DecalCreateItem s_DecalCreateList[15] __attribute__((section(".bss"))) = {{0}};
/** Next slot to reuse in each room group. */
#ifdef VERSION_US_1_1
int s_NextDecal[26] __attribute__((section(".bss"))) = {0};
#else
int s_NextDecal[27] __attribute__((section(".bss"))) = {0};
/** Head of the draw list of each room. */
Decal *s_pDecalDrawList[212] __attribute__((section(".bss"))) = {0};
#endif

/**
 * Preloads the textures used by decals.
 *
 * @behavior Queues the twelve names of s_DecalTextures for preload.
 */
void decalPreload(void) {
    int i;
    for (i = 0; i < 12; i++) {
        preloadAddTexName(s_DecalTextures[i].name, 0);
    }
}

/**
 * Frees every decal slot and empties the draw lists and the request queue.
 *
 * @behavior Sizes the room groups from bgNumRooms, marks all slots free and looks up the texture numbers. Outside US
 * 1.1 the slots per group are capped at 75.
 * @note decalPreload MUST have queued the textures first.
 */
void decalRestart(void) {
    int i;
    s_MovingPropRoom = bgNumRooms;
    s_NumGroups = (bgNumRooms + 8) / 8;
    if (s_NumGroups < 1) {
        s_NumGroups = 1;
    }
#ifdef VERSION_US_1_1
    s_DecalsToGroup = 500 / s_NumGroups;
#else
    s_DecalsToGroup = s_MaxNumDecals / s_NumGroups;
    if (s_DecalsToGroup > 75) {
        s_DecalsToGroup = 75;
    }
#endif
    for (i = 0; i < s_NumGroups; i++) {
        s_NextDecal[i] = 0;
    }
#ifdef VERSION_US_1_1
    for (i = 0; i < 500; i++) {
        s_Decals[i].room = -1;
    }
#else
    for (i = 211; i >= 0; i--) {
        s_pDecalDrawList[i] = 0;
    }
    for (i = 0; i < s_MaxNumDecals; i++) {
        s_Decals[i].room = -1;
        s_Decals[i].next = 0;
        s_Decals[i].prev = 0;
        s_Decals[i].drawRoom = 0;
    }
#endif
    for (i = 0; i < 12; i++) {
        s_DecalTextures[i].id = preloadGetTexName(s_DecalTextures[i].name)->loaded;
    }
    for (i = 14; i >= 0; i--) {
        s_DecalCreateList[i].target = 0;
    }
    s_DecalCreateListRead = 0;
    s_DecalCreateListWrite = 0;
}
#ifdef VERSION_US_1_1

/**
 * Allocates the decal pool for a new level (US 1.1).
 *
 * @behavior Allocates and zeroes 500 slots with memAlloc, then calls decalRestart.
 */
void decalReset(void) {
    s_Decals = memAlloc(500 * sizeof(Decal), 1);
    memset(s_Decals, 0, 500 * sizeof(Decal));
    decalRestart();
}
#else

/**
 * Allocates the decal pool for a new level.
 *
 * @behavior Picks 500, 400, 265 or 200 slots for 1 to 4 players, allocates and zeroes them, then calls decalRestart.
 */
void decalReset(void) {
    register unsigned int bytes __asm__("$2");
    switch (lvnumplayers) {
    case 1:
    default: s_MaxNumDecals = 500; break;
    case 2: s_MaxNumDecals = 400; break;
    case 3: s_MaxNumDecals = 265; break;
    case 4: s_MaxNumDecals = 200; break;
    }
    bytes = s_MaxNumDecals * sizeof(Decal);
    s_Decals = memAlloc(bytes, 1);
    memset(s_Decals, 0, sizeof(Decal) * s_MaxNumDecals);
    decalRestart();
}
#endif

/**
 * Drops the decal pool pointer.
 *
 * @behavior Clears s_Decals unless a level restart is pending.
 */
void decalEnd(void) {
    if (!restart) {
        s_Decals = 0;
    }
}

float sqrtf(float);
float hitTestDistancePointToLineSegmentSquared(float *, float *, float *, float *);

#define DIFF3(d, a, b) ((d)[0] = (a)[0] - (b)[0], (d)[1] = (a)[1] - (b)[1], (d)[2] = (a)[2] - (b)[2])
#define COPY3(d, s) ((d)[0] = (s)[0], (d)[1] = (s)[1], (d)[2] = (s)[2])
#define DOT3(a, b) ((a)[0] * (b)[0] + (a)[1] * (b)[1] + (a)[2] * (b)[2])
int obInstLineTest(void *, float *, float *, int, int, int);
#define CROSS3(d, a, b)                                                                                        \
    ((d)[0] = (a)[1] * (b)[2] - (a)[2] * (b)[1], (d)[1] = (a)[2] * (b)[0] - (a)[0] * (b)[2],                   \
     (d)[2] = (a)[0] * (b)[1] - (a)[1] * (b)[0])
#define SCALE3(d, s) ((d)[0] *= (s), (d)[1] *= (s), (d)[2] *= (s))
#define NORMALIZE(d)                                                                                           \
    {                                                                                                          \
        float inv = 1.0f / sqrtf(DOT3(d, d));                                                                  \
        SCALE3(d, inv);                                                                                        \
    }

#define INTERSECTION()                                                        \
    {                                                                         \
        float t;                                                              \
        DIFF3(delta, cur, prev);                                              \
        t = (DOT3(plane, a) - DOT3(plane, prev)) / DOT3(plane, delta);        \
        out[n][0] = prev[0] + t * delta[0];                                   \
        out[n][1] = prev[1] + t * delta[1];                                   \
        out[n][2] = prev[2] + t * delta[2];                                   \
        n++;                                                                  \
    }
#define RECORD_EDGE()                                                         \
    if (edges && first && used < 8) {                                                \
        edges[used].from = i;                                                 \
        edges[used].to = next;                                                \
        first = 0;                                                            \
        used++;                                                               \
    }

/* The EE compiler spills these loop temporaries in a different order.
   Keep each reload paired with its store, as in particle.c. */
#define DECAL_SLOT(from, to) \
    ".ifc \\addr," #from "($sp)\n\\op \\reg," #to "($sp)\n" \
    "decalSlots \\op\n.exitm\n.endif\n"
#define DECAL_SLOTS(map) \
    __asm__(".macro decalSlots op\n" \
            ".macro \\op reg,addr\n.purgem \\op\n" map \
            "\\op \\reg,\\addr\ndecalSlots \\op\n.endm\n.endm\n" \
            "decalSlots sw\ndecalSlots lw")
#define END_DECAL_SLOTS __asm__(".purgem sw\n.purgem lw\n.purgem decalSlots")

#ifdef VERSION_US_1_1
DECAL_SLOTS(DECAL_SLOT(372, 356) DECAL_SLOT(348, 372) DECAL_SLOT(352, 376)
            DECAL_SLOT(368, 352) DECAL_SLOT(340, 364) DECAL_SLOT(376, 360)
            DECAL_SLOT(344, 368) DECAL_SLOT(364, 340) DECAL_SLOT(356, 344)
            DECAL_SLOT(360, 348));
#else
/* Keep the edge origin in f11 and f13 across normalization. */
__asm__(".macro decalOrigin\n"
        ".macro l.s dst,addr\n.purgem l.s\n"
        ".ifc \\dst,$f13\nl.s $f11,\\addr\n"
        ".else\n.ifc \\dst,$f11\nl.s $f13,\\addr\n"
        ".else\nl.s \\dst,\\addr\n.endif\n.endif\ndecalOrigin\n.endm\n.endm\n"
        ".macro decalAxis op\n.macro \\op dst,x,y\n.purgem \\op\n"
        ".ifc \\y,$f13\n\\op \\dst,\\x,$f11\n"
        ".else\n.ifc \\y,$f11\n\\op \\dst,\\x,$f13\n"
        ".else\n\\op \\dst,\\x,\\y\n.endif\n.endif\ndecalAxis \\op\n.endm\n.endm\n"
        "decalOrigin\ndecalAxis sub.s\ndecalAxis mul.s");
#endif

/* On entering the polygon, calculate the next output offset while the
   intersection's Z component is in flight. */
#define DECAL_PIN(op, args) ".macro " #op " " #args "\n.purgem " #op "\n"
__asm__(".macro div.s scale:vararg\n.purgem div.s; div.s \\scale\n"
        ".macro div.s leave:vararg\n.purgem div.s; div.s \\leave\n"
        ".macro div.s enter:vararg\n.purgem div.s; div.s \\enter\n"
#ifndef VERSION_US_1_1
        ".purgem l.s\n.purgem sub.s\n.purgem mul.s\n"
#endif
        DECAL_PIN(add.s, x:vararg) "add.s \\x\n"
        DECAL_PIN(add.s, y:vararg) "add.s \\y\n"
        DECAL_PIN(add.s, z:vararg)
        DECAL_PIN(s.s, storeZ:vararg)
        DECAL_PIN(mult, offset:vararg)
        "mult \\offset\nadd.s \\z\ns.s \\storeZ\n"
        DECAL_PIN(l.s, loadX:vararg)
        DECAL_PIN(addu, address:vararg)
        "addu \\address\nl.s \\loadX\n"
        ".endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm\n");
#undef DECAL_PIN

/**
 * Clips a decal to a surface polygon and assigns its texture coordinates.
 *
 * @behavior Cuts the quad by each polygon edge, keeping the inner side, writes the result into d and records the edges
 * that cut it.
 * @hazard The clip buffers hold 8 vertices and are not bounds checked.
 * @param d Decal holding the unclipped quad; receives the clipped points, texture coordinates and count.
 * @param normal Surface normal.
 * @param u Corner index, 0 to 3, choosing the quad side that u is measured from.
 * @param v Corner index, 0 to 3, choosing the quad side that v is measured from.
 * @param vertices Vertex positions of the surface.
 * @param indices Vertex indices of the polygon.
 * @param count Number of indices.
 * @param edges Receives up to 8 cutting edges, ended by from -1 when shorter; MAY be null.
 * @return Nonzero when at least 3 vertices remain.
 */
int decalClipToPoly(Decal *d, float *normal, int u, int v, Point *vertices, u8 *indices, int count, Edge *edges) {
    Point buffer[2][8], us[2], vs[2], plane, side, offset, delta;
    Point *in = buffer[0], *out = buffer[1];
    int size = 4, used = 0, i, j;
    float width, height;
    float x, y, z;
#define SIDE_LENGTH(result, corner)                  \
    {                                                \
        x = d->point[0][0] - d->point[corner][0];   \
        y = d->point[0][1] - d->point[corner][1];   \
        z = d->point[0][2] - d->point[corner][2];   \
        result = x * x + y * y + z * z;             \
    }
    if (u == 1 || u == 3)
        SIDE_LENGTH(width, 1)
    else
        SIDE_LENGTH(width, 3)
    if (v == 1 || v == 3)
        SIDE_LENGTH(height, 1)
    else
        SIDE_LENGTH(height, 3)
#undef SIDE_LENGTH
    for (i = 0; i < size; i++) {
        float *p = (float *)((int)(i * 2 + i) * 4 + (int)in);
        COPY3(p, d->point[i]);
    }

    /* Clip against each polygon edge, keeping the half plane facing inward. */
    for (i = 0; i < count; i++) {
        int next = (i + 1) % count;
        float *a = vertices[indices[i]], *b = vertices[indices[next]];
        float *prev, *cur;
        int first = 1, n, inside, wasInside;
        DIFF3(side, b, a);
        CROSS3(plane, side, normal);
        NORMALIZE(plane);
        n = 0;
        prev = in[(unsigned)(size - 1)];
        DIFF3(offset, prev, a);
        wasInside = DOT3(offset, plane) <= 0;
        for (j = 0; j < size; j++) {
            cur = in[j];
            DIFF3(offset, cur, a);
            inside = DOT3(offset, plane) <= 0;
            if (wasInside) {
                if (inside) {
                    COPY3(out[n], cur);
                    n++;
                } else {
                    INTERSECTION();
                    RECORD_EDGE();
                }
            } else if (inside) {
                INTERSECTION();
                asm("" : : : "memory");
                COPY3(out[n], cur);
                n++;
                RECORD_EDGE();
            }
            wasInside = inside;
            prev = cur;
        }
        size = n;
        in = in == buffer[0] ? buffer[1] : buffer[0];
        out = out == buffer[0] ? buffer[1] : buffer[0];
    }

    /* Measure texture coordinates from the original sides of the quad. */
#ifdef VERSION_US_1_1
    COPY3(us[0], d->point[u]);
    COPY3(us[1], d->point[(u + 1) % 4]);
    COPY3(vs[0], d->point[v]);
    COPY3(vs[1], d->point[(v + 1) % 4]);
#else
    COPY3(us[0], d->point[(u + 3) % 4]);
    COPY3(us[1], d->point[u]);
    COPY3(vs[0], d->point[(v + 3) % 4]);
    COPY3(vs[1], d->point[v]);
#endif
    for (i = 0; i < size; i++) {
        float *p;
#ifdef VERSION_US_1_1
        p = in[i];
#else
        if (i & 1)
            p = in[(unsigned)(i / 2 + 1)];
        else
            p = in[(size - i / 2) % size];
#endif
        COPY3(d->point[i], p);
        d->uv[i][0] = sqrtf(hitTestDistancePointToLineSegmentSquared(p, us[0], us[1], 0) / width);
        d->uv[i][1] = sqrtf(hitTestDistancePointToLineSegmentSquared(p, vs[0], vs[1], 0) / height);
        if (d->uv[i][0] < 0) d->uv[i][0] = 0;
        if (d->uv[i][0] > 1) d->uv[i][0] = 1;
        if (d->uv[i][1] < 0) d->uv[i][1] = 0;
        if (d->uv[i][1] > 1) d->uv[i][1] = 1;
    }
    d->count = size;
    if (edges && used < 8)
        edges[used].from = -1;
    if (d->count < 3)
        return 0;
    return 1;
}
#ifdef VERSION_US_1_1
END_DECAL_SLOTS;
#else
__asm__(".purgem decalOrigin\n.purgem decalAxis");
#endif
#undef INTERSECTION
#undef RECORD_EDGE

/**
 * Gets the room a prop belongs to for decal purposes.
 *
 * @behavior Maps moving props (type 256) to the pseudo room s_MovingPropRoom.
 * @param p The prop.
 * @return The room index.
 */
int decalGetRoomFromProp(Prop *p) {
    return (p->type == 256) ? s_MovingPropRoom : p->room;
}

#ifndef VERSION_US_1_1

/**
 * Links a decal into the draw list of a room.
 *
 * @behavior Puts d at the head of the list and recomputes the alpha of every slot in the room group, fading those next
 * due for reuse.
 * @param d Unlinked decal.
 * @param room Room index.
 */
void decalAddToDrawList(Decal *d, int room) {
    int group = room / 8;
    int start = group * s_DecalsToGroup;
    int i;
    if (s_pDecalDrawList[room]) {
        s_pDecalDrawList[room]->prev = d;
        d->next = s_pDecalDrawList[room];
    }
    d->drawRoom = room;
    s_pDecalDrawList[room] = d;
    d = &s_Decals[start];
    for (i = 0; i < s_DecalsToGroup; i++, d++) {
        int age = (s_DecalsToGroup + i - s_NextDecal[group]) % s_DecalsToGroup;
        d->alpha = age <= 10 ? age * 0.1f : 1.0f;
    }
}

/**
 * Unlinks a decal from its room draw list.
 *
 * @behavior Fixes the neighbour links or the list head and sets drawRoom to 0.
 * @param d Decal to remove.
 * @return Unspecified, no value is set; callers MUST NOT use it.
 */
int decalRemoveFromDrawList(Decal *d) {
    if (d->next == 0 && d->prev == 0) {
        if (d->drawRoom > 0 && s_pDecalDrawList[d->drawRoom] == d) {
            s_pDecalDrawList[d->drawRoom] = 0;
        }
    } else if (d->prev == 0) {
        s_pDecalDrawList[d->drawRoom] = d->next;
        d->next->prev = 0;
        d->next = 0;
    } else if (d->next == 0) {
        d->prev->next = 0;
        d->prev = 0;
    } else {
        d->next->prev = d->prev;
        d->prev->next = d->next;
        d->prev = 0;
        d->next = 0;
    }
    d->drawRoom = 0;
}
#endif

ObInstance *obGetLastHitInst(int *, int *, int *);
void matrixRotZXY(float *, float, float, float);
void matrixRotY(float *, float);
void sceVu0InversMatrix(float *, float *);
void sceVu0CopyMatrix(float *, float *);
void matrixVecMul(float *, float *);
#define CORNER(i, op, axis, a, b)                                                                              \
    {                                                                                                          \
        corners[i][0] = d->point[i][0] = pos[0] op axis[0];                                                    \
        corners[i][1] = d->point[i][1] = pos[1] op axis[1];                                                    \
        corners[i][2] = d->point[i][2] = pos[2] op axis[2];                                                    \
        uv[i][0] = d->uv[i][0] = (u == a || u == b) ? 0.0f : 1.0f;                                             \
        uv[i][1] = d->uv[i][1] = (v == a || v == b) ? 0.0f : 1.0f;                                             \
    }

/**
 * Fills the next slot of a room group with a new mark.
 *
 * @behavior Builds a square around pos, clips it to the polygon and, on success, advances the group ring. Keeps the
 * whole square when all four corners hit the prop model.
 * @hazard With non null edges and a cut polygon, prop MUST be non null.
 * @param tex Index into s_DecalTextures.
 * @param u Corner index, 0 to 3, that orients the u coordinate.
 * @param v Corner index, 0 to 3, that orients the v coordinate.
 * @param scale Size factor applied to the texture base size.
 * @param colour Packed 24 bit tint.
 * @param prop Prop the mark sticks to, or null. A type 2 prop is not stored.
 * @param part Prop part matrix index; stored only with a prop.
 * @param room Room index.
 * @param pos Impact position.
 * @param normal Surface normal.
 * @param vertices Vertex positions of the surface.
 * @param indices Vertex indices of the polygon.
 * @param count Number of indices.
 * @param edges Receives the cutting edges; MAY be null.
 * @return The slot index, or -1 when clipping leaves no visible area.
 */
int decalAddNewDecal(int tex, int u, int v, float scale, int colour, Prop *prop, int part, int room,
                     float *pos, float *normal, Point *vertices, u8 *indices, int count, Edge *edges) {
    int invalid = -1;
    int group = room / 8;
    int index = group * s_DecalsToGroup + s_NextDecal[group];
    float radius = s_DecalTextures[tex].f * scale;
    Decal *d = &s_Decals[index];
    Point up = {0, 1, 0}, sum, right, diff, down, corners[4];
    float uv[4][2], dot;
#ifndef VERSION_US_1_1
    /* Keep the sentinel live across removal. */
    asm("" : "+r"(invalid));
    decalRemoveFromDrawList(d);
#endif
    if (prop && prop->type != 2) {
#ifdef VERSION_US_1_1
        /* The earlier layout reloads the owner after testing its type. */
        asm("" : : "r"(part), "r"(invalid) : "$4");
#else
        asm("" : : "r"(part));
#endif
        d->part = part;
        d->prop = prop;
    } else {
        d->part = invalid;
        d->prop = 0;
    }
#ifndef VERSION_US_1_1
    d->alphaScale = 1;
#endif
    d->alpha = 1;
    d->room = s_DecalTextures[tex].id;
    d->colour = colour;
#ifdef VERSION_US_1_1
    d->group = room;
#else
    d->drawRoom = room;
#endif
    /* Choose a reference axis away from the surface normal. */
    dot = DOT3(up, normal);
    dot = dot >= 0 ? dot : -dot;
    if (dot > 0.70710678) {
        up[0] = 1;
        up[1] = 0;
    }
    CROSS3(right, normal, up);
    NORMALIZE(right);
    CROSS3(down, normal, right);
    NORMALIZE(down);
    sum[0] = right[0] + down[0];
    sum[1] = right[1] + down[1];
    sum[2] = right[2] + down[2];
    NORMALIZE(sum);
    DIFF3(diff, right, down);
    NORMALIZE(diff);
    SCALE3(sum, radius);
    SCALE3(diff, radius);
    d->count = 4;
    CORNER(0, -, diff, 0, 1);
    CORNER(1, -, sum, 1, 2);
    CORNER(2, +, diff, 2, 3);
    CORNER(3, +, sum, 0, 3);
#ifdef VERSION_US_1_1
    COPY3(d->centre, pos);
    COPY3(d->normal, normal);
#endif
    if (decalClipToPoly(d, normal, u, v, vertices, indices, count, edges)) {
        if (edges && edges[0].from >= 0) {
            Point start, dir;
            int hit[4], i, j, all = 1;
            dir[0] = -normal[0] * 0.08f;
            dir[1] = -normal[1] * 0.08f;
            dir[2] = -normal[2] * 0.08f;
            for (i = 0; i < 4; i++) {
                start[0] = corners[i][0] + normal[0] * 0.04f;
                start[1] = corners[i][1] + normal[1] * 0.04f;
                start[2] = corners[i][2] + normal[2] * 0.04f;
                hit[i] = obInstLineTest(prop->ob, start, dir, 0, 0, 0);
                if (!hit[i])
                    all = 0;
            }
            /* Keep the whole quad when all four corners hit the model. */
            if (all) {
                edges[0].from = -1;
                for (i = 0; i < 4; i++) {
#ifdef VERSION_US_1_1
                    j = i;
#else
                    if (i & 1)
                        j = i / 2 + 1;
                    else
                        j = (4 - i / 2) % 4;
#endif
                    COPY3(d->point[i], corners[j]);
                    d->uv[i][0] = uv[j][0];
                    d->uv[i][1] = uv[j][1];
                }
            }
        }
        s_NextDecal[group] = (s_NextDecal[group] + 1) % s_DecalsToGroup;
#ifndef VERSION_US_1_1
        decalAddToDrawList(d, d->drawRoom);
#endif
        return index;
    }
    d->room = -1;
    return -1;
}

#undef CORNER

int bgLineTest(int, const float *, const float *, int, float *, float *, int *, int, void *, int *);

/**
 * Queues a mark request for the prop instance hit last.
 *
 * @behavior Stores the hit in prop space in s_DecalCreateList and commits it only if a short background line test
 * through pos succeeds. A full ring drops its oldest request.
 * @param kind Bullet decal type.
 * @param prop Prop that was hit; null and unsupported types are ignored.
 * @param pos Impact position.
 * @param normal Surface normal.
 */
void decalNewDecalMain(int kind, Prop *prop, float *pos, float *normal)
{
    float start[3], delta[3];
    DecalCreateItem *item;
    ObInstance *target;
    ObPart *part;
    if (!prop || (prop->flags10 & 0x400))
        return;
    switch (prop->type) {
    case 1:
    case 2:
    case 4:
    case 128:
    case 256:
    case 512:
        break;
    default:
        return;
    }
    if ((s_DecalCreateListWrite + 1) % 15 == s_DecalCreateListRead)
        s_DecalCreateListRead = (s_DecalCreateListRead + 1) % 15;
    item = &s_DecalCreateList[s_DecalCreateListWrite];
    item->kind = kind;
    target = obGetLastHitInst(&item->part, &item->face, &item->index);
    item->target = target;
    part = (ObPart *)target->model - target->model->numparts + item->part;
    item->pos[0] = pos[0];
    item->pos[1] = pos[1];
    item->pos[2] = pos[2];
    item->normal[0] = normal[0];
    item->normal[1] = normal[1];
    item->normal[2] = normal[2];
    if (prop->type != 2) {
        float matrix[16] __attribute__((aligned(16)));
        float inverse[16] __attribute__((aligned(16)));
        float scale;
        if (prop->mode == 2)
            matrixRotZXY(matrix, prop->pitch * 3.14159274f / 180, prop->yaw * 3.14159274f / 180, prop->rollOffset * 3.14159274f / 180);
        else
            matrixRotY(matrix, prop->yaw * 3.14159274f / 180);
        item->pos[0] -= prop->pos[0];
        item->pos[1] -= prop->pos[1];
        item->pos[2] -= prop->pos[2];
        sceVu0InversMatrix(inverse, matrix);
        matrixVecMul(inverse, item->pos);
        matrixVecMul(inverse, item->normal);
        if (item->target->mtx && part->matrix >= 0) {
            sceVu0CopyMatrix(matrix, ((float (*)[16])item->target->mtx)[part->matrix]);
            item->pos[0] -= matrix[12];
            item->pos[1] -= matrix[13];
            item->pos[2] -= matrix[14];
            matrix[12] = 0;
            matrix[13] = 0;
            matrix[14] = 0;
            sceVu0InversMatrix(inverse, matrix);
            matrixVecMul(inverse, item->pos);
            matrixVecMul(inverse, item->normal);
        }
        scale = 1.0f / sqrtf(item->normal[0] * item->normal[0] + item->normal[1] * item->normal[1] + item->normal[2] * item->normal[2]);
        item->normal[0] *= scale;
        item->normal[1] *= scale;
        item->normal[2] *= scale;
    }
    start[0] = pos[0] + normal[0] * 0.1f;
    start[1] = pos[1] + normal[1] * 0.1f;
    start[2] = pos[2] + normal[2] * 0.1f;
    delta[0] = normal[0] * -0.2f;
    delta[1] = normal[1] * -0.2f;
    delta[2] = normal[2] * -0.2f;
    if (bgLineTest(prop->room, start, delta, 0, 0, 0, 0, 8, 0, 0))
        s_DecalCreateListWrite = (s_DecalCreateListWrite + 1) % 15;
}

/* Probes half a unit from pos along (x, y, z) and queues a mark for a surface no earlier probe hit. It stays a
   macro so that decalNewDecal holds all six probes unrolled. */
#define DECAL_PROBE(x, y, z)                                                                                  \
    {                                                                                                         \
        delta[0] = (x);                                                                                       \
        delta[1] = (y);                                                                                       \
        delta[2] = (z);                                                                                       \
        hit = (Prop *)bgLineTest(room, pos, delta, 0, point, direction, 0, 56, 0, 0);                         \
        if (hit) {                                                                                            \
            int fresh = 1, i;                                                                                 \
            targets[count] = obGetLastHitInst(&parts[count], &faces[count], &indices[count]);                 \
            for (i = 0; i < count; i++) {                                                                     \
                if (targets[count] == targets[i] && parts[count] == parts[i] && faces[count] == faces[i] &&   \
                    indices[count] == indices[i]) {                                                           \
                    fresh = 0;                                                                                \
                    break;                                                                                    \
                }                                                                                             \
            }                                                                                                 \
            if (fresh) {                                                                                      \
                count++;                                                                                      \
                decalNewDecalMain(kind, hit, point, direction);                                               \
            }                                                                                                 \
        }                                                                                                     \
    }

/**
 * Tells whether a bullet decal type is placed by probing around the impact.
 *
 * @behavior Returns 1 for types 8 to 18 and 0 for every other type.
 * @param kind Bullet decal type.
 * @return Nonzero when the type probes the surrounding surfaces.
 */
static inline int decalProbesSurfaces(int kind)
{
    switch (kind) {
    case 8 ... 18:
        return 1;
    }
    return 0;
}

/**
 * Requests the marks of one bullet impact.
 *
 * @behavior Types 8 to 18 probe half a unit along both directions of each axis and queue a mark for each distinct
 * surface found. Other types queue one mark on prop.
 * @param kind Bullet decal type.
 * @param room Room searched by the probes.
 * @param prop Prop that was hit, or null.
 * @param pos Impact position; the probing types shift it 0.01 along normal when prop is non null.
 * @param normal Surface normal.
 */
void decalNewDecal(int kind, int room, Prop *prop, float *pos, float *normal)
{
    float delta[3], point[3], direction[3];
    ObInstance *targets[6];
    int parts[6], faces[6], indices[6];
    Prop *hit;
    int count;

    if (decalProbesSurfaces(kind)) {
        count = 0;
        if (prop) {
            pos[0] += normal[0] * 0.01f;
            pos[1] += normal[1] * 0.01f;
            pos[2] += normal[2] * 0.01f;
        }
        DECAL_PROBE(0.5f, 0, 0);
        DECAL_PROBE(-0.5f, 0, 0);
        DECAL_PROBE(0, 0.5f, 0);
        DECAL_PROBE(0, -0.5f, 0);
        DECAL_PROBE(0, 0, 0.5f);
        DECAL_PROBE(0, 0, -0.5f);
    } else {
        decalNewDecalMain(kind, prop, pos, normal);
    }
}
#undef DECAL_PROBE
unsigned int newrnd(void);

/**
 * Looks up texture, scale and colour for a bullet decal type.
 *
 * @behavior Picks a random texture within the type range. With cheat bit 16 allowed, selected and unlocked, uses paint
 * splat textures and a colour per type.
 * @param type Bullet decal type.
 * @param tex Receives the texture index.
 * @param scale Receives the size factor.
 * @param col Receives the packed colour, white without the cheat.
 */
void decalGetBulletTexScaleCol(int type, int *tex, float *scale, int *col) {
    switch (type) {
    case 2: case 3: case 4: default:
        *tex = newrnd() % 2;
        *scale = 1.0f;
        break;
    case 5: case 6: case 7:
        *tex = newrnd() % 3 + 2;
        *scale = 0.3f;
        break;
    case 8: case 9: case 10: case 11: case 12: case 13:
    case 14: case 15: case 16: case 17: case 18:
        *tex = newrnd() % 3 + 2;
        *scale = 1.0f;
        break;
    }
    if (allowedcheats & selectedcheats & unlockedcheats & 16) {
        *scale = 1.0f;
        switch (type) {
        case 2: default: *col = 0x3fff; break;
        case 3: *col = 0xff3f00; break;
        case 4: *col = 0xffff; break;
        case 5: *col = 0xff; break;
        case 6: *col = 0xff00; break;
        case 7: *col = 0xff0000; break;
        case 8: case 9: *col = 0xff003f; *scale = 2.0f; break;
        case 10: case 11: case 12: case 13: *col = 0xff00ff; *scale = 2.0f; break;
        case 14: case 15: case 16: *col = 0x3fff00; *scale = 2.0f; break;
        case 17: case 18: *col = 0xffff00; *scale = 2.0f; break;
        }
        *tex = newrnd() % 2 + 10;
    } else {
        *col = 0xffffff;
    }
}

/**
 * Creates a glass crack decal at once.
 *
 * @behavior Picks one of the five glass textures and calls decalAddNewDecal without a prop or edge record. The paint
 * cheat replaces the texture and colour.
 * @param type Bullet decal type, used only by the cheat.
 * @param room Room index.
 * @param pos Impact position.
 * @param normal Surface normal.
 * @param vertices Pane vertices.
 * @param count Number of vertices; at most 10 are used.
 * @return The slot index, or -1.
 */
int decalNewGlassDecal(int type, int room, float *pos, float *normal, Point *vertices, int count) {
    int tex = newrnd() % 5 + 5;
    int a = newrnd() % 4;
    int b;
    float scale;
    int col;
    if (a == 0 || a == 2)
        b = (newrnd() % 2) * 2 + 1;
    else
        b = (newrnd() % 2) * 2;
    {
        u8 list[10] = {0,1,2,3,4,5,6,7,8,9};
        int white = 0xffffff;
        if (count > 10) count = 10;
        scale = 1.0f;
        col = white;
        if (allowedcheats & selectedcheats & unlockedcheats & 16)
            decalGetBulletTexScaleCol(type, &tex, &scale, &col);
        return decalAddNewDecal(tex, a, b, scale, col, 0, 0, room, pos, normal, vertices, list, count, 0);
    }
}
#ifdef VERSION_US_1_1
/* With an int return type $2 stays live at the return, and the compiler no longer fills the delay slot as the
   program does. */

/**
 * Frees one decal slot (US 1.1).
 *
 * @behavior Marks the slot free; negative indices are ignored.
 * @hazard There is no upper bound check.
 * @param idx Slot index.
 */
void decalRemoveDecal(int idx) {
    if (idx >= 0) {
        s_Decals[idx].room = -1;
    }
}
#else
/* Return type unconfirmed, see decalRemoveFromDrawList. */

/**
 * Frees one decal slot.
 *
 * @behavior Marks the slot free and unlinks it from its draw list; out of range indices are ignored.
 * @param idx Slot index.
 * @return Unspecified; callers MUST NOT use it.
 */
int decalRemoveDecal(int idx) {
    if (idx < s_MaxNumDecals && idx >= 0) {
        s_Decals[idx].room = -1;
        return decalRemoveFromDrawList(&s_Decals[idx]);
    }
}
#endif

/**
 * Removes every decal and queued request of a prop.
 *
 * @behavior Frees matching slots, unlinking them outside US 1.1, and cancels queued requests that target the prop.
 * @param p Prop whose marks go.
 */
void decalRemoveDecalsFromProp(void *p) {
    int i;
#ifdef VERSION_US_1_1
    for (i = 0; i < 500; i++) {
        if (s_Decals[i].prop == p) {
            s_Decals[i].room = -1;
        }
    }
#else
    for (i = 0; i < s_MaxNumDecals; i++) {
        if (s_Decals[i].prop == p) {
            s_Decals[i].room = -1;
            decalRemoveFromDrawList(&s_Decals[i]);
        }
    }
#endif
    for (i = 0; i < 15; i++) {
        if (s_DecalCreateList[i].target != 0 && s_DecalCreateList[i].target->definition == p) {
            s_DecalCreateList[i].target = 0;
        }
    }
}

/**
 * Sets how opaque a decal draws.
 *
 * @behavior Writes the opacity factor of the slot.
 * @param idx Slot index; not bounds checked.
 * @param alpha Opacity factor.
 */
void decalSetAlphaScale(int idx, float alpha) {
#ifdef VERSION_US_1_1
    s_Decals[idx].alpha = alpha;
#else
    s_Decals[idx].alphaScale = alpha;
#endif
}

#define BOUNDS(k)                                      \
    if (a[k] < b[k]) {                                 \
        bounds[0][k] = a[k];                                 \
        bounds[1][k] = b[k];                                 \
    } else {                                           \
        bounds[0][k] = b[k];                                 \
        bounds[1][k] = a[k];                                 \
    }
#define ABSVAL(x) ((x) >= 0 ? (x) : -(x))
#define PARALLEL(x, y)                                 \
    CROSS3(cross, x, y);                               \
    cross[0] = ABSVAL(cross[0]);                       \
    cross[1] = ABSVAL(cross[1]);                       \
    cross[2] = ABSVAL(cross[2]);                       \
    if (cross[0] <= 0.01f && cross[1] <= 0.01f && cross[2] <= 0.01f)
#define ADD_HIT(p, f, k, position, direction)          \
    {                                                  \
        hits[total].part = p;                          \
        hits[total].face = f;                          \
        hits[total].index = k;                         \
        COPY3(hits[total].pos, position);              \
        COPY3(hits[total].normal, direction);          \
        total++;                                       \
    }

/* Pair the loop temporaries with their original frame slots. */
DECAL_SLOTS(DECAL_SLOT(728, 732) DECAL_SLOT(732, 728));

/**
 * Builds the marks of the oldest queued request.
 *
 * @behavior Processes at most one request per call: marks the hit polygon, then follows clipped edges onto adjacent
 * faces of the model, on up to 10 polygons.
 * @bug On US 1.1 a cancelled request is not skipped: the read index stays on it until new requests fill the ring.
 * @hazard A null face record would repeat the work loop without advancing.
 */
void decalTick(void) {
    Edge edges[8];
    DecalHit hits[10];
    Point pos, normal, bounds[2], side, plane, from, to, cross, delta;
    int tex, col;
    float scale;
    DecalCreateItem *item;
    int type, p, f, k;
    ObInstance *target;
    Prop *prop;
    PropObModel *header;
    ObPart *parts, *part;
    DecalFace *face;
    ObVifChunk *ranges;
    Point *vertices;
    int room, read, total, u, v;

    if (s_DecalCreateListRead == s_DecalCreateListWrite)
        return;
    item = &s_DecalCreateList[s_DecalCreateListRead];
    type = item->kind;
    target = item->target;
    p = item->part;
    f = item->face;
    k = item->index;
#ifndef VERSION_US_1_1
    s_DecalCreateListRead = (s_DecalCreateListRead + 1) % 15;
#endif
    if (!target)
        return;
    read = 0;
    total = 0;
    header = target->model;
    prop = (Prop *)target->definition;
    parts = (ObPart *)header - header->numparts;
    room = decalGetRoomFromProp(prop);
    u = newrnd() % 4;
    if (u == 0 || u == 2)
        v = (newrnd() % 2) * 2 + 1;
    else
        v = (newrnd() % 2) * 2;
    item->target = 0;
#ifdef VERSION_US_1_1
    s_DecalCreateListRead = (s_DecalCreateListRead + 1) % 15;
#endif
    COPY3(pos, item->pos);
    COPY3(normal, item->normal);
    decalGetBulletTexScaleCol(type, &tex, &scale, &col);
    ADD_HIT(p, f, k, pos, normal);

    /* Follow clipped edges onto adjacent faces of the model. */
    while (read < total) {
        ObGeometry *currentMesh;
        int e, i, j, n, m;
        p = hits[read].part;
        f = hits[read].face;
        k = hits[read].index;
        part = &parts[p];
        face = &((DecalFace *)part->bounds)[f];
        if (!face)
            continue;
        if (face->alternate) {
            ranges = &part->chunks[1][f];
            currentMesh = &part->geometry[1];
        } else {
            ranges = &part->chunks[0][f];
            currentMesh = &part->geometry[0];
        }
        vertices = currentMesh->xyz + ranges->start;

        {
            int result = decalAddNewDecal(tex, u, v, scale, col, prop,
                                          target->mtx && part->matrix >= 0 ? part->matrix : -1,
                                          room, hits[read].pos, hits[read].normal, vertices,
                                          face->polys[k].indices, face->polys[k].count, edges);
            read++;
            if (result < 0)
                continue;
        }

        e = 0;
        while (e < 8 && edges[e].from >= 0 && total < 10) {
            float *a = vertices[face->polys[k].indices[edges[e].from]];
            float *b = vertices[face->polys[k].indices[edges[e].to]];
            e++;
            DIFF3(side, a, b);
            BOUNDS(0);
            BOUNDS(1);
            BOUNDS(2);
            for (i = 0; i < header->numparts && total < 10; i++) {
                ObPart *candidate = &parts[i];
                DecalFace *other = (DecalFace *)candidate->bounds;
                ObVifChunk *range;
                ObGeometry *mesh;
                if (!other)
                    continue;
                if (other->alternate) {
                    range = candidate->chunks[1];
                    mesh = &candidate->geometry[1];
                } else {
                    range = candidate->chunks[0];
                    mesh = &candidate->geometry[0];
                }
                if ((unsigned short)candidate->visibilityMask && !(target->flags & (unsigned short)candidate->visibilityMask))
                    continue;
                if (!range)
                    continue;
                for (j = 0; range->format >= 0 && total < 10; range++, other++, j++) {
                    Point *points;
                    if (!(bounds[0][0] <= other->max[0] && bounds[1][0] >= other->min[0] &&
                          bounds[0][1] <= other->max[1] && bounds[1][1] >= other->min[1] &&
                          bounds[0][2] <= other->max[2] && bounds[1][2] >= other->min[2]))
                        continue;
                    points = mesh->xyz + range->start;
                    for (n = 0; n < other->count && total < 10; n++) {
                        float dot, alignment;
                        int fresh = 1;
                        plane[0] = other->polys[n].normal[0] / 32767.0f;
                        plane[1] = other->polys[n].normal[1] / 32767.0f;
                        plane[2] = other->polys[n].normal[2] / 32767.0f;
                        dot = DOT3(plane, side);
                        if (!(ABSVAL(dot) <= 0.01f))
                            continue;
                        NORMALIZE(plane);
                        alignment = DOT3(plane, normal);
                        if (!(alignment >= 0.7f))
                            continue;
                        for (m = 0; m < total; m++) {
                            if (hits[m].part == i && hits[m].face == j && hits[m].index == n) {
                                fresh = 0;
                                break;
                            }
                        }
                        if (!fresh)
                            continue;
                        for (m = 0; m < other->polys[n].count; m++) {
                            float *c = points[other->polys[n].indices[m]];
                            float *d = points[other->polys[n].indices[(m + 1) % other->polys[n].count]];
                            int match = 0, sameA = 0, sameB = 0;
                            DIFF3(from, c, b);
                            DIFF3(to, d, a);
                            if (from[0] == 0 && from[1] == 0 && from[2] == 0)
                                sameA = 1;
                            if (to[0] == 0 && to[1] == 0 && to[2] == 0)
                                sameB = 1;
                            if (sameA) {
                                if (sameB)
                                    match = 1;
                                else {
                                    PARALLEL(side, to)
                                        match = 1;
                                }
                            } else if (sameB) {
                                PARALLEL(side, from)
                                    match = 1;
                            } else {
                                PARALLEL(from, to)
                                    if (DOT3(from, to) <= 0)
                                        match = 1;
                            }
                            if (match) {
                                if (alignment >= 0.999999f) {
                                    ADD_HIT(i, j, n, pos, plane);
                                    break;
                                } else if (alignment >= 0.7f) {
                                    float distance;
                                    DIFF3(delta, pos, c);
                                    distance = -DOT3(delta, plane);
                                    hits[total].part = i;
                                    hits[total].face = j;
                                    hits[total].index = n;
                                    hits[total].pos[0] = pos[0] + distance * plane[0];
                                    hits[total].pos[1] = pos[1] + distance * plane[1];
                                    hits[total].pos[2] = pos[2] + distance * plane[2];
                                    COPY3(hits[total].normal, plane);
                                    total++;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
END_DECAL_SLOTS;
#undef DECAL_SLOT
#undef DECAL_SLOTS
#undef END_DECAL_SLOTS
#undef ADD_HIT
#undef PARALLEL
#undef ABSVAL
#undef BOUNDS
#undef NORMALIZE
#undef CROSS3
#undef SCALE3
#undef DOT3
#undef COPY3
#undef DIFF3

void matrixVecMulAligned(float *, float *);
int ilinkGetNumLocalPlayers(void);
void matrixTransRotZXY(float *, float, float, float, float, float, float);
void matrixTransRotY(float *, float, float, float, float);
void sceVu0MulMatrix(float *, float *, float *);
void matrixVec3Mul4Aligned(float *, float *, float *);
void dlSelectTextureKick(int);
void *memdbAlloc(int);

/**
 * Appends a DMA reference tag to the display list.
 *
 * @behavior Writes a ref tag at gfxtag and advances the cursor. The data MUST stay valid until the DMA has read it.
 * @param addr Packet data.
 * @param count Length in quadwords.
 */
static __inline__ void decalRef(void *addr, int count)
{
    gfxtag->id = 48;
    gfxtag->next = addr;
    gfxtag->qwc = count;
    gfxtag++;
}

#ifdef VERSION_EU
#define DECAL_Y 30720
#else
#define DECAL_Y 30976
#endif
#define DECAL_ABS(x) ((x) >= 0 ? (x) : -(x))

/**
 * Draws one decal as a textured polygon.
 *
 * @behavior Projects the vertices and queues a GS packet. Skips marks that are off screen, cross the depth range or
 * have a degenerate first edge.
 * @param d Decal to draw.
 * @param alpha Fade factor, multiplied with the opacity of the slot.
 */
void decalDraw(Decal *d, float alpha)
{
    float clip[8][4];
    int x[3], y[3];
#ifdef VERSION_US_1_1
    /* This edition offsets each vertex along the normal before projection. */
    float pos[4], world[16], offset[4], inv[8];
    float dx, dy, dz, distance;
#else
    float transform[16], world[16], part[16], inv[8];
    float *matrix;
#endif
    int i, skip = 1, outside = 0;
    unsigned int *p, colour;
    Prop *prop;
#ifdef VERSION_US_1_1
    float *part = 0;
#endif
    memset(x, 0, sizeof(x));
    memset(y, 0, sizeof(y));
    prop = d->prop;
#ifdef VERSION_US_1_1
    if (prop) {
#else
    if (prop && d->part >= 0) {
#endif
        if (prop->mode == 2) {
            matrixTransRotZXY(world, prop->pos[0], prop->pos[1], prop->pos[2],
                              prop->pitch * 3.1415927f / 180, prop->yaw * 3.1415927f / 180,
                              prop->rollOffset * 3.1415927f / 180);
        } else {
            matrixTransRotY(world, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.1415927f / 180);
        }
#ifdef VERSION_US_1_1
        if (d->part >= 0) part = ((float (*)[16])((Prop *)d->prop)->ob->mtx)[d->part];
        else part = 0;
    }
    pos[0] = d->centre[0];
    pos[1] = d->centre[1];
    pos[2] = d->centre[2];
    if (part) {
        matrixVecMulAligned(part, pos);
        matrixVecMulAligned(world, pos);
    }
    dx = currentplayer->camera.x - pos[0];
    dy = currentplayer->camera.y - pos[1];
    dz = currentplayer->camera.z - pos[2];
    distance = sqrtf(dx*dx + dy*dy + dz*dz);
    if (distance < 0.5f) distance = 0.5f;
    else if (distance > 40) distance = 40;
    distance -= 0.5f;
    if (distance < 2.5f) distance = distance * 0.00375000015f + 0.001f;
    else distance = distance * 0.00125f + 0.00725f;
    if (ilinkGetNumLocalPlayers() > 1) distance *= 2;
    offset[0] = distance * d->normal[0];
    offset[1] = distance * d->normal[1];
    offset[2] = distance * d->normal[2];
#else
        sceVu0MulMatrix(part, world, ((float (*)[16])((Prop *)d->prop)->ob->mtx)[d->part]);
        sceVu0MulMatrix(transform, currentplayer->combined, part);
        matrix = transform;
    } else {
        matrix = currentplayer->combined;
    }
#endif
    for (i = 0; i < d->count; i++) {
#ifdef VERSION_US_1_1
        pos[0] = d->point[i][0] + offset[0];
        pos[1] = d->point[i][1] + offset[1];
        pos[2] = d->point[i][2] + offset[2];
        if (part) {
            matrixVecMulAligned(part, pos);
            matrixVecMulAligned(world, pos);
        }
        matrixVec3Mul4Aligned(currentplayer->combined, pos, clip[i]);
#else
        matrixVec3Mul4Aligned(matrix, d->point[i], clip[i]);
        if (clip[i][2] < -clip[i][3] || clip[i][2] > clip[i][3]) {
            outside = 1;
            break;
        }
#endif
        if (clip[i][0] < -clip[i][3]) x[0] = 1;
        else if (clip[i][0] > clip[i][3]) x[2] = 1;
        else x[1] = 1;
        if (clip[i][1] < -clip[i][3]) y[0] = 1;
        else if (clip[i][1] > clip[i][3]) y[2] = 1;
        else y[1] = 1;
#ifdef VERSION_US_1_1
        if (clip[i][2] < -clip[i][3] || clip[i][2] > clip[i][3]) {
            outside = 1;
            break;
        }
#endif
    }
    if ((x[1] || (x[0] && x[2])) && (y[1] || (y[0] && y[2])) && !outside)
        skip = 0;
    if (skip) return;
    for (i = 0; i < d->count; i++) {
        inv[i] = 1.0f / clip[i][3];
        clip[i][0] = window.xc + window.hw * clip[i][0] * inv[i];
        clip[i][1] = window.yc + -window.hh * clip[i][1] * inv[i];
        clip[i][2] = clip[i][2] * -32767.0f * inv[i] + 32768.0f;
#ifndef VERSION_US_1_1
        clip[i][2] *= 1.01f;
#endif
        if (i == 1 && DECAL_ABS(clip[0][0] - clip[1][0]) <= 1 &&
            DECAL_ABS(clip[0][1] - clip[1][1]) <= 1) {
            skip = 1;
            break;
        }
    }
    if (skip) return;
#ifdef VERSION_US_1_1
    colour = d->colour | ((int)(alpha * 127 * d->alpha) << 24);
#else
    colour = d->colour | ((int)(alpha * 127 * d->alphaScale) << 24);
#endif
    dlSelectTextureKick(d->room);
    p = memdbAlloc((d->count * 3 + 2) * 16);
    decalRef(p, d->count * 3 + 2);
    *p++ = 0x6c008000 | ((3 * d->count + 1) << 16);
    *p++ = 0x8000 | d->count;
#ifdef VERSION_US_1_1
    *p++ = 0x302ec000;
#else
    *p++ = 0x302e4000;
#endif
    *p++ = 0xeee;
    *p++ = 0;
    for (i = 0; i < d->count; i++) {
        *p++ = colour;
        *(float *)p++ = inv[i];
        *p++ = 1;
        *p++ = 0;
        *(float *)p++ = d->uv[i][0] * inv[i];
        *(float *)p++ = d->uv[i][1] * inv[i];
        *p++ = 2;
        *p++ = 0;
        *p++ = (((int)(clip[i][0] * 16) + 27648) & 65535) |
               (((int)(clip[i][1] * 16) + DECAL_Y) << 16);
        *p++ = (int)clip[i][2];
        *p++ = 5;
        *p++ = 0;
    }
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p = 0;
}
#undef DECAL_ABS
#undef DECAL_Y

#ifdef VERSION_US_1_1

/**
 * Draws the decals of a room (US 1.1).
 *
 * @behavior Scans the slots of the room group and fades the eleven next due for reuse.
 * @param room Room index.
 */
void decalGfx(int room) {
    int group = room / 8;
    int base = group * s_DecalsToGroup;
    int zb;
    int i;
    float alpha;
    zb = dlSetZB(2);
    alpha = 1.0f;
    dlSetBlend(2);
    dlSetDitherMatrix(2);
    for (i = 0; i < s_DecalsToGroup; i++) {
        Decal *d = &s_Decals[base + i];
        if (d->room >= 0 && d->group == room) {
            int age = (s_DecalsToGroup + i - s_NextDecal[group]) % s_DecalsToGroup;
            if (age < 11) {
                alpha = age / 10.0f;
            }
            decalDraw(d, alpha);
        }
    }
    dlSetDitherMatrix(1);
    dlSetZB(zb);
}
#else

/**
 * Draws the decals of a room.
 *
 * @behavior Walks the draw list of the room, then restores the depth test mode.
 * @param room Room index.
 */
void decalGfx(int room) {
    int zb = dlSetZB(2);
    Decal *decal;
    dlSetBlend(1);
    dlSetDitherMatrix(2);
    decal = s_pDecalDrawList[room];
    while (decal) {
        decalDraw(decal, decal->alpha);
        decal = decal->next;
    }
    dlSetDitherMatrix(1);
    dlSetZB(zb);
}
#endif

#ifdef VERSION_US_1_1

/**
 * Draws the decals on moving props (US 1.1).
 *
 * @behavior Scans the slots of the group of s_MovingPropRoom.
 */
void decalGfxMoving(void) {
    int group = s_MovingPropRoom / 8;
    int base = group * s_DecalsToGroup;
    int zb;
    int i;
    float alpha;
    zb = dlSetZB(2);
    alpha = 1.0f;
    dlSetBlend(2);
    dlSetDitherMatrix(2);
    for (i = 0; i < s_DecalsToGroup; i++) {
        Decal *d = &s_Decals[base + i];
        if (d->room >= 0 && d->group == s_MovingPropRoom) {
            int age = (s_DecalsToGroup + i - s_NextDecal[group]) % s_DecalsToGroup;
            if (age < 11) {
                alpha = age / 10.0f;
            }
            decalDraw(d, alpha);
        }
    }
    dlSetDitherMatrix(1);
    dlSetZB(zb);
}
#else

/**
 * Draws the decals on moving props.
 *
 * @behavior Walks the draw list of s_MovingPropRoom, then restores the depth test mode.
 */
void decalGfxMoving(void) {
    int zb = dlSetZB(2);
    Decal *d;
    dlSetBlend(1);
    dlSetDitherMatrix(2);
    d = s_pDecalDrawList[s_MovingPropRoom];
    while (d != 0) {
        decalDraw(d, d->alpha);
        d = d->next;
    }
    dlSetDitherMatrix(1);
    dlSetZB(zb);
}
#endif
