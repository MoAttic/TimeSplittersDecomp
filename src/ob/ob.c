#include "../../include/ps2regs.h"
#include "../../include/anim_layout.h"
#include "../../include/ob_layout.h"
#include "../../include/player_layout.h"
#include "../../include/ob.h"
#include "../../include/ob_globals.h"
/* TimeSplitters (USA) v2.00, ob/ob.c. */
#include "../../include/chr.h"
#include "../../include/game.h"
#include "../../include/hittest.h"
#include "../../include/lv.h"
#include "../../include/timer.h"

void *memAlloc(int size, int align);
Preload *preloadGetOb(int id);
void *fileGetMem(int id);
void *fileLoad(int id, int, int);
void obPrecalcGfxData(ObModel *ob);
void obLoadTextures(void *ob);
void preloadPass2AddTexNum(int tex, int, int);
void *memset(void *dst, int c, unsigned int n);


void emResetTexBuffer(int idx);
void obCalcPartBounds(ObPart *p, void *bounds);

void bglightRestart(void);

/* VIF commands that unpack the light matrices and the light colours into VU memory. */
int vif_load_lmtx1[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c04801a };
int vif_load_lmtx2[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c04801e };
int vif_load_lmtx3[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c048022 };
int vif_load_lcol[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c048016 };
/* VIF commands that start the VU programs which load the light colours and directions. */
int vif_entry_loadlcol[4] __attribute__((section(".data"))) = { 0x1400075f, 0, 0, 0x11000000 };
int vif_entry_loadldir1[4] __attribute__((section(".data"))) = { 0x1400076a, 0, 0, 0x11000000 };
int vif_entry_loadldir2[4] __attribute__((section(".data"))) = { 0x14000775, 0, 0, 0x11000000 };
int vif_entry_loadldir3[4] __attribute__((section(".data"))) = { 0x14000780, 0, 0, 0x11000000 };
/* VIF commands that unpack up to three model matrices and start the programs that load them. */
static int vif_load_mmtx[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c048004 };
int vif_load_mmtx2[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c048008 };
int vif_load_mmtx3[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c04800c };
static int vif_entry_loadm[4] __attribute__((section(".data"))) = { 0x140007a8, 0, 0, 0x11000000 };
int vif_entry_loadm2[4] __attribute__((section(".data"))) = { 0x140007c4, 0, 0, 0x11000000 };
int vif_entry_loadm3[4] __attribute__((section(".data"))) = { 0x140007e0, 0, 0, 0x11000000 };
/* In use flags of texture buffers 1 to 4. */
void *tbuffers[4] __attribute__((section(".data"))) = { 0 };
/* Preset light angles of level 102 in degrees, three lights for each of four presets. */
float theta[4][3] __attribute__((section(".data"))) = { { 0 } };
float phi[4][3] __attribute__((section(".data"))) = { { 0 } };
float lighty[4][3] __attribute__((section(".data"))) = { { 0 } };
/** Downward unit vector, the direction in which obinstCalcAmbientLight looks for the floor. */
const float obinstAmbientDown[4] __attribute__((section(".rodata"))) = { 0.0f, -1.0f, 0.0f };
/** Vector of length 10 downward that obinstCalcAmbientLight copies and passes to bgPortalCrossed. */
const float obinstAmbientProbe[4] __attribute__((section(".rodata"))) = { 0.0f, -10.0f, 0.0f };

/* Ambient brightness of the preset lighting, and the instance pool and background light counts. */
float frontambient __attribute__((section(".sdata"))) = 0.0f;
int max_instances __attribute__((section(".sdata"))) = 0;
void *obinstances __attribute__((section(".sdata"))) = 0;
int numbglights __attribute__((section(".sdata"))) = 0;
/* The record bgBulletGetClosest refills for muzzle flashes and explosions, the background lights and the light tests. */
Bullet MuzzleFlashBullet __attribute__((section(".bss"))) = { 0 };
ObBgLight *bglights[300] __attribute__((section(".bss"))) = { 0 };
LightTest test1 __attribute__((section(".bss"))) = { 0 };
LightTest test2 __attribute__((section(".bss"))) = { 0 };
LightTest test3 __attribute__((section(".bss"))) = { 0 };

float sqrtf(float value);

/**
 * Normalize a 3D vector by dividing by its length.
 *
 * @behavior MUST write `src` divided by its length into `dst`.
 * @param dst Output vector of 3 floats. MAY alias `src`.
 * @param src Input vector of 3 floats. SHOULD have a nonzero length.
 * @note Quirk: a zero vector gives NaN values because there is no length check. The sqrt.s macro
 *     emits the R5900 encoding.
 */
void v3Normalize(float *dst, const float *src) {
    float length = sqrtf(src[0] * src[0] + src[1] * src[1] + src[2] * src[2]);
    dst[0] = src[0] / length;
    dst[1] = src[1] / length;
    dst[2] = src[2] / length;
}

/**
 * Normalize a 3D vector using one reciprocal and three multiplies.
 *
 * @behavior MUST write `src` scaled by the reciprocal of its length into `dst`.
 * @param dst Output vector of 3 floats. MAY alias `src`.
 * @param src Input vector of 3 floats. SHOULD have a nonzero length.
 */
void v3NormalizeFaster(float *dst, const float *src) {
    float inv = 1.0f / sqrtf(src[0] * src[0] + src[1] * src[1] + src[2] * src[2]);
    dst[0] = src[0] * inv;
    dst[1] = src[1] * inv;
    dst[2] = src[2] * inv;
}
/**
 * Restart the background light list.
 *
 * @behavior MUST do nothing.
 */
void bglightRestart(void) {
}

/**
 * Clear the background light list and restart it.
 *
 * @behavior MUST set `numbglights` to 0 and then call bglightRestart.
 */
void bglightReset(void) {
    numbglights = 0;
    bglightRestart();
}
/**
 * Add every light of every part of a model to the background light list.
 *
 * @behavior MUST append a pointer to each part light to `bglights` and MUST drop lights past 300.
 * @param ob Pointer to the model pointer. MUST NOT be null. The parts MUST precede the model in
 *     memory.
 * @hazard The list keeps pointers into the model, so the model MUST outlive the list.
 */
void bglightAdd(ObModel **ob) {
    ObModel *m = *ob;
    ObPart *p = (ObPart *)m - m->numparts;
    while (p < (ObPart *)m) {
        int i;
        for (i = 0; i < p->numlights; i++) {
            ObBgLight *light = &p->lights[i];
            if (numbglights < 300) {
                bglights[numbglights] = light;
                numbglights++;
            }
        }
        p++;
    }
}

/**
 * Find the two nearest background lights for an instance.
 *
 * @behavior MUST reuse the cached pair on seven of every eight frames per instance and MUST search
 *     again when a cached light is 20 units away or more. MUST ignore directional lights that face
 *     away. The two cached light indices are kept in the owner prop's partIndex and textureIndex.
 * @param inst Lit instance inside `obinstances` whose owner prop stores the two cached indices.
 * @param pos World position of the point to light, 3 floats.
 * @param first Receives the test of the nearest light. Its `light` is null when none is in range.
 * @param second Receives the test of the second nearest light. Its `light` is null when none is in
 *     range.
 * @hazard The results point at shared static test records that the next call overwrites.
 */
void bglightGet(ObInst *inst, float *pos, LightTest **first, LightTest **second)
{
    int id = inst - (ObInst *)obinstances;
    LightTest *a = &test1, *b = &test2, *c = &test3;
    int frame = gameframe;
    int refresh;
    if (updateframesi > 0)
        frame /= updateframesi;
    b->light = 0;
    refresh = 1;
    
    a->light = 0;
    if ((id & 7) != (frame & 7)) {
        int x = inst->prop->partIndex, y = inst->prop->textureIndex;
        refresh = 0;
        if (x >= 0) {
            a->light = (Light *)bglights[x];
            a->x = pos[0] - a->light->pos[0];
            a->y = pos[1] - a->light->pos[1];
            a->z = pos[2] - a->light->pos[2];
            a->dist = a->x * a->x + a->y * a->y + a->z * a->z;
            if (a->dist >= 400.0f)
                refresh = 1;
        }
        if (y >= 0) {
            b->light = (Light *)bglights[y];
            b->x = pos[0] - b->light->pos[0];
            b->y = pos[1] - b->light->pos[1];
            b->z = pos[2] - b->light->pos[2];
            b->dist = b->x * b->x + b->y * b->y + b->z * b->z;
            if (b->dist >= 400.0f)
                refresh = 1;
        }
    }
    if (refresh) {
        Prop *l = inst->prop;
        int i;
            b->light = a->light = 0;
        l->textureIndex = l->partIndex = -1;
        for (i = 0; i < numbglights; i++) {
            LightTest *swap;
            c->light = (Light *)bglights[i];
            c->x = pos[0] - c->light->pos[0];
            c->y = pos[1] - c->light->pos[1];
            c->z = pos[2] - c->light->pos[2];
            if (c->light->directional && c->x*c->light->dir[0] + c->y*c->light->dir[1] + c->z*c->light->dir[2] <= 0.0f)
                c->dist = 3.402823466e38f;
            else
                c->dist = c->x * c->x + c->y * c->y + c->z * c->z;
            if (c->dist < 400.0f) {
                if (!a->light || c->dist < a->dist) {
                    swap = a; a = c; c = swap;
                    if (!b->light || c->dist < b->dist) {
                        swap = b; b = c; c = swap;
                        l->textureIndex = l->partIndex;
                    }
                    l->partIndex = i;
                } else if (!b->light || c->dist < b->dist) {
                    swap = b; b = c; c = swap;
                    l->textureIndex = i;
                }
            }
        }
    }
    *first = a;
    *second = b;
}
/* Storage of obMaxDistance, the largest float. A scalar keeps its alignment of 4, an array would raise it to 8. */
static float s_maxFloat __attribute__((section(".sdata"))) = 3.402823466e38f;
/* Nonzero enables clipping when DMA lists are built. */
int doclip __attribute__((section(".sdata"))) = 1;
/* The last line test hit and the pending hit that obConfirmLastHitInst accepts. */
void *s_pLastHitInst __attribute__((section(".sdata"))) = 0;
void *s_pPossibleLastHitInst __attribute__((section(".sdata"))) = 0;
static int s_LastHitPart __attribute__((section(".sdata"))) = 0;
static int s_PossibleLastHitPart __attribute__((section(".sdata"))) = 0;
int s_LastHitChunk __attribute__((section(".sdata"))) = 0;
int s_PossibleLastHitChunk __attribute__((section(".sdata"))) = 0;
int s_LastHitPoly __attribute__((section(".sdata"))) = 0;
int s_PossibleLastHitPoly __attribute__((section(".sdata"))) = 0;
/* Cycle and polygon test counters of the line test. */
int totalcycles __attribute__((section(".sdata"))) = 0;
int cycles __attribute__((section(".sdata"))) = 0;
int totaltests __attribute__((section(".sdata"))) = 0;
int tests __attribute__((section(".sdata"))) = 0;
int gunGetBulletType(GunViewState *hand);
void bulletGetBulletColour(int type, float *colour);
int bgPortalCrossed(float *from, float *dir, int room, int fromroom, int allowfar);

/* Split a packed colour into three components from 0 to 1. */
#define OB_RGB(dst, colour)                                                                        \
    dst[0] = (colour) & 0xff;                                                                      \
    dst[0] *= 1.0f / 255;                                                                          \
    dst[1] = (colour) >> 8 & 0xff;                                                                 \
    dst[1] *= 1.0f / 255;                                                                          \
    dst[2] = (colour) >> 16 & 0xff;                                                                \
    dst[2] *= 1.0f / 255
#define OB_DIFF(d, a, b)                                                                           \
    d[0] = a[0] - b[0];                                                                            \
    d[1] = a[1] - b[1];                                                                            \
    d[2] = a[2] - b[2]
#define OB_COPY(d, a)                                                                              \
    d[0] = a[0];                                                                                   \
    d[1] = a[1];                                                                                   \
    d[2] = a[2]
#define OB_DOT(a, b) (a[0] * b[0] + a[1] * b[1] + a[2] * b[2])
/* The colours that replace those of a room part, two geometry sets for each part. */
#define OB_ROOM_COLOURS(room, part) ((ObGeometry(*)[2])((ObInst *)roomprops[room]->ob)->overridePtrs)[part]
/* The muzzle flash of a hand is lit while bit 0 of its model instance is set. */
#define OB_FLASH(hand) ((ObInst *)player->hands[hand].model->ob)

/**
 * Squared distance between two points.
 * @param a First point.
 * @param b Second point.
 * @return The squared distance.
 */
static inline float obDistanceSquared(float *a, float *b) {
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return x * x + y * y + z * z;
}

/**
 * Interpolates between two vectors.
 * @param d Result.
 * @param a Vector at t 0.
 * @param b Vector at t 1.
 * @param t Factor from 0 to 1.
 */
static inline void obInterpolate(float *d, float *a, float *b, float t) {
    d[0] = a[0] + t * (b[0] - a[0]);
    d[1] = a[1] + t * (b[1] - a[1]);
    d[2] = a[2] + t * (b[2] - a[2]);
}

/**
 * Tells whether a starting light mode changes the light over time.
 * @param mode Mode of a RoomLightInitial record.
 * @return 1 for the pulse, blink and flicker modes 1 to 3.
 */
static inline int obLightFlickers(int mode) {
    return mode >= 1 && mode <= 3;
}

/**
 * Finds the ambient colour of an instance from the floor below it.
 * @behavior Reuses the colour kept in the owner prop when that is still good: on three of four frames, for an attached
 * prop, and for a prop that stands still in a room with a constant light. Otherwise it drops a line from just above the
 * prop, tests it against every triangle of the room model, and through a floor portal of the rooms below, and blends
 * the vertex colours of the nearest triangle at the hit point. Grey 0.3 stands for no hit. The result goes to the prop.
 * A player also gets a share of the colour of the muzzle flash, and the override colour of the instance goes on last.
 * @param inst Instance to light. Its owner prop MUST be set.
 * @param out Receives red, green and blue from 0 to 1.
 * @note US 1.1 has no case for a detached head, whose position is relative to its first matrix.
 */
void obinstCalcAmbientLight(ObInst *inst, float *out) {
    Prop *prop = inst->prop;
    int slot = inst - (ObInst *)obinstances;
    int room = prop->room;
    float *pos = prop->pos;
    float *prev = prop->previousPos;
#ifdef VERSION_US_1_1
    int frame = updateframesi > 0 ? gameframe / updateframesi : gameframe;
#else
    int frame = updateframesi > 1 ? gameframe / updateframesi : gameframe;
#endif
    int done = 0;
    int isPlayer = 0;
    int flicker = 0;
    PlayerRecord *player = 0;
#ifndef VERSION_US_1_1
    float world[3];
#endif
    float point[3], start[3];
    ObVector down;
    float tri[3][3];
    unsigned int colours[3];
    ObVector edge;
    float delta[3], side[3];
    float cols[2][3], rgb[3][3], ends[2][3];
    float best;

#ifdef VERSION_US_1_1
    if (room >= 201 && room <= 204) {
        isPlayer = 1;
        player = &players[room - 201];
        pos = player->eye;
        prev = player->prevFeet;
        room = player->room;
    }
    if (prop->type == 8) {
        if (prop->handlerFlags)
            pos = ((PlayerRecord *)prop->handlerFlags)->eye;
        else
            pos = ((CnChr *)prop->door)->origin;
    }
#else
    if (prop->type == 2048) {
        float *m = inst->u.mtx[0];
        pos = world;
        world[0] = prop->pos[0] + m[12];
        world[1] = prop->pos[1] + m[13];
        world[2] = prop->pos[2] + m[14];
    } else if (prop->type == 8) {
        if (prop->handlerFlags)
            pos = ((PlayerRecord *)prop->handlerFlags)->eye;
        else
            pos = ((CnChr *)prop->door)->origin;
    } else if (room >= 201 && room <= 204) {
        isPlayer = 1;
        player = &players[room - 201];
        pos = player->eye;
        prev = player->prevFeet;
        room = player->room;
    }
#endif
    if (prop->colour != 0xffffffff && (slot & 3) != (frame & 3)) {
        OB_RGB(out, prop->colour);
        done = 1;
#ifdef VERSION_US_1_1
    }
    if (prop->attached) {
#else
    } else if (prop->attached) {
#endif
        prop->colour = ((ObInst *)prop->attached)->prop->colour;
        OB_RGB(out, prop->colour);
        done = 1;
    }
    if (roomlightinitial)
        flicker = obLightFlickers(roomlightinitial[room - 1].mode);
    if (!done && (prop->colour == 0xffffffff || flicker || pos[0] != prev[0] || pos[2] != prev[2])) {
        memset(point, 0, sizeof(point));
        down = *(ObVector *)obinstAmbientDown;
        start[0] = pos[0];
        start[1] = pos[1] + 0.2f;
        start[2] = pos[2];
        best = obMaxDistance[0];
        do {
            int i;
            if (room <= 0 || room > bgNumRooms)
                break;
            {
                ObModel *model = ((ObInst *)roomprops[room]->ob)->model;
                ObPart *parts = (ObPart *)model - model->numparts;
                for (i = 0; i < model->numparts; i++) {
                    ObChunkBounds *box;
                    ObVifChunk *chunk;
                    ObGeometry *geom;
                    ObPart *part;
                    int *rgba;
                    part = &parts[i];
                    box = (ObChunkBounds *)part->bounds;
                    if (!box)
                        continue;
                    if (box->mode) {
                        chunk = part->chunks[1];
                        geom = &part->geometry[1];
                        rgba = OB_ROOM_COLOURS(room, i)[1].rgba;
                        if (!rgba)
                            rgba = geom->rgba;
                    } else {
                        chunk = part->chunks[0];
                        geom = &part->geometry[0];
                        rgba = OB_ROOM_COLOURS(room, i)[0].rgba;
                        if (!rgba)
                            rgba = geom->rgba;
                    }
                    if ((unsigned short)part->visibilityMask && !(inst->mask & (unsigned short)part->visibilityMask))
                        continue;
                    if (!chunk || !box)
                        continue;
                    for (; chunk->format >= 0; chunk++, box++) {
                        int(*packet)[4] = geom->packets + chunk->firstPacket;
                        float(*v)[3] = geom->xyz + chunk->start;
                        int *c = rgba + chunk->start;
                        int over = 0;
                        int size, last, flip, j;
                        if (!hitTestLineBox(start, down.v, box->bounds.min, box->bounds.max, 0, 0))
                            continue;
                        size = (*packet)[0] & 0x7fff;
                        last = (*packet)[0] & 0x8000;
                        flip = (*packet)[0] >> 16;
                        flip ^= 1;
                        flip &= 1;
                        while (!over) {
                            for (j = 0; j < size - 2; j++) {
                                if (hittestLineTri(start, down.v, v[0], flip ? v[1] : v[2], flip ? v[2] : v[1], edge.v, 0)) {
                                    float distance;
                                    OB_DIFF(delta, edge.v, start);
                                    distance = OB_DOT(delta, delta);
                                    if (distance < best) {
                                        float *second = flip ? v[1] : v[2];
                                        float *third = flip ? v[2] : v[1];
                                        int *secondColour = flip ? c + 1 : c + 2;
                                        int *thirdColour = flip ? c + 2 : c + 1;
                                        best = distance;
                                        OB_COPY(point, edge.v);
                                        colours[0] = c[0];
                                        colours[1] = *secondColour;
                                        colours[2] = *thirdColour;
                                        OB_COPY(tri[0], v[0]);
                                        OB_COPY(tri[1], second);
                                        OB_COPY(tri[2], third);
                                    }
                                }
                                v++;
                                c++;
                                flip = 1 - flip;
                            }
                            v += 2;
                            c += 2;
                            if (!last) {
                                packet++;
                                size = (*packet)[0] & 0x7fff;
                                last = (*packet)[0] & 0x8000;
                                flip = (*packet)[0] >> 16;
                                flip ^= 1;
                                flip &= 1;
                            } else {
                                over = 1;
                            }
                        }
                    }
                }
            }
            if (best == obMaxDistance[0]) {
                int next;
                edge = *(ObVector *)obinstAmbientProbe;
                next = bgPortalCrossed(pos, edge.v, room, 0, 0);
                if (room == next)
                    break;
                room = next;
            }
        } while (best == obMaxDistance[0]);
        if (best != obMaxDistance[0]) {
            float inv, t, along, num, den, x, y, z, fx, fy, fz;
            OB_RGB(rgb[0], colours[0]);
            OB_RGB(rgb[1], colours[1]);
            OB_RGB(rgb[2], colours[2]);
            /* The share of the way to the third corner is the ratio of the distances from the first edge. */
            OB_DIFF(edge.v, tri[1], tri[0]);
            inv = 1.0f / sqrtf(OB_DOT(edge.v, edge.v));
            edge.v[0] *= inv;
            edge.v[1] *= inv;
            edge.v[2] *= inv;
            x = point[0] - tri[0][0];
            y = point[1] - tri[0][1];
            z = point[2] - tri[0][2];
            fx = tri[2][0] - tri[0][0];
            fy = tri[2][1] - tri[0][1];
            fz = tri[2][2] - tri[0][2];
            along = x * edge.v[0] + y * edge.v[1] + z * edge.v[2];
            x -= along * edge.v[0];
            y -= along * edge.v[1];
            z -= along * edge.v[2];
            along = fx * edge.v[0] + fy * edge.v[1] + fz * edge.v[2];
            side[0] = fx - along * edge.v[0];
            side[1] = fy - along * edge.v[1];
            side[2] = fz - along * edge.v[2];
            num = x * x + y * y + z * z;
            den = OB_DOT(side, side);
            t = sqrtf(num / den);
            obInterpolate(ends[0], tri[0], tri[2], t);
            obInterpolate(ends[1], tri[1], tri[2], t);
            obInterpolate(cols[0], rgb[0], rgb[2], t);
            obInterpolate(cols[1], rgb[1], rgb[2], t);
            num = obDistanceSquared(point, ends[0]);
            OB_DIFF(side, ends[1], ends[0]);
            den = OB_DOT(side, side);
            t = sqrtf(num / den);
            obInterpolate(out, cols[0], cols[1], t);
            prop->colour = (int)(out[0] * 255.0f) | (int)(out[1] * 255.0f) << 8 | (int)(out[2] * 255.0f) << 16;
        } else {
            prop->colour = 0x4c4c4c;
            out[2] = out[1] = out[0] = 0.3f;
        }
    } else {
        OB_RGB(out, prop->colour);
    }
    if (isPlayer) {
        int left, right, bullet = 0;
        if (player->hands[0].model)
            left = OB_FLASH(0)->mask & 1;
        else
            left = 0;
        if (player->hands[1].model)
            right = OB_FLASH(1)->mask & 1;
        else
            right = 0;
        if (left)
            bullet = gunGetBulletType(&player->hands[0]);
        else if (right)
            bullet = gunGetBulletType(&player->hands[1]);
        if (bullet) {
            bulletGetBulletColour(bullet, point);
            if ((left && OB_FLASH(0) == inst) || (right && OB_FLASH(1) == inst)) {
                out[0] += point[0] * 0.1f;
                out[1] += point[1] * 0.1f;
                out[2] += point[2] * 0.1f;
            } else {
                out[0] += point[0] * 0.05f;
                out[1] += point[1] * 0.05f;
                out[2] += point[2] * 0.05f;
            }
            if (out[0] > 1.0f)
                out[0] = 1.0f;
            if (out[1] > 1.0f)
                out[1] = 1.0f;
            if (out[2] > 1.0f)
                out[2] = 1.0f;
        }
    }
    if (inst->f312 > 0) {
        float keep = 1.0f - inst->f312;
        out[0] = out[0] * keep + inst->c1 * inst->f312 * (1.0f / 255);
        out[1] = out[1] * keep + inst->c2 * inst->f312 * (1.0f / 255);
        out[2] = out[2] * keep + inst->c3 * inst->f312 * (1.0f / 255);
    }
}
#undef OB_RGB
#undef OB_DIFF
#undef OB_COPY
#undef OB_DOT
#undef OB_ROOM_COLOURS
#undef OB_FLASH

Bullet *bulletGetClosest(float *pos, float *distance);
int particleGetClosestExplosion(float *pos, float *centre, float *distance, float *colour);

/**
 * Find the bullet or explosion that lights an instance most strongly.
 *
 * @behavior MUST prefer the gun muzzle flash when the owner is in room 201 to 204, a player room. Otherwise MUST pick
 *     the closest bullet or explosion and write its strength.
 * @param inst Lit instance with an owner record.
 * @param pos World position of the point to light, 3 floats.
 * @param strength Receives the light strength. It MAY stay unwritten when the return is null.
 * @return The lighting bullet, or the shared muzzle flash record for a flash or explosion, or null
 *     when nothing lights the point.
 * @note Quirk: versions differ. US 1.1 searches explosions on every call. US 2.0 and EU refresh
 *     that search once per four frames per instance.
 * @hazard The shared muzzle flash record is overwritten by each call.
 */
Bullet *bgBulletGetClosest(ObInst *inst, float *pos, float *strength)
{
    float centre[4], colour[4], flashColour[4];
    float distance;
    Bullet *bullet;
    Prop *owner = inst->prop;
    int room = owner->room;
#ifndef VERSION_US_1_1
    int index = inst - (ObInst *)obinstances;
    float explosionDistance, light = 0.0f;
    int frame = gameframe;
    int refresh;
    if (updateframesi > 0)
        frame /= updateframesi;
    refresh = 1;
#endif
    if (room >= 201 && room <= 204) {
        PlayerRecord *player = &players[room - 201];
        int right = player->hands[0].model ? ((ObInst *)player->hands[0].model->ob)->mask & 1 : 0;
        int left = player->hands[1].model ? ((ObInst *)player->hands[1].model->ob)->mask & 1 : 0;
        GunViewState *hand;
        if (right)
            hand = &player->hands[0];
        else {
            hand = &player->hands[1];
            if (!left)
                hand = 0;
        }
        if (hand) {
            int type = gunGetBulletType(hand);
            if (type) {
                bulletGetBulletColour(type, flashColour);
                MuzzleFlashBullet.color[0] = flashColour[0];
                MuzzleFlashBullet.color[1] = flashColour[1];
                MuzzleFlashBullet.color[2] = flashColour[2];
                MuzzleFlashBullet.pos[0] = hand->pos[0];
                MuzzleFlashBullet.pos[1] = hand->pos[1];
                MuzzleFlashBullet.pos[2] = hand->pos[2];
                MuzzleFlashBullet.pos[0] += player->camUp[0] * 0.5f;
                MuzzleFlashBullet.pos[1] += player->camUp[1] * 0.5f;
                MuzzleFlashBullet.pos[2] += player->camUp[2] * 0.5f;
                *strength = 1.0f;
                return &MuzzleFlashBullet;
            }
        }
    }
#ifdef VERSION_US_1_1
    bullet = bulletGetClosest(pos, strength);
    if (particleGetClosestExplosion(pos, centre, &distance, colour) && distance < *strength)
#else
    bullet = bulletGetClosest(pos, &distance);
    if (bullet)
        *strength = distance <= 3.0f ? 1.0f : 1.0f / (distance - 2.0f);
    if ((index & 3) != (frame & 3)) {
        unsigned int packed = owner->explosionColour;
        refresh = 0;
        if (packed != 0xffffffff) {
            float x = pos[0] - owner->explosionPos[0];
            float y = pos[1] - owner->explosionPos[1];
            float z = pos[2] - owner->explosionPos[2];
            colour[0] = ((packed >> 24) & 255) * (1.0f / 255.0f);
            colour[1] = ((packed >> 16) & 255) * (1.0f / 255.0f);
            colour[2] = ((packed >> 8) & 255) * (1.0f / 255.0f);
            centre[0] = owner->explosionPos[0];
            centre[1] = owner->explosionPos[1];
            centre[2] = owner->explosionPos[2];
            explosionDistance = sqrtf(x*x + y*y + z*z) * 0.5f;
            light = explosionDistance <= 2.0f ? 1.0f : 1.0f / (explosionDistance - 1.0f);
        }
    }
    if (refresh) {
        if (particleGetClosestExplosion(pos, centre, &explosionDistance, colour)) {
            owner->explosionColour = ((unsigned int)(colour[0] * 255.0f) << 24) |
                               ((unsigned int)(colour[1] * 255.0f) << 16) |
                               ((unsigned int)(colour[2] * 255.0f) << 8);
            owner->explosionPos[0] = centre[0];
            owner->explosionPos[1] = centre[1];
            owner->explosionPos[2] = centre[2];
            explosionDistance *= 0.5f;
            light = explosionDistance <= 2.0f ? 1.0f : 1.0f / (explosionDistance - 1.0f);
        } else {
            owner->explosionColour = 0xffffffff;
        }
    }
    if (owner->explosionColour != 0xffffffff && (!bullet || *strength < light))
#endif
    {
#ifdef VERSION_US_1_1
        *strength = distance;
#else
        *strength = light;
#endif
        MuzzleFlashBullet.color[0] = colour[0];
        MuzzleFlashBullet.color[1] = colour[1];
        MuzzleFlashBullet.color[2] = colour[2];
        MuzzleFlashBullet.pos[0] = centre[0];
        MuzzleFlashBullet.pos[1] = centre[1];
        MuzzleFlashBullet.pos[2] = centre[2];
        return &MuzzleFlashBullet;
    }
    return bullet;
}

float cosf(float), sinf(float);
void matrixTransRotY(float *, float, float, float, float);
void matrixVecRotAligned(float *, float *);
void sceVu0MulMatrix(float *, float *, float *);
void sceVu0TransposeMatrix(float *, float *);
#define THREE(op)                                                                                  \
    {                                                                                              \
        op(0);                                                                                     \
        op(1);                                                                                     \
        op(2);                                                                                     \
    }
#define RAD(x) ((x) * 3.14159265f / 180.0f)
#define ANGLE(i)                                                                                   \
    {                                                                                              \
        a[i][0] = 10.0f * cosf(RAD(theta[n][i]));                                                  \
        a[i][1] = 10.0f * sinf(RAD(phi[n][i]));                                                    \
        a[i][2] = 10.0f * sinf(RAD(theta[n][i])) * cosf(RAD(phi[n][i]));                           \
    }
#define UNIT(out, x, sign)                                                                         \
    {                                                                                              \
        inv = 1.0f / sqrtf(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);                               \
        out[0] = sign x[0] * inv;                                                                  \
        out[1] = sign x[1] * inv;                                                                  \
        out[2] = sign x[2] * inv;                                                                  \
    }
#define SET3(v, w)                                                                                 \
    {                                                                                              \
        (v)[0] = (w)[0];                                                                           \
        (v)[1] = (w)[1];                                                                           \
        (v)[2] = (w)[2];                                                                           \
    }
#define BLACK(v)                                                                                   \
    {                                                                                              \
        (v)[0] = 0;                                                                                \
        (v)[1] = 0;                                                                                \
        (v)[2] = 0;                                                                                \
    }
#define MIX(v, w, delta)                                                                           \
    {                                                                                              \
        delta[0] = (w)[0] - (v)[0];                                                                \
        delta[1] = (w)[1] - (v)[1];                                                                \
        delta[2] = (w)[2] - (v)[2];                                                                \
        (v)[0] += delta[0] * 0.05f;                                                                \
        (v)[1] += delta[1] * 0.05f;                                                                \
        (v)[2] += delta[2] * 0.05f;                                                                \
    }
#define SPOT(k, test, work)                                                                        \
    if (test->light) {                                                                             \
        float gain = test->dist <= 9.0f ? 1.0f : (20.0f - sqrtf(test->dist)) / 17.0f;              \
        gain *= 1.0f / 256.0f;                                                                     \
        gain *= test->light->intensity * (1.0f / 256.0f);                                          \
        rgb[0] = (float)((test->light->colour >> 24) & 255U);                                      \
        rgb[1] = (float)((test->light->colour >> 16) & 255U);                                      \
        rgb[2] = (float)((test->light->colour >> 8) & 255U);                                       \
        if (obj->previous[k]) {                                                                    \
            MIX(obj->position[k], test->light->pos, work);                                         \
            dir[k][0] = obj->position[k][0] - pos[0];                                              \
            dir[k][1] = obj->position[k][1] - pos[1];                                              \
            dir[k][2] = obj->position[k][2] - pos[2];                                              \
            MIX(obj->rgb[k], rgb, work);                                                           \
        } else {                                                                                   \
            SET3(obj->position[k], test->light->pos);                                              \
            dir[k][0] = test->x;                                                                   \
            dir[k][1] = test->y;                                                                   \
            dir[k][2] = test->z;                                                                   \
            SET3(obj->rgb[k], rgb);                                                                \
        }                                                                                          \
        col[k][0] = obj->rgb[k][0] * gain;                                                         \
        col[k][1] = obj->rgb[k][1] * gain;                                                         \
        col[k][2] = obj->rgb[k][2] * gain;                                                         \
        obj->previous[k] = test->light;                                                            \
    } else {                                                                                       \
        dir[k][0] = 1;                                                                             \
        dir[k][1] = 0;                                                                             \
        dir[k][2] = 0;                                                                             \
        BLACK(col[k]);                                                                             \
    }
#define FOUR(x, y, z, w)                                                                           \
    {                                                                                              \
        *out++ = (x);                                                                              \
        *out++ = (y);                                                                              \
        *out++ = (z);                                                                              \
        *out++ = (w);                                                                              \
    }
#define DIR_ROW(i) FOUR(rgb[i], delta[i], third[i], 0)
#define COL_ROW(i) FOUR(col[i][0], col[i][1], col[i][2], 0)

/**
 * Build the light direction and colour matrices of a lit instance.
 *
 * @behavior MUST take preset lights on level 102. Elsewhere MUST blend two background lights, one
 *     bullet or explosion light and the ambient light. MUST rotate the directions into the space
 *     of every model matrix.
 * @param obj Lit instance to update. Its `directions` and `colours` buffers are written.
 * @note On level 102 the preset is the owner prop's poolIndex, and -1 leaves the instance unchanged. Values 201 to 204
 *     in the owner's room word select the four players.
 * @note The colour and position of a
 *     light that stays in its slot move 5 percent toward the new value per call.
 */
void obInstLightUpdate(ObInst *obj)
{
    float a[3][4], dir[3][4], col[4][4];
    float world[16], combined[16], trans[16], temp[16];
    float pos[4], rgb[4], delta[4], spare[4], third[4];
    LightTest *first, *second;
    float strength;
    int usePlayer = 0;
    PlayerRecord *player = 0;
    Prop *src = obj->prop;
    int count, i;
    float inv;
    float *out;
    if (lvlevelnum == 102) {
        int n = src->poolIndex;
        if (n == -1)
            return;
        THREE(ANGLE);
        UNIT(dir[0], a[0], -);
        UNIT(dir[1], a[1], -);
        UNIT(dir[2], a[2], -);
        col[0][0] = sinf(RAD(phi[n][0] * 0.5f));
        col[0][1] = col[0][0];
        col[0][2] = col[0][0];
        BLACK(col[1]);
        BLACK(col[2]);
        col[3][0] = frontambient;
        col[3][1] = frontambient;
        col[3][2] = frontambient;
#ifndef VERSION_US_1_1
        UNIT(dir[2], dir[2], +);
#endif
    } else {
        int id;
        Bullet *bullet;
        LightTest *swap;
        first = 0;
        second = 0;
        id = src->room;
#ifndef VERSION_US_1_1
        if (src->type == 2048) {
            pos[0] = src->pos[0] + obj->u.mtx[0][12];
            pos[1] = src->pos[1] + obj->u.mtx[0][13];
            pos[2] = src->pos[2] + obj->u.mtx[0][14];
        } else
#endif
        if ((unsigned)(id - 201) < 4) {
            player = players + (id - 201);
            usePlayer = 1;
            pos[0] = ((float *)player)[38];
            pos[1] = ((float *)player)[39];
            pos[2] = ((float *)player)[40];
        } else
            SET3(pos, src->pos);
        if (src->type == 8 || src->type == 4096
#ifndef VERSION_US_1_1
            || src->type == 2048
#endif
        )
            pos[1] += 1.0f;
        bglightGet(obj, pos, &first, &second);
        bullet = bgBulletGetClosest(obj, pos, &strength);
        if (first->light && first->light == obj->previous[1]) {
            swap = first;
            first = second;
            second = swap;
        }
        if (second->light && second->light == obj->previous[0]) {
            swap = first;
            first = second;
            second = swap;
        }
        SPOT(0, first, delta);
        SPOT(1, second, spare);
        if (bullet) {
#ifdef VERSION_US_1_1
            float gain;
#endif
            dir[2][0] = bullet->pos[0] - pos[0];
            dir[2][1] = bullet->pos[1] - pos[1];
            dir[2][2] = bullet->pos[2] - pos[2];
#ifdef VERSION_US_1_1
            gain = strength <= 3.0f ? 1.0f : 1.0f / (strength - 2.0f);
            col[2][0] = bullet->color[0] * gain;
            col[2][1] = bullet->color[1] * gain;
            col[2][2] = bullet->color[2] * gain;
#else
            col[2][0] = bullet->color[0] * strength;
            col[2][1] = bullet->color[1] * strength;
            col[2][2] = bullet->color[2] * strength;
#endif
        } else {
            dir[2][0] = 1;
            dir[2][1] = 0;
            dir[2][2] = 0;
            BLACK(col[2]);
        }
        obinstCalcAmbientLight(obj, col[3]);
    }
    UNIT(dir[0], dir[0], +);
    UNIT(dir[1], dir[1], +);
    UNIT(dir[2], dir[2], +);
    matrixTransRotY(world, src->pos[0], src->pos[1], src->pos[2], RAD(src->yaw));
    count = obj->model->numMatrices;
    if (count <= 0)
        count = 1;
    for (i = 0; i < count; i++) {
        SET3(rgb, dir[0]);
        SET3(delta, dir[1]);
        SET3(third, dir[2]);
        if (obj->u.mtx) {
            if (usePlayer) {
                sceVu0MulMatrix(temp, player->inverseViewMatrix, world);
                sceVu0MulMatrix(combined, temp, obj->u.mtx[i]);
            } else
                sceVu0MulMatrix(combined, world, obj->u.mtx[i]);
            sceVu0TransposeMatrix(trans, combined);
            matrixVecRotAligned(trans, rgb);
            matrixVecRotAligned(trans, delta);
            matrixVecRotAligned(trans, third);
        }
        out = obj->directions[i];
        THREE(DIR_ROW);
        FOUR(0, 0, 0, 1);
    }
    out = obj->colours;
    THREE(COL_ROW);
    FOUR(col[3][0], col[3][1], col[3][2], 1);
}

#undef THREE
#undef RAD
#undef ANGLE
#undef UNIT
#undef SET3
#undef BLACK
#undef MIX
#undef SPOT
#undef FOUR
#undef DIR_ROW
#undef COL_ROW

/**
 * Drop every object instance.
 *
 * @behavior MUST set the instance count and the deleted instance count to 0.
 */
void obRestart(void) {
    num_instances = 0;
    num_deleted_instances = 0;
}

/**
 * Allocate and clear the instance pool for a level.
 *
 * @behavior MUST allocate 20 instances on level 102 and 300 elsewhere, clear them and restart the
 *     pool.
 */
void obReset(void)
{
    int size = 328;
    int mask = -16;
    int n = lvlevelnum == 102 ? 20 : 300;
    int bytes = n * size;
    max_instances = n;
    obinstances = memAlloc(bytes, 1);
    memset(obinstances, 0, (max_instances * size + 15) & mask);
    obRestart();
}

/* Scope the EE register allocation and delay slot scheduling to the
   corresponding operations emitted by the compiler. */
#define POLY_STEP(op,args) ".macro " #op " " #args "\n.purgem " #op "\n"
#define POLY_END4 ".endm\n.endm\n.endm\n.endm\n"
__asm__(".macro polyBase\n"
        ".macro addu dst base offset\n"
        ".purgem addu\n"
        ".ifc \\dst,$18\n"
        "addu \\dst,\\offset,\\base\n"
        ".else\n"
        "addu \\dst,\\base,\\offset\n"
        "polyBase\n"
        ".endif\n"
        ".endm\n"
        ".endm\n"
        "polyBase\n");
__asm__(".macro polyWinding\n"
        POLY_STEP(daddu,init zero unused) "daddu $6,\\zero,\\unused\n"
        POLY_STEP(movn,idx inc valid)
        POLY_STEP(daddu,defaultA:vararg)
        POLY_STEP(lw,pointB:vararg) "lw \\pointB\nmovn $6,\\inc,\\valid\ndaddu \\defaultA\n"
        POLY_STEP(xor,flagA aEnd adjacent) "xor \\flagA,\\aEnd,$6\n"
        POLY_STEP(lw,temp bEnd) "lw $3,\\bEnd\n"
        POLY_STEP(xor,flagB bIndex before) "xor $2,$3,\\before\n"
        POLY_STEP(movz,reversed clear cond) "movz \\reversed,\\clear,$2\n"
        POLY_STEP(sw,invalid:vararg) "sw \\invalid\n"
        POLY_STEP(sw,swapA:vararg) "sw \\swapA\n"
        POLY_STEP(sw,old slot) "sw $3,\\slot\npolyPoints\n"
        POLY_END4 POLY_END4 ".endm\n.endm\n.endm\n"
        ".endm\n");
__asm__(".macro polyFlags\n"
        ".macro lw reg addr\n"
        ".purgem lw\n"
        ".ifc \\reg,$7\n"
        "lw \\reg,\\addr\n.ifc \\addr,48($sp)\npolyWinding\n.else\npolyFlags\n.endif\n"
        ".else\n"
        "lw \\reg,\\addr\n"
        "polyFlags\n"
        ".endif\n"
        ".endm\n"
        ".endm\n"
        "polyFlags\n");
__asm__(".macro polyCorner0\n"
        POLY_STEP(l.s,y:vararg)
        POLY_STEP(mov.s,copyX:vararg)
        POLY_STEP(l.s,firstX:vararg) "l.s \\firstX\nl.s \\y\nmov.s \\copyX\n"
        POLY_STEP(mov.s,copyZ srcZ)
        POLY_STEP(mov.s,copyY:vararg)
        POLY_STEP(sub.s,deltaX:vararg) "sub.s \\deltaX\nl.s $f3,8($10)\nmov.s \\copyY\n"
        POLY_STEP(l.s,firstY:vararg) "l.s \\firstY\nl.s \\copyZ,8($10)\n"
        POLY_STEP(sub.s,deltaY:vararg) "sub.s \\deltaY\npolyCoordinates\n"
        POLY_END4 POLY_END4 ""
        ".endm\n");
__asm__(".macro polyCorner1\n"
        POLY_STEP(l.s,y:vararg)
        POLY_STEP(mov.s,copyX:vararg)
        POLY_STEP(l.s,firstX:vararg) "l.s \\firstX\nl.s \\y\nmov.s \\copyX\n"
        POLY_STEP(mov.s,copyZ srcZ)
        POLY_STEP(mov.s,copyY:vararg)
        POLY_STEP(sw,skipped:vararg)
        POLY_STEP(sub.s,deltaX:vararg) "sub.s \\deltaX\nl.s $f3,8($17)\nmov.s \\copyY\n"
        POLY_STEP(l.s,firstY:vararg) "l.s \\firstY\nl.s \\copyZ,8($17)\n"
        POLY_STEP(sub.s,deltaY:vararg) "sub.s \\deltaY\nsw \\skipped\npolyDestination\n"
        POLY_END4 POLY_END4 ".endm\n"
        ".endm\n");
#define POLY_AP(off) ".ifc \\addr," #off "($15)\nl.s \\f," #off "($24)\npolyCoordinates\n.exitm\n.endif\n"
__asm__(".macro polyCoordinates\n"
        ".macro l.s f addr\n"
        ".purgem l.s\n"
        ".ifc \\f,$f3\n"
        ".ifc \\addr,8($10)\npolyCorner0\n.exitm\n.else\n.ifc \\addr,8($17)\npolyCorner1\n.exitm\n.else\nl.s \\f,\\addr\n.endif\n.endif\npolyCoordinates\n"
        ".else\n"
        POLY_AP(0) POLY_AP(4) POLY_AP(8) "l.s \\f,\\addr\n"
        "polyCoordinates\n"
        ".endif\n"
        ".endm\n"
        ".endm\n"
        "polyCoordinates\n");
#undef POLY_AP

/* Carry both endpoint indices through the four cyclic neighbor lookups. */
__asm__(".macro polyPoints\n"
        POLY_STEP(lw,e aEnd) "lw $13,\\aEnd\n"
        POLY_STEP(bltz,a discard) "bltz $13,\\discard\n"
        POLY_STEP(addu,next start increment) "lw $4,52($sp)\n"
        POLY_STEP(lw,ia arrayA) "addu $6,\\start,\\increment\nlw $9,\\arrayA\n"
        POLY_STEP(lw,b bEnd)
        POLY_STEP(addu,prev first decrement) "addu $7,\\first,\\decrement\n"
        POLY_STEP(addu,ix list pos)
        POLY_STEP(lw,ib arrayB) "lw \\ib,\\arrayB\n"
        POLY_STEP(lbu,vx vertexA)
        POLY_STEP(daddu,saved previous zero) "daddu $15,$4,\\zero\naddu $3,$9,\\pos\n"
        POLY_STEP(addu,jx listB posB)
        POLY_STEP(lbu,n countA) "lbu $12,\\countA\naddu $2,\\listB,$15\nlbu $4,0($3)\n"
        POLY_STEP(mult,prodA indexA stride)
        POLY_STEP(lbu,vy vertexB) "lbu $5,0($2)\n"
        POLY_STEP(mult,prodB indexB width)
        POLY_STEP(addu,p x vertices)
        POLY_STEP(slt,test value limit) "slt $3,$6,$12\n.set push\n.set arch=r5900\nmult \\prodA,$4,\\stride\n.set pop\naddu \\p,\\x,\\vertices\n"
        POLY_STEP(movz,wrap nil cond) "daddu $2,\\nil,\\nil\nmovn $2,$6,$3\n.set push\n.set arch=r5900\nmult \\prodB,$5,\\width\n.set pop\n"
        POLY_STEP(addu,q y verts)
        POLY_STEP(bgez,before valid) "bgez $7,\\valid\n"
        POLY_STEP(daddu,copy:vararg) "addu \\q,\\y,\\verts\n"
        POLY_STEP(addu,last total minus) "addu $7,$12,\\minus\n"
        POLY_STEP(beql,prior end found) "beq $7,$13,\\found\n"
        POLY_STEP(addu,aa baseA alt) "addu \\aa,$9,\\alt\n"
        POLY_STEP(addu,ab baseB other) "addu \\ab,$9,$7\n"
        POLY_STEP(addu,firstPoint offset points) "addu $24,\\offset,\\points\npolySecond\n"
        POLY_END4 POLY_END4 POLY_END4 POLY_END4 POLY_END4 POLY_END4 ".endm\n.endm\n"
        ".endm\n");
__asm__(".macro polySecond\n"
        POLY_STEP(daddu,start index zero) "daddu $14,\\index,\\zero\n"
        POLY_STEP(addu,inc:vararg) "addu \\inc\n"
        POLY_STEP(addu,prev src minus) "addu $7,$14,\\minus\n"
        POLY_STEP(bgez,p valid) "bgez $7,\\valid\n"
        POLY_STEP(addu,last count dec) "addu $7,\\count,\\dec\n"
        POLY_STEP(beql,before end found) "beq $7,$15,\\found\n"
        POLY_STEP(addu,nextAddress:vararg) "addu \\nextAddress\n"
        POLY_STEP(addu,result base alt) "addu \\result,\\base,$7\n"
        POLY_STEP(addu,point:vararg) "addu \\point\npolyEnds\n"
        POLY_END4 POLY_END4 ".endm\n"
        ".endm\n");
__asm__(".macro polyEnds\n"
        POLY_STEP(addu,next end one) "addu \\next,$13,\\one\n"
        POLY_STEP(slt,test value count) "slt \\test,\\value,$12\n"
        POLY_STEP(addu,before source minus) "addu $7,\\source,\\minus\n"
        POLY_STEP(bgez,p valid) "bgez $7,\\valid\n"
        POLY_STEP(addu,last total dec) "addu $7,$12,\\dec\n"
        POLY_STEP(beq,prior start ok) "bnel $7,\\start,\\ok\n"
        POLY_STEP(addu,ix base alt) "addu \\ix,$9,$7\n"
        POLY_STEP(addu,result array other) "addu \\result,$9,\\alt\n"
        POLY_STEP(lbu,vertex address) "lbu $3,\\address\n"
        POLY_STEP(mult,prod v stride) "mult \\prod,$3,\\stride\n"
        POLY_STEP(addu,point:vararg) "addu \\point\npolyFinal\n"
        POLY_END4 POLY_END4 ".endm\n.endm\n.endm\n"
        ".endm\n");
__asm__(".macro polyFinal\n"
        POLY_STEP(addu,next end one) "addu \\next,$15,\\one\n"
        POLY_STEP(movz,wrap:vararg)
        POLY_STEP(addu,before source minus) "addu $7,\\source,\\minus\n"
        POLY_STEP(bltzl,p valid) "bgez $7,\\valid\nmovz \\wrap\n"
        POLY_STEP(addu,last count dec) "addu $7,\\count,\\dec\n"
        POLY_STEP(beq,prior start ok) "bnel $7,$14,\\ok\n"
        POLY_STEP(addu,ix base alt) "addu \\ix,\\base,$7\n"
        POLY_STEP(addu,result array other) "addu \\result,\\array,\\alt\n"
        POLY_STEP(lbu,vertex address) "lbu $3,\\address\n"
        POLY_STEP(mult,prod v stride) "mult \\prod,$3,\\stride\n"
        POLY_END4 POLY_END4 ".endm\n.endm\n"
        ".endm\n");
__asm__(".macro polyOutput\n"
        POLY_STEP(daddu,count:vararg)
        POLY_STEP(sw,skip:vararg)
        POLY_STEP(lw,destination:vararg) "lw \\destination\ndaddu \\count\n"
        POLY_STEP(mult,offset number stride) "mult $3,\\number,\\stride\nlw $4,28($19)\n"
        POLY_STEP(lw,last:vararg)
        POLY_STEP(lw,data address) "lw $2,\\address\nlw \\last\naddu $2,$2,$4\n"
        POLY_STEP(addu,ptr dataReg bytes)
        POLY_STEP(addu,polygon offsetReg array) "addu $3,$3,\\array\nsw \\skip\n"
        POLY_STEP(sw,newData field) "sw $2,8($3)\n"
        POLY_STEP(lw,skipFlag:vararg) "lw \\skipFlag\npolyEnd\n"
        POLY_END4 POLY_END4 ".endm\n.endm\n"
        ".endm\n");
__asm__(".macro polyEnd\n"
        ".macro lw target slot\n"
        ".purgem lw\n"
        ".ifc \\slot,52($sp)\n"
        "lw $4,\\slot\n.macro beq left right targetLabel\n.purgem beq\nbeq \\left,$4,\\targetLabel\n.macro lw d a\n.purgem lw\nlw \\d,\\a\npolyLast\n.endm\n.endm\n"
        ".else\n"
        "lw \\target,\\slot\n"
        "polyEnd\n"
        ".endif\n"
        ".endm\n"
        ".endm\n"
        "\n");
__asm__(".macro polyLast\n"
        ".macro lw target slot\n"
        ".purgem lw\n"
        ".ifc \\slot,52($sp)\n"
        "lw $4,\\slot\n.macro bne left right targetLabel\n.purgem bne\nbne \\left,$4,\\targetLabel\n.endm\n"
        ".else\n"
        "lw \\target,\\slot\n"
        "polyLast\n"
        ".endif\n"
        ".endm\n"
        ".endm\n"
        "\n");
__asm__(".macro polyDestination\n"
        ".macro lw reg arg\n"
        ".purgem lw\n"
        ".ifc \\arg,28($19)\n"
        "polyOutput\n"
        ".else\n"
        "lw \\reg,\\arg\n"
        "polyDestination\n"
        ".endif\n"
        ".endm\n"
        ".endm\n"
        "\n");
#undef POLY_STEP
#undef POLY_END4
#define POLY_NEXT(p, i) ((i) + 1 < (p)->count ? (i) + 1 : 0)
#define POLY_PREV(p, i) ((i) - 1 >= 0 ? (i) - 1 : (p)->count - 1)
#define POLY_DOT(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define POLY_NORMALIZE(v)                                                                          \
    {                                                                                              \
        float inv = 1.0f / sqrtf(POLY_DOT(v, v));                                                  \
        (v)[0] *= inv;                                                                             \
        (v)[1] *= inv;                                                                             \
        (v)[2] *= inv;                                                                             \
    }
#define POLY_CORNER(center, first, second, skip)                                                   \
    {                                                                                              \
        float tz = center[2];                                                                      \
        float ty = center[1];                                                                      \
        float tx = center[0];                                                                      \
        float cx = tx;                                                                             \
        float cy = ty;                                                                             \
        float cz = tz;                                                                             \
        __asm__("" : "+f"(tx), "+f"(ty), "+f"(tz));                                                \
        u[0] = first[0] - tx;                                                                      \
        u[1] = first[1] - ty;                                                                      \
        u[2] = first[2] - tz;                                                                      \
        v[0] = second[0] - cx;                                                                     \
        v[1] = second[1] - cy;                                                                     \
        v[2] = second[2] - cz;                                                                     \
        POLY_NORMALIZE(u);                                                                         \
        POLY_NORMALIZE(v);                                                                         \
        skip = POLY_DOT(u, v) <= -0.99875f;                                                        \
        cross[0] = u[1] * v[2] - u[2] * v[1];                                                      \
        cross[1] = u[2] * v[0] - u[0] * v[2];                                                      \
        cross[2] = u[0] * v[1] - u[1] * v[0];                                                      \
        POLY_NORMALIZE(cross);                                                                     \
    }

/**
 * Merge pairs of coplanar polygons that share an edge into a new polygon list.
 *
 * @behavior MUST join a pair only when the result stays convex, MUST drop straight corners and
 *     MUST copy polygons that find no partner. MUST set the count of each merged source polygon to
 *     0.
 * @param in Merge work state. Its polygon and index counts are reset and then count the output.
 * @param dst Receives the output list. Its polygon and index buffers MUST be large enough.
 * @param src Input list. Merged entries are consumed.
 * @param other List searched for partners. The caller passes `src`.
 * @param points Vertex array that the polygon indices refer to.
 * @return Nonzero when at least one pair was merged, so another pass MAY merge more.
 */
int obMergePolys(ObMerge *in, ObChunkBounds *dst, ObChunkBounds *src, ObChunkBounds *other,
                 float (*points)[3])
{
    register ObMerge *merge __asm__("$19") = in;
    register float(*verts)[3] __asm__("$21") = points;
    int i, changed = 0, j, merged;
    __asm__("" : "+r"(verts));
    merge->numPolys = 0;
    merge->numIndices = 0;
    for (i = 0; i < src->index; i++) {
        int k;
        if (!src->polys[i].count)
            continue;
        merged = 0;
        for (j = 0; j < other->index; j++) {
            ObPolygon *a, *b = j + other->polys;
            float na[3], nb[3];
            int start[2], end[2], l;
            register float *p __asm__("$10");
            float *ap;
            float *bp;
            register float *q __asm__("$17"), *aq, *bq;
            float u[3], v[3], cross[3];
            int skip[2], straight;
            int count;
            if (!b->count)
                continue;
            a = &src->polys[i];
            if (a == b)
                continue;
            na[0] = a->normal[0] / 32767.0f;
            na[1] = a->normal[1] / 32767.0f;
            na[2] = a->normal[2] / 32767.0f;
            nb[0] = b->normal[0] / 32767.0f;
            nb[1] = b->normal[1] / 32767.0f;
            nb[2] = b->normal[2] / 32767.0f;
            if (!(POLY_DOT(na, nb) >= 0.999999f))
                continue;
            start[0] = start[1] = end[0] = end[1] = -1;
            for (k = 0; k < a->count; k++) {
                int next = POLY_NEXT(a, start[0]);
                int prev = POLY_PREV(a, start[0]);
                if (start[0] >= 0 && k != next && k != prev)
                    continue;
                {
                    float *x = verts[a->indices[k]];
                    float x0 = x[0];
                    float x1 = x[1];
                    float x2 = x[2];
                    for (l = 0; l < b->count; l++) {
                        int next = POLY_NEXT(b, start[1]);
                        int prev = POLY_PREV(b, start[1]);
                        if (start[0] >= 0 && l != next && l != prev)
                            continue;
                        {
                            float *y = verts[b->indices[l]];
                            float y0 = y[0];
                            float y1 = y[1];
                            float y2 = y[2];
                            if (x0 == y0 && x1 == y1 && x2 == y2) {
                                if (start[0] < 0) {
                                    start[0] = k;
                                    start[1] = l;
                                } else {
                                    end[0] = k;
                                    end[1] = l;
                                }
                                break;
                            }
                        }
                    }
                    if (end[0] >= 0)
                        break;
                }
            }
            if (start[0] < 0)
                continue;
            /* Orient the common edge in opposite directions. */
            if (end[0] >= 0) {
                int inc = start[0] + 1;
                int next = 0;
                register int one __asm__("$10") = 1;
                register int prev __asm__("$6");
                int reverseA;
                register int reverseB __asm__("$4");
                __asm__("" : "+r"(next), "+r"(one));
                if (inc < a->count)
                    next = inc;
                reverseA = one;
                __asm__("" : "+r"(reverseA), "+r"(next));
                if (end[0] == next)
                    reverseA = 0;
                prev = POLY_PREV(b, start[1]);
                reverseB = one;
                __asm__("" : "+r"(reverseB), "+r"(prev) : "r"(end[1]));
                if (end[1] == prev)
                    reverseB = 0;
                if (reverseA) {
                    if (reverseB) {
                        int s = start[1], t = start[0];
                        start[0] = end[0];
                        end[0] = t;
                        start[1] = end[1];
                        end[1] = s;
                    } else
                        start[0] = start[1] = end[0] = end[1] = -1;
                } else if (reverseB)
                    start[0] = start[1] = end[0] = end[1] = -1;
            }
            if (start[0] < 0 || end[0] < 0)
                continue;
            /* Reject concave joins and omit straight corners. */
            p = verts[a->indices[start[0]]];
            __asm__("" : "+r"(p));
            q = verts[b->indices[end[1]]];
            {
                int next = POLY_NEXT(a, start[0]);
                int prev = POLY_PREV(a, start[0]);
                ap = prev != end[0] ? verts[a->indices[prev]] : verts[a->indices[next]];
            }
            {
                int next = POLY_NEXT(b, start[1]);
                int prev = POLY_PREV(b, start[1]);
                bp = prev != end[1] ? verts[b->indices[prev]] : verts[b->indices[next]];
            }
            {
                register int next __asm__("$2") = POLY_NEXT(a, end[0]);
                int prev = POLY_PREV(a, end[0]);
                __asm__("" : : "r"(next));
                aq = prev != start[0] ? verts[a->indices[prev]] : verts[a->indices[next]];
            }
            {
                register int next __asm__("$2") = POLY_NEXT(b, end[1]);
                int prev = POLY_PREV(b, end[1]);
                __asm__("" : : "r"(next));
                bq = prev != start[1] ? verts[b->indices[prev]] : verts[b->indices[next]];
            }
            POLY_CORNER(p, bp, ap, straight);
            if (!(POLY_DOT(na, cross) >= 0) && !straight)
                continue;
            skip[0] = straight;
            POLY_CORNER(q, aq, bq, straight);
            if (!(POLY_DOT(na, cross) >= 0) && !straight)
                continue;
            {
                int off = merge->numIndices;
                count = 0;
                skip[1] = straight;
                dst->polys[merge->numPolys].indices = &dst->polys->indices[off];
            }
            for (k = end[0]; k != start[0]; k = POLY_NEXT(a, k))
                if (!skip[1] || k != end[0])
                    dst->polys[merge->numPolys].indices[count++] = a->indices[k];
            for (k = start[1]; k != end[1]; k = POLY_NEXT(b, k))
                if (!skip[0] || k != start[1])
                    dst->polys[merge->numPolys].indices[count++] = b->indices[k];
            dst->polys[merge->numPolys].normal[0] = a->normal[0];
            dst->polys[merge->numPolys].normal[1] = a->normal[1];
            dst->polys[merge->numPolys].normal[2] = a->normal[2];
            dst->polys[merge->numPolys].count = count;
            merge->numIndices += count;
            a->count = 0;
            b->count = 0;
            merge->numPolys++;
            changed = merged = 1;
            break;
        }
        if (!merged) {
            dst->polys[merge->numPolys].indices = &dst->polys->indices[merge->numIndices];
            for (k = 0; k < src->polys[i].count; k++)
                dst->polys[merge->numPolys].indices[k] = src->polys[i].indices[k];
            dst->polys[merge->numPolys].normal[0] = src->polys[i].normal[0];
            dst->polys[merge->numPolys].normal[1] = src->polys[i].normal[1];
            dst->polys[merge->numPolys].normal[2] = src->polys[i].normal[2];
            dst->polys[merge->numPolys].count = src->polys[i].count;
            merge->numIndices += src->polys[i].count;
            merge->numPolys++;
        }
    }
    dst->index = merge->numPolys;
    return changed;
}
#undef POLY_NEXT
#undef POLY_PREV
#undef POLY_DOT
#undef POLY_CORNER

#undef POLY_NORMALIZE

/* The EE scheduler keeps the second bounds address in a register.
   Delay a compiler instruction until its corresponding operand is ready. */
#define CH_STEP(op,args) ".macro " #op " " #args "\n.purgem " #op "\n"
#define CH_SAVE(op,name) CH_STEP(op,name:vararg) \
    ".macro " #name "\n.purgem " #name "\n" #op " \\" #name "\n.endm\n"
#define CH_END4 ".endm\n.endm\n.endm\n.endm\n"
__asm__(CH_STEP(addu,tmp base offset)
        CH_STEP(sd,first:vararg) "sd \\first\n"
        CH_SAVE(sd,saveMerge)
        CH_STEP(daddu,buffer:vararg)
        "daddu \\buffer\nsaveMerge\naddu $17,\\base,\\offset\n"
        CH_STEP(daddu,merge:vararg) "daddu \\merge\n"
        CH_STEP(daddu,dst src zero)
        CH_SAVE(sd,saveHigh)
        CH_STEP(daddu,source:vararg) "daddu \\source\nsaveHigh\n"
        CH_SAVE(sd,saveIndex)
        CH_STEP(daddu,pass:vararg) "daddu \\pass\nsaveIndex\n"
        CH_SAVE(sd,saveLast)
        CH_STEP(li,stride:vararg) "li \\stride\nsaveLast\n"
        CH_SAVE(sd,saveSecond)
        CH_STEP(li,sentinel:vararg) "li \\sentinel\nsaveSecond\n"
        CH_STEP(sw,spill addr)
        /* Recompute the address at each use instead of spilling it. */
        ".macro chunkFrame\n.macro lw reg,slot\n.purgem lw\n"
        ".ifc \\slot,\\addr\naddu \\reg,\\base,\\offset\n"
        ".ifc \\reg,$12\n.purgem chunkFrame\n.endif\n"
        ".else\nlw \\reg,\\slot\nchunkFrame\n.endif\n.endm\n.endm\n"
        CH_STEP(lw,geom geomSlot)
        CH_STEP(lw,chunk:vararg) "lw \\chunk\nlw $2,\\geomSlot\n"
        CH_STEP(lw,packets pointer)
        CH_STEP(lw,vertex:vararg) "lw \\vertex\nlw \\packets,0($2)\nchunkFrame\n"
        CH_END4 CH_END4 CH_END4 CH_END4 ".endm\n.endm\n.endm\n");

/* Interleave the buffer swap, argument loads and count resets. */
__asm__(CH_STEP(xor,srcTest:vararg) "xor \\srcTest\n"
        CH_SAVE(sw,clearPolys)
        CH_SAVE(daddu,defaultSrc)
        CH_SAVE(sw,clearIndices)
        CH_SAVE(movn,selectSrc)
        CH_STEP(daddu,nextBuffer:vararg) "daddu \\nextBuffer\ndefaultSrc\n"
        CH_SAVE(lw,readCount)
        CH_STEP(xor,dstTest:vararg) "xor \\dstTest\nselectSrc\n"
        CH_STEP(daddu,defaultDst:vararg) "daddu \\defaultDst\nreadCount\n"
        CH_STEP(mult,bytes count stride)
        CH_STEP(movn,selectDst:vararg) "movn \\selectDst\nclearPolys\n"
        CH_SAVE(sw,storePolys)
        CH_STEP(addu,indices size buffer)
        CH_SAVE(sw,storeIndices)
        CH_SAVE(lw,readChunk)
        CH_STEP(daddu,mergeArg:vararg) "daddu \\mergeArg\nclearIndices\n"
        ".set push\n.set arch=r5900\nmult $3,\\count,\\stride\n.set pop\n"
        CH_STEP(lw,geom geomSlot)
        CH_SAVE(daddu,dstArg)
        CH_SAVE(lw,readFirst)
        CH_STEP(daddu,srcArg:vararg)
        "daddu \\srcArg\nreadChunk\nlw $5,\\geomSlot\nreadFirst\n"
        "addu \\indices,$3,\\buffer\n"
        CH_STEP(lw,xyz pointer) "lw $3,4($5)\n"
        CH_STEP(mult,vertexOffset:vararg)
        "mult \\vertexOffset\nstorePolys\nstoreIndices\ndstArg\n"
        CH_STEP(sq,saveBuf:vararg) "sq \\saveBuf\n"
        CH_STEP(sq,saveSrc:vararg) "sq \\saveSrc\n"
        CH_SAVE(sq,saveBounds)
        CH_SAVE(jal,mergeCall)
        CH_STEP(addu,vertices xyzReg displacement)
        "addu \\vertices,$3,\\displacement\nmergeCall\nchunkFrame\n"
        ".set push\n.set arch=r5900\nsaveBounds\n.set pop\n"
        CH_END4 CH_END4 CH_END4 CH_END4 CH_END4 CH_END4 ".endm\n.endm\n.endm\n");
#undef CH_END4
#undef CH_SAVE
#undef CH_STEP

/**
 * Turn the triangle strips of one chunk into merged collision polygons.
 *
 * @behavior MUST split the strips into triangles and, when the pass needs them, merge until no
 *     pair remains. Pass 0 MUST only measure the work size, pass 1 MUST add the output size and
 *     pass 2 MUST write the output.
 * @param merge Merge state shared across the chunks. `pass` MUST be 0, 1 or 2.
 * @param geom Geometry that owns the strip packets and vertices.
 * @param chunk Chunk record. Word 1 is the first packet and word 3 the first vertex.
 * @param bounds Receives the polygon list in pass 2.
 * @hazard Passes 1 and 2 write into buffers sized by the earlier passes, so the passes MUST run in
 *     order over the same chunks.
 */
void obMergeChunkPolys(ObMerge *merge, ObGeometry *geom, int *chunk, ObChunkBounds *bounds)
{
    ObChunkBounds a, b;
    char *buffer = 0;
    register ObChunkBounds *dst __asm__("$17") = &b;
    ObChunkBounds *src = &a;
    int pass, i, j;

    for (pass = 0; pass < 2; pass++) {
        int (*packet)[4];
        float (*v)[3];
        int index;
        merge->numPolys = 0;
        merge->numIndices = 0;
        index = 0;
        packet = geom->packets + chunk[1];
        v = geom->xyz + chunk[3];
        do {
            int n = ((*packet)[0] & 0x7fff) - 2;
            int flip = ((unsigned)(*packet)[0] >> 16) & 1;
            while (n--) {
                if (pass == 1) {
                    float u[3], w[3], normal[3];
                    float *p = flip ? v[2] : v[1];
                    float *q = flip ? v[1] : v[2];
                    int first = flip ? index + 2 : index + 1;
                    int second = flip ? index + 1 : index + 2;
                    u[0] = p[0] - v[0][0];
                    u[1] = p[1] - v[0][1];
                    u[2] = p[2] - v[0][2];
                    w[0] = q[0] - v[0][0];
                    w[1] = q[1] - v[0][1];
                    w[2] = q[2] - v[0][2];
                    normal[0] = u[1]*w[2] - u[2]*w[1];
                    normal[1] = u[2]*w[0] - u[0]*w[2];
                    normal[2] = u[0]*w[1] - u[1]*w[0];
                    {
                        float inv = 1.0f / sqrtf(normal[0]*normal[0] + normal[1]*normal[1] + normal[2]*normal[2]);
                        normal[0] *= inv;
                        normal[1] *= inv;
                        normal[2] *= inv;
                    }
                    dst->polys[merge->numPolys].indices = dst->polys->indices + merge->numIndices;
                    dst->polys[merge->numPolys].count = 3;
                    dst->polys[merge->numPolys].indices[0] = index;
                    dst->polys[merge->numPolys].indices[1] = first;
                    dst->polys[merge->numPolys].indices[2] = second;
                    dst->polys[merge->numPolys].normal[0] = normal[0] * 32767.0f;
                    dst->polys[merge->numPolys].normal[1] = normal[1] * 32767.0f;
                    dst->polys[merge->numPolys].normal[2] = normal[2] * 32767.0f;
                }
                merge->numPolys++;
                merge->numIndices += 3;
                index++;
                v++;
                flip = 1 - flip;
            }
            index += 2;
            v += 2;
            if ((*packet)[0] & 0x8000) break;
            packet++;
        } while (1);
        if (!merge->numPolys)
            return;
        if (!pass) {
            if (!merge->pass) {
                int size = (merge->numPolys * sizeof(ObPolygon) + merge->numIndices + 15) & 0xfffffff0U;
                if (size > merge->size)
                    merge->size = size;
                return;
            }
            dst->index = merge->numPolys;
            buffer = merge->first;
            dst->polys = (ObPolygon *)buffer;
            dst->polys->indices = (unsigned char *)(dst->polys + merge->numPolys);
        }
    }
    do {
        buffer = buffer == merge->first ? merge->second : merge->first;
        dst = dst == &a ? &b : &a;
        src = src == &a ? &b : &a;
        merge->numPolys = 0;
        merge->numIndices = 0;
        dst->polys = (ObPolygon *)buffer;
        dst->polys->indices = (unsigned char *)(dst->polys + src->index);
        __asm__("" : : : "memory");
    } while (obMergePolys(merge, dst, src, src, geom->xyz + chunk[3]));
    src = src == &a ? &b : &a;
    if (merge->pass == 1) {
        merge->outputSize += (merge->numPolys * sizeof(ObPolygon) + merge->numIndices + 15) & 0xfffffff0U;
        return;
    }
    bounds->polys = (ObPolygon *)((char *)merge->output + merge->outputSize);
    bounds->polys->indices = (unsigned char *)(bounds->polys + merge->numPolys);
    merge->outputSize += (merge->numPolys * sizeof(ObPolygon) + merge->numIndices + 15) & 0xfffffff0U;
    bounds->index = src->index;
    merge->numIndices = 0;
    for (i = 0; i < src->index; i++) {
        bounds->polys[i].count = src->polys[i].count;
        bounds->polys[i].normal[0] = src->polys[i].normal[0];
        bounds->polys[i].normal[1] = src->polys[i].normal[1];
        bounds->polys[i].normal[2] = src->polys[i].normal[2];
        bounds->polys[i].indices = bounds->polys->indices + merge->numIndices;
        merge->numIndices += src->polys[i].count;
        for (j = 0; j < src->polys[i].count; j++)
            bounds->polys[i].indices[j] = src->polys[i].indices[j];
    }
}

/**
 * Compute the bounding box of the vertices of one chunk.
 *
 * @behavior MUST walk the strip packets until the end bit and write the minimum and maximum of
 *     each axis.
 * @param geometry Geometry that owns the packets and vertices.
 * @param chunk Chunk record with the first packet and first vertex.
 * @param bounds Receives the minimum and maximum corners.
 * @note The vertex sum is accumulated and then discarded.
 */
void obCalcChunkBounds(ObGeometry *geometry, ObVifChunk *chunk, struct ObBounds *bounds) {
    int (*packet)[4] = geometry->packets + chunk->firstPacket;
    float (*vertex)[3] = geometry->xyz + chunk->start;
    float lo[4], hi[4], sum[4];
    int count, i;
    lo[0] = lo[1] = lo[2] = 1.0e30f;
    hi[0] = hi[1] = hi[2] = -1.0e30f;
    sum[0] = sum[1] = sum[2] = 0.0f;
    for (;; packet++) {
        count = (*packet)[0] & 0x7fff;
        while (count--) {
            for (i = 0; i < 3; i++) {
                if ((*vertex)[i] < lo[i]) lo[i] = (*vertex)[i];
                if ((*vertex)[i] > hi[i]) hi[i] = (*vertex)[i];
                sum[i] += (*vertex)[i];
            }
            vertex++;
        }
        if ((*packet)[0] & 0x8000)
            break;
    }
    for (i = 0; i < 3; i++) {
        bounds->min[i] = lo[i];
        bounds->max[i] = hi[i];
    }
}
void memFree(void *ptr);
void exit(int code);

/**
 * Build the collision boxes and merged polygons of one model part.
 *
 * @behavior MUST allocate one entry per chunk, store the array in the part and fill its boxes and
 *     polygons. MUST store null when the part has no chunk.
 * @param p Model part to process.
 * @param bounds Selects the geometry. Null uses the first chunk list, any other value the second.
 *     It is stored in every entry as its mode.
 * @note The game exits with status 1 when the entry array cannot be allocated.
 * @hazard The part keeps the allocated arrays. The later allocations are not checked.
 */
void obCalcPartBounds(ObPart *p, void *bounds)
{
    ObMerge merge;
    ObGeometry *geometry;
    int *first, *chunk;
    int n, i;
    ObChunkBounds *entry;
    if (bounds) {
        first = ((int **)p)[3];
        geometry = &p->geometry[1];
    } else {
        first = ((int **)p)[2];
        geometry = &p->geometry[0];
    }
    n = 0;
    for (chunk = first; chunk && chunk[5] >= 0; chunk += 6)
        n++;
    if (!n) {
        ((ObChunkBounds **)p)[19] = 0;
        return;
    }
    entry = memAlloc((n * sizeof(*entry) + 15) & ~15, 1);
    if (!entry)
        exit(1);
    ((ObChunkBounds **)p)[19] = entry;
    for (i = 0; i < n; i++)
        ((ObChunkBounds **)p)[19][i].mode = bounds;
    for (chunk = first, entry = ((ObChunkBounds **)p)[19]; chunk[5] >= 0; chunk += 6, entry++)
        obCalcChunkBounds(geometry, (ObVifChunk *)chunk, &entry->bounds);
    for (i = 0; i < n; i++)
        ((ObChunkBounds **)p)[19][i].index = -1;
    merge.pass = 0;
    merge.size = 0;
    merge.outputSize = 0;
    for (chunk = first, entry = ((ObChunkBounds **)p)[19]; chunk[5] >= 0; chunk += 6, entry++)
        obMergeChunkPolys(&merge, geometry, chunk, entry);
    merge.pass = 1;
    merge.first = memAlloc((merge.size * 2 + 15) & 0xfffffff0U, 0);
    merge.second = merge.first + merge.size;
    for (chunk = first, entry = ((ObChunkBounds **)p)[19]; chunk[5] >= 0; chunk += 6, entry++)
        obMergeChunkPolys(&merge, geometry, chunk, entry);
    merge.pass = 2;
    merge.output = memAlloc(merge.outputSize, 1);
    merge.outputSize = 0;
    for (chunk = first, entry = ((ObChunkBounds **)p)[19]; chunk[5] >= 0; chunk += 6, entry++)
        obMergeChunkPolys(&merge, geometry, chunk, entry);
    memFree(merge.first);
}

/**
 * Build the collision data of every part of a model.
 *
 * @behavior MUST call obCalcPartBounds once per part.
 * @param ob Model whose parts precede it in memory.
 * @param bounds Geometry selector passed to obCalcPartBounds.
 */
void obCalcBounds(ObModel *ob, void *bounds) {
    int n = ob->numparts;
    ObPart *p = (ObPart *)ob - n;
    int i = n - 1;
    if (n != 0) {
        do {
            obCalcPartBounds(p, bounds);
            p++;
        } while (--i != -1);
    }
}

#define RL(f) if (f) f += base

/**
 * Turn the file offsets of every model part into pointers.
 *
 * @behavior MUST add `base` to each nonzero pointer word of each part and MUST clear the collision
 *     box pointer.
 * @param ob Loaded model whose parts precede it in memory.
 * @param base Load address of the file.
 * @hazard MUST run exactly once on a loaded file. A second run corrupts every pointer.
 */
void obRelocate(ObModel *ob, int base)
{
    int i;
    RlPart *parts = (RlPart *)ob - ob->numparts;
    for (i = 0; i < ob->numparts; i++) {
        RL(parts[i].w[2]);
        RL(parts[i].w[5]);
        RL(parts[i].w[6]);
        RL(parts[i].w[7]);
        RL(parts[i].w[8]);
        RL(parts[i].w[9]);
        RL(parts[i].w[10]);
        RL(parts[i].w[3]);
        RL(parts[i].w[11]);
        RL(parts[i].w[12]);
        RL(parts[i].w[13]);
        RL(parts[i].w[14]);
        RL(parts[i].w[15]);
        RL(parts[i].w[16]);
        RL(parts[i].w[4]);
        RL(parts[i].w[18]);
        parts[i].w[19] = 0;
    }
}
#undef RL

/**
 * Queue the numbered textures of a preloaded model.
 *
 * @behavior MUST register each texture of the list with the second preload pass and mark the
 *     record preloaded. MUST do nothing without a preload record or for a list that holds
 *     addresses.
 * @param id File id of the model.
 */
void obPreloadTextures(int id) {
    Preload *p = preloadGetOb(id);
    if (p != 0) {
        int *base = p->arg;
        ObTexInfo *tex = (ObTexInfo *)(base[0] + (unsigned int)base);
        ObTex *tail = (ObTex *)(base[1] + (unsigned int)base);
        if (!(tex->flags & 0x10000000)) {
            int i;
            for (i = 0; tex[i].offset != -1; i++) {
                preloadPass2AddTexNum(tex[i].offset, (int)&tex[i], 0);
            }
            tail->loaded = 1;
        }
    }
}

/**
 * Set the clipping flag used when DMA lists are built.
 *
 * @behavior MUST store `clip` in `doclip`.
 * @param clip Nonzero enables clipping.
 */
void obLoadSetClip(int clip) {
    doclip = clip;
}

/**
 * Turn the texture offsets of a list into addresses.
 *
 * @behavior MUST add `base` to every entry that has flag 0x10000000, up to the entry whose offset
 *     is -1.
 * @param info Texture list that ends with an offset of -1.
 * @param base Load address of the file.
 */
void texinfoRelocate(ObTexInfo *info, int base) {
    int i = 0;
    while (info[i].offset != -1) {
        if (info[i].flags & 0x10000000) {
            info[i].offset += base;
        }
        i++;
    }
}

/**
 * Release the four texture buffers.
 *
 * @behavior MUST mark all four buffers free and reset texture buffers 1 to 4.
 */
void obResetTextures(void) {
    tbuffers[0] = 0;
    tbuffers[1] = 0;
    tbuffers[2] = 0;
    tbuffers[3] = 0;
    emResetTexBuffer(1);
    emResetTexBuffer(2);
    emResetTexBuffer(3);
    emResetTexBuffer(4);
}
void emSelectTexBuffer(int buf);
void emLoadTextureAddr(int offset, ObTexInfo *entry, ObTexInfo *target);
void emLoadTextureNum(int offset, ObTexInfo *entry, ObTexInfo *target);
void bcopy(const void *src, void *dst, unsigned size);

/**
 * Load the textures of a model.
 *
 * @behavior MUST copy an address list, take a free texture buffer and load each entry by address.
 *     Otherwise MUST load each entry by number into buffer 0. MUST mark the model loaded.
 * @param ob Model texture header.
 * @hazard With no free buffer the buffer number stays -1 and the code writes before `tbuffers`.
 */
void obLoadTextures(void *ob)
{
    ObTex *tex = ob;
    ObTexInfo *list = tex->model.textures;
    int i;
    if (list->flags & 0x10000000) {
        int bytes;
        int j;
        for (j = 0; list[j].offset != -1; j++) {
        }
        bytes = (j + 1) * sizeof(ObTexInfo);
        if (!((ObTexInfo **)tex)[4])
            ((ObTexInfo **)tex)[4] = memAlloc(bytes, 1);
        bcopy(list, ((ObTexInfo **)tex)[4], bytes);
        tex->buf = -1;
        list = ((ObTexInfo **)tex)[4];
        {
            int k;
            for (k = 0; k < 4; k++) {
                if (!tbuffers[k])
                    tex->buf = k + 1;
            }
        }
        emSelectTexBuffer(tex->buf);
        {
            int slot = tex->buf - 1;
            ((int *)tbuffers)[slot] = 1;
        }
        i = 0;
        while (list[i].offset != -1) {
            emLoadTextureAddr(list[i].offset, &list[i], &list[i]);
            i++;
        }
        emSelectTexBuffer(0);
    } else {
        tex->buf = 0;
        ((ObTexInfo **)tex)[4] = 0;
        for (i = 0; list[i].offset != -1; i++)
            emLoadTextureNum(list[i].offset, &list[i], &list[i]);
    }
    tex->loaded = 1;
}

/**
 * Release the texture buffer of a model.
 *
 * @behavior MUST mark the model unloaded and free its buffer.
 * @param tex Model texture header. It MUST own buffer 1 to 4.
 * @hazard A model that uses buffer 0 indexes one before `tbuffers`.
 */
void obFreeTextures(ObTex *tex) {
    tex->loaded = 0;
    emResetTexBuffer(tex->buf);
    tbuffers[tex->buf - 1] = 0;
}

/**
 * Load a model file and prepare it for drawing.
 *
 * @behavior MUST take the preloaded data, the file in memory or a fresh load, relocate it, load
 *     numbered textures and build the graphics data.
 * @param id File id of the model.
 * @return The relocated model inside the file buffer.
 * @note Textures of a list that holds addresses are loaded later, by obInstNew.
 */
void *obLoad(int id) {
    Preload *pre = preloadGetOb(id);
    int *buf;
    ObTex *ob;
    if (pre != 0) {
        buf = pre->arg;
    } else {
        buf = (int *)fileGetMem(id);
        if (buf == 0) {
            buf = (int *)fileLoad(id, 1, 0);
        }
    }
    ob = (ObTex *)(buf[1] + (int)buf);
    ob->model.textures = (void *)(buf[0] + (int)buf);
    texinfoRelocate((ObTexInfo *)ob->model.textures, (int)buf);
    obRelocate((ObModel *)ob, (int)buf);
    if (!(((ObTexInfo *)ob->model.textures)->flags & 0x10000000)) {
        obLoadTextures(ob);
    }
    obPrecalcGfxData((ObModel *)ob);
    return ob;
}

#define VIF_UNPACK(table, op, count) \
    *dst++ = 0; \
    *dst++ = 0; \
    *dst++ = 0x01000404; \
    *dst++ = (op) | ((count) << 16) | table[chunk->format]

/**
 * Build the VIF unpack commands of one part and buffer.
 *
 * @behavior MUST write one command block per chunk, 80 bytes for part type 0 and 96 bytes for
 *     types 1 to 3, and store the block pointer in the model.
 * @param ob Model that owns the part.
 * @param part Part index from 0 to numparts - 1.
 * @param buffer Chunk set, 0 or 1.
 * @hazard The pointer is null for a part without chunks or of another type.
 */
void partPrecalcVifData(ObModel *ob, int part, int buffer)
{
    ObPart *p = (ObPart *)ob - ob->numparts + part;
    ObVifChunk *chunk = buffer ? p->chunks[1] : p->chunks[0];
    int n = 0;
    int *data = 0;
    int i;

    if (chunk) {
        ObVifChunk *end;
        for (end = chunk; end->format >= 0; end++)
            n++;
        if ((unsigned char)p->kind == 0) {
            data = memAlloc(n * 80, 1);
            for (i = 0; i < n; i++, chunk++) {
                int *dst = data + i * 20;
                VIF_UNPACK(ucode_loadgif, 0x6c008000, chunk->packets);
                VIF_UNPACK(ucode_loadxyzw, 0x68008000, (chunk->vertices + 3) & ~3U);
                VIF_UNPACK(ucode_loadst, 0x6c008000, chunk->vertices);
                VIF_UNPACK(ucode_loadrgba, 0x6e008000, (chunk->vertices + 3) & ~3U);
                if (chunk->format == 3) {
                    VIF_UNPACK(ucode_loadnorm, 0x68008000, (chunk->vertices + 3) & ~3U);
                }
            }
        } else if ((unsigned char)p->kind >= 1 && (unsigned char)p->kind <= 3) {
            data = memAlloc(n * 96, 1);
            for (i = 0; i < n; i++, chunk++) {
                int *dst = data + i * 24;
                VIF_UNPACK(ucode_loadgif, 0x6c008000, chunk->packets);
                VIF_UNPACK(ucode_loadxyzw, 0x68008000, (chunk->vertices + 3) & ~3U);
                VIF_UNPACK(ucode_loadbind, 0x6e008000, (chunk->vertices + 3) & ~3U);
                VIF_UNPACK(ucode_loadst, 0x6c008000, chunk->vertices);
                VIF_UNPACK(ucode_loadrgba, 0x6e008000, (chunk->vertices + 3) & ~3U);
                if (chunk->format == 4) {
                    VIF_UNPACK(ucode_loadnorm, 0x68008000, (chunk->vertices + 3) & ~3U);
                }
            }
        }
    }
    ((int **)ob->vifData[buffer])[part] = data;
}
#undef VIF_UNPACK

void dlPushDmaTag(ObDmaTag *tags);
void dlPopDmaTag(void);

/**
 * Append one DMA tag that sends data by reference.
 *
 * @param data Quadword aligned data.
 * @param qwc Size in quadwords.
 */
static __inline__ void obPushRef(void *data, int qwc)
{
    gfxtag->id = 0x30;
    gfxtag->next = data;
    gfxtag->qwc = qwc;
    gfxtag++;
}
#define OB_STREAM(addr, size) { \
    obPushRef(commands, 1); \
    { void *stream = (addr); obPushRef(stream, size); } \
    commands += 4; \
}
#define OB_DMA_LIST(tags, normalFormat, stride, bind) { \
    ObVifChunk *end = chunk; \
    int n = 0; \
    for (; end->format >= 0; end++) { \
        n += tags; \
        if (end->format == normalFormat) \
            n += 2; \
        if (end->texture >= 0) \
            n++; \
    } \
    data = memAlloc((n + 1) * 16, 1); \
    dlPushDmaTag(data); \
    for (; chunk->format >= 0; chunk++, i++) { \
        int *commands = vif + i * stride; \
        OB_STREAM((void *)(chunk->firstPacket * 16 + (int)g->packets), chunk->packets); \
        OB_STREAM((void *)(chunk->start * 12 + (int)g->xyz), (((chunk->vertices + 3) & ~3U) * 3) >> 2); \
        if (bind) { \
            OB_STREAM((void *)(chunk->start * 4 + (int)g->indices), (chunk->vertices + 3) >> 2); \
        } \
        OB_STREAM((void *)(chunk->start * 16 + (int)g->st), chunk->vertices); \
        OB_STREAM((void *)(chunk->start * 4 + (int)g->rgba), (chunk->vertices + 3) >> 2); \
        if (chunk->format == normalFormat) { \
            OB_STREAM((void *)(chunk->start * 12 + (int)g->normals), (((chunk->vertices + 3) & ~3U) * 3) >> 2); \
        } \
        if (chunk->texture >= 0) { \
            int index = textures[chunk->texture].offset; \
            if (index < 0) \
                index = 0; \
            obPushRef(((EmImage *)thistexbuf->texs)[index].commands, 8); \
        } \
        { \
            int (*program)[8] = startucode; \
            if (!bind && chunk->format == 3 && !doclip) { \
                obPushRef(program[5], 1); \
            } else { \
                obPushRef(startucode[chunk->format], 1); \
            } \
        } \
    } \
    dlPopDmaTag(); \
}

/**
 * Build the DMA list that draws one part and buffer.
 *
 * @behavior MUST chain the VIF commands, vertex streams, texture commands and microprogram of each
 *     chunk and store the list in the model. MUST store null on level 102.
 * @param ob Model that owns the part. partPrecalcVifData MUST have run for it.
 * @param part Part index from 0 to numparts - 1.
 * @param buffer Chunk set, 0 or 1.
 */
void partPrecalcDmaData(ObModel *ob, int part, int buffer)
{
    ObPart *p = (ObPart *)ob - ob->numparts + part;
    ObVifChunk *chunk = buffer ? p->chunks[1] : p->chunks[0];
    ObGeometry *g = buffer ? &p->geometry[1] : &p->geometry[0];
    ObTexInfo *textures = ob->textureOverride;
    ObDmaTag *data = 0;
    int *vif;
    int i;
    if (!textures)
        textures = ob->textures;
    if (lvlevelnum == 102) {
        ((ObDmaTag **)ob->dmaData[buffer])[part] = 0;
        return;
    }
    vif = ((int **)ob->vifData[buffer])[part];
    if (chunk) {
        i = 0;
        if (p->kind == 0) {
            OB_DMA_LIST(9, 3, 20, 0);
        } else if ((unsigned char)p->kind >= 1 && (unsigned char)p->kind <= 3) {
            OB_DMA_LIST(11, 4, 24, 1);
        }
    }
    ((ObDmaTag **)ob->dmaData[buffer])[part] = data;
}
#undef OB_DMA_LIST
#undef OB_STREAM

void partPrecalcVifData(ObModel *ob, int part, int buffer);
void partPrecalcDmaData(ObModel *ob, int part, int buffer);

/**
 * Build the graphics data of every part of a model.
 *
 * @behavior MUST allocate the VIF and DMA tables and fill both buffers of every part.
 * @param ob Relocated model.
 */
void obPrecalcGfxData(ObModel *ob) {
    int part = 0;
    ob->vifData[0] = memAlloc((ob->numparts * 4 + 15) & 0xfffffff0u, 1);
    ob->vifData[1] = memAlloc((ob->numparts * 4 + 15) & 0xfffffff0u, 1);
    ob->dmaData[0] = memAlloc((ob->numparts * 4 + 15) & 0xfffffff0u, 1);
    ob->dmaData[1] = memAlloc((ob->numparts * 4 + 15) & 0xfffffff0u, 1);
    for (; part < ob->numparts;) {
        partPrecalcVifData(ob, part, 0);
        partPrecalcVifData(ob, part, 1);
        partPrecalcDmaData(ob, part, 0);
        partPrecalcDmaData(ob, part++, 1);
    }
}

#define BUILD_DMA(frame, side, field) { \
    savedDma = ((int **)inst->model->dmaData[side])[i]; \
    ((int **)inst->model->dmaData[side])[i] = 0; \
    part->field = memAlloc(bytes, 1); \
    partPrecalcDmaData(inst->model, i, side); \
    inst->dma[frame][side][i] = ((int **)inst->model->dmaData[side])[i]; \
    inst->data[frame][side][i] = part->field; \
    ((int **)inst->model->dmaData[side])[i] = savedDma; \
    part->field = savedData; \
}

#define BUILD_SIDE(side, field) { \
    if (part->chunks[side]) { \
        ObVifChunk *entry = part->chunks[side]; \
        int *savedDma; \
        int bytes; \
        if (entry->format >= 0) { \
            while (entry[1].format >= 0) { \
                savedDma = ((int **)inst->model->dmaData[side])[i]; \
                entry++; \
            } \
        } \
        savedData = part->field; \
        bytes = ((entry->start + entry->vertices) * 4 + 15) & 0xfffffff0U; \
        BUILD_DMA(0, side, field); \
        BUILD_DMA(1, side, field); \
    } else { \
        inst->dma[0][side][i] = 0; \
        inst->data[0][side][i] = 0; \
        inst->dma[1][side][i] = 0; \
        inst->data[1][side][i] = 0; \
    } \
}

/**
 * Give an instance its own double buffered vertex data and DMA lists.
 *
 * @behavior MUST allocate two copies of the data of each part that has entries, build a DMA list
 *     for each copy and mark the instance active.
 * @param input Instance with a model whose graphics data is built.
 * @hazard The model tables are swapped for a moment and restored, so the call MUST NOT run while
 *     the model is drawn.
 */
void obPrecalcDbufGfxData(ObInst *input)
{
    ObInst *inst = input;
    ObPart *parts = (ObPart *)inst->model - inst->model->numparts;
    int i;
#define ALLOC_TABLE() memAlloc((inst->model->numparts * 4 + 15) & 0xfffffff0U, 1)
    inst->dma[0][0] = ALLOC_TABLE();
    inst->dma[0][1] = ALLOC_TABLE();
    inst->dma[1][0] = ALLOC_TABLE();
    inst->dma[1][1] = ALLOC_TABLE();
    inst->data[0][0] = ALLOC_TABLE();
    inst->data[0][1] = ALLOC_TABLE();
    inst->data[1][0] = ALLOC_TABLE();
    inst->data[1][1] = ALLOC_TABLE();
#undef ALLOC_TABLE
    inst->active = 1;
    for (i = 0; i < inst->model->numparts; i++) {
        ObPart *part = &parts[i];
        int *savedData;
        BUILD_SIDE(0, geometry[0].rgba);
        BUILD_SIDE(1, geometry[1].rgba);
    }
}
#undef BUILD_SIDE
#undef BUILD_DMA

/**
 * Shift the texture indices of a part, its children and its siblings.
 *
 * @behavior MUST add `off` to every nonnegative texture index of both entry lists. MUST NOT
 *     descend below a part of type 3.
 * @param ob Model that owns the parts.
 * @param idx First part index.
 * @param off Amount to add.
 */
void partSetTextureOffset(ObModel *ob, int idx, int off)
{
    ObPart *part = (ObPart *)ob - ob->numparts + idx;
    ObVifChunk *entry0, *entry1;
    if (part->chunks[0]) {
        entry0 = part->chunks[0];
        for (; entry0->format >= 0; entry0++) {
            if (entry0->texture >= 0) {
                entry0->texture += off;
            }
        }
    }
    if (part->chunks[1]) {
        entry1 = part->chunks[1];
        for (; entry1->format >= 0; entry1++) {
            if (entry1->texture >= 0) {
                entry1->texture += off;
            }
        }
    }
    if (part->child >= 0 && part->kind != 3) {
        partSetTextureOffset(ob, part->child, off);
    }
    if (part->next >= 0) {
        partSetTextureOffset(ob, part->next, off);
    }
}

/**
 * Replace the texture list of a model.
 *
 * @behavior MUST call partSetTextureOffset2 with 0 and then store the list.
 * @param tex Model texture header.
 * @param list New texture list. It MUST outlive the model.
 */
void obSetTexList(ObTex *tex, void *list) {
    partSetTextureOffset2(tex, 0);
    tex->model.textures = list;
}
void partTransform(void *a, int b, int c, void *d);
void partColour(void *a, int b, int c, void *d);

void matrixVecMul(void *matrix, void *vector);

/**
 * Apply a matrix to the vertex data of a part, its children and its siblings.
 *
 * @behavior MUST transform every vertex of the chosen chunk list in place. For the second set MUST
 *     also transform the light vectors and part points.
 * @param a Model that owns the parts.
 * @param idx First part index.
 * @param option Geometry set, 0 or 1.
 * @param mat Transform matrix.
 * @hazard The change is permanent, so a second call applies the matrix again.
 */
void partTransform(void *a, int idx, int option, void *mat)
{
    ObModel *ob = a;
    ObPart *p = (ObPart *)ob - ob->numparts + idx;
    ObVifChunk *chunk = option ? p->chunks[1] : p->chunks[0];
    ObGeometry *geometry = option ? &p->geometry[1] : &p->geometry[0];
    int i, j;
    if (option) {
        for (i = 0; i < p->numlights; i++) {
            float *v = (float *)((char *)&p->lights[i] + 8);
            for (j = 0; j < 5; j++) {
                matrixVecMul(mat, v);
                matrixVecMul(mat, v + 15);
                v += 3;
            }
        }
        for (i = 0; i < (signed char)p->numpoints; i++)
            matrixVecMul(mat, ((float **)p)[18] + 3 * i);
    }
    if (chunk) {
            for (; chunk->format >= 0; chunk++) {
                int (*packet)[4] = geometry->packets + chunk->firstPacket;
                float (*vertex)[3] = geometry->xyz + chunk->start;
                int count = (*packet)[0] & 0x7fff;
                int end = (*packet)[0] & 0x8000;
                int finished = 0;
                while (!finished) {
                    for (i = 0; i < count; i++) {
                        matrixVecMul(mat, *vertex);
                        vertex++;
                    }
                    if (!end) {
                        packet++;
                        count = (*packet)[0] & 0x7fff;
                        end = (*packet)[0] & 0x8000;
                    } else {
                        finished = 1;
                    }
                }
            }
    }
    if (p->child >= 0 && p->kind != 3)
        partTransform(ob, p->child, option, mat);
    if (p->next >= 0)
        partTransform(ob, p->next, option, mat);
}

/**
 * Apply a matrix to both geometry sets of a model.
 *
 * @behavior MUST call partTransform from part 0 for set 0 and set 1.
 * @param a Model to transform.
 * @param b Transform matrix.
 */
void obTransform(void *a, void *b) {
    partTransform(a, 0, 0, b);
    partTransform(a, 0, 1, b);
}

/**
 * Multiply the vertex colours of a part, its children and its siblings by a colour.
 *
 * @behavior MUST scale each byte of each vertex colour by the byte of the packed colour in the
 *     opposite position, divided by 256.
 * @param a Model that owns the parts.
 * @param idx First part index.
 * @param alt Geometry set, 0 or 1.
 * @param colour Packed 32 bit colour passed as a pointer value.
 * @hazard The change is permanent, so repeated calls darken the model.
 */
void partColour(void *a, int idx, int alt, void *colour)
{
    ObModel *ob = a;
    unsigned int col = (unsigned int)colour;
    ObPart *p = (ObPart *)ob - ob->numparts + idx;
    ObVifChunk *chunk = alt ? p->chunks[1] : p->chunks[0];
    ObGeometry *geometry;
    int i;
    if (alt) {
        for (i = 0; i < p->numlights; i++) {
        }
        geometry = &p->geometry[1];
    } else {
        geometry = &p->geometry[0];
    }
    if (chunk) {
        for (; chunk->format >= 0; chunk++) {
            unsigned int *rgba = (unsigned int *)geometry->rgba + chunk->start;
            for (i = 0; i < chunk->vertices; i++) {
                unsigned int v = rgba[i];
                unsigned int a = (v & 255) * (col >> 24) >> 8;
                unsigned int b = (v >> 8 & 255) * (col >> 16 & 255) >> 8;
                unsigned int g = (v >> 16 & 255) * (col >> 8 & 255) >> 8;
                unsigned int r = (v >> 24) * (col & 255) >> 8;
                rgba[i] = a | (b << 8) | (g << 16) | (r << 24);
            }
        }
    }
    if (p->child >= 0 && p->kind != 3)
        partColour(ob, p->child, alt, colour);
    if (p->next >= 0)
        partColour(ob, p->next, alt, colour);
}

/**
 * Multiply both vertex colour sets of a model by a colour.
 *
 * @behavior MUST call partColour from part 0 for set 0 and set 1.
 * @param a Model to colour.
 * @param b Packed 32 bit colour passed as a pointer value.
 */
void obColour(void *a, void *b) {
    partColour(a, 0, 0, b);
    partColour(a, 0, 1, b);
}

void obBindSkeleton(ObInst *inst, ObSkeletalModel *model, int secondary);

/**
 * Create an object instance for a model.
 *
 * @behavior MUST load the textures when needed, reuse a deleted slot or take a new one, and reset
 *     its state. MUST bind the skeleton for skeleton 0 or 1 and add the model lights when the
 *     owner type is 2.
 * @param owner Owner record of the instance.
 * @param model Skeletal model record to instance.
 * @return The new instance.
 * @hazard The pool size is not checked. Animated instances share one scratchpad address for their
 *     matrices.
 */
ObInst *obInstNew(int *owner, ObSkeletalModel *model)
{
    ObInst *inst = 0;
    ObModel *geometry = model->model;
    int i;
    int *words;
    if (!((ObTex *)geometry)->loaded) {
        obLoadTextures(geometry);
        geometry = model->model;
    }
    if (!num_deleted_instances) {
        inst = &((ObInst *)obinstances)[num_instances++];
    } else {
        for (i = 0; !inst && i < num_instances; i++) {
            ObInst *candidate = &((ObInst *)obinstances)[i];
            if (!*(ObModel **)candidate)
                inst = candidate;
        }
        if (!inst) {
            inst = &((ObInst *)obinstances)[num_instances++];
            num_deleted_instances = 0;
        } else {
            num_deleted_instances--;
        }
    }
    words = (int *)inst;
    words[61] = (int)owner;
    words[24] = 0;
    words[25] = 0;
    words[35] = 0;
    words[38] = 0;
    words[40] = 0;
    words[41] = 0;
    words[51] = 0;
    words[54] = 0;
    words[56] = 0;
    words[57] = 0;
    words[58] = 0;
    words[59] = 0;
    words[60] = 0;
    words[63] = 0;
    words[64] = 0;
    words[65] = 0;
    words[66] = 0;
    words[67] = 0;
    words[68] = 0;
    words[69] = 0;
    words[70] = 0;
    words[71] = 0;
    words[72] = 0;
    *(ObModel **)inst = geometry;
    obInstResetOverride(inst);
    if (!model->model->numMatrices
#ifndef VERSION_US_1_1
        || ((int *)words[61])[2] != 8
#endif
    ) {
        words[1] = 0;
        words[6] = 0;
        words[7] = 0;
    } else {
        ObModel *m = *(ObModel **)inst;
        int addr = 0x70000000;
        int n;
        int bytes;
        words[6] = 0;
        n = m->numMatrices;
        words[7] = 0;
        bytes = n * 128;
        addr = bytes + addr;
        n *= 64;
        words[1] = addr;
        addr += n;
        words[2] = addr;
        addr += n;
        words[3] = addr;
        addr += n;
        words[4] = addr;
        addr += n;
        words[5] = addr;
    }
    if ((unsigned)model->skeleton < 2)
        obBindSkeleton((ObInst *)inst, model, !model->bones);
    else {
        words[22] = 0;
        words[23] = 0;
    }
    if (owner[2] == 2)
        bglightAdd((ObModel **)inst);
    *(short *)&words[73] = 0;
    words[62] = 0;
    words[8] = 0;
    words[9] = 0;
    return inst;
}

/**
 * Restore the default draw overrides of an instance.
 *
 * @behavior MUST select the default blend, dither and depth modes and clear the override colour.
 *     The default blend mode is 0 on US 1.1 and -1 elsewhere.
 * @param o Instance to reset.
 */
void obInstResetOverride(ObInst *o) {
#ifdef VERSION_US_1_1
    o->blendMode = 0;
#else
    o->blendMode = -1;
#endif
    o->ditherMatrix = -1;
    o->zbMode = -1;
    o->fixedRgba = 0;
    o->f312 = 0.0f;
    o->c1 = 0;
    o->c2 = 0;
    o->c3 = 0;
}

void relocateParts(ObInst *inst, void *model, int first);

/**
 * Attach a skeleton and its shared bone tables to an instance.
 *
 * @behavior MUST allocate the bone tables of the model once, pose the skeleton and record the bone
 *     matrix numbers.
 * @param inst Instance to bind.
 * @param model Skeletal model record. `skeleton` SHOULD be 0 or 1.
 * @param secondary Nonzero also converts the part vertices into bone space. The caller passes
 *     nonzero the first time.
 * @hazard A skeleton of -1 gives a null pointer that is then read.
 */
void obBindSkeleton(ObInst *inst, ObSkeletalModel *model, int secondary) {
    ObBones *bones = model->bones;
    ObSkeleton *skeleton;
    if (!bones) {
        ObBones *allocated = memAlloc(sizeof(ObBones), 1);
        ObModel *geometry;
        void *lastMatrix;
        geometry = model->model;
        model->bones = allocated;
        model->bones->matrixToPart = memAlloc((geometry->numMatrices * 4 + 15) & 0xfffffff0u, 1);
        model->bones->partToBone = memAlloc((model->model->numparts * 4 + 15) & 0xfffffff0u, 1);
        model->bones->matrices[0] = memAlloc(64, 1);
        lastMatrix = memAlloc(64, 1);
        bones = model->bones;
        bones->matrices[1] = lastMatrix;
    }
    skeleton = model->skeleton == -1 ? 0 : &skeletons[model->skeleton];
    inst->skeleton = skeleton;
    inst->bones = bones;
    relocateParts(inst, (void *)skeleton->arg, secondary == 0);
    getBoneMatrixNum(model->model, model->bones);
}

/**
 * Release an object instance.
 *
 * @behavior MUST clear the instance kind and timer and count one more deleted instance.
 * @param inst Live instance. It MUST NOT be deleted twice.
 */
void obInstDelete(ObInst *inst) {
    inst->model = 0;
    num_deleted_instances++;
    inst->directions = 0;
    inst->colours = 0;
}

/**
 * Start an animation on an instance.
 *
 * @behavior MUST set the animation and speed, rewind to frame 0 and clear the blend state.
 * @param o Instance to animate.
 * @param anim Animation id.
 * @param speed Playback speed multiplier. 1.0 is normal and 0 holds the frame.
 */
void obInstSetAnim(ObInst *o, int anim, float speed) {
    o->a.anim = anim;
    o->a.speed = speed;
    o->a.frame = 0;
    o->a.side = -1;
    o->b.side = -1;
    o->a.x = 0;
    o->a.y = 0;
    o->a.z = 0;
    o->a.pos[0] = 0;
    o->a.pos[1] = 0;
    o->a.pos[2] = 0;
    o->a.prev[0] = 0;
    o->a.prev[1] = 0;
    o->a.prev[2] = 0;
    o->b.x = 0;
    o->b.y = 0;
    o->b.z = 0;
    o->b.pos[0] = 0;
    o->b.pos[1] = 0;
    o->b.pos[2] = 0;
    o->b.prev[0] = 0;
    o->b.prev[1] = 0;
    o->b.prev[2] = 0;
}
/**
 * A light of a part as partGfx draws its glow.
 *
 * @behavior The record of Light with the fields named that only the glow code uses.
 */
typedef struct {
    /** 0 glow, 1 not drawn, 2 flickering glow, 3 flare. */
    int type;
    /** Size handed to the glow and flare code. */
    short size;
    /** Nonzero when the glow is lit from its front alone. */
    short directional;
    float corners[5][3];
    /** Centre and four rim points that the depth test samples. */
    float spots[5][3];
    float dir[3];
    unsigned int colour;
    /** Brightness each player saw last. */
    signed char seen[4];
    unsigned char intensity, fade;
} PartGlow;

/* The two halves of the word at offset 68 of a part: instance mask and triangle count. */
#define PART_MASK(p) (((unsigned short *)&(p)->visibilityMask)[0])
#define PART_TRIS(p) (((unsigned short *)&(p)->visibilityMask)[1])

extern int window[], ucodetris, bgtris, bgcurtris;
char *memdbAlloc(int n);
void matrixTransRotZXY(float m[4][4], float tx, float ty, float tz, float rx, float ry, float rz);
void matrixroll(float m[4][4], float *axis, float angle);
void matrixVec3Mul4Aligned(float m[4][4], float v[4], float out[4]);
void sceVu0CopyMatrix(ObMatrix *destination, const ObMatrix *source);
int ilinkGetNumLocalPlayers(void);
int roomlightGetRoomColourIntensity(int room, unsigned int *col, unsigned int *intensity);
#ifdef VERSION_US_1_1
void zbtestStartAddGlow(void);
#else
int zbtestStartAddGlow(void);
#endif
void zbtestEndAddGlow(void);
void zbtestAddPoint(int a, int b, int c, int x, int y, int depth, int flag);
int zbtestGetVisibleBias(int id, int second, int c);
void zbtestDrawFlareFx(int u0, int u1, float *pos, int u2);
void zbtestDrawGlow(int u0, int u1, float x, float y, int sz, unsigned int col);

/** Append one DMA tag that calls a finished list. */
static __inline__ void obPushCall(void *data)
{
    gfxtag->id = 0x50;
    gfxtag->next = data;
    gfxtag->qwc = 0;
    gfxtag++;
}

#define PART_STREAM(addr, size) { \
    obPushRef(commands, 1); \
    { void *stream = (addr); obPushRef(stream, size); } \
    commands += 4; \
}
/* Draw the chunks: the finished list of the model, the list of the instance, or one built here. */
#define PART_LIST(normalFormat, stride, bind) { \
    if (!replaced && dma) { \
        obPushCall(dma); \
    } else if (inst->active) { \
        obPushCall(inst->dma[inst->dmaFrame][buffer][part]); \
    } else { \
        for (; chunk->format >= 0; chunk++, i++) { \
            int *commands = vif + i * stride; \
            PART_STREAM((void *)(chunk->firstPacket * 16 + (int)g->packets), chunk->packets); \
            PART_STREAM((void *)(chunk->start * 12 + (int)xyz), (((chunk->vertices + 3) & ~3U) * 3) >> 2); \
            if (bind) { \
                PART_STREAM((void *)(chunk->start * 4 + (int)g->indices), (chunk->vertices + 3) >> 2); \
            } \
            PART_STREAM((void *)(chunk->start * 16 + (int)st), chunk->vertices); \
            PART_STREAM((void *)(chunk->start * 4 + (int)rgba), (chunk->vertices + 3) >> 2); \
            if (chunk->format == normalFormat) { \
                PART_STREAM((void *)(chunk->start * 12 + (int)g->normals), (((chunk->vertices + 3) & ~3U) * 3) >> 2); \
            } \
            if (chunk->texture >= 0) { \
                int index = textures[chunk->texture].offset; \
                if (index < 0) \
                    index = 0; \
                obPushRef(((EmImage *)thistexbuf->texs)[index].commands, 8); \
            } \
            obPushRef(startucode[chunk->format], 1); \
        } \
    } \
}

/**
 * Draw one part of an instance, its glows and the parts below and beside it.
 *
 * @behavior Skips the part when its mask and the mask of the instance share no bit. Queues the matrix, the light matrices and
 *     the chunks as DMA tags: the finished list of the model, the list of the instance, or tags built here. A model without
 *     matrices, an attached prop and a prop of mode 4 build their matrix from the prop. Pass 0 then draws the glows of the
 *     part: nine points of each light are tested against the depth buffer and the visible share fades the glow.
 * @param inst Instance to draw.
 * @param part Part index. The walk goes on with its child, not for kind 3, and its next part.
 * @param buffer Geometry pass, 0 or 1.
 * @note Outside US 1.1 a glow of type 0 smaller than 8 pixels is dropped.
 */
void partGfx(ObInst *inst, int part, int buffer)
{
    float local[4][4], temp[4][4], view[4][4], world[4][4];
    float clip[9][4], points[9][4], screen[9][3];
    float toEye[3], flare[3];
    unsigned int colour, level;
    ObModel *model = inst->model;
    ObPart *parts = (ObPart *)model - model->numparts;
    ObPart *p = &parts[part];
    Prop *prop = inst->prop;
    ObTexInfo *textures = model->textureOverride;
    ObGeometry *own;
    int *vif;
    void *dma;
    int replaced;
    int visible;
    float (*mtx)[16];

    if (!textures)
        textures = model->textures;
    own = inst->overridePtrs ? &((ObGeometry (*)[2])inst->overridePtrs)[part][buffer] : 0;
    mtx = 0;
    visible = 1;
    replaced = 0;
    if (own && (own->packets || own->xyz || own->st || own->rgba || own->indices || own->normals))
        replaced = 1;
    vif = ((int **)model->vifData[buffer])[part];
    dma = ((void **)model->dmaData[buffer])[part];
    switch (((PlayerRecord *)currentplayer)->index) {
    case 0:
        mtx = inst->viewMtx[0];
        break;
    case 1:
        mtx = inst->viewMtx[1];
        break;
    case 2:
        mtx = inst->viewMtx[2];
        break;
    case 3:
        mtx = inst->viewMtx[3];
        break;
    }
    if (PART_MASK(p) && !(inst->mask & PART_MASK(p)))
        visible = 0;
    if (visible) {
        ObVifChunk *chunk;
        ObGeometry *g;
        if (buffer == 0) {
            ucodetris += PART_TRIS(p);
            if (((PlayerRecord *)currentplayer)->index == 0 && inst->prop->type == 2) {
                bgtris += PART_TRIS(p);
                if (((PlayerRecord *)currentplayer)->room == inst->prop->id - 512)
                    bgcurtris += PART_TRIS(p);
            }
        }
        if (buffer == 0) {
            chunk = p->chunks[0];
            g = &p->geometry[0];
        } else {
            chunk = p->chunks[1];
            g = &p->geometry[1];
        }
        if (chunk) {
            float (*xyz)[3];
            int (*st)[4];
            int *rgba;
            int i;
            xyz = own ? (own->xyz ? own->xyz : g->xyz) : g->xyz;
            st = own ? (own->st ? own->st : g->st) : g->st;
            rgba = own ? (own->rgba ? own->rgba : g->rgba) : g->rgba;
            i = 0;
            if (model->numMatrices == 0 || prop->attached || prop->mode == 4) {
                float (*m)[4] = (float (*)[4])memdbAlloc(64);
                switch (prop->mode) {
                case 0:
                    if (prop->previousMode == 0)
                        sceVu0CopyMatrix((ObMatrix *)m, (ObMatrix *)((PlayerRecord *)currentplayer)->viewMatrix);
                    break;
                case 1:
                    matrixTransRotY((float *)local, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.14159265f / 180.0f);
                    switch (prop->previousMode) {
                    case 1:
                        sceVu0MulMatrix((float *)m, (float *)((PlayerRecord *)currentplayer)->viewMatrix, (float *)local);
                        break;
                    case 2:
                        sceVu0CopyMatrix((ObMatrix *)m, (ObMatrix *)local);
                        break;
                    }
                    break;
                case 2:
                    matrixTransRotZXY(local, prop->pos[0], prop->pos[1], prop->pos[2], prop->pitch * 3.14159265f / 180.0f,
                                      prop->yaw * 3.14159265f / 180.0f, prop->rollOffset * 3.14159265f / 180.0f);
                    switch (prop->previousMode) {
                    case 1:
                        sceVu0MulMatrix((float *)m, (float *)((PlayerRecord *)currentplayer)->viewMatrix, (float *)local);
                        break;
                    case 2:
                        sceVu0CopyMatrix((ObMatrix *)m, (ObMatrix *)local);
                        break;
                    }
                    break;
                case 3:
                    matrixTransRotY((float *)local, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.14159265f / 180.0f);
                    switch (prop->previousMode) {
                    case 1:
                        sceVu0MulMatrix((float *)temp, (float *)((PlayerRecord *)currentplayer)->viewMatrix, (float *)local);
                        sceVu0MulMatrix((float *)m, (float *)temp, (float *)prop->ob->mtx);
                        if (part)
                            sceVu0MulMatrix((float *)m, (float *)m, (float *)&prop->ob->mtx[part]);
                        break;
                    case 2:
                        sceVu0MulMatrix((float *)m, (float *)local, (float *)prop->ob->mtx);
                        break;
                    }
                    break;
                case 4:
                    matrixTransRotY((float *)local, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.14159265f / 180.0f);
                    matrixroll((float (*)[4])prop->ob->mtx, prop->rollAxis, prop->rollAngle);
                    sceVu0MulMatrix((float *)local, (float *)local, (float *)prop->ob->mtx);
                    switch (prop->previousMode) {
                    case 1:
                        sceVu0MulMatrix((float *)m, (float *)((PlayerRecord *)currentplayer)->viewMatrix, (float *)local);
                        break;
                    case 2:
                        sceVu0CopyMatrix((ObMatrix *)m, (ObMatrix *)local);
                        break;
                    }
                    break;
                }
                obPushRef(vif_load_mmtx, 1);
                obPushRef(m, 4);
                obPushRef(vif_entry_loadm, 1);
                if (inst->model->lightCount && inst->directions && inst->colours) {
                    obPushRef(vif_load_lmtx1, 1);
                    obPushRef(inst->directions, 4);
                    obPushRef(vif_entry_loadldir1, 1);
                    obPushRef(vif_load_lcol, 1);
                    obPushRef(inst->colours, 4);
                    obPushRef(vif_entry_loadlcol, 1);
                }
                PART_LIST(3, 20, 0);
            } else if (p->kind == 0) {
                obPushRef(vif_load_mmtx, 1);
                obPushRef(mtx[p->matrix], 4);
                obPushRef(vif_entry_loadm, 1);
                if (inst->model->lightCount && inst->directions && inst->colours) {
                    obPushRef(vif_load_lmtx1, 1);
                    obPushRef(inst->directions[p->matrix], 4);
                    obPushRef(vif_entry_loadldir1, 1);
                    obPushRef(vif_load_lcol, 1);
                    obPushRef(inst->colours, 4);
                    obPushRef(vif_entry_loadlcol, 1);
                }
                PART_LIST(3, 20, 0);
            } else if ((unsigned char)p->kind >= 1 && (unsigned char)p->kind <= 3) {
                obPushRef(vif_load_mmtx, 1);
                obPushRef(mtx[parts[p->parent].matrix], 4);
                obPushRef(vif_entry_loadm, 1);
                obPushRef(vif_load_mmtx2, 1);
                obPushRef(mtx[parts[p->child].matrix], 4);
                obPushRef(vif_entry_loadm2, 1);
                if (p->matrix >= 0) {
                    obPushRef(vif_load_mmtx3, 1);
                    obPushRef(mtx[p->matrix], 4);
                    obPushRef(vif_entry_loadm3, 1);
                }
                if (inst->model->lightCount) {
                    obPushRef(vif_load_lmtx1, 1);
                    obPushRef(inst->directions[parts[p->parent].matrix], 4);
                    obPushRef(vif_entry_loadldir1, 1);
                    obPushRef(vif_load_lmtx2, 1);
                    obPushRef(inst->directions[parts[p->child].matrix], 4);
                    obPushRef(vif_entry_loadldir2, 1);
                    if (p->matrix >= 0) {
                        obPushRef(vif_load_lmtx3, 1);
                        obPushRef(inst->directions[p->matrix], 4);
                        obPushRef(vif_entry_loadldir3, 1);
                    }
                    obPushRef(vif_load_lcol, 1);
                    obPushRef(inst->colours, 4);
                    obPushRef(vif_entry_loadlcol, 1);
                }
                PART_LIST(4, 24, 1);
            }
        }
        if (buffer == 0 && p->numlights > 0) {
            PartGlow *light = (PartGlow *)p->lights;
            int i, j;
            switch (prop->mode) {
            case 0:
                if (prop->previousMode == 0)
                    sceVu0CopyMatrix((ObMatrix *)view, (ObMatrix *)((PlayerRecord *)currentplayer)->viewProjectionMatrix);
                break;
            case 1:
                matrixTransRotY((float *)local, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.14159265f / 180.0f);
                switch (prop->previousMode) {
                case 1:
                    sceVu0MulMatrix((float *)view, (float *)((PlayerRecord *)currentplayer)->viewProjectionMatrix, (float *)local);
                    break;
                case 2:
                    sceVu0MulMatrix((float *)view, (float *)((PlayerRecord *)currentplayer)->projectionMatrix, (float *)local);
                    break;
                }
                break;
            case 2:
                matrixTransRotZXY(local, prop->pos[0], prop->pos[1], prop->pos[2], prop->pitch * 3.14159265f / 180.0f,
                                  prop->yaw * 3.14159265f / 180.0f, prop->rollOffset * 3.14159265f / 180.0f);
                switch (prop->previousMode) {
                case 1:
                    sceVu0MulMatrix((float *)view, (float *)((PlayerRecord *)currentplayer)->viewProjectionMatrix, (float *)local);
                    break;
                case 2:
                    sceVu0MulMatrix((float *)view, (float *)((PlayerRecord *)currentplayer)->projectionMatrix, (float *)local);
                    break;
                }
                break;
            case 3:
                matrixTransRotY((float *)local, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.14159265f / 180.0f);
                switch (prop->previousMode) {
                case 1:
                    sceVu0MulMatrix((float *)temp, (float *)((PlayerRecord *)currentplayer)->viewMatrix, (float *)local);
                    sceVu0MulMatrix((float *)view, (float *)temp, (float *)prop->ob->mtx);
                    break;
                case 2:
                    sceVu0MulMatrix((float *)view, (float *)local, (float *)prop->ob->mtx);
                    break;
                }
                break;
            case 4:
                matrixTransRotY((float *)local, prop->pos[0], prop->pos[1], prop->pos[2], prop->yaw * 3.14159265f / 180.0f);
                matrixroll((float (*)[4])prop->ob->mtx, prop->rollAxis, prop->rollAngle);
                sceVu0MulMatrix((float *)local, (float *)local, (float *)prop->ob->mtx);
                switch (prop->previousMode) {
                case 1:
                    sceVu0MulMatrix((float *)view, (float *)((PlayerRecord *)currentplayer)->viewProjectionMatrix, (float *)local);
                    break;
                case 2:
                    sceVu0MulMatrix((float *)view, (float *)((PlayerRecord *)currentplayer)->projectionMatrix, (float *)local);
                    break;
                }
                break;
            }
            for (i = 0; i < p->numlights; light++, i++) {
                float (*use)[4];
#ifndef VERSION_US_1_1
                int started;
#endif
                if (light->type == 1) {
                    light->intensity = 255;
                    continue;
                }
#ifndef VERSION_US_1_1
                started = 1;
                if (!zbtestStartAddGlow())
                    continue;
#endif
                if (prop->ob->mtx) {
                    sceVu0MulMatrix((float *)world, (float *)view, (float *)&prop->ob->mtx[part]);
                    use = world;
                } else {
                    use = view;
                }
                for (j = 0; j < 5; j++) {
                    points[j][0] = light->spots[j][0];
                    points[j][1] = light->spots[j][1];
                    points[j][2] = light->spots[j][2];
                }
                for (j = 0; j < 4; j++) {
                    points[j + 5][0] = light->spots[0][0] + (light->spots[j + 1][0] - light->spots[0][0]) * 0.5f;
                    points[j + 5][1] = light->spots[0][1] + (light->spots[j + 1][1] - light->spots[0][1]) * 0.5f;
                    points[j + 5][2] = light->spots[0][2] + (light->spots[j + 1][2] - light->spots[0][2]) * 0.5f;
                }
#ifdef VERSION_US_1_1
                zbtestStartAddGlow();
#endif
                if (light->type != 2) {
                    light->intensity = 255;
                    if (roomlightGetRoomColourIntensity(prop->room, &colour, &level)) {
                        light->colour = colour;
                        light->intensity = level;
                    }
                } else if (updateframesi > 0) {
                    int next;
                    if (!(newrnd() & 31))
                        light->intensity = 160;
                    light->fade = 8;
                    next = light->intensity + 8;
                    if (next < 0)
                        next = 0;
                    if (next > 255)
                        next = 255;
                    light->intensity = next;
                }
                for (j = 0; j < 9; j++) {
                    matrixVec3Mul4Aligned(use, points[j], clip[j]);
                    if (clip[j][0] < clip[j][3] && clip[j][0] > -clip[j][3] && clip[j][1] < clip[j][3] && clip[j][1] > -clip[j][3] && clip[j][2] < clip[j][3] && clip[j][2] > -clip[j][3]) {
                        float inv = 1.0f / clip[j][3];
                        float x, y, z;
                        int size;
                        x = clip[j][0] * inv;
                        y = clip[j][1] * inv;
                        z = clip[j][2] * inv;
                        screen[j][0] = window[2] + window[4] * x;
                        screen[j][1] = window[7] - window[9] * y;
                        screen[j][2] = 32768.0f - z * 32767.0f;
#ifndef VERSION_US_1_1
                        if (light->type == 0) {
                            float radius = screen[j][2] * 0.028f * (60.0f / ((PlayerRecord *)currentplayer)->fov[0]);
                            int width;
                            if (ilinkGetNumLocalPlayers() > 1) {
                                width = (int)(radius * 0.5f);
                            } else {
                                width = (int)radius;
                            }
                            if (width < 8) {
                                started = 0;
                                break;
                            }
                        }
#endif
                        size = 100;
                        if (j) {
                            size = 25;
                            if (j <= 4)
                                size = 10;
                        }
                        zbtestAddPoint(((PlayerRecord *)currentplayer)->index, (int)light, (int)inst, (int)screen[j][0], (int)screen[j][1], (int)screen[j][2], size);
                        if ((j == 0 && (light->type == 0 || light->type == 3)) || (j == 8 && light->type == 2)) {
                            float dot, distance, facing, bright;
                            unsigned int seen, alpha;
                            toEye[0] = ((PlayerRecord *)currentplayer)->camera[0] - light->spots[0][0];
                            toEye[1] = ((PlayerRecord *)currentplayer)->camera[1] - light->spots[0][1];
                            toEye[2] = ((PlayerRecord *)currentplayer)->camera[2] - light->spots[0][2];
                            dot = light->dir[0] * toEye[0] + light->dir[1] * toEye[1] + light->dir[2] * toEye[2];
                            distance = sqrtf(toEye[0] * toEye[0] + toEye[1] * toEye[1] + toEye[2] * toEye[2]);
                            facing = dot / distance;
                            if (light->directional) {
                                if (facing > -0.5f)
                                    bright = (facing + 0.5f) / 1.5f;
                                else
                                    bright = 0.0f;
                            } else {
                                bright = (facing + 1.0f) * 0.25f + 0.5f;
                            }
#ifdef VERSION_US_1_1
                            bright *= zbtestGetVisibleBias(((PlayerRecord *)currentplayer)->index, (int)light, (int)inst) / 240.0f;
#else
                            bright *= zbtestGetVisibleBias(((PlayerRecord *)currentplayer)->index, (int)light, (int)inst) * (1.0f / 240.0f);
#endif
                            seen = bright * 127.0f;
                            alpha = (light->seen[((PlayerRecord *)currentplayer)->index] + seen) >> 1;
                            light->seen[((PlayerRecord *)currentplayer)->index] = seen;
                            alpha = alpha * (light->intensity / 256.0f);
                            if (alpha) {
                                if (light->type == 3) {
                                    flare[0] = light->spots[0][0];
                                    flare[1] = light->spots[0][1];
                                    flare[2] = light->spots[0][2];
                                    if (prop->ob->mtx)
                                        matrixVecMul((float *)&prop->ob->mtx[part], flare);
                                    flare[0] += prop->pos[0];
                                    flare[1] += prop->pos[1];
                                    flare[2] += prop->pos[2];
                                    zbtestDrawFlareFx(((PlayerRecord *)currentplayer)->index, light->size, flare, alpha);
                                } else {
                                    float radius = screen[0][2] * 0.028f * (60.0f / ((PlayerRecord *)currentplayer)->fov[0]);
                                    int width;
                                    if (ilinkGetNumLocalPlayers() > 1) {
                                        width = (int)(radius * 0.5f);
                                    } else {
                                        width = (int)radius;
                                    }
                                    zbtestDrawGlow(((PlayerRecord *)currentplayer)->index, light->size, screen[0][0], screen[0][1], width * alpha / 127, light->colour | alpha);
                                }
                            }
                        }
                    }
                }
#ifndef VERSION_US_1_1
                if (started)
#endif
                    zbtestEndAddGlow();
            }
        }
    }
    if (p->child >= 0 && p->kind != 3)
        partGfx(inst, p->child, buffer);
    if (p->next >= 0)
        partGfx(inst, p->next, buffer);
}

void emSelectTexBuffer(int buf);
void dlSetFixedRGBA(int col);
int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);
int dlSetZB(int mode);

/**
 * Draw an instance for the current player.
 *
 * @behavior MUST skip an instance hidden from that player or flagged 0x100. MUST apply the draw
 *     overrides, draw the parts and restore the previous modes.
 * @param inst Instance to draw.
 * @param flag Geometry pass. A blend override with a nonzero flag draws pass 0 and then pass 1.
 */
void obInstGfx(ObInst *inst, int flag)
{
    ObModel *model = *(ObModel **)inst;
    unsigned int flags = inst->prop->flags10;
    int blend, dither, zb;
    if (!((0x1000000 << *currentplayer) & flags)) {
        return;
    }
    if (flags & 0x100) {
        return;
    }
    blend = -1;
    dither = -1;
    zb = -1;
    if (((ObTex *)model)->buf) {
        emSelectTexBuffer(((ObTex *)model)->buf);
    }
#ifdef VERSION_US_1_1
    if (inst->blendMode != 0)
#else
    if (inst->blendMode != -1)
#endif
    {
        dlSetFixedRGBA(inst->fixedRgba);
        blend = dlSetBlend(inst->blendMode);
    }
    if (inst->ditherMatrix != -1) {
        dither = dlSetDitherMatrix(inst->ditherMatrix);
    }
    if (inst->zbMode != -1) {
        zb = dlSetZB(inst->zbMode);
    }
#ifdef VERSION_US_1_1
    if (inst->blendMode != 0 && inst->blendMode != 1 && flag)
#else
    if (inst->blendMode != -1 && inst->blendMode != 0 && flag)
#endif
    {
        partGfx(inst, 0, 0);
        partGfx(inst, 0, 1);
    } else {
        partGfx(inst, 0, flag);
    }
    if (blend != -1) {
        dlSetBlend(blend);
    }
    if (dither != -1) {
        dlSetDitherMatrix(dither);
    }
    if (zb != -1) {
        dlSetZB(zb);
    }
    if (!(*(ObTex **)inst)->buf) {
        return;
    }
    emSelectTexBuffer(0);
}

/**
 * Record the matrix numbers of the named bones of a model.
 *
 * @behavior MUST count bones by parts of kind 0, fill the part to bone table and store the
 *     matrices of bones 0, 1, 2, 6, 10 and 11.
 * @param model Model whose parts are walked.
 * @param bones Bone tables to fill. `partToBone` MUST hold numparts entries.
 */
void getBoneMatrixNum(ObModel *model, ObBones *bones) {
    int i;
    int bone = 0;
    ObPart *parts = (ObPart *)model - model->numparts;
    for (i = 0; i < model->numparts; i++) {
        ObPart *part = &parts[i];
        switch (bone) {
        case 6:
            bones->boneMatrix[4] = part->matrix;
            break;
        case 10:
            bones->boneMatrix[5] = part->matrix;
            break;
        case 0:
            bones->boneMatrix[0] = part->matrix;
            break;
        case 2:
            bones->boneMatrix[2] = part->matrix;
            break;
        case 1:
            bones->boneMatrix[1] = part->matrix;
            break;
        case 11:
            bones->boneMatrix[3] = part->matrix;
            break;
        }
        bones->partToBone[i] = bone;
        if (part->kind == 0) {
            bone++;
        }
    }
}

void sceVu0CopyMatrix(ObMatrix *destination, const ObMatrix *source);
void matrixAlign(ObInst *inst, const ObMatrix *matrices, int part, int *index);
void partRelocate(ObModel **ob, int part);

void loadAnimation(char *, int);
AnimEntry *getAnimation(int);
int strlen(const char *);
int strcasecmp(const char *, const char *);
float chrGetScale(int);
void extractAnimData(ObInst *, AnimEntry *, int, int, Pose *, float);
void quaternionToMatrix(ObMatrix *, float *);
void calGlobalMatrices(void *, ObMatrix *, int, int);
void animSetMatrixArray(ObMatrix *);
void calDoubleFillets(void *, int, float);
void sceVu0UnitMatrix(ObMatrix *);
void animSetModelview(ObMatrix *, int);
void animPopModelview(void);

/**
 * A scratchpad matrix as floats or as raw words.
 *
 * @behavior Overlays both views, so a write through one is seen by a read through any type.
 */
typedef union {
    /** Rows and columns; value[3][0] to [2] are the translation. */
    float value[4][4];
    /** The same 64 bytes as integers. */
    int words[4][4];
} ScratchMatrix;

/**
 * Pose a skeleton in its rest frame and align the model matrices to it.
 *
 * @behavior MUST load the animation, build the bone matrices in the scratchpad, align the model to
 *     them and store the hand bone matrices and root height.
 * @param inst Instance with a skeleton and bone tables.
 * @param model Path of the skeleton animation file.
 * @param first Zero also converts the part vertices into bone space with partRelocate.
 * @note A file name that ends in fskel.raw scales by the last character scale divided by 1.03999.
 */
void relocateParts(ObInst *inst, void *model, int first)
{
    Pose pose;
    float q[4];
    ObMatrix identity;
    int index;
    int saved;
    int i;
    AnimEntry *anim;
    char *name = model;
    ScratchMatrix *scratch = (ScratchMatrix *)EE_SCRATCHPAD;
    ObInst *obj = inst;
    loadAnimation(name, 2);
    anim = getAnimation(2);
    saved = ((Skeleton *)inst->skeleton)->idx;
    ((Skeleton *)inst->skeleton)->idx = 0;
    for (i = 0; i < anim->kind; ) {
        if (!strcasecmp(name + (strlen(name) - 9), "fskel.raw"))
            extractAnimData(inst, anim, i, 0, &pose, chrGetScale(chrnew_lastchrnum) / 1.03999f);
        else
            extractAnimData(inst, anim, i, 0, &pose, chrGetScale(chrnew_lastchrnum));
        ((Pose *)inst->skeleton->pose)[i] = pose;
        q[0] = pose.rotation[0];
        q[1] = pose.rotation[1];
        q[2] = pose.rotation[2];
        q[3] = pose.rotation[3];
        quaternionToMatrix(&scratch[i], q);
        scratch[i].value[3][0] = pose.pos[0];
        scratch[i].value[3][1] = pose.pos[1];
        scratch[i].value[3][2] = pose.pos[2];
        i++;
    }
    ((Skeleton *)inst->skeleton)->idx = saved;
    index = 0;
    matrixAlign(obj, scratch, 0, &index);
    calGlobalMatrices(inst, obj->u.matrices, 0, -1);
    animSetMatrixArray(obj->u.matrices);
    calDoubleFillets(inst, 0, 0.5f);
    sceVu0CopyMatrix(inst->bones->matrices[0], &obj->u.matrices[inst->bones->matrixToPart[11]]);
    sceVu0CopyMatrix(inst->bones->matrices[1], &obj->u.matrices[inst->bones->matrixToPart[2]]);
    sceVu0UnitMatrix(&identity);
    animSetModelview(&identity, 1);
    *(float *)&inst->bones->rootY = obj->u.matrices[0].value[3][1];
    if (!first)
        partRelocate((ObModel **)inst, 0);
    animPopModelview();
}

/**
 * Copy the bone matrices to the matrix slots of the parts in tree order.
 *
 * @behavior MUST skip parts of kind 1 and 3, map each bone to its matrix for parts of kind 0, and
 *     visit children and siblings.
 * @param inst Instance whose matrices are written.
 * @param matrices One matrix per bone in bone order.
 * @param part First part index.
 * @param index Running bone index. It advances once per part of kind 0.
 */
void matrixAlign(ObInst *inst, const ObMatrix *matrices, int part, int *index) {
    ObModel *model;
    ObPart *entry;
loop:
    model = inst->model;
    entry = (ObPart *)model - model->numparts + part;
    if (entry->kind != 1 && entry->kind != 3) {
        sceVu0CopyMatrix(&inst->u.matrices[entry->matrix], &matrices[*index]);
        if (entry->kind == 0) {
            inst->bones->matrixToPart[*index] = entry->matrix;
            (*index)++;
        }
    }
    if (entry->child >= 0 && entry->kind != 3) {
        matrixAlign(inst, matrices, entry->child, index);
    }
    if (entry->next >= 0) {
        part = entry->next;
        goto loop;
    }
}
void transformPart(ObModel **ob, ObPart *p, int flag);

/**
 * Convert a part tree into bone space.
 *
 * @behavior MUST call transformPart for both geometry sets of the part, its children and its
 *     siblings. MUST NOT descend below a part of kind 3.
 * @param ob Pointer to the model pointer.
 * @param part First part index.
 */
void partRelocate(ObModel **ob, int part) {
    ObModel *m;
    ObPart *p;
loop:
    m = *ob;
    p = (ObPart *)m - m->numparts + part;
    transformPart(ob, p, 0);
    transformPart(ob, p, 1);
    if (p->child >= 0 && p->kind != 3) {
        partRelocate(ob, p->child);
    }
    if (p->next >= 0) {
        part = p->next;
        goto loop;
    }
}

void sceVu0TransposeMatrix(float *dst, float *src);
void matrixVecRotAligned(float *m, float *v);
void matrixVecRot(float *m, float *v);
void animLoadMatrix(int matrix);
float *animGetModelview(void);

/**
 * Move the vertices of one part into the space of its bone matrices.
 *
 * @behavior MUST rewrite positions and normals in place. For joint parts of kinds 1 to 3 MUST also
 *     remap each vertex matrix number to 0 for the parent, 1 for the child or 2 for the part.
 * @param ob Pointer to the model pointer.
 * @param p Part to convert.
 * @param flag Geometry set, 0 or 1.
 * @hazard The data is converted in place, so a part MUST NOT be converted twice.
 */
void transformPart(ObModel **ob, ObPart *p, int flag)
{
    float local[16] __attribute__((aligned(16)));
    float parent[16] __attribute__((aligned(16)));
    float child[16] __attribute__((aligned(16)));
    float tmp[16] __attribute__((aligned(16)));
    float vec[4] __attribute__((aligned(16)));
    ObPart *part = p;
    ObVifChunk *e;
    unsigned int j;
    ObPart *a, *b;
    ObGeometry *g;

    if (!flag) {
        if (!part->chunks[0])
            return;
        e = part->chunks[0];
        g = &part->geometry[0];
    } else {
        if (!part->chunks[1])
            return;
        e = part->chunks[1];
        g = &part->geometry[1];
    }
    if (p->kind >= 1 && p->kind <= 3) {
        ObPart *parts = (ObPart *)*ob - (*ob)->numparts;
        a = parts + p->parent;
        b = parts + p->child;
        if (a->matrix >= 0) {
            animLoadMatrix(a->matrix);
            sceVu0CopyMatrix((ObMatrix *)parent, (ObMatrix *)animGetModelview());
        }
        if (b->matrix >= 0) {
            animLoadMatrix(b->matrix);
            sceVu0CopyMatrix((ObMatrix *)child, (ObMatrix *)animGetModelview());
        }
        if (p->matrix >= 0) {
            animLoadMatrix(p->matrix);
            sceVu0CopyMatrix((ObMatrix *)local, (ObMatrix *)animGetModelview());
        }
        for (; e->format >= 0; e++) {
            float *v = (float *)g->xyz + e->start * 3;
            unsigned char (*index)[4] = (unsigned char (*)[4])g->indices + e->start;
            float *n = 0;
            if (g->normals) {
                n = (float *)g->normals + e->start * 3;
            }
            for (j = 0; j < e->vertices; j++, index++) {
                float *mtx;
                if ((*index)[0] == a->matrix) {
                    (*index)[0] = 0;
                    mtx = parent;
                } else if ((*index)[0] == b->matrix) {
                    (*index)[0] = 1;
                    mtx = child;
                } else {
                    (*index)[0] = 2;
                    mtx = local;
                }
                sceVu0TransposeMatrix(tmp, mtx);
                vec[0] = v[0] - mtx[12];
                vec[1] = v[1] - mtx[13];
                vec[2] = v[2] - mtx[14];
                matrixVecRotAligned(tmp, vec);
                v[0] = vec[0];
                v[1] = vec[1];
                v[2] = vec[2];
                v += 3;
                if (n) {
                    matrixVecRot(tmp, n);
                    n += 3;
                }
            }
        }
    } else {
        animLoadMatrix(p->matrix);
        sceVu0CopyMatrix((ObMatrix *)local, (ObMatrix *)animGetModelview());
        for (; e->format >= 0; e++) {
            float *v = (float *)g->xyz + e->start * 3;
            float *n = 0;
            if (g->normals) {
                n = (float *)g->normals + e->start * 3;
            }
            for (j = 0; j < e->vertices; j++) {
                sceVu0TransposeMatrix(tmp, local);
                vec[0] = v[0] - local[12];
                vec[1] = v[1] - local[13];
                vec[2] = v[2] - local[14];
                matrixVecRotAligned(tmp, vec);
                v[0] = vec[0];
                v[1] = vec[1];
                v[2] = vec[2];
                v += 3;
                if (n) {
                    matrixVecRot(tmp, n);
                    n += 3;
                }
            }
        }
    }
}

/**
 * Move the first geometry set of a part into the space of a matrix.
 *
 * @behavior MUST rewrite positions and normals in place for every entry of the first list.
 * @param ob Unused.
 * @param part Part to convert. A part without a first list is left unchanged.
 * @param mtx 4 by 4 matrix of 16 floats.
 */
void transformHead(void *ob, ObPart *part, float *mtx)
{
    float tmp[16] __attribute__((aligned(16)));
    float vec[4] __attribute__((aligned(16)));
    if (part->chunks[0]) {
        ObVifChunk *e = part->chunks[0];
        ObGeometry *g = &part->geometry[0];
        for (; e->format >= 0; e++) {
            float *v = (float *)g->xyz + e->start * 3;
            float *n = 0;
            unsigned int j;
            if (g->normals) {
                n = (float *)g->normals + e->start * 3;
            }
            for (j = 0; j < e->vertices; j++) {
                sceVu0TransposeMatrix(tmp, mtx);
                vec[0] = v[0] - mtx[12];
                vec[1] = v[1] - mtx[13];
                vec[2] = v[2] - mtx[14];
                matrixVecRotAligned(tmp, vec);
                v[0] = vec[0];
                v[1] = vec[1];
                v[2] = vec[2];
                v += 3;
                if (n) {
                    matrixVecRot(tmp, n);
                    n += 3;
                }
            }
        }
    }
}

/**
 * Compute the squared distance from a point to an infinite line.
 *
 * @behavior MUST project the point on the line and return the squared distance to the projection.
 * @param start A point on the line, 3 floats.
 * @param direction Line direction of 3 floats. SHOULD have a nonzero length.
 * @param point Point to measure, 3 floats.
 * @return The squared distance.
 */
float linePointDistanceSquared(const float *start, const float *direction, const float *point) {
    float distance[3], norm[3], nearest[3], dot, result;

    v3NormalizeFaster(norm, direction);
    dot = (point[0] - start[0]) * norm[0];
    dot += (point[1] - start[1]) * norm[1];
    dot += (point[2] - start[2]) * norm[2];
    nearest[0] = norm[0] * dot + start[0];
    nearest[1] = norm[1] * dot + start[1];
    nearest[2] = norm[2] * dot + start[2];
    distance[0] = point[0] - nearest[0];
    distance[1] = point[1] - nearest[1];
    distance[2] = point[2] - nearest[2];
    result = distance[0] * distance[0] + distance[1] * distance[1] + distance[2] * distance[2];
    return result;
}

/**
 * Accept the pending line test hit as the last hit.
 *
 * @behavior MUST copy the possible instance, part, chunk and polygon to the last hit record.
 */
void obConfirmLastHitInst(void) {
    s_pLastHitInst = s_pPossibleLastHitInst;
    s_LastHitPart = s_PossibleLastHitPart;
    s_LastHitChunk = s_PossibleLastHitChunk;
    s_LastHitPoly = s_PossibleLastHitPoly;
}

/**
 * Set the last hit record.
 *
 * @behavior MUST store the four values.
 * @param inst Hit instance, or null to clear the record.
 * @param part Part index.
 * @param chunk Chunk index.
 * @param poly Polygon index.
 */
void obSetLastHitInst(void *inst, int part, int chunk, int poly) {
    s_pLastHitInst = inst;
    s_LastHitPart = part;
    s_LastHitChunk = chunk;
    s_LastHitPoly = poly;
}

/**
 * Read the last hit record.
 *
 * @behavior MUST write the requested indices only when an instance is recorded.
 * @param part Receives the part index. MAY be null.
 * @param chunk Receives the chunk index. MAY be null.
 * @param poly Receives the polygon index. MAY be null.
 * @return The hit instance, or null when there is none.
 */
void *obGetLastHitInst(int *part, int *chunk, int *poly) {
    void *inst = s_pLastHitInst;
    if (inst != 0) {
        if (part != 0) {
            *part = s_LastHitPart;
        }
        if (chunk != 0) {
            *chunk = s_LastHitChunk;
        }
        if (poly != 0) {
            *poly = s_LastHitPoly;
        }
    }
    return inst;
}

void matrixRotZXY(ObMatrix *, float, float, float);
void matrixRotY(ObMatrix *, float);
void sceVu0InversMatrix(ObMatrix *, ObMatrix *);
void matrixVecMulAligned(ObMatrix *, float *);
int hitTestLineBox(float *, float *, float *, float *, float *, float *);
int hittestLinePoly(float *, float *, float (*)[3], unsigned char *, int, float *, float *, float *);

#define OB_COPY(d,s) ((d)[0]=(s)[0], (d)[1]=(s)[1], (d)[2]=(s)[2])
#define OB_SUB(d,a,b) ((d)[0]=(a)[0]-(b)[0], (d)[1]=(a)[1]-(b)[1], (d)[2]=(a)[2]-(b)[2])
#define OB_LEN2(v) ((v)[0]*(v)[0]+(v)[1]*(v)[1]+(v)[2]*(v)[2])
#define OB_OUTSIDE(i) ((origin[i] < box->bounds.min[i] && origin[i]+delta[i] < box->bounds.min[i]) || \
                       (origin[i] > box->bounds.max[i] && origin[i]+delta[i] > box->bounds.max[i]))

/**
 * Test a line against the collision polygons of an instance.
 *
 * @behavior MUST find the hit nearest to the start, report it in world space and record it as the
 *     possible last hit.
 * @param inst Instance with built collision data.
 * @param start Line start, 3 floats.
 * @param dir Vector from the start to the end, 3 floats.
 * @param ray Zero limits the hit to the length of `dir`. Nonzero accepts any distance.
 * @param hit Receives the hit point. MAY be null.
 * @param normal Receives the unit normal. MAY be null.
 * @return 1 on a hit and 0 otherwise.
 * @note The owner type 2 marks a model that is already in world space.
 */
int obInstLineTest(ObInst *inst, float *start, float *dir, int ray, float *hit, float *normal)
{
    ObModel *model = inst->model;
    ObPart *parts = (ObPart *)model - model->numparts;
    Prop *owner = inst->prop;
    float bestPoint[3] = {0}, bestNormal[3] = {0,1,0};
    float origin[3], delta[3];
    ObMatrix rotation, inverse;
    float distance = 3.402823466e38f, limit;
    int i;
    if (!ray)
        distance = OB_LEN2(dir);
    limit = distance;
    if (owner->type != 2) {
        if (owner->mode == 2)
            matrixRotZXY(&rotation, owner->pitch * 3.14159265f / 180.0f,
                         owner->yaw * 3.14159265f / 180.0f, owner->rollOffset * 3.14159265f / 180.0f);
        else
            matrixRotY(&rotation, owner->yaw * 3.14159265f / 180.0f);
        sceVu0InversMatrix(&inverse, &rotation);
    }
    cycles = 0;
    tests = 0;
    for (i = 0; i < model->numparts; i++) {
        ObPart *p = &parts[i];
        ObChunkBounds *box = ((ObChunkBounds **)p)[19];
        int *chunk, j;
        ObGeometry *geom;
        unsigned short mask;
        if (!box)
            continue;
        if (box->mode) {
            chunk = ((int **)p)[3];
            geom = &p->geometry[1];
        } else {
            chunk = ((int **)p)[2];
            geom = &p->geometry[0];
        }
        mask = ((unsigned short *)p)[34];
        if (mask && !(mask & inst->mask))
            continue;
        if (!chunk)
            continue;
        if (owner->type != 2) {
            ObMatrix transform, local;
            OB_SUB(origin, start, owner->pos);
            OB_COPY(delta, dir);
            matrixVecMulAligned(&inverse, origin);
            matrixVecMulAligned(&inverse, delta);
            sceVu0CopyMatrix(&transform, &inst->u.matrices[p->matrix]);
            OB_SUB(origin, origin, transform.value[3]);
            transform.value[3][0] = 0;
            transform.value[3][1] = 0;
            transform.value[3][2] = 0;
            sceVu0InversMatrix(&local, &transform);
            matrixVecMulAligned(&local, origin);
            matrixVecMulAligned(&local, delta);
        } else {
            OB_COPY(origin, start);
            OB_COPY(delta, dir);
        }
        for (j = 0; chunk[5] >= 0; chunk += 6, box++, j++) {
            float (*verts)[3] = geom->xyz + chunk[3];
            int k;
            if (!ray && (OB_OUTSIDE(0) || OB_OUTSIDE(1) || OB_OUTSIDE(2)))
                continue;
            if (!hitTestLineBox(origin, delta, box->bounds.min, box->bounds.max, 0, 0))
                continue;
            for (k = 0; k < box->index; k++) {
                float point[3], surface[3], n[3], offset[3];
                int found;
                n[0] = box->polys[k].normal[0] / 32767.0f;
                n[1] = box->polys[k].normal[1] / 32767.0f;
                n[2] = box->polys[k].normal[2] / 32767.0f;
                found = hittestLinePoly(origin, delta, verts, box->polys[k].indices, box->polys[k].count, n, point, surface);
                tests++;
                if (found) {
                    float d;
                    OB_SUB(offset, point, origin);
                    d = OB_LEN2(offset);
                    if (d < distance) {
                        distance = d;
                        OB_COPY(bestPoint, point);
                        OB_COPY(bestNormal, surface);
                        s_pPossibleLastHitInst = inst;
                        s_PossibleLastHitPart = i;
                        s_PossibleLastHitChunk = j;
                        s_PossibleLastHitPoly = k;
                        if (owner->type != 2) {
                            ObMatrix world;
                            sceVu0CopyMatrix(&world, &inst->u.matrices[p->matrix]);
                            matrixVecMulAligned(&world, bestPoint);
                            world.value[3][0] = 0;
                            world.value[3][1] = 0;
                            world.value[3][2] = 0;
                            matrixVecMulAligned(&world, bestNormal);
                        }
                    }
                }
            }
        }
    }
    totalcycles += cycles;
    totaltests += tests;
    if (distance < limit) {
        if (hit) {
            OB_COPY(hit, bestPoint);
            if (owner->type != 2) {
                matrixVecMul(&rotation, hit);
                hit[0] += owner->pos[0];
                hit[1] += owner->pos[1];
                hit[2] += owner->pos[2];
            }
        }
        if (normal) {
            float scale = 1.0f / sqrtf(OB_LEN2(bestNormal));
            normal[0] = bestNormal[0] * scale;
            normal[1] = bestNormal[1] * scale;
            normal[2] = bestNormal[2] * scale;
            if (owner->type != 2)
                matrixVecMul(&rotation, normal);
        }
        return 1;
    }
    return 0;
}
#undef OB_COPY
#undef OB_SUB
#undef OB_LEN2
#undef OB_OUTSIDE
/* Used slots of the instance pool and how many of them are deleted. */
int num_instances __attribute__((section(".sdata"))) = 0;
int num_deleted_instances __attribute__((section(".sdata"))) = 0;

/**
 * Override the draw states of an instance.
 *
 * @behavior MUST store the blend mode, dither matrix, depth mode and fixed alpha.
 * @param o Instance to change.
 * @param a Blend mode. The default mode of the build disables the override.
 * @param b Dither matrix, or -1 for no override.
 * @param c Depth mode, or -1 for no override.
 * @param d Fixed alpha from 0 to 255.
 */
void obInstSetOverrideStates(ObInst *o, int a, int b, int c, unsigned char d) {
    o->blendMode = a;
    o->ditherMatrix = b;
    o->zbMode = c;
    o->fixedRgba = d;
}

/**
 * Store the override colour of an instance.
 *
 * @behavior MUST store the factor and the three colour components.
 * @param o Instance to change.
 * @param f Override strength.
 * @param a First colour component.
 * @param b Second colour component.
 * @param c Third colour component.
 */
void obInstSetOverrideCol(ObInst *o, float f, int a, int b, int c) {
    o->f312 = f;
    o->c1 = a;
    o->c2 = b;
    o->c3 = c;
}

/**
 * Count down the value behind a double pointer.
 *
 * @behavior MUST have no visible effect.
 * @param p Pointer to a pointer to a count. Both pointers MUST NOT be null.
 */
void testspecialfillets(int **p) {
    int n = **p;
    if (n > 0) {
        do {
            n--;
        } while (n != 0);
    }
}

/* Name the storage of the largest float for the uses above. */
#define OB_NAMES_MAX_DISTANCE
#include "../../include/ob_globals.h"
