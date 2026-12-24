#include "../../include/specialfx_layout.h"
#include "../../include/specialfx.h"
/* TimeSplitters (USA) v2.00, fx/specialfx.c. */
#include "../../include/lv.h"
void specialfxRestart(void);
void spawnfxTick(void);
void specialfxGroupsTick(void);
#include "../../include/rnd.h"
void propDelete(SpecialFxProp *p);
void specialPropDelete(SpecialFxProp *p);
void propDeleteCorpse(SpecialFxProp *p);
void particleFree(void *p);
#include "../../include/timer.h"
#include "../../include/trig.h"

void propAddPreLoad(int type);
void preloadAddTexName(const char *name, int flags);

SpecialFxTexture *preloadGetTexName(const char *name);
void *memset(void *dest, int value, unsigned int size);

int bgLineTest(int room, SpecialFxVector *start, SpecialFxVector *end, int type,
    float *distance, float *normal, int index, int flags, int, int);
void specialfxTimeSplitterHandsGfx(int idx);
void *bgGetWalls(int room);
float distFromWallSq(SpecialFxVector *pos, void *wall, int, float, float);
void specialfxTimeSplitterRadiusGfx(int idx);

/**
 * VIF codes that open a matrix upload in the effect DMA lists.
 * @behavior Referenced by the list builder of the hand effect.
 */
static int fxVifLoadMmtx[4] = { 0, 0, 0x01000404, 0x6c048004 };

/**
 * VIF codes that start the microprogram entry which loads the matrix.
 * @behavior Referenced by the list builder of the hand effect.
 */
static int fxVifEntryLoadm[4] = { 0x140007a8, 0, 0, 0x11000000 };

/**
 * Colours of the planet spawn effects, two per row of three values.
 * @behavior specialfxNewSpawn passes one row to specialfxNew; each word holds the bits of a float colour component.
 */
int planetspawncolours[3][6] = {
	{ 0x3f6e5604, 0x3f30a3d7, 0x3f753f7d, 0x3f800000, 0x3f666666, 0x3f800000 },
	{ 0x3f800000, 0x3e99999a, 0x3dcccccd, 0x3f800000, 0x3f266666, 0x3ecccccd },
	{ 0x3f800000, 0x3f800000, 0x3e4ccccd, 0x3f800000, 0x3f800000, 0x3ecccccd },
};

/** Seconds a prop takes to fade out, by spawn style. */
float spawnfadeouttime[8] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 5.0f };

#ifdef VERSION_US_1_1
/** Seconds a prop takes to fade in, by spawn style. */
float spawnfadeintime[8] = { 0.5f, 1.0f, 1.0f, 0.6f, 0.6f, 0.0f, 2.0f };

/** Seconds a spawn keeps the caller locked, by spawn style. */
float spawnlockedtime[8] = { 0.2f, 0.5f, 0.5f, 0.2f, 0.2f };
#else
/** Seconds a prop takes to fade in, by spawn style. */
float spawnfadeintime[8] = { 0.5f, 1.5f, 1.5f, 0.6f, 0.6f, 0.0f, 2.0f };

/** Seconds a spawn keeps the caller locked, by spawn style. */
float spawnlockedtime[8] = { 0.2f, 1.5f, 1.5f, 0.2f, 0.2f };
#endif

/** The effect slots. */
SpecialFxGroup fxgroups[56] = { { 0 } };

/** The spawn transition slots. */
SpawnFxGroup spawngroups[14] = { { 0 } };

const char tsElectricTexture[32] = "host0:textures/misc/tselec.qpm";
const char tsBlastTexture[32] = "host0:textures/misc/tsblast.qpm";
int tselecnum __attribute__((section(".sbss"))) = 0;
int tsblastnum __attribute__((section(".sbss"))) = 0;

/**
 * Preloads the textures used by special effects.
 * @behavior Preloads props 294 to 307 and the electric and blast textures.
 */
void specialfxPreload(void) {
    propAddPreLoad(294);
    propAddPreLoad(295);
    propAddPreLoad(296);
    propAddPreLoad(297);
    propAddPreLoad(298);
    propAddPreLoad(299);
    propAddPreLoad(300);
    propAddPreLoad(301);
    propAddPreLoad(302);
    propAddPreLoad(303);
    propAddPreLoad(304);
    propAddPreLoad(305);
    propAddPreLoad(306);
    propAddPreLoad(307);
    preloadAddTexName(tsElectricTexture, 0);
    preloadAddTexName(tsBlastTexture, 0);
}
/**
 * Restarts the special effect system and clears every slot.
 * @behavior Marks all 56 effect and 14 spawn slots free and looks up the two effect texture numbers. Callers
 * MUST preload the textures first.
 */
void specialfxRestart(void) {
    int i;
    memset(fxgroups, 0, 56 * sizeof(*fxgroups));
    for (i = 55; i >= 0; i--) {
        fxgroups[i].type = -1;
    }
    memset(spawngroups, 0, 14 * sizeof(*spawngroups));
    for (i = 13; i >= 0; i--) {
        spawngroups[i].type = -1;
    }
    tselecnum = preloadGetTexName(tsElectricTexture)->loaded;
    tsblastnum = preloadGetTexName(tsBlastTexture)->loaded;
}
/**
 * Resets the special effect system for a new level.
 * @behavior Calls specialfxRestart.
 */
void specialfxReset(void) {
    specialfxRestart();
}

void specialfxFree(int idx);
/**
 * Ends the special effect system.
 * @behavior Calls specialfxFree on every effect slot.
 */
void specialfxEnd(void) {
    int i;
    for (i = 0; i < 56; i++) {
        specialfxFree(i);
    }
}

void *particleNewTrail(void *, int, float *, int);
void *particleNewManual(void *, int, float *);
void sceVu0UnitMatrix(float *);
/* The EE passes the external reference in the second integer register. */
SpecialFxProp *specialPropNew(int id, float x, float y, float z, float angle, int extref);

#define FX_RAND (newrnd() * 2.3283064e-10f)
#define FX_GROUP fxgroups[group]
#define FX_PART(n) ((FxManual *)FX_GROUP.particles[n])
#define FX_MANUAL(n) (((union FxParticle *)FX_GROUP.particles[n])->manual)
#define FX_POSITION(v, s) \
    (v)[0] = (s)[0]; \
    (v)[1] = (s)[1]; \
    (v)[2] = (s)[2]
#define FX_PROP(n, id, y, angle) \
    FX_GROUP.props[n] = specialPropNew(id, pos[0], y, pos[2], angle, -1); \
    if (!FX_GROUP.props[n]) \
        return 0
#define FX_START(n, id) FX_GROUP.particles[n] = particleNewManual(&FX_GROUP.particles[n], id, zero)
#define FX_MATRIX(n, y, w, h) \
    do { \
        FxManual *p = FX_PART(n); \
        float *m = p->matrix; \
        sceVu0UnitMatrix(m); \
        { \
            m[12] = FX_GROUP.pos[0]; \
            m[13] = y; \
            { \
                register float pz __asm__("$f1") = FX_GROUP.pos[2]; \
                m[14] = pz; \
            } \
            m[0] = w; \
            m[5] = h; \
            m[10] = w; \
        } \
    } while (0)
#define FX_TRANSFORM(y, w, h) { \
    float px = FX_GROUP.pos[0]; \
    m[12] = px; \
    m[13] = y; \
    m[14] = FX_GROUP.pos[2]; \
    m[0] = w; \
    m[5] = h; \
    m[10] = w; \
}
#define FX_LAST(n, y, w, h) \
    do { \
        FxManual *p = FX_PART(n); \
        float *m = p->matrix; \
        sceVu0UnitMatrix(m); \
        FX_TRANSFORM(y, w, h) \
    } while (0)
#define FX_DISTRIBUTE(n, x, y, z, col) \
    { \
        FX_MANUAL(n).pos[i][0] = x; \
        FX_MANUAL(n).pos[i][1] = y; \
        FX_MANUAL(n).pos[i][2] = z; \
        FX_MANUAL(n).spin[i] = 0; \
        FX_MANUAL(n).colour[i] = col; \
    }
#define FX_TINT(rgb) \
    red = (unsigned int)(rgb[0] - FX_RAND * 10); \
    green = (unsigned int)(rgb[1] - FX_RAND * 10); \
    blue = (unsigned int)(rgb[2] - FX_RAND * 10); \
    tint = red | (green << 8) | (blue << 16)
#define FX_RGB(r, g, b) \
    rgb[0] = r; \
    rgb[1] = g; \
    rgb[2] = b

/**
 * Creates a special effect of a type.
 *
 * @behavior Fills fxgroups[group] and creates the props and particle systems of the type.
 * @param type Effect type.
 * @param pos Start position.
 * @param dir Facing direction.
 * @param vel Start velocity.
 * @param room Room index.
 * @param owner Owner of the effect.
 * @param arg Type specific argument.
 * @param group Group index.
 * @return The new effect, or null when none is free.
 */
void *specialfxCreate(int type, const float *pos, const float *dir, const float *vel, int room,
                      int owner, void *arg, int group) {
    /**
     * A particle system handle seen as a manual system.
     * @behavior Lets the fill loops reload the system from the slot after each store.
     */
    union FxParticle {
        /** Fields of the manual system. */
        FxManual manual;
        /** Byte view of the same storage; not accessed. */
        unsigned char raw[sizeof(FxManual)];
    };
    int i;
    FX_GROUP.type = type;
    FX_GROUP.direction = room;
    FX_GROUP.owner = owner;
    if (owner < 0)
        FX_GROUP.owner = 0;
    FX_POSITION(FX_GROUP.pos, pos);
    if (dir) {
        FX_POSITION(FX_GROUP.dir, dir);
    } else {
        FX_POSITION(FX_GROUP.dir, pos);
    }
    if (vel) {
        FX_POSITION(FX_GROUP.vel, vel);
    } else {
        FX_POSITION(FX_GROUP.vel, pos);
    }
    FX_GROUP.time = 0;
    switch (FX_GROUP.type) {
    case 8:
        FX_GROUP.particles[0] = particleNewTrail(&FX_GROUP.particles[0], 14, FX_GROUP.pos, 60);
        FX_GROUP.velocity[0] = (FX_RAND - 0.5f) * 10;
        FX_GROUP.velocity[1] = FX_RAND + 1;
        FX_GROUP.velocity[2] = (FX_RAND - 0.5f) * 10;
        break;
    case 0:
        FX_GROUP.rnd = FX_RAND;
        break;
    case 2:
    case 3: {
        float zero[3] = {0, 0, 0};
        float *data;
        FX_PROP(0, 294, pos[1], 0);
        data = (float *)FX_GROUP.props[0]->door;
        if (arg) {
            FX_POSITION(data + 19, (float *)arg);
            FX_POSITION(data + 22, (float *)arg + 3);
        }
        if (FX_GROUP.type == 2) {
#ifdef VERSION_US_1_1
            int i = 0;
#endif
            FX_START(0, 9);
#ifndef VERSION_US_1_1
            if (FX_PART(0))
#endif
            {
#ifdef VERSION_US_1_1
                for (; i < FX_PART(0)->count; ++i) {
#else
                int i;
                for (i = 0; i < FX_MANUAL(0).count; ++i) {
#endif
                    FX_DISTRIBUTE(0, (FX_RAND - 0.5f) * 2, FX_RAND * 2, (FX_RAND - 0.5f) * 2,
                                  16777215.0f);
                }
#ifdef VERSION_US_1_1
                FX_MATRIX(0, FX_GROUP.pos[1] + 1 - 0.1f, 12.999999f, 6.9999995f);
#else
                FX_MATRIX(0, FX_GROUP.pos[1] + 1 - 0.1f, 13, 7);
#endif
            }
        }
        break;
    }
    case 4:
        FX_PROP(0, 295, pos[1] + 1, 0);
        break;
    case 5:
        FX_PROP(0, owner + 296, pos[1] + 1, 0);
        break;
    case 6: {
        unsigned int tint = 0;
        float zero[3] = {0, 0, 0};
#define FX_RING(n, angle) \
    FX_PROP(n, owner + 296, pos[1] + 1, angle); \
    FX_GROUP.props[n]->pitch = angle
        FX_RING(0, 0);
        FX_RING(1, 90);
        FX_RING(2, 180);
        FX_RING(3, 270);
#undef FX_RING
        FX_START(0, 10);
#ifndef VERSION_US_1_1
        if (FX_PART(0))
#endif
        {
            switch (owner) {
            case 0:
                tint = 0x2f4f7f;
                break;
            case 1:
                tint = 0x2f5f5f;
                break;
            case 2:
                tint = 0x7f4f2f;
                break;
            case 3:
                tint = 0x2f7f2f;
                break;
            }
            {
                int i;
                for (i = 0; i < FX_MANUAL(0).count; i++) {
                    FX_DISTRIBUTE(0, (FX_RAND - 0.5f) * 1.7f, FX_RAND * 2, (FX_RAND - 0.5f) * 1.7f,
                                  tint);
                }
            }
            {
                FxManual *p = FX_PART(0);
                float *m = p->matrix;
                sceVu0UnitMatrix(m);
                {
                    float scale = 0.1f;

                    FX_TRANSFORM(FX_GROUP.pos[1] + 1 - scale, scale, scale)
                }
            }
        }
        break;
    }
    case 7:
        FX_PROP(0, owner + 300, pos[1], 0);
        break;
    case 1: {
        unsigned int tint;
#ifdef VERSION_US_1_1
        float zero[3] = {0, 0, 0}, rgb[4];
#else
        float zero[3] = {0, 0, 0}, rgb[3];
#endif
        FX_PROP(0, owner + 304, pos[1] + 1 + 0.2f, 0);
        FX_START(0, 11);
#ifndef VERSION_US_1_1
        if (FX_PART(0))
#endif
        {
            switch (owner) {
            case 0:
                tint = 0x2f5f7f;
                FX_RGB(127, 60, 30);
                break;
            case 1:
                tint = 0x2f5f5f;
                FX_RGB(100, 100, 30);
                break;
            case 2:
                tint = 0x7f3f2f;
                FX_RGB(30, 30, 127);
                break;
            case 3:
                tint = 0x3f7f3f;
                FX_RGB(30, 127, 30);
                break;
            }
            {
                for (i = 0; i < FX_MANUAL(0).count; i++) {
                    unsigned int red;
                    unsigned int green;
                    unsigned int blue;
                    red = (unsigned int)(rgb[0] - FX_RAND * 10);
                    green = (unsigned int)(rgb[1] - FX_RAND * 10);
                    blue = (unsigned int)(rgb[2] - FX_RAND * 10);

                    FX_DISTRIBUTE(0, (FX_RAND - 0.5f) * 0.8f, (FX_RAND - 0.5f) * 2.2f,
                                  (FX_RAND - 0.5f) * 0.8f, red | (green << 8) | (blue << 16));
                }
            }
            {
                FxManual *p = FX_PART(0);
                float *m = p->matrix;
                sceVu0UnitMatrix(m);
                {
                    float one = 1;

                    FX_TRANSFORM(FX_GROUP.pos[1] + 1 + 0.2f, 1, 1)
                }
            }
        }
#ifdef VERSION_US_1_1
        i = 0;
#endif
        FX_START(1, 12);
#ifndef VERSION_US_1_1
        if (FX_PART(1))
#endif
        {
#ifdef VERSION_US_1_1
            for (; i < FX_PART(1)->count; i++) {
#else
            for (i = 0; i < FX_MANUAL(1).count; i++) {
#endif
                FX_DISTRIBUTE(1, (FX_RAND - 0.5f) * 0.8f, (FX_RAND - 0.5f) * 2.2f,
                              (FX_RAND - 0.5f) * 0.8f, tint);
            }
            {
                FxManual *p = FX_PART(1);
                float *m = p->matrix;
                sceVu0UnitMatrix(m);
                {
                    float one = 1;

                    FX_TRANSFORM(FX_GROUP.pos[1] + 1 + 0.2f, 1, 1)
                }
            }
        }
        break;
    }
    case 9: {
        unsigned int tint;
#ifdef VERSION_US_1_1
        float zero[3] = {0, 0, 0}, rgb[4];
#else
        float zero[3] = {0, 0, 0}, rgb[3];
#endif
        FX_START(0, 16);
#ifndef VERSION_US_1_1
        if (FX_PART(0))
#endif
        {
            switch (owner) {
            case 0:
            case 3:
                FX_RGB(127, 60, 30);
                break;
            case 1:
                FX_RGB(100, 100, 30);
                break;
            case 2:
                FX_RGB(30, 30, 127);
                break;
            }
            {
                int i;
                for (i = 0; i < FX_MANUAL(0).count; i++) {
                    float t = (float)i / FX_MANUAL(0).count;
                    int angle;
                    unsigned int red;
                    unsigned int green;
                    unsigned int blue;
                    FX_TINT(rgb);
                    angle = (int)(t * t * t * 360 * 3.1415927f / 180 * 325.94931f + 0.5f);
                    FX_MANUAL(0).pos[i][0] = g_SinTable[(angle + 512) & 2047] * 0.85f;
                    FX_MANUAL(0).pos[i][1] = 0;
                    FX_MANUAL(0).pos[i][2] = g_SinTable[angle & 2047] * 0.85f;
                    FX_MANUAL(0).spin[i] = (1 - t) * 60;
                    FX_MANUAL(0).colour[i] = tint;
                }
            }
#ifdef VERSION_US_1_1
            FX_LAST(0, FX_GROUP.pos[1], 0.1f, 1);
#else
            FX_LAST(0, FX_GROUP.pos[1], 0.11f, 1);
#endif
        }
        break;
    }
    case 10:
    case 11:
        FX_GROUP.rnd = 0;
        break;
    }
    return &FX_GROUP;
}
#undef FX_GROUP
#undef FX_MANUAL
#undef FX_PART
#undef FX_POSITION
#undef FX_PROP
#undef FX_START
#undef FX_MATRIX
#undef FX_LAST
#undef FX_TRANSFORM
#undef FX_DISTRIBUTE
#undef FX_TINT
#undef FX_RGB
#undef FX_RAND

/**
 * Starts a special effect in the first free slot.
 *
 * @behavior Frees the slot again when specialfxCreate fails.
 * @param type Effect kind, as SpecialFxGroup.type.
 * @param pos Anchor position.
 * @param dir Second point, or null to repeat pos.
 * @param vel Third point, or null to repeat pos.
 * @param room Stored as the rotation direction.
 * @param owner Colour number; negative is stored as 0.
 * @param arg Type specific argument, or null.
 * @return The effect slot, or null when none is free or creation fails.
 */
void *specialfxNew(int type, const float *pos, const float *dir, const float *vel,
    int room, int owner, void *arg) {
#ifndef VERSION_US_1_1
    void *effect = 0;
#else
    void *effect;
#endif
    int group = -1;
    int slot = 0;
    int i;
    SpecialFxGroup *entry = fxgroups;
#ifndef VERSION_US_1_1
    slot = (int)effect;
#endif

    do {
        if (group < 0 && entry->type == -1) {
            group = slot;
        }
        entry++;
    } while (++slot < 56);
#ifdef VERSION_US_1_1
    if (group < 0) {
        return 0;
    }
    {
#else
    if (group >= 0) {
#endif
        for (i = 3; i >= 0; i--) {
            fxgroups[group].props[i] = 0;
        }
        for (i = 1; i >= 0; i--) {
            fxgroups[group].particles[i] = 0;
        }
        effect = specialfxCreate(type, pos, dir, vel, room, owner, arg, group);
#ifdef VERSION_US_1_1
        if (effect) {
            return effect;
        }
        specialfxFree(group);
#else
        if (!effect) {
            specialfxFree(group);
        }
#endif
    }
#ifdef VERSION_US_1_1
    return 0;
#else
    return effect;
#endif
}
/**
 * Frees an effect given by pointer.
 *
 * @behavior Does nothing when p is null or not an effect slot.
 * @param p Effect returned by specialfxNew.
 */
void specialfxFreePtr(void *p) {
    int i;
    if (p != 0) {
        for (i = 0; i < 56; i++) {
            if (p == &fxgroups[i]) {
                specialfxFree(i);
                return;
            }
        }
    }
}
/**
 * Frees an effect slot.
 *
 * @behavior Deletes its props by prop type, releases its particle systems and marks the slot free.
 * @param idx Slot in fxgroups.
 */
void specialfxFree(int idx) {
    int i;
    for (i = 0; i < 4; i++) {
        SpecialFxProp *p = fxgroups[idx].props[i];
        if (p != 0) {
            switch (p->type) {
            case 128:
                specialPropDelete(p);
                break;
            case 4096:
                propDeleteCorpse(p);
                break;
            default:
                propDelete(p);
                break;
            }
            fxgroups[idx].props[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (fxgroups[idx].particles[i] != 0) {
            particleFree(fxgroups[idx].particles[i]);
            fxgroups[idx].particles[i] = 0;
        }
    }
    fxgroups[idx].type = -1;
}

void *memdbAlloc(int);
void sceVu0CopyMatrix(void *, void *);
/**
 * Appends a reference DMA tag to the display list.
 *
 * @behavior Writes the tag at gfxtag and advances it.
 * @param addr Referenced data.
 * @param count Size of the data in quadwords.
 */
static __inline__ void fxRef(void *addr, int count)
{
    gfxtag->id = 48;
    gfxtag->next = addr;
    gfxtag->qwc = count;
    gfxtag++;
}

/**
 * Queues a textured quad given by four world points.
 *
 * @behavior Appends the matrix, vertex, texture coordinate and colour packets, selects the texture and starts
 * the microcode.
 * @param texture Texture number; negative selects 0.
 * @param matrix Matrix copied into frame memory for the quad.
 * @param points Four corners; the fourth column is not read.
 * @param width Not used.
 * @param height Not used.
 * @param c0 Colour of corner 0.
 * @param c1 Colour of corner 1.
 * @param col2 Colour of corner 2.
 * @param col3 Colour of corner 3.
 * @param u Offset added to the horizontal texture coordinate.
 * @param v Offset added to the vertical texture coordinate.
 */
void quadRenderAligned(int texture, void *matrix, float points[4][4], int width, int height,
    unsigned int c0, unsigned int c1, unsigned int col2, unsigned int col3, float u, float v)
{
    unsigned int c2 = col2;
    register unsigned int c3 __asm__("$23") = col3;
    void *copy = memdbAlloc(64);
    unsigned int *p = memdbAlloc(144);
    sceVu0CopyMatrix(copy, matrix);
    if (texture < 0) texture = 0;
    fxRef(fxVifLoadMmtx, 1);
    fxRef(copy, 4);
    fxRef(fxVifEntryLoadm, 1);
    gfxtag->id = 48;
    *p = 0x6c018000;
    gfxtag->next = p;
    gfxtag->qwc = 9;
    gfxtag++;
    p++;
    *p++ = 0x8004;
    *p++ = 0x302e4000;
    *p++ = 1042;
    *p++ = 0;
    *p++ = ucode_loadxyzw[0] | 0x68048000;
    *(float *)p++ = points[0][0];
    *(float *)p++ = points[0][1];
    *(float *)p++ = points[0][2];
    *(float *)p++ = points[1][0];
    *(float *)p++ = points[1][1];
    *(float *)p++ = points[1][2];
    *(float *)p++ = points[2][0];
    *(float *)p++ = points[2][1];
    *(float *)p++ = points[2][2];
    *(float *)p++ = points[3][0];
    *(float *)p++ = points[3][1];
    *(float *)p++ = points[3][2];
    *p++ = ucode_loadst[0] | 0x68048000;
    *(float *)p++ = u + 0.0f;
    *(float *)p++ = v + 0.0f;
    *(float *)p++ = 1.0f;
    *(float *)p++ = u + 1.0f;
    *(float *)p++ = v + 0.0f;
    *(float *)p++ = 1.0f;
    *(float *)p++ = u + 0.0f;
    *(float *)p++ = v + 1.0f;
    *(float *)p++ = 1.0f;
    *(float *)p++ = u + 1.0f;
    *(float *)p++ = v + 1.0f;
    *(float *)p++ = 1.0f;
    *p++ = ucode_loadrgba[0] | 0x6e048000;
    *p++ = c0;
    *p++ = c1;
    p[0] = c2;
    {
        register void *addr __asm__("$4");
        __asm__("sw %3,%1\n\tlw %0,%2" : "=r"(addr), "=m"(p[1]) : "m"(thistexbuf->entries[texture].kick), "r"(c3));
        fxRef(addr, 8);
    }
    fxRef(startucode, 1);
}

int dlSetBlend(int mode);
int dlSetZB(int mode);
void dlSelectTextureKick(int texture);
void sceVu0MulMatrix(void *d, void *a, void *b);
void matrixVec3Mul4Aligned(float *matrix, float *pos, float *clip);
void particleRender(int w, int h, unsigned int col, float *a, float *b, float *c, float *d);
float sqrtf(float x);

void specialfxBlastRadius(const float *position, float time, float start, float duration, float height);

/**
 * Converts an angle to a sine table index.
 *
 * @behavior Scales by 2048 steps per turn and rounds; callers MUST mask the result to the table size.
 * @param radians Angle.
 * @return The unmasked table index.
 */
static inline int fxAngle(float radians)
{
    return (int)(radians * 325.94931f + 0.5f);
}

#ifdef VERSION_US_1_1
#define FX_BLEND 3
#else
#define FX_BLEND 2
#endif

/* Keep the group base in the multiply scratch register. The EE interleaves
   its address loads and the blend argument with the callee saves. */
__asm__(".macro lui hi,base\n.purgem lui\n"
    ".macro mult out,idx,stride\n.purgem mult\n"
    "mult \\out,\\idx,\\stride\n"
    ".macro sd saved,slot\n.purgem sd\nsd \\saved,\\slot\n"
    "lui \\stride,\\base\n"
    ".macro addiu ptr,tmp,low\n.purgem addiu\n"
    ".macro sd link,addr\n.purgem sd\nsd \\link,\\addr\n"
    "addiu \\ptr,\\stride,\\low\n"
    ".macro li arg,mode\n.purgem li\n"
    ".macro sd reg,offset\n.purgem sd\nsd \\reg,\\offset\nli \\arg,\\mode\n"
    ".endm\n.endm\n.endm\n.endm\n.endm\n.endm\n.endm\n");

/* The blast passes address time and position from the same group base.
   GCC folds the position offset into both relocations. */
__asm__(".macro bne lhs,rhs,to\n.purgem bne\nbne \\lhs,\\rhs,\\to\n"
    ".macro lui hi,base\n.purgem lui\nlui \\hi,%hi(fxgroups)\n"
    ".macro addiu ptr,tmp,low\n.purgem addiu\naddiu \\ptr,\\tmp,%lo(fxgroups)\n"
    ".macro addu time,group,offset\n.purgem addu\naddiu \\time,\\group,\\offset+12\n"
    ".macro li.s f,value\n.purgem li.s\nli.s \\f,\\value\n"
    ".macro li.s g,constant\n.purgem li.s\nli.s \\g,\\constant\naddiu \\group,\\group,12\n"
    ".endm\n.endm\n.endm\n.endm\n.endm\n.endm\n");

/* The EE puts the second angle divide before the sqrt branch.
   The argument move occupies the branch delay slot. */
__asm__(".macro mov.s fd,fs\n.purgem mov.s\n"
    ".macro bc1t target\n.purgem bc1t\n"
    ".macro div.s dst,num,den\n.purgem div.s\n"
    "1: div.s \\dst,\\num,\\den\n"
    "bc1t \\target\nmov.s \\fd,\\fs\n.endm\n.endm\n.endm\n");
/**
 * Draws the time splitter radius effect.
 *
 * @behavior Draws six fanned quads from 1.2 to 3.2 seconds of age and three ground rings, then restores blend
 * and depth modes.
 * @param idx Slot in fxgroups.
 */
void specialfxTimeSplitterRadiusGfx(int idx)
{
    float u = fxgroups[idx].rnd;
    int zb, blend;
    blend = dlSetBlend(FX_BLEND);
    zb = dlSetZB(2);

    if (fxgroups[idx].time >= 1.2f && fxgroups[idx].time < 3.2f) {
        float points[4][4];
        float t = (fxgroups[idx].time - 1.2f) * 0.5f;
        int alpha = (int)((1 - t * t) * 127);
        unsigned int top = ((unsigned int)alpha << 24) | 0x4f6a7f;
        unsigned int bottom = ((unsigned int)(int)(alpha * 0.0f) << 24) | 0x4f6a7f;
        int i;
        for (i = 0; i < 6; i++) {
            float angle = i * 60.0f + t * 360 * 0.5f;
            float left = (angle - 25) * 3.14159274f / 180;
            float right = (angle + 25) * 3.14159274f / 180;
            float wave = g_SinTable[(int)(sqrtf(t) * 3.141592653589793 * 325.94931f + 0.5) & 2047];
            float height = wave * 2.5f;
            float radius = sqrtf(t) * 2.5f;
            float span = wave * -10 + 25;
            int a = fxAngle(left);
            int b = fxAngle(right);
            int c = fxAngle((angle - span) * 3.14159274f / 180);
            int d = fxAngle((angle + span) * 3.14159274f / 180);
            points[0][0] = fxgroups[idx].pos[0] + g_SinTable[a & 2047] * 0.3f;
            points[0][1] = fxgroups[idx].pos[1];
            points[0][2] = fxgroups[idx].pos[2] + g_SinTable[(a + 512) & 2047] * 0.3f;
            points[1][0] = fxgroups[idx].pos[0] + g_SinTable[c & 2047] * radius;
            points[1][1] = fxgroups[idx].pos[1] + height;
            points[1][2] = fxgroups[idx].pos[2] + g_SinTable[(c + 512) & 2047] * radius;
            points[2][0] = fxgroups[idx].pos[0] + g_SinTable[b & 2047] * 0.3f;
            points[2][1] = fxgroups[idx].pos[1];
            points[2][2] = fxgroups[idx].pos[2] + g_SinTable[(b + 512) & 2047] * 0.3f;
            points[3][0] = fxgroups[idx].pos[0] + g_SinTable[d & 2047] * radius;
            points[3][1] = fxgroups[idx].pos[1] + height;
            points[3][2] = fxgroups[idx].pos[2] + g_SinTable[(d + 512) & 2047] * radius;
            quadRenderAligned(tselecnum, currentplayer->view, points, 128, 64,
                top, bottom, top, bottom, u, 0);
        }
    }
    specialfxBlastRadius(fxgroups[idx].pos, fxgroups[idx].time, 0.7f, 1.5f, 0.05f);
    specialfxBlastRadius(fxgroups[idx].pos, fxgroups[idx].time, 1, 1.5f, 0.05f);
    specialfxBlastRadius(fxgroups[idx].pos, fxgroups[idx].time, 1.4f, 1.9f, 0.05f);
    dlSetBlend(blend);
    dlSetZB(zb);
}

/* The EE schedules the perspective divide before the sqrt NaN branch. */
__asm__(".macro c.eq.s fs,ft\n.purgem c.eq.s\n"
    ".macro nop\n.purgem nop\n.endm\n"
    ".macro bc1t target\n.purgem bc1t\n"
    ".macro div.s dst,num,den\n.purgem div.s\n"
    "1: div.s \\dst,\\num,\\den\n"
    ".set push\n.set arch=r5900\nc.eq.s \\fs,\\ft\n.set pop\n"
    "bc1t \\target\nnop\n.endm\n.endm\n.endm\n");
/**
 * Draws the time splitter hand effect.
 *
 * @behavior Draws a fading quad between the two hand points and then a growing sprite at each visible hand.
 * @param idx Slot in fxgroups.
 */
void specialfxTimeSplitterHandsGfx(int idx)
{
    float u = fxgroups[idx].rnd;
    int blend = dlSetBlend(FX_BLEND);
    int zb = dlSetZB(2);

    if (fxgroups[idx].time >= 1.5f && fxgroups[idx].time < 1.5f + 0.6f) {
        float points[4][4];
        float t = (fxgroups[idx].time - 1.5f) / 0.6f;
        unsigned int col = ((unsigned int)(int)((1 - t*t) * 90) << 24) | 0x7f7f7f;
        points[0][0] = fxgroups[idx].dir[0];
        points[0][1] = fxgroups[idx].dir[1] + 0.4f;
        points[0][2] = fxgroups[idx].dir[2];
        points[1][0] = fxgroups[idx].vel[0];
        points[1][1] = fxgroups[idx].vel[1] + 0.4f;
        points[1][2] = fxgroups[idx].vel[2];
        points[2][0] = fxgroups[idx].dir[0];
        points[2][1] = fxgroups[idx].dir[1] + 0.0f;
        points[2][2] = fxgroups[idx].dir[2];
        points[3][0] = fxgroups[idx].vel[0];
        points[3][1] = fxgroups[idx].vel[1] + 0.0f;
        points[3][2] = fxgroups[idx].vel[2];
        quadRenderAligned(tselecnum, currentplayer->view, points, 128, 64,
            col, col, col, col, u, 0);
    }
    if (fxgroups[idx].time >= 1.7f && fxgroups[idx].time < 1.7f + 0.6f) {
        float m[16], hands[2][4], clip[4], screen[4], a[4], b[4], c[4], d[4];
        float t = (fxgroups[idx].time - 1.7f) / 0.6f;
        int i;
        sceVu0MulMatrix(m, currentplayer->projection, currentplayer->view);
        hands[0][0] = fxgroups[idx].dir[0];
        hands[0][1] = fxgroups[idx].dir[1] + 0.25f;
        hands[0][2] = fxgroups[idx].dir[2];
        hands[1][0] = fxgroups[idx].vel[0];
        hands[1][1] = fxgroups[idx].vel[1] + 0.25f;
        hands[1][2] = fxgroups[idx].vel[2];
        dlSelectTextureKick(tsblastnum);
        for (i = 0; i < 2; i++) {
            matrixVec3Mul4Aligned(m, hands[i], clip);
            if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
                clip[1] >= -clip[3] && clip[1] <= clip[3] &&
                clip[2] >= -clip[3] && clip[2] <= clip[3]) {
                float scale = 60.0f / currentplayer->fov;
                float size = sqrtf(t) * 600 * scale / clip[2];
                float inv = 1.0f / clip[3];
                unsigned int col = ((unsigned int)(int)(127 - t * 127) << 24) | 0x7f3f3f;
                clip[0] *= inv;
                clip[1] *= inv;
                clip[2] *= inv;
                screen[0] = window.xc + window.hw * clip[0];
                screen[1] = window.yc + -window.hh * clip[1];
                screen[2] = clip[2] * -32767.0f + 32768.0f + 100;
                a[0] = screen[0] - size;
                a[1] = screen[1] - size * 0.5f;
                a[2] = screen[2];
                b[0] = screen[0] + size;
                b[1] = screen[1] - size * 0.5f;
                b[2] = screen[2];
                c[0] = screen[0] - size;
                c[1] = screen[1] + size * 0.5f;
                c[2] = screen[2];
                d[0] = screen[0] + size;
                d[1] = screen[1] + size * 0.5f;
                d[2] = screen[2];
                particleRender(128, 128, col, a, b, c, d);
            }
        }
    }
    dlSetBlend(blend);
    dlSetZB(zb);
}

/**
 * Draws an expanding ground ring.
 *
 * @behavior Draws a flat quad that grows to 3 units and fades, only while time is inside the window.
 * @param position Centre of the ring.
 * @param time Current effect age.
 * @param start Age at which the ring appears.
 * @param duration Seconds the ring lasts. MUST be above 0.
 * @param height Offset above position.
 */
void specialfxBlastRadius(const float *position, float time, float start, float duration, float height) {
    if (time >= start && time < start + duration) {
        float points[4][4];
        float progress = (time - start) / duration;
        float y = position[1] + height;
        float radius = progress * 3.0f;
        unsigned int color = ((unsigned int)(int)(127.0f - 127.0f * progress) << 24) | 0x003f6a7f;
        points[0][0] = position[0] - radius;
        points[0][1] = y;
        points[0][2] = position[2] + radius;
        points[1][0] = position[0] + radius;
        points[1][1] = y;
        points[1][2] = position[2] + radius;
        points[2][0] = position[0] - radius;
        points[2][1] = y;
        points[2][2] = position[2] - radius;
        points[3][0] = position[0] + radius;
        points[3][1] = y;
        points[3][2] = position[2] - radius;
        quadRenderAligned(tsblastnum, currentplayer->view, points, 128, 128,
            color, color, color, color, 0.0f, 0.0f);
    }
}
/**
 * Draws the special effects that have their own geometry.
 *
 * @behavior Draws the live effects of types 10 and 11.
 */
void specialfxGfx(void) {
    int i;
    for (i = 0; i < 56; i++) {
        int type = fxgroups[i].type;
        if (type == -1) {
            continue;
        }
        switch (type) {
        case 10:
            specialfxTimeSplitterHandsGfx(i);
            break;
        case 11:
            specialfxTimeSplitterRadiusGfx(i);
            break;
        }
    }
}
#ifdef VERSION_US_1_1
#define SPAWN_OVERRIDE 4
#define SPAWN_CLEAR 0
#else
#define SPAWN_OVERRIDE 3
#define SPAWN_CLEAR -1
#endif

void obInstSetOverrideStates(void *inst, int state, int color, int blend, unsigned char alpha);
void specialfxFreeSpawn(int *p);

#ifdef VERSION_US_1_1
/* Keep the EE's 32-bit address addition for the spawn group base. */
__asm__(".macro la reg, symbol\n"
        "lui \\reg, %hi(\\symbol)\n"
        "addiu \\reg, \\reg, %lo(\\symbol)\n"
        ".endm");
#endif
/**
 * Advances every spawn transition.
 *
 * @behavior Fades each prop out, then in, then clears its override states; type 5 removes the prop and type 6
 * frees the slot after 4 seconds.
 * @bug The completion branch reads prop->gunData without testing prop for null.
 */
void spawnfxTick(void)
{
    int i;
#ifdef VERSION_EU
    float delta = updateframesf / 50.0f;
#else
    float delta = updateframesf / 60.0f;
#endif
    for (i = 0; i < 14; i++) {
        float out, in, locked;
#ifdef VERSION_US_1_1
        float end;
#endif
        if (spawngroups[i].type == -1)
            continue;
        out = spawnfadeouttime[spawngroups[i].type];
#ifdef VERSION_US_1_1
        if (spawngroups[i].special)
            out *= 0.2f;
        in = spawnfadeintime[spawngroups[i].type];
        if (spawngroups[i].special)
            in *= 0.2f;
        end = out + in;
        spawngroups[i].time += delta;
        spawngroups[i].locked = spawngroups[i].time < spawnlockedtime[spawngroups[i].type];
#else
        if (spawngroups[i].special || lvnumplayers >= 3)
            out *= 0.2f;
        __asm__("" : : "r"(spawngroups));
        if ((spawngroups[i].special || lvnumplayers >= 3) && spawngroups[i].type == 6)
            in = spawnfadeintime[6] * 0.2f;
        else
            in = spawnfadeintime[spawngroups[i].type];
        locked = spawnlockedtime[spawngroups[i].type];
        if (curgameparms.gametype == 6 || curgameparms.gametype == 7)
            locked *= 0.5f;
        spawngroups[i].locked = spawngroups[i].time < locked;
        spawngroups[i].time += delta;
#endif
        if (spawngroups[i].time < out) {
            spawngroups[i].phase = 0;
            if (spawngroups[i].prop && spawngroups[i].prop->ob) {
                float t = spawngroups[i].time / out;
                unsigned char alpha;
                int blend = -1;
                if (t <= 1) {
                    alpha = 127 - t * 127;
                    if (alpha < 44 && spawngroups[i].special)
                        blend = 2;
                    obInstSetOverrideStates(spawngroups[i].prop->ob, SPAWN_OVERRIDE, -1, blend, alpha);
                }
            }
#ifdef VERSION_US_1_1
        } else if (spawngroups[i].time >= out && spawngroups[i].time < end) {
#else
        } else if (spawngroups[i].time >= 0 && spawngroups[i].time < in) {
#endif
            spawngroups[i].phase = 1;
            if (spawngroups[i].prop && spawngroups[i].prop->ob) {
                float t;
                unsigned char alpha;
                int blend;
#ifdef VERSION_US_1_1
                t = (spawngroups[i].time - out) / in;
                __asm__("" : : "f"(t), "r"(spawngroups[i].type < 5));
                blend = -1;
                if (spawngroups[i].type < 5)
                    alpha = (float)(t * 97 + 30.0);
                else
                    alpha = t * t * t * 127;
#else
                float opacity;
                t = spawngroups[i].time / in;
                blend = -1;
                {
                    /* An explicit jump table keeps the fade and game mode bases distinct. */
                    static void *const fade[] __attribute__((aligned(16))) = {
                        &&linear, &&square, &&square, &&linear, &&linear
                    };
                    unsigned type = spawngroups[i].type;
                    if (type >= 5) goto cubic;
                    goto *fade[type];
                }
linear:
                opacity = t * 97 + 30;
                goto finish;
square:
                {
                    register float factor __asm__("$f1") = 127;
                    opacity = t * t * factor;
                    goto finish;
                }
cubic:
                opacity = t * t * t * 127;
finish:
                alpha = opacity;
                __asm__("" : : : "$3");
#endif
                if (alpha < 44 && spawngroups[i].special)
                    blend = 2;
                obInstSetOverrideStates(spawngroups[i].prop->ob, SPAWN_OVERRIDE, -1, blend, alpha);
                if (spawngroups[i].prop->gunData)
                    obInstSetOverrideStates(((Prop *)spawngroups[i].prop->gunData)->ob, SPAWN_OVERRIDE, -1, -1, alpha);
            }
#ifdef VERSION_US_1_1
        } else if (spawngroups[i].time >= end) {
#else
        } else if (spawngroups[i].time >= in && spawngroups[i].time >= out && spawngroups[i].time >= locked) {
#endif
            spawngroups[i].phase = 2;
            if (spawngroups[i].prop && spawngroups[i].prop->ob)
                obInstSetOverrideStates(spawngroups[i].prop->ob, SPAWN_CLEAR, -1, -1, 0);
            if (spawngroups[i].prop->gunData)
                obInstSetOverrideStates(((Prop *)spawngroups[i].prop->gunData)->ob, SPAWN_CLEAR, -1, -1, 0);
            switch (spawngroups[i].type) {
            case 5:
                if (spawngroups[i].prop && spawngroups[i].prop->type == 4096) {
                    propDeleteCorpse(spawngroups[i].prop);
                    spawngroups[i].prop = 0;
                } else
                    propDelete(spawngroups[i].prop);
                spawngroups[i].prop = 0;
                specialfxFreeSpawn(&spawngroups[i].type);
                break;
            case 6:
                if (spawngroups[i].time > 4)
                    specialfxFreeSpawn(&spawngroups[i].type);
                break;
            }
        }
    }
}
#ifdef VERSION_US_1_1
__asm__(".purgem la");
#endif
void *particleNewStream(void *owner, int type, float *pos, int flag, float f, int rate);
void particleUpdatePos(void *p, float *pos);
void particleUpdateRate(void *p, float rate);

void soundStartRange(int id, float *pos, float distance, int flags);

/**
 * Moves a blast shard trail.
 *
 * @behavior Places the trail along its arc, lowers its emission rate and frees the effect after 2 seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxBlastShardTick(int idx) {
    if (fxgroups[idx].particles[0]) {
        float pos[3];
        pos[0] = fxgroups[idx].pos[0] + fxgroups[idx].velocity[0] * fxgroups[idx].time;
        pos[1] = fxgroups[idx].pos[1] + fxgroups[idx].velocity[1] * g_SinTable[(int)(fxgroups[idx].time * 3.141592653589793 * 325.94931f + 0.5) & 2047];
        pos[2] = fxgroups[idx].pos[2] + fxgroups[idx].velocity[2] * fxgroups[idx].time;
        particleUpdatePos(fxgroups[idx].particles[0], pos);
        particleUpdateRate(fxgroups[idx].particles[0], (1.0f - fxgroups[idx].time) * 60.0f);
    }
    if (fxgroups[idx].time > 2.0f)
        specialfxFree(idx);
}

/**
 * Runs a rocket smoke effect.
 *
 * @behavior Waits for a random trigger, then starts one smoke stream with two sounds and varies its rate over 2
 * seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxOccasionalRocketSmokeTick(int idx) {
#ifdef VERSION_US_1_1
    if (!fxgroups[idx].particles[0]) {
        if (newrnd() % 2000 == (int)(fxgroups[idx].rnd * 1999.0f)) {
#else
    if (!fxgroups[idx].particles[0] && updateframesi > 0) {
#ifdef VERSION_EU
        if (newrnd() % (1700 / updateframesi) == (int)(fxgroups[idx].rnd * 1999.0f)) {
#else
        if (newrnd() % (2040 / updateframesi) == (int)(fxgroups[idx].rnd * 1999.0f)) {
#endif
#endif
            fxgroups[idx].particles[0] = particleNewStream(&fxgroups[idx].particles[0], 8, fxgroups[idx].pos, 0, 0.0f, 0);
            fxgroups[idx].rnd = newrnd() * 2.3283064e-10f;
            fxgroups[idx].time = 0.0f;
            if (updateframesi > 0) {
                soundStartRange(13, fxgroups[idx].pos, 40.0f, 0);
                soundStartRange(10, fxgroups[idx].pos, 40.0f, 0);
            }
        }
    }
    if (fxgroups[idx].particles[0]) {
        if (fxgroups[idx].time < 2.0f) {
            float value = g_SinTable[(int)((fxgroups[idx].time * 0.5f) * 3.141592653589793 * 325.94931f + 0.5) & 2047];
            particleUpdateRate(fxgroups[idx].particles[0], (int)(value * 25.0f + 1.0f));
        } else {
            particleUpdateRate(fxgroups[idx].particles[0], 0.0f);
        }
    }
}

#ifdef VERSION_EU
#define SPAWN_TICK (1.0f / 50.0f)
#else
#define SPAWN_TICK (1.0f / 60.0f)
#endif

void matrixRotY(float *m, float a);
void matrixScaleSet(float *m, float x, float y, float z);
void sceVu0MulMatrix(void *d, void *a, void *b);

/**
 * Animates a planet spawn effect.
 *
 * @behavior Animates and then deletes the prop, spins and shrinks the particles and frees the effect after 4
 * seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxPlanetSpawnTick(int idx) {
#ifndef VERSION_US_1_1
    float t = updateframesf * SPAWN_TICK;
#endif
    register SpecialFxProp *p __asm__("$3") = fxgroups[idx].props[0];
    if (p) {
        float phase = fxgroups[idx].time / 1.7f;
        float *data;
        double pi;
        double scale;
        double half;
        float radius;
        /* Load the sine constants after the divide, before the conversion call. */
        __asm__("li.d %0,3.141592653589793\n\tli.d %1,325.949310302734375\n\tli.d %2,0.5\n\tli.s %3,1.10000002384185791016"
                : "=r"(pi), "=r"(scale), "=r"(half), "=f"(radius) : "f"(phase) : "memory");
        data = (float *)p->door;
        data[11] = g_SinTable[(int)((phase * pi + pi) * scale + half) & 2047] * 2.2f + 2.9f;
        data[13] = g_SinTable[(int)((fxgroups[idx].time / 1.7f) * pi * scale + half) & 2047] * radius;
        data[14] = g_SinTable[(int)((fxgroups[idx].time + -0.2f) * pi * scale + half) & 2047] * radius;
        if (fxgroups[idx].time < 0.0f)
            data[11] = 0.0f;
        if (fxgroups[idx].time > 1.7f) {
            specialPropDelete(fxgroups[idx].props[0]);
            fxgroups[idx].props[0] = 0;
        }
    }
    if (fxgroups[idx].particles[0]) {
        float rot[16];
        float scale[16];
        float s;
#ifdef VERSION_US_1_1
        matrixRotY(rot, updateframesf * 0.10471976f * fxgroups[idx].direction);
        s = 1.0f - updateframesf * 0.04f;
        matrixScaleSet(scale, s, 1.0f - updateframesf * 0.02f, s);
#else
        matrixRotY(rot, t * 360.0f * 3.14159265f / 180.0f * fxgroups[idx].direction);
        s = 1.0f - t * 2.4f;
        matrixScaleSet(scale, s, 1.0f - t * 1.2f, s);
#endif
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[0])->matrix, ((FxManual *)fxgroups[idx].particles[0])->matrix, scale);
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[0])->matrix, ((FxManual *)fxgroups[idx].particles[0])->matrix, rot);
    }
    if (fxgroups[idx].time > 4.0f)
        specialfxFree(idx);
}

/**
 * Ages a planet glow effect.
 *
 * @behavior Deletes the prop after 1.7 seconds and frees the effect after 4 seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxPlanetSpawnGlowTick(int idx) {
    SpecialFxProp *p = fxgroups[idx].props[0];
    if (p && fxgroups[idx].time > 1.7f) {
        specialPropDelete(p);
        fxgroups[idx].props[0] = 0;
    }
    if (fxgroups[idx].time > 4.0f) {
        specialfxFree(idx);
    }
}

/**
 * Animates a rotating spawn effect.
 *
 * @behavior Drives the prop by a sine, deletes it after 1.5 seconds and frees the effect after 2.2 seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxRotateSpawnTick(int idx) {
    SpecialFxProp *p = fxgroups[idx].props[0];
    if (p) {
        float *data = (float *)p->door;
        if (fxgroups[idx].time < 0.0f)
            data[11] = 0.0f;
        else
            data[11] = g_SinTable[(int)((fxgroups[idx].time / 1.5f) * 3.141592653589793 * 325.94931f + 0.5) & 2047];
        if (fxgroups[idx].time > 1.5f) {
            specialPropDelete(fxgroups[idx].props[0]);
            fxgroups[idx].props[0] = 0;
        }
    }
    if (fxgroups[idx].time > 2.2f)
        specialfxFree(idx);
}

/**
 * Animates a blast spawn effect.
 *
 * @behavior Drives two prop values by sines and frees the effect after 1.5 seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxBlastSpawnTick(int idx) {
    SpecialFxProp *p = fxgroups[idx].props[0];
    if (p) {
        float phase = fxgroups[idx].time / 1.5f;
        float *data;
        register double pi __asm__("$20");
        register double scale __asm__("$21");
        register double half __asm__("$22");
        /* Keep the double constants after the divide and out of the call delay slot. */
        __asm__("li.d %0,3.141592653589793\n\tli.d %1,325.949310302734375\n\tli.d %2,0.5"
                : "=r"(pi), "=r"(scale), "=r"(half) : "f"(phase) : "memory");
        data = (float *)p->door;
        data[11] = g_SinTable[(int)(phase * pi * scale + half) & 2047];
        if (fxgroups[idx].time < 0.75f)
            data[12] = 1.0f;
        else
            data[12] = g_SinTable[(int)((fxgroups[idx].time / 1.5f) * pi * scale + half) & 2047];
        if (fxgroups[idx].time > 1.5f) {
            specialPropDelete(fxgroups[idx].props[0]);
            fxgroups[idx].props[0] = 0;
        }
    }
    if (fxgroups[idx].time > 1.5f)
        specialfxFree(idx);
}

/**
 * Animates a ring spawn effect.
 *
 * @behavior Drives the prop, turns the two particle systems in opposite directions and frees the effect after 3
 * seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxRingSpawnTick(int idx) {
    float rot[16];
    float scale[16];
#ifndef VERSION_US_1_1
    float t = updateframesf * SPAWN_TICK;
#endif
    if (fxgroups[idx].props[0]) {
        float *data = (float *)fxgroups[idx].props[0]->door;
        data[11] = g_SinTable[(int)((fxgroups[idx].time / 1.5f) * 3.141592653589793 * 325.94931f + 0.5) & 2047];
        if (fxgroups[idx].time > 1.5f) {
            specialPropDelete(fxgroups[idx].props[0]);
            fxgroups[idx].props[0] = 0;
        }
    }
    if (fxgroups[idx].particles[0]) {
#ifdef VERSION_US_1_1
        matrixRotY(rot, updateframesf * 0.08726647f * fxgroups[idx].direction);
#else
        matrixRotY(rot, t * 300.0f * 3.14159265f / 180.0f * fxgroups[idx].direction);
#endif
        matrixScaleSet(scale, 1.0f, 1.0f, 1.0f);
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[0])->matrix, ((FxManual *)fxgroups[idx].particles[0])->matrix, scale);
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[0])->matrix, ((FxManual *)fxgroups[idx].particles[0])->matrix, rot);
    }
    if (fxgroups[idx].particles[1]) {
#ifdef VERSION_US_1_1
        matrixRotY(rot, updateframesf * -0.08726647f * fxgroups[idx].direction);
#else
        matrixRotY(rot, t * -300.0f * 3.14159265f / 180.0f * fxgroups[idx].direction);
#endif
        matrixScaleSet(scale, 1.0f, 1.0f, 1.0f);
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[1])->matrix, ((FxManual *)fxgroups[idx].particles[1])->matrix, scale);
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[1])->matrix, ((FxManual *)fxgroups[idx].particles[1])->matrix, rot);
    }
    if (fxgroups[idx].time > 3.0f)
        specialfxFree(idx);
}

/**
 * Animates a sphere spawn effect.
 *
 * @behavior Drives the four props, spins and grows the particles and frees the effect after 4 seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxSphereSpawnTick(int idx) {
#ifndef VERSION_US_1_1
    float t = updateframesf * SPAWN_TICK;
#endif
    int i;
    for (i = 0; i < 4; i++) {
        SpecialFxProp *p = fxgroups[idx].props[i];
        if (p) {
            float *data = (float *)p->door;
            if (fxgroups[idx].time < 0.0f)
                data[11] = 0.0f;
            else
                data[11] = g_SinTable[(int)(fxgroups[idx].time * 3.141592653589793 / 1.7f * 325.94931f + 0.5) & 2047];
            if (fxgroups[idx].time > 1.7f) {
                specialPropDelete(fxgroups[idx].props[i]);
                fxgroups[idx].props[i] = 0;
            }
        }
    }
    if (fxgroups[idx].particles[0]) {
        float rot[16];
        float scale[16];
        float s;
#ifdef VERSION_US_1_1
        matrixRotY(rot, updateframesf * 0.05235988f * fxgroups[idx].direction);
        s = updateframesf * 0.015f + 1.0f;
        matrixScaleSet(scale, s, s, s);
#else
        matrixRotY(rot, t * 300.0f * 3.14159265f / 180.0f * fxgroups[idx].direction);
        s = t * 0.9f + 1.0f;
        matrixScaleSet(scale, s, t * 0.9 + 1.0, s);
#endif
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[0])->matrix, ((FxManual *)fxgroups[idx].particles[0])->matrix, scale);
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[0])->matrix, ((FxManual *)fxgroups[idx].particles[0])->matrix, rot);
    }
    if (fxgroups[idx].time > 4.0f)
        specialfxFree(idx);
}

/**
 * Animates a pickup spawn effect.
 *
 * @behavior Spins and widens the particles and frees the effect after 3.5 seconds.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxPickupSpawnTick(int idx) {
#ifndef VERSION_US_1_1
    float t = updateframesf * SPAWN_TICK;
#endif
    if (fxgroups[idx].particles[0]) {
        float rot[16];
        float scale[16];
        float s;
#ifdef VERSION_US_1_1
        matrixRotY(rot, updateframesf * 0.17453294f);
        s = updateframesf * 0.008f + 1.0f;
#else
        matrixRotY(rot, t * 600.0f * 3.14159265f / 180.0f);
        s = t * 0.48f + 1.0f;
#endif
        matrixScaleSet(scale, s, 1.0f, s);
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[0])->matrix, ((FxManual *)fxgroups[idx].particles[0])->matrix, scale);
        sceVu0MulMatrix(((FxManual *)fxgroups[idx].particles[0])->matrix, ((FxManual *)fxgroups[idx].particles[0])->matrix, rot);
    }
    if (fxgroups[idx].time > 3.5f) {
        specialfxFree(idx);
    }
}

/**
 * Ticks a time splitter radius effect.
 *
 * @behavior Starts a particle stream at each hand point from 1.5 seconds, follows them, stops them after 2.5
 * seconds and rerolls rnd each frame. Does not free the effect.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxTimesplitterRadiusTick(int idx) {
    if (fxgroups[idx].time >= 1.5f && fxgroups[idx].time < 2.0f && !fxgroups[idx].particles[0] && !fxgroups[idx].particles[1]) {
        fxgroups[idx].particles[0] = particleNewStream(&fxgroups[idx].particles[0], 21, fxgroups[idx].dir, 0, 0.0f, 20);
        fxgroups[idx].particles[1] = particleNewStream(&fxgroups[idx].particles[1], 21, fxgroups[idx].vel, 0, 0.0f, 20);
    }
    if (fxgroups[idx].particles[0]) {
        float pos[3];
        pos[0] = fxgroups[idx].dir[0];
        pos[1] = fxgroups[idx].dir[1] + 0.25f;
        pos[2] = fxgroups[idx].dir[2];
        particleUpdatePos(fxgroups[idx].particles[0], pos);
        if (fxgroups[idx].time > 2.5f) {
            particleUpdateRate(fxgroups[idx].particles[0], 0.0f);
        }
    }
    if (fxgroups[idx].particles[1]) {
        float pos2[3];
        pos2[0] = fxgroups[idx].vel[0];
        pos2[1] = fxgroups[idx].vel[1] + 0.25f;
        pos2[2] = fxgroups[idx].vel[2];
        particleUpdatePos(fxgroups[idx].particles[1], pos2);
        if (fxgroups[idx].time > 2.5f) {
            particleUpdateRate(fxgroups[idx].particles[1], 0.0f);
        }
    }
    if (updateframesi > 0) {
        fxgroups[idx].rnd = newrnd() * 2.3283064e-10f;
    }
}
/**
 * Ticks a time splitter hand effect.
 *
 * @behavior Starts a particle stream at each hand point from 1.5 seconds, follows them, stops them after 2.5
 * seconds and rerolls rnd each frame. Does not free the effect.
 * @param idx Slot in fxgroups. MUST name a live effect of this kind.
 */
void specialfxTimesplitterHandsTick(int idx) {
    if (fxgroups[idx].time >= 1.5f && fxgroups[idx].time < 2.0f && !fxgroups[idx].particles[0] && !fxgroups[idx].particles[1]) {
        fxgroups[idx].particles[0] = particleNewStream(&fxgroups[idx].particles[0], 20, fxgroups[idx].dir, 0, 0.0f, 40);
        fxgroups[idx].particles[1] = particleNewStream(&fxgroups[idx].particles[1], 20, fxgroups[idx].vel, 0, 0.0f, 40);
    }
    if (fxgroups[idx].particles[0]) {
        float pos[3];
        pos[0] = fxgroups[idx].dir[0];
        pos[1] = fxgroups[idx].dir[1] + 0.25f;
        pos[2] = fxgroups[idx].dir[2];
        particleUpdatePos(fxgroups[idx].particles[0], pos);
        if (fxgroups[idx].time > 2.5f) {
            particleUpdateRate(fxgroups[idx].particles[0], 0.0f);
        }
    }
    if (fxgroups[idx].particles[1]) {
        float pos2[3];
        pos2[0] = fxgroups[idx].vel[0];
        pos2[1] = fxgroups[idx].vel[1] + 0.25f;
        pos2[2] = fxgroups[idx].vel[2];
        particleUpdatePos(fxgroups[idx].particles[1], pos2);
        if (fxgroups[idx].time > 2.5f) {
            particleUpdateRate(fxgroups[idx].particles[1], 0.0f);
        }
    }
    if (updateframesi > 0) {
        fxgroups[idx].rnd = newrnd() * 2.3283064e-10f;
    }
}
void specialfxBlastShardTick(int idx);
void specialfxOccasionalRocketSmokeTick(int idx);
void specialfxPlanetSpawnTick(int idx);
void specialfxRotateSpawnTick(int idx);
void specialfxBlastSpawnTick(int idx);
void specialfxRingSpawnTick(int idx);
void specialfxSphereSpawnTick(int idx);

/**
 * Ages and ticks every live effect.
 *
 * @behavior Adds the frame time to each live slot and calls the handler of its type.
 */
void specialfxGroupsTick(void) {
    int i;
#ifdef VERSION_EU
    float delta = updateframesf / 50.0f;
#else
    float delta = updateframesf / 60.0f;
#endif
    for (i = 0; i < 56; i++) {
        int type = fxgroups[i].type;
        if (type == -1) continue;
        fxgroups[i].time += delta;
        switch (type) {
        case 8: specialfxBlastShardTick(i); break;
        case 0: specialfxOccasionalRocketSmokeTick(i); break;
        case 2: case 3: specialfxPlanetSpawnTick(i); break;
        case 4: specialfxPlanetSpawnGlowTick(i); break;
        case 5: specialfxRotateSpawnTick(i); break;
        case 7: specialfxBlastSpawnTick(i); break;
        case 1: specialfxRingSpawnTick(i); break;
        case 6: specialfxSphereSpawnTick(i); break;
        case 9: specialfxPickupSpawnTick(i); break;
        case 10: specialfxTimesplitterHandsTick(i); break;
        case 11: specialfxTimesplitterRadiusTick(i); break;
        }
    }
}

/**
 * Ticks spawn transitions and effects.
 *
 * @behavior Calls spawnfxTick and then specialfxGroupsTick.
 */
void specialfxTick(void) {
    spawnfxTick();
    specialfxGroupsTick();
}

SpecialFxProp *propNewCorpse(SpecialFxProp *p);
int soundStart(int id, float *pos);
int bgRoomBBIntersectionNumRooms(float bounds[2][3]);

/**
 * Starts a spawn or respawn transition.
 *
 * @behavior Claims a free spawn slot, picks the prop and colour, plays the sound and starts the effects of the
 * type.
 * @param type Spawn style, as SpawnFxGroup.type.
 * @param pos Spawn position.
 * @param colour Colour number, or -1 to pick one.
 * @param chr Character being spawned, or null.
 * @param prop Prop to fade when chr is null; may be null.
 * @return The slot, or null when none is free or the style is detached (5 and above).
 */
SpawnFxGroup *specialfxNewSpawn(int type, float *pos, int colour, SpawnChr *chr, SpecialFxProp *prop)
{
    SpawnFxGroup *result = 0;
#ifdef VERSION_US_1_1
    int slot = -1, i;
    float bounds[2][3];

    for (i = 0; i < 14; i++) {
        if (slot < 0 && spawngroups[i].type == -1)
            slot = i;
    }
#else
    int slot;
    int i;
    float bounds[2][3];
    int j;
    slot = -1;
    __asm__("daddu %0,%1,$0" : "=r"(i) : "r"(result));
    j = 0;
    do {
        if (slot < 0 && spawngroups[j].type == -1)
            slot = i;
        j++;
    } while (++i < 14);
#endif
#ifdef VERSION_US_1_1
    if (slot < 0) return 0;
    {
#else
    if (slot >= 0) {
#endif
    spawngroups[slot].type = type;
    spawngroups[slot].prop = 0;
    spawngroups[slot].locked = 1;
    spawngroups[slot].special = 0;
    if (chr) {
        if (type == 5) {
            spawngroups[slot].prop = propNewCorpse(chr->prop);
            spawngroups[slot].phase = 0;
        } else {
            soundStart(213, pos);
            spawngroups[slot].prop = chr->prop;
            spawngroups[slot].phase = 1;
        }
    } else {
        soundStart(214, pos);
        spawngroups[slot].prop = prop;
        spawngroups[slot].phase = 1;
    }
    if (spawngroups[slot].prop) {
        bounds[0][0] = spawngroups[slot].prop->pos[0] - 0.85f;
        bounds[1][0] = spawngroups[slot].prop->pos[0] + 0.85f;
        bounds[0][1] = spawngroups[slot].prop->pos[1];
        bounds[1][1] = spawngroups[slot].prop->pos[1] + 0.85f;
        bounds[0][2] = spawngroups[slot].prop->pos[2] - 0.85f;
        bounds[1][2] = spawngroups[slot].prop->pos[2] + 0.85f;
        if (bgRoomBBIntersectionNumRooms(bounds) >= 2)
            spawngroups[slot].special = 1;
    }
    spawngroups[slot].time = 0;
    spawngroups[slot].colour = 2;
    if (type < 5) {
        spawngroups[slot].detached = 0;
        if (colour == -1) {
            spawngroups[slot].colour = newrnd() & 3;
            if ((curgameparms.flags & 1) && chr && (unsigned int)(chr->team - 1) < 4) {
                switch (chr->team) {
                case 1: spawngroups[slot].colour = 0; break;
                case 2: spawngroups[slot].colour = 2; break;
                case 3: spawngroups[slot].colour = 1; break;
                case 4: spawngroups[slot].colour = 3; break;
                }
            }
        } else {
            spawngroups[slot].colour = colour;
        }
#ifndef VERSION_US_1_1
        if (type == 1 || type == 2)
            spawngroups[slot].colour = -1;
#endif
    } else {
        spawngroups[slot].detached = 1;
        spawngroups[slot].colour = colour;
    }
    switch (spawngroups[slot].type) {
    case 1: {
        SpecialFxGroup *first, *second, *third;
        int index = newrnd() % 3;
        first = specialfxNew(2, pos, 0, 0, 1, spawngroups[slot].colour, planetspawncolours[index]);
        second = specialfxNew(2, pos, 0, 0, -1, spawngroups[slot].colour, planetspawncolours[newrnd() % 3]);
        third = specialfxNew(2, pos, 0, 0, 1, spawngroups[slot].colour, planetspawncolours[newrnd() % 3]);
        specialfxNew(4, pos, 0, 0, -1, spawngroups[slot].colour, 0);
        if (first && second && third) {
            first->time = -0.3f;
            second->time = -0.6f;
            third->time = -0.9f;
        }
        break;
    }
    case 2: {
        SpecialFxGroup *first, *second, *third;
        int index = newrnd() % 3;
        first = specialfxNew(3, pos, 0, 0, 1, spawngroups[slot].colour, planetspawncolours[index]);
        second = specialfxNew(3, pos, 0, 0, -1, spawngroups[slot].colour, planetspawncolours[newrnd() % 3]);
        third = specialfxNew(3, pos, 0, 0, 1, spawngroups[slot].colour, planetspawncolours[newrnd() % 3]);
        specialfxNew(4, pos, 0, 0, -1, spawngroups[slot].colour, 0);
        if (first && second && third) {
            first->time = -0.3f;
            second->time = -0.6f;
            third->time = -0.9f;
        }
        break;
    }
    case 0:
        specialfxNew(1, pos, 0, 0, -1, spawngroups[slot].colour, 0);
        break;
    case 3:
        specialfxNew(6, pos, 0, 0, -1, spawngroups[slot].colour, 0);
        break;
    case 4: {
        SpecialFxGroup *first, *second, *third;
        first = specialfxNew(7, pos, 0, 0, 1, spawngroups[slot].colour, 0);
        second = specialfxNew(7, pos, 0, 0, -1, spawngroups[slot].colour, 0);
        third = specialfxNew(7, pos, 0, 0, 1, spawngroups[slot].colour, 0);
        if (first && second && third) {
            second->time = -0.35f;
            third->time = -0.7f;
        }
        third = specialfxNew(5, pos, 0, 0, -1, spawngroups[slot].colour, 0);
        if (third) third->time = -0.2f;
        break;
    }
    case 6:
        specialfxNew(9, pos, 0, 0, 1, spawngroups[slot].colour, 0);
        break;
    }
#ifdef VERSION_US_1_1
    if (spawngroups[slot].detached)
        return 0;
    return &spawngroups[slot];
#else
    if (!spawngroups[slot].detached)
        result = &spawngroups[slot];
#endif
    }
    return result;
}

/** The straight up direction. */
const SpecialFxVector outdoorsDirection = { 0.0f, 1.0f, 0.0f };

/**
 * Frees a spawn slot.
 *
 * @behavior Writes -1 through the pointer unless it is null.
 * @param p Type word of the spawn slot.
 */
void specialfxFreeSpawn(int *p) {
    if (p != 0) {
        *p = -1;
    }
}

/**
 * Tests whether a position is under open sky.
 *
 * @behavior Line tests from the position along outdoorsDirection.
 * @param position Position to test.
 * @param room Room of the position.
 * @return Nonzero when the line hits nothing.
 */
int specialfxIsOutdoors(SpecialFxVector *position, int room) {
    SpecialFxVector direction = outdoorsDirection;
    return !bgLineTest(room, position, &direction, 1, 0, 0, 0, 4089, 0, 0);
}
#ifndef VERSION_US_1_1
/**
 * Gets the squared distance to the nearest wall.
 *
 * @behavior Scans the wall list of the room, capped at 4.
 * @param pos Position to measure.
 * @param room Room of the position.
 * @return The smallest squared distance, or 0 when the room has no wall list.
 */
float specialfxCalcDistSqFromWall(SpecialFxVector *pos, int room) {
    float best = 4.0f;
    void **walls = bgGetWalls(room);
    void **p;
    void *w;
    float d;
    if (walls != 0) {
        w = *walls;
        p = walls + 1;
        while (w) {
            d = distFromWallSq(pos, w, 0, 1.2f, 4.0f);
            if (d < best) {
                best = d;
            }
            w = *p++;
        }
    } else {
        return 0.0f;
    }
    return best;
}
/**
 * Tests whether a spawn style fits at a position.
 *
 * @behavior Type 0 always fits; 1 needs open sky and wall clearance, 2 open sky, 3 and 4 squared wall clearance
 * of 1 and 2.25.
 * @param type Spawn style.
 * @param position Spawn position.
 * @param room Room of the position.
 * @return Nonzero when the style fits.
 * @note Quirk: the US 1.1 build also accepts every style in a room without a wall list.
 */
int specialfxIsSpace(int type, SpecialFxVector *position, int room) {
    int result = 0;
    float dist;
    if (type == 0) goto clear;
    if (type == 2) goto outdoor;
    dist = specialfxCalcDistSqFromWall(position, room);
    if (type < 3) {
        if (type == 1) goto open;
    } else {
        if (type == 3) goto near;
        if (type == 4) goto far;
    }
    goto done;
open:
    if (specialfxIsOutdoors(position, room) && dist >= 1.0f) {
clear:
        result = 1;
    }
    return result;
outdoor:
    result = specialfxIsOutdoors(position, room);
    goto done;
near:
    result = dist >= 1.0f;
    return result;
far:
    result = dist >= 2.25f;
done:
    return result;
}
#else
/**
 * Tests whether a spawn style fits at a position.
 *
 * @behavior Type 0 always fits; 1 needs open sky and wall clearance, 2 open sky, 3 and 4 squared wall clearance
 * of 1 and 2.25.
 * @param type Spawn style.
 * @param position Spawn position.
 * @param room Room of the position.
 * @return Nonzero when the style fits.
 * @note Quirk: the US 1.1 build also accepts every style in a room without a wall list.
 */
int specialfxIsSpace(int type, SpecialFxVector *position, int room) {
    float dist = 4.0f;
    void **walls = bgGetWalls(room);
    void *wall;
    int i;
    int result;
    if (walls) {
        wall = walls[0];
        i = 1;
        while (wall) {
            float d = distFromWallSq(position, wall, 0, 1.2f, 4.0f);
            if (d < dist) dist = d;
            wall = walls[i++];
        }
    } else {
        return 1;
    }
    switch (type) {
    case 1:
        result = 0;
        if (specialfxIsOutdoors(position, room) && dist > 1.0f)
            result = 1;
        return result;
    case 2:
        return specialfxIsOutdoors(position, room);
    case 3:
        return dist >= 1.0f;
    case 4:
        return dist >= 2.25f;
    case 0:
        return 1;
    default:
        return 0;
    }
}
#endif

#ifdef VERSION_US_1_1
/**
 * Picks a random spawn style that fits a position.
 *
 * @behavior Starts at a random style and steps down until one fits.
 * @param player Player number; numbers from lvnumplayers up may get any of five styles instead of three.
 * @param pos Spawn position.
 * @param room Room of the position.
 * @return The spawn style.
 */
int specialfxGetBestSpawnType(int player, SpecialFxVector *pos, int room) {
    int choice;
    int limit = player < lvnumplayers ? 3 : 5;
    int result;
    choice = newrnd() % limit;
    do {
        switch (choice) {
        case 0: result = 0; break;
        case 1: result = 3; break;
        case 2: result = 4; break;
        case 3: result = 2; break;
        case 4: result = 1; break;
        }
        choice--;
    } while (!specialfxIsSpace(result, pos, room));
    return result;
}
#else
/**
 * Picks a random spawn style that fits a position.
 *
 * @behavior Starts at a random style and steps down until one fits.
 * @param player Player number; numbers from lvnumplayers up may get any of five styles instead of three.
 * @param pos Spawn position.
 * @param room Room of the position.
 * @return The spawn style.
 */
int specialfxGetBestSpawnType(int player, SpecialFxVector *pos, int room) {
    int choice;
    int limit = player < lvnumplayers ? 3 : 5;
    int result = -1;
    float dist;
    choice = newrnd() % limit;
    if (lvnumplayers >= 3 || choice == 0) {
        result = 0;
    } else {
        dist = 0.0f;
        do {
            if (choice != 3 && dist == 0.0f)
                dist = specialfxCalcDistSqFromWall(pos, room);
            switch (choice) {
            case 0:
                result = 0;
                break;
            case 1:
                if (dist >= 1.0f) result = 3;
                break;
            case 2:
                if (dist >= 2.25f) result = 4;
                break;
            case 3:
            case 4:
                if (specialfxIsOutdoors(pos, room)) {
                    result = dist >= 1.0f ? 1 : 2;
                } else {
                    choice = 3;
                }
                break;
            }
            choice--;
        } while (result == -1);
    }
    return result;
}
#endif
/**
 * Moves the anchor points of a running effect.
 *
 * @behavior Does nothing when g is null or not an effect slot.
 * @param g Effect returned by specialfxNew.
 * @param pos New anchor position.
 * @param dir New second point.
 * @param vel New third point.
 */
void specialfxUpdatePos(SpecialFxGroup *g, float *pos, float *dir, float *vel) {
    int i;
    if (g == 0) {
        return;
    }
    for (i = 0; i < 56; i++) {
        if (g == &fxgroups[i]) {
            fxgroups[i].pos[0] = pos[0];
            fxgroups[i].pos[1] = pos[1];
            fxgroups[i].pos[2] = pos[2];
            fxgroups[i].dir[0] = dir[0];
            fxgroups[i].dir[1] = dir[1];
            fxgroups[i].dir[2] = dir[2];
            fxgroups[i].vel[0] = vel[0];
            fxgroups[i].vel[1] = vel[1];
            fxgroups[i].vel[2] = vel[2];
            return;
        }
    }
}
