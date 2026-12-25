#include "../../include/special_layout.h"
#include "../../include/ob_layout.h"
#include "../../include/chr_layout.h"
#include "../../include/player_layout.h"
#include "../../include/challenge_layout.h"
#include "../../include/special.h"
/* TimeSplitters (USA) v2.00, prop/special.c. */
#include "../../include/boss.h"
#include "../../include/enemy.h"
#include "../../include/game.h"
#include "../../include/lv.h"
#include "../../include/timer.h"
#include "../../include/trig.h"

void preloadAddTexName(char *name, int flag);
void matrixScaleSet(float (*mtx)[4], float sx, float sy, float sz);
void matrixRotX(float (*mtx)[4], float radians);
void sceVu0UnitMatrix(float (*mtx)[4]);
void swingProp(SpecialProp *p, int part, float stiffness, float damping, float limit);

void *memAlloc(int size, int align);
void *memset(void *s, int c, unsigned int n);
void propDelete(SpecialProp *p);
int soundStart(int sound, float *pos);

/**
 * Texture files of the sixteen water animation frames.
 * @behavior specialPreload queues each one.
 */
char *watertexnames[] __attribute__((section(".data"))) = {
    "host0:textures/misc/seaframe00.qpm",
    "host0:textures/misc/seaframe01.qpm",
    "host0:textures/misc/seaframe02.qpm",
    "host0:textures/misc/seaframe03.qpm",
    "host0:textures/misc/seaframe04.qpm",
    "host0:textures/misc/seaframe05.qpm",
    "host0:textures/misc/seaframe06.qpm",
    "host0:textures/misc/seaframe07.qpm",
    "host0:textures/misc/seaframe08.qpm",
    "host0:textures/misc/seaframe09.qpm",
    "host0:textures/misc/seaframe10.qpm",
    "host0:textures/misc/seaframe11.qpm",
    "host0:textures/misc/seaframe12.qpm",
    "host0:textures/misc/seaframe13.qpm",
    "host0:textures/misc/seaframe14.qpm",
    "host0:textures/misc/seaframe15.qpm"
};
/** Data slots of the special props, one per prop in use. */
unsigned char tmpSpecialData[50][148] __attribute__((section(".data"))) = {{0}};
/** Nonzero for each slot of tmpSpecialData in use. */
int tmpSpecialDataUsed[50] __attribute__((section(".data"))) = {0};
/** Nonzero while an electric arc is active. */
int electricityOn[12] __attribute__((section(".data"))) = {0};
/** Time value of each electric arc. */
float electricityTime[12] __attribute__((section(".data"))) = {0};
/** Texture scroll offset of each electric arc. */
float electricityTextureOffset[12] __attribute__((section(".data"))) = {0};
/** Loaded frames of the water animation. */
WaterTextureInfo watertexinfo[16] __attribute__((section(".data"))) = {{0}};

/** Block of level special data that specialReset allocates. */
void *levelspecials __attribute__((section(".sdata"))) = 0;
/** Number of special data records in use. */
int numspecials __attribute__((section(".sdata"))) = 0;
/** First scroll offset of the water texture. */
float waterOffsets __attribute__((section(".sdata"))) = 0.0f;
/** Second scroll offset of the water texture. */
float waterOffsett __attribute__((section(".sdata"))) = 0.0f;
/** Opacity of the hologram. */
float hologramAlpha __attribute__((section(".sdata"))) = 0.0f;
/** Damping weight tables of the main and alternate water vertex lists. */
float *waterMemory[2] __attribute__((section(".sdata"))) = {0};
/** Wave period along x of the current water prop. */
float waterperiodx __attribute__((section(".sdata"))) = 0.0f;
/** Wave period along z of the current water prop. */
float waterperiodz __attribute__((section(".sdata"))) = 0.0f;
/** Wave speed along x of the current water prop. */
float waterspeedx __attribute__((section(".sdata"))) = 0.0f;
/** Wave speed along z of the current water prop. */
float waterspeedz __attribute__((section(".sdata"))) = 0.0f;
/** Wave height of the current water prop. */
float wateramplitude __attribute__((section(".sdata"))) = 0.0f;
/** Height taken off the current water prop, scaled by each damping weight. */
float waterreduction __attribute__((section(".sdata"))) = 0.0f;

/** Hour hand angle of the clock. */
float clockRadHours __attribute__((section(".sbss"))) = 0.0f;
/** Minute hand angle of the clock. */
float clockRadMinutes __attribute__((section(".sbss"))) = 0.0f;
/** Second hand angle of the clock. */
float clockRadSeconds __attribute__((section(".sbss"))) = 0.0f;
/** Hour shown by the clock. */
int clockHours __attribute__((section(".sbss"))) = 0;
/** Minute shown by the clock. */
int clockMinutes __attribute__((section(".sbss"))) = 0;
/** Second shown by the clock. */
int clockSeconds __attribute__((section(".sbss"))) = 0;
/** Set once the clock has chimed. */
int clockChimed __attribute__((section(".sbss"))) = 0;

/**
 * Queues the water animation textures.
 * @behavior Queues the sixteen watertexnames on levels 2, 21 and 24. Does nothing elsewhere.
 */
void specialPreload(void) {
    int i;
    if (lvlevelnum == 2 || lvlevelnum == 21 || lvlevelnum == 24) {
        for (i = 0; i < 16; i++) {
            preloadAddTexName(watertexnames[i], 0);
        }
    }
}
/**
 * Resets the special bookkeeping for a level restart.
 * @behavior Frees all 50 temporary data slots and sets numspecials to 0.
 */
void specialRestart(void) {
    int i;
    for (i = 49; i >= 0; i--) {
        tmpSpecialDataUsed[i] = 0;
    }
    numspecials = 0;
}

/**
 * Allocates the level special data.
 * @behavior Allocates and zeroes a 3712 byte block in levelspecials, then calls specialRestart.
 * @hazard The memAlloc result is not checked for null.
 */
void specialReset(void) {
    levelspecials = memAlloc(3712, 1);
    memset(levelspecials, 0, 3712);
    specialRestart();
}
/**
 * Drops the level special data at level end.
 * @behavior Clears levelspecials unless the level is restarting. It does not free the block.
 */
void specialEnd(void) {
    if (!restart) {
        levelspecials = 0;
    }
}

SpecialProp *propNew(int id, float x, float y, float z, float angle);
void allocateOverridePointers(SpecialProp *p);
void nullOverridePointers(SpecialProp *p);
void obInstSetAnim(void *ob, int anim, float speed);
void obInstSetOverrideStates(void *ob, int, int, int, int);
int soundStartLoopRange(int sound, float *pos, float range);
void calculateClockTime(void);
int newrnd(void);
SpecialDamageFunc pubsignDamage, boatsignDamage, gongDamage, bannerDamage, lanternDamage, chandelierDamage;

/* US 1.10 swings banners harder and damps banners and chandeliers more than the later builds. */
#ifdef VERSION_US_1_1
#define BANNER_WIND_SCALE 0.2f
#define BANNER_DAMPING 0.85f
#define CHANDELIER_DAMPING 0.85f
#else
#define BANNER_WIND_SCALE 0.15f
#define BANNER_DAMPING 0.93f
#define CHANDELIER_DAMPING 0.93f
#endif

#ifdef VERSION_US_1_1
#define SPECIAL_LOCKED_STATE 0
#define SPECIAL_OPEN_STATE 3
#else
#define SPECIAL_LOCKED_STATE -1
#define SPECIAL_OPEN_STATE 2
#endif
#define SPECIAL_DAMAGE(p) ((p)->handlers[3].damage)

/**
 * Creates a special prop with its data record.
 * @behavior Flag 0x800 props take one of 50 temporary slots, others one of 25 level slots of
 *   148 bytes. Initializes the record, then sets flags, room, mode, sounds and damage hook by
 *   id. Id 276 falls into 277 and 294 into 295.
 * @param id Prop id that picks the behavior.
 * @param arg Stored in record word 1.
 * @param x World x position.
 * @param y World y position.
 * @param z World z position.
 * @param angle Initial angle.
 * @return The new prop, or 0 when no data slot is free; the prop is deleted in that case.
 * @hazard The propNew result is not checked for null.
 */
SpecialProp *specialPropNew(int id, int arg, float x, float y, float z, float angle) {
    SpecialProp *p = propNew(id, x, y, z, angle);
    int *data;
    int slot;
    int i;

    if (p->flags10 & 0x800) {
        for (i = 0; i < 50; i++) {
            if (tmpSpecialDataUsed[i] == 0) {
                slot = i;
                tmpSpecialDataUsed[i] = 1;
                p->door = (DoorData *)tmpSpecialData[slot];
                break;
            }
        }
        if (i == 50) {
            propDelete(p);
            return 0;
        }
    } else {
        if (numspecials >= 25) {
            propDelete(p);
            return 0;
        }
        p->door = (DoorData *)((unsigned char *)levelspecials + numspecials++ * 148);
        slot = -1;
    }
    data = (int *)p->door;
    data[0] = slot;
    data[1] = arg;
    ((float *)data)[2] = 0.0f;
    ((float *)data)[3] = 0.0f;
    ((float *)data)[4] = 0.0f;
    ((float *)data)[5] = 0.0f;
    ((float *)data)[6] = 0.0f;
    ((float *)data)[7] = 0.0f;
    ((float *)data)[9] = 0.0f;
    ((float *)data)[10] = 0.0f;
    ((float *)data)[11] = 1.0f;
    ((float *)data)[12] = 1.0f;
    ((float *)data)[13] = 1.0f;
    ((float *)data)[14] = 1.0f;
    ((float *)data)[15] = 0.0f;
    ((float *)data)[16] = 0.0f;
    ((float *)data)[17] = 0.0f;
    data[18] = 0;
    ((float *)data)[19] = 0.0f;
    ((float *)data)[20] = 0.0f;
    ((float *)data)[21] = 0.0f;
    ((float *)data)[22] = 0.0f;
    ((float *)data)[23] = 0.0f;
    ((float *)data)[24] = 0.0f;
    switch (p->id) {
    case 246:
        soundStartLoopRange(12, p->pos, 25.0f);
        p->flags10 |= 0x40000000;
        break;
    case 247:
    case 271:
        obInstSetAnim(p->ob, 1, 0.0f);
        calculateClockTime();
        clockChimed = 0;
        p->flags10 |= 0x40000000;
        break;
    case 250:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = (void (*)(void))gongDamage;
        p->flags10 |= 0x40000010;
        break;
    case 248:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = (void (*)(void))pubsignDamage;
        p->flags10 |= 0x40000010;
        break;
    case 249:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = (void (*)(void))boatsignDamage;
        p->flags10 |= 0x40000010;
        break;
    case 251:
    case 252:
        p->flags10 |= 0x40000000;
        p->mode = 1;
        break;
    case 253:
        p->mode = 2;
        p->flags10 |= 0x40000200;
        soundStartLoopRange(6, p->pos, 40.0f);
        break;
    case 289:
    case 290:
        p->flags10 |= 0x40000000;
        p->mode = 2;
        p->ob->flags = 2;
        break;
    case 273:
        p->flags10 |= 0x40000200;
        p->mode = 2;
        break;
    case 272:
    case 284:
    case 285:
    case 286:
    case 314:
    case 318:
        p->room = 211;
        p->flags10 |= 0x40000400;
        obInstSetOverrideStates(p->ob, SPECIAL_LOCKED_STATE, 0, -1, 0);
        break;
    case 319:
        p->flags10 |= 0x200;
        allocateOverridePointers(p);
        p->flags10 |= 0x40000400;
        p->room = 9;
        break;
    case 255:
        allocateOverridePointers(p);
        p->mode = 2;
        p->rollOffset = 25.0f;
        p->flags10 |= 0x40000200;
        break;
    case 254:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = (void (*)(void))bannerDamage;
        p->flags10 |= 0x40000010;
        break;
    case 256:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = (void (*)(void))lanternDamage;
        p->flags10 |= 0x40000010;
        break;
    case 270:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = (void (*)(void))chandelierDamage;
        p->flags10 |= 0x40000010;
        break;
    case 258:
        {
            int k;

            for (k = 0; k < 12; k++) {
                electricityOn[k] = 0;
                electricityTextureOffset[k] = 0.0f;
            }
        }
        allocateOverridePointers(p);
        p->flags10 |= 0x600;
        soundStartLoopRange(17, p->pos, 25.0f);
        p->flags10 |= 0x40000000;
        break;
    case 265:
        allocateOverridePointers(p);
        p->room = 16;
        p->mode = 2;
        p->flags10 |= 0x40000200;
        ((float *)data)[8] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
        p->flags10 |= 0x40000000;
        break;
    case 266:
        p->flags10 |= 0x40000000;
        p->room = 16;
        p->mode = 2;
        ((float *)data)[8] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
        p->flags10 |= 0x40000000;
        break;
    case 267:
        p->flags10 |= 0x40000000;
        p->room = 47;
        p->mode = 2;
        ((float *)data)[8] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
        p->flags10 |= 0x40000000;
        break;
    case 268:
        allocateOverridePointers(p);
        p->flags10 |= 0x40000600;
        break;
    case 276: {
        float position[3] = {5.434f, -13.597f, 21.62f};

        soundStartLoopRange(21, p->pos, 100.0f);
    }
    case 277:
        p->flags10 |= 0x600;
        allocateOverridePointers(p);
        p->flags10 |= 0x40000000;
        p->room = 28;
        break;
    case 274:
        p->mode = 2;
        p->flags10 |= 0x400;
        hologramAlpha = 0.0f;
        allocateOverridePointers(p);
        p->flags10 |= 0x40000000;
        break;
    case 275:
        p->flags10 |= 0x400;
        p->mode = 2;
        obInstSetAnim(p->ob, 1, 0.0f);
        allocateOverridePointers(p);
        p->flags10 |= 0x40000000;
        break;
    case 257:
        p->flags10 |= 0x40000220;
        break;
    case 278:
        p->flags10 |= 0x20;
        ((float *)data)[11] = 5.5f;
        data[18] = curgameparms[18] != 7;
        ((float *)data)[15] = -14.939f;
        ((float *)data)[16] = 26.003f;
        ((float *)data)[17] = 2.175f;
        p->flags10 |= 0x40000000;
        break;
    case 294:
        obInstSetAnim(p->ob, 1, 0.0f);
        p->ob->overridePtrs = ((SpecialData *)data)->overrides;
        ((float *)data)[11] = 0.0f;
        nullOverridePointers(p);
        obInstSetOverrideStates(p->ob, SPECIAL_OPEN_STATE, 0, -1, 0);
    case 295:
        p->flags10 |= 0x400;
        break;
    case 296:
    case 297:
    case 298:
    case 299:
    case 300:
    case 301:
    case 302:
    case 303:
    case 304:
    case 305:
    case 306:
    case 307:
        p->flags10 |= 0x400;
        obInstSetAnim(p->ob, 1, 0.0f);
        ((float *)data)[11] = 0.0f;
        obInstSetOverrideStates(p->ob, SPECIAL_OPEN_STATE, 0, -1, 0);
        p->mode = 2;
        break;
    case 308:
        p->flags10 |= 0x400;
        obInstSetAnim(p->ob, 1, 0.0f);
        ((float *)data)[11] = 0.0f;
        obInstSetOverrideStates(p->ob, SPECIAL_OPEN_STATE, 0, -1, 0);
        break;
    case 283:
        p->flags10 = (p->flags10 & ~0x21) | 0x40000400;
        allocateOverridePointers(p);
        break;
    }
    return p;
}
/** Wave period of each water kind. */
const WaterParameters waterPeriodTable = {{3.0f, 2.5f, 2.5f}};
/** Wave speed of each water kind. */
const WaterParameters waterSpeedTable = {{0.04f, 0.04f, 0.1f}};
/** Wave height of each water kind. */
const WaterParameters waterAmplitudeTable = {{0.9f, 0.2f, 0.05f}};
/** Damped height of each water kind. */
const WaterParameters waterReductionTable = {{2.0f, 0.0f, 0.0f}};
/** Low x bound of each water kind. */
const WaterParameters waterMinXTable = {{-315.864f, 0.0f, 0.0f}};
/** High x bound of each water kind. */
const WaterParameters waterMaxXTable = {{-3.864f, 0.0f, 0.0f}};
/** Low z bound of each water kind. */
const WaterParameters waterMinZTable = {{-206.4f, 0.0f, 0.0f}};
/** High z bound of each water kind. */
const WaterParameters waterMaxZTable = {{243.6f, 0.0f, 0.0f}};
/** Swing axis along z. */
const SwingVector swingAxisX = {0.0f, 0.0f, 1.0f};
/** Swing axis along x. */
const SwingVector swingAxisY = {1.0f, 0.0f, 0.0f};
/** Rotation angles applied to a damaged banner. */
const SwingVector bannerDamageAngle = {0.0f, 90.0f, 0.0f};
/** Swing axis along negative x. */
const SwingVector swingAxisZ = {-1.0f, 0.0f, 0.0f};
/**
 * Deletes a special prop.
 * @behavior Frees the temporary data slot when record word 0 is not -1, then calls propDelete.
 * @param p Prop to delete; a null pointer is ignored.
 */
void specialPropDelete(SpecialProp *p) {
    if (p == 0) {
        return;
    }
    if (p->door != 0 && ((int *)p->door)[0] != -1) {
        tmpSpecialDataUsed[((int *)p->door)[0]] = 0;
    }
    propDelete(p);
}

float sqrtf(float value);

/**
 * Prepares the wave parameters and reduction table of a water prop.
 * @behavior Loads the wave globals for kind p->id - 315, then fills waterMemory[index] with one
 *   damping weight per point. The table is allocated unless the level is restarting.
 * @param index 0 for the main vertex list, 1 for the alternate one.
 * @param p Water prop, id 315 to 317.
 * @hazard The kind is not range checked and the memAlloc result is not checked for null.
 */
void vtxlistWaterxyzPre(int index, SpecialProp *p) {
    PropObModel *model = p->ob->model;
    ObPart *part = (ObPart *)model - model->numparts;
    ObVifChunk *src;
    ObVifChunk *group;
    int kind = p->id - 315;
    int count = 0;
    WaterParameters periodX = waterPeriodTable;
    WaterParameters periodZ = waterPeriodTable;
    WaterParameters speedX = waterSpeedTable;
    WaterParameters speedZ = waterSpeedTable;
    WaterParameters amplitude = waterAmplitudeTable;
    WaterParameters reduction = waterReductionTable;
    WaterParameters minX = waterMinXTable;
    WaterParameters maxX = waterMaxXTable;
    WaterParameters minZ = waterMinZTable;
    WaterParameters maxZ = waterMaxZTable;
    float width = maxX.values[kind] - minX.values[kind];
    float depth = maxZ.values[kind] - minZ.values[kind];
    float (*vertex)[3];
    int i;

    waterperiodx = periodX.values[kind];
    waterperiodz = periodZ.values[kind];
    waterspeedx = speedX.values[kind];
    waterspeedz = speedZ.values[kind];
    wateramplitude = amplitude.values[kind];
    waterreduction = reduction.values[kind];
    if (index == 1 && (src = part->chunks[1]) != 0) {
        group = src;
        if (group->format >= 0) {
            while (group[1].format >= 0) {
                group++;
            }
        }
        vertex = part->geometry[1].xyz;
        count = group->start + group->vertices;
    } else if (index == 0 && (src = part->chunks[0]) != 0) {
        group = src;
        if (group->format >= 0) {
            while (group[1].format >= 0) {
                group++;
            }
        }
        vertex = part->geometry[0].xyz;
        count = group->start + group->vertices;
    }
    if (count && !restart) {
        waterMemory[index] = memAlloc((count * sizeof(float) + 15) & ~15U, 1);
    }
    for (i = 0; i < count; i++, vertex++) {
        float x = (*vertex)[0];
        float z = (*vertex)[2];
        switch (kind) {
        case 0: {
            float t = (z - minZ.values[0]) / depth;
            float near = 1.0f, far;
            if (t < 0.5f) near = (z - minZ.values[0]) / (depth * 0.5f);
            far = 1.0f;
            if (t > 0.5f) far = (maxZ.values[0] - z) / (depth * 0.5f);
            waterMemory[index][i] = near * far * ((x - minX.values[0]) / width);
            break;
        }
        case 1:
            waterMemory[index][i] = 1.0f - sqrtf(x * x + z * z) / 80.0f;
            break;
        case 2:
            waterMemory[index][i] = 1.0f;
            break;
        }
    }
}
/**
 * Writes the animated water surface positions.
 * @behavior Adds two sine waves along x and z to each rest height, weighted by the reduction
 *   table. Copies x and z.
 * @param source Rest positions.
 * @param destination Output positions.
 * @param count Number of points.
 * @param mode Index of the reduction table.
 * @param p Ignored.
 * @hazard waterMemory[mode] MUST hold at least count entries.
 */
void vtxlistWaterxyz(const float source[][3], float destination[][3], int count, int mode, SpecialProp *p) {
    int i;

    for (i = 0; i < count; i++) {
        float frame = (float)gameframe;
        float x = (*source)[0];
        float z = (*source)[2];
        float a, b, reduce, wave, y;

        (*destination)[0] = x;
        a = x * waterperiodx + frame * waterspeedx;
        b = z * waterperiodz + frame * waterspeedz;
        wave = g_SinTable[(int)(a * 325.94931f + 0.5f) & 2047] + g_SinTable[(int)(b * 325.94931f + 0.5f) & 2047];
        y = (*source)[1];
        reduce = waterMemory[mode][i];
        (*destination)[2] = z;
        (*destination)[1] = y + wave * wateramplitude * reduce - waterreduction * reduce;
        source++;
        destination++;
    }
}

/**
 * Scrolls the water texture coordinates.
 * @behavior Writes the scrolled coordinates with a sine wobble, then advances waterOffsets and
 *   waterOffsett and wraps them once past -1.
 * @param source Rest coordinates.
 * @param destination Output coordinates.
 * @param count Number of coordinates.
 */
void vtxlistWaterst(const float source[][4], float destination[][4], int count) {
    float phase = (float)gameframe * 0.022f * 325.94931f;
    float s = waterOffsets + g_SinTable[(int)(phase + 0.5f) & 2047] * 0.06f;
    float nextS;
    float nextT;

    if (count > 0) {
        float weight = 1.0f;
        do {
            (*destination)[0] = (*source)[0] + s;
            (*destination)[1] = (*source)[1] + waterOffsett;
            (*destination)[2] = weight;
            (*destination)[3] = weight;
            source++;
            destination++;
        } while (--count != 0);
    }
    nextS = waterOffsets - updateframesf * 0.001f;
    nextT = waterOffsett - updateframesf * 0.0016f;
    waterOffsets = nextS;
    waterOffsett = nextT;
    if (nextS <= -1.0f) {
        waterOffsets = nextS + 1.0f;
    }
    if (nextT <= -1.0f) {
        waterOffsett = nextT + 1.0f;
    }
}

SpecialProp *propNew(int id, float x, float y, float z, float angle);
void allocateOverridePointers(SpecialProp *p);
Preload *preloadGetTexName(const char *name);
void vtxlistWaterxyzPre(int index, SpecialProp *p);

/**
 * Creates a water prop.
 * @behavior Picks the room by id, resets the scroll, loads the sixteen animation textures and
 *   builds both reduction tables.
 * @param id Water prop id, 315 to 317.
 * @param x World x position.
 * @param y World y position.
 * @param z World z position.
 * @param angle Initial angle.
 * @return The new prop.
 * @hazard The propNew and preloadGetTexName results are not checked for null.
 */
SpecialProp *waterPropNew(int id, float x, float y, float z, float angle) {
    SpecialProp *p = propNew(id, x, y, z, angle);
    char **name;
    WaterTextureInfo *info;
    int remaining;

    p->flags10 |= 0x40000000;
    switch (id) {
    case 315:
        p->room = 209;
        break;
    case 316:
        p->room = 209;
        break;
    case 317:
        p->room = 210;
        break;
    }
    allocateOverridePointers(p);
    waterOffsets = 0.0f;
    waterOffsett = 0.0f;
    name = watertexnames;
    info = watertexinfo;
    for (remaining = 0; remaining < 16; remaining++) {
        info[remaining].texture = preloadGetTexName(name[remaining])->loaded;
        info[remaining].flags = 0;
        info[remaining].width = 0;
        info[remaining].height = 0;
    }
    vtxlistWaterxyzPre(0, p);
    vtxlistWaterxyzPre(1, p);
    return p;
}

void allocateOverrideChunk(SpecialProp *p, int part, int stream, int buffer);
float (*getOverrideChunk(SpecialProp *p, int part, int stream, int buffer, int *count))[4];
void vtxlistWaterxyz(const float source[][3], float destination[][3], int count, int mode, SpecialProp *p);

/**
 * Animates a water prop.
 * @behavior Rewrites the positions and coordinates of every part and switches the surface
 *   texture every five frames through sixteen textures.
 * @param p Water prop.
 */
void waterPropTick(SpecialProp *p) {
    PropObModel *model = p->ob->model;
    const ObPart *part = (const ObPart *)model - model->numparts;
    int *activeTexture;
    int animationFrame;
    int i;
    int count;
    register int framesPerTexture = 5;
    int frameIndex;
    int texture;

    for (i = 0; i < p->ob->model->numparts; i++) {
        allocateOverrideChunk(p, i, 1, 1);
        allocateOverrideChunk(p, i, 1, 2);
    }
    for (i = 0; i < p->ob->model->numparts; i++, part++) {
        float (*vertices)[3] = (float (*)[3])getOverrideChunk(p, i, 1, 1, &count);
        float (*coordinates)[4];

        if (vertices != 0) {
            vtxlistWaterxyz((const float (*)[3])part->geometry[1].xyz, vertices, count, 1, p);
        }
        coordinates = getOverrideChunk(p, i, 1, 2, &count);
        if (coordinates != 0) {
            vtxlistWaterst((const float (*)[4])part->geometry[1].st, coordinates, count);
        }
    }
    activeTexture = p->ob->model->texture;
    animationFrame = gameframe / framesPerTexture;
    frameIndex = animationFrame % 16;
    texture = watertexinfo[frameIndex].texture;
    *activeTexture = texture;
}
/**
 * Waves the streamer vertices.
 * @behavior Offsets each vertex of part 0 by three sine terms scaled by its x, phased by record
 *   word 1.
 * @param p Streamer prop.
 */
void streamersPropTick(SpecialProp *p) {
    int *data = (int *)p->door;
    PropObModel *model = p->ob->model;
    const ObPart *part = (const ObPart *)model - model->numparts;
    float (*chunk)[3];
    int count;

    allocateOverrideChunk(p, 0, 1, 1);
    chunk = (float (*)[3])getOverrideChunk(p, 0, 1, 1, &count);
    if (chunk != 0) {
        float (*destination)[3] = chunk;
        float time = (float)gameframe + (float)(data[1] << 5);
        float time2 = time + time;
        const float (*source)[3] = (const float (*)[3])part->geometry[1].xyz;
        int i;

        for (i = 0; i < count; i++) {
            float x = (*source)[0];
            float a = x * 3.5f + time2 * 0.15f;
            float b = x * 3.5f + time2 * 0.1f;
            float c = x * 3.5f + time2 * 0.12f;

            (*destination)[0] = x + g_SinTable[(int)(a * 325.94931f + 0.5f) & 2047] * 0.15f * x;
            (*destination)[1] = (*source)[1] + g_SinTable[(int)(b * 325.94931f + 0.5f) & 2047] * 0.08f * x;
            (*destination)[2] = (*source)[2] + (g_SinTable[(int)(c * 325.94931f + 0.5f) & 2047] - 0.5f) * 0.1f * x;
            source++;
            destination++;
        }
    }
}

/**
 * Ripples the reflection surface.
 * @behavior Offsets x and z of each vertex of part 0 by sine terms of its height and the frame
 *   counter. Copies y.
 * @param p Reflection prop.
 */
void reflectionsPropTick(SpecialProp *p) {
    PropObModel *model = p->ob->model;
    const ObPart *part = (const ObPart *)model - model->numparts;
    void *override;
    int count;

    allocateOverrideChunk(p, 0, 1, 1);
    override = getOverrideChunk(p, 0, 1, 1, &count);
    if (override != 0) {
        float (*destination)[3] = override;
        const float (*source)[3] = (const float (*)[3])part->geometry[1].xyz;
        int i;

        for (i = 0; i < count; i++) {
            float x = (*source)[0];
            float time = (float)gameframe * 0.1f;
            float phase = (*source)[1] * 8.0f;

            (*destination)[0] = x + g_SinTable[(int)((phase + time * 0.7f) * 325.94931f + 0.5f) & 2047] * 0.15f;
            (*destination)[1] = (*source)[1];
            (*destination)[2] = (*source)[2]
                    + g_SinTable[(int)(((*source)[1] * 8.0f + time * 0.2f) * 325.94931f + 0.5f) & 2047] * 0.08f;
            source++;
            destination++;
        }
    }
}
/**
 * Turns the scanner.
 * @behavior Sets mode 2 and turns x by 0.5 degrees per frame, wrapping at 360.
 * @param p Scanner prop.
 */
void scannerPropTick(SpecialProp *p) {
    p->mode = 2;
    p->pitch += updateframesf * 0.5f;
    if (p->pitch >= 360.0f) {
        p->pitch -= 360.0f;
    }
}

/**
 * Spins the fan.
 * @behavior Turns the y angle by 5 degrees per frame and wraps it once.
 * @param p Fan prop.
 */
void fanPropTick(SpecialProp *p) {
    p->yaw += updateframesf * 5.0f;
    if (p->yaw >= 360.0f) {
        p->yaw -= 360.0f;
    }
}

/**
 * Spins the fan shadow.
 * @behavior Turns the y angle by 5 degrees per frame and wraps it once.
 * @param p Fan shadow prop.
 */
void fanshadowPropTick(SpecialProp *p) {
    p->yaw += updateframesf * 5.0f;
    if (p->yaw >= 360.0f) {
        p->yaw -= 360.0f;
    }
}

/**
 * Spins the sci-fi fan.
 * @behavior Turns the x angle by -2.5 degrees per frame and wraps it once.
 * @param p Sci-fi fan prop.
 */
void fanscifiPropTick(SpecialProp *p) {
    p->pitch -= updateframesf * 2.5f;
    if (p->pitch < 0.0f) {
        p->pitch += 360.0f;
    }
}

/**
 * Spins the Chinese level fan.
 * @behavior Turns the y angle by -7 degrees per frame and wraps it once.
 * @param p Chinese level fan prop.
 */
void fanChinesePropTick(SpecialProp *p) {
    p->yaw -= updateframesf * 7.0f;
    if (p->yaw <= 0.0f) {
        p->yaw += 360.0f;
    }
}

/**
 * Spins the first mall fan.
 * @behavior Turns the z angle by -4 degrees per frame and wraps it once.
 * @param p First mall fan prop.
 */
void mallfan1PropTick(SpecialProp *p) {
    p->rollOffset -= updateframesf * 4.0f;
    if (p->rollOffset <= 0.0f) {
        p->rollOffset += 360.0f;
    }
}

/**
 * Spins the second mall fan.
 * @behavior Turns the z angle by -10 degrees per frame and wraps it once.
 * @param p Second mall fan prop.
 */
void mallfan2PropTick(SpecialProp *p) {
    p->rollOffset -= updateframesf * 10.0f;
    if (p->rollOffset <= 0.0f) {
        p->rollOffset += 360.0f;
    }
}

void getHoursMinutesSeconds(int *hours, int *minutes, int *seconds);
void matrixRotZ(float (*mtx)[4], float radians);
int soundStartRange(int sound, float *pos, int range, float dist);

/**
 * Reads the clock into the hand globals.
 * @behavior Stores hours, minutes and seconds and their hand angles in radians.
 */
void calculateClockTime(void) {
    int hours, minutes, seconds;
    float hoursDegrees, minutesDegrees, secondsDegrees;

    getHoursMinutesSeconds(&hours, &minutes, &seconds);
    hoursDegrees = (float)hours / 12.0f * 360.0f;
    minutesDegrees = (float)minutes / 60.0f * 360.0f;
    secondsDegrees = (float)seconds / 60.0f * 360.0f;
    clockHours = hours;
    clockMinutes = minutes;
    clockSeconds = seconds;
    clockRadHours = hoursDegrees * 3.1415927f / 180.0f;
    clockRadSeconds = secondsDegrees * 3.1415927f / 180.0f;
    clockRadMinutes = minutesDegrees * 3.1415927f / 180.0f;
}

/**
 * Turns the clock hands.
 * @behavior Refreshes the time, rotates the three hand matrices around x and plays the chime
 *   once at the top of each hour.
 * @param p Clock prop.
 */
void clockPropTick(SpecialProp *p) {
    if (updateframesi != 0) {
        calculateClockTime();
    }
    sceVu0UnitMatrix(p->ob->mtx[0]);
    matrixRotX(p->ob->mtx[1], clockRadHours);
    matrixRotX(p->ob->mtx[2], clockRadMinutes);
    matrixRotX(p->ob->mtx[3], clockRadSeconds);
    if (updateframesi != 0) {
        if (clockMinutes == 0 && clockSeconds == 0) {
            if (clockChimed == 0) {
                clockChimed = 1;
                soundStart(28, p->pos);
            }
        } else {
            clockChimed = 0;
        }
    }
}

/**
 * Turns the mall clock hands.
 * @behavior Refreshes the time, rotates the three hand matrices around z and plays a tick on
 *   each new second.
 * @param p Mall clock prop.
 */
static void mallclockPropTick(SpecialProp *p) {
    if (updateframesi != 0) {
        calculateClockTime();
    }
    sceVu0UnitMatrix(p->ob->mtx[0]);
    matrixRotZ(p->ob->mtx[1], clockRadHours);
    matrixRotZ(p->ob->mtx[2], clockRadMinutes);
    matrixRotZ(p->ob->mtx[3], clockRadSeconds);
    if (updateframesi != 0 && clockChimed != clockSeconds) {
        clockChimed = clockSeconds;
        soundStartRange(30, p->pos, 0, 8.0f);
    }
}

float sqrtf(float value);
float acosf(float value);
void matrixRotZXY(float (*matrix)[4], float x, float y, float z);
void matrixVecRot(float (*matrix)[4], float *vector);

/**
 * Converts a hit direction into a swing push factor.
 * @behavior Rotates the normalized direction by the angles and grades its angle to the axis.
 * @param direction Hit direction; MUST NOT be zero.
 * @param axis Swing axis to compare against.
 * @param angle Rotation in degrees.
 * @return A factor from -1 to 1.
 */
float getSwingDirectionMultiplier(const float *direction, SwingVector *axis, SwingVector *angle) {
    float matrix[4][4];
    float localDirection[3];
    float multiplier = 0.0f;
    float length = sqrtf(direction[0] * direction[0] + direction[1] * direction[1]
            + direction[2] * direction[2]);
    float angleToAxis;
    float xAngle;
    float yAngle;
    float zAngle;
    float normalizedY;

    localDirection[0] = direction[0] / length;
    normalizedY = direction[1] / length;
    localDirection[2] = direction[2] / length;
    xAngle = angle->x * 3.14159265f;
    yAngle = angle->y * 3.14159265f;
    zAngle = angle->z * 3.14159265f;
    xAngle /= 180.0f;
    yAngle /= 180.0f;
    zAngle /= 180.0f;
    localDirection[1] = normalizedY;
    matrixRotZXY(matrix, xAngle, yAngle, zAngle);
    matrixVecRot(matrix, localDirection);
    angleToAxis = acosf(axis->x * localDirection[0] + axis->y * localDirection[1]
            + axis->z * localDirection[2]) * 180.0f / 3.14159265f;
    if (angleToAxis < 0.0f) {
        angleToAxis += 360.0f;
    }
    if (angleToAxis < 90.0f) {
        multiplier = -((90.0f - angleToAxis) / 90.0f);
    }
    if (angleToAxis >= 90.0f && angleToAxis < 180.0f) {
        multiplier = (angleToAxis - 90.0f) / 90.0f;
    }
    if (angleToAxis >= 180.0f && angleToAxis < 270.0f) {
        multiplier = (90.0f - (angleToAxis - 180.0f)) / 90.0f;
    }
    if (angleToAxis >= 270.0f) {
        multiplier = -((angleToAxis - 270.0f) / 90.0f);
    }
    return multiplier;
}

/**
 * Handles a hit on the pub sign.
 * @behavior Adds damage times 24 times the direction factor to the swing speed and plays sound
 *   34.
 * @param p Prop that was hit.
 * @param damage Damage dealt.
 * @param source Ignored.
 * @param pos Ignored.
 * @param hitPart Ignored.
 * @param hitType Ignored.
 * @param direction Hit direction.
 */
void pubsignDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->door;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 24.0f;
    soundStart(34, p->pos);
}

/**
 * Handles a hit on the boat sign.
 * @behavior Adds damage times 18 times the direction factor to the swing speed.
 * @param p Prop that was hit.
 * @param damage Damage dealt.
 * @param source Ignored.
 * @param pos Ignored.
 * @param hitPart Ignored.
 * @param hitType Ignored.
 * @param direction Hit direction.
 */
void boatsignDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->door;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 18.0f;
}

/**
 * Handles a hit on the gong.
 * @behavior Adds damage times 9 times the direction factor to the swing speed and plays sound
 *   14.
 * @param p Prop that was hit.
 * @param damage Damage dealt.
 * @param source Ignored.
 * @param pos Ignored.
 * @param hitPart Ignored.
 * @param hitType Ignored.
 * @param direction Hit direction.
 */
void gongDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->door;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 9.0f;
    soundStart(14, p->pos);
}

/**
 * Handles a hit on the banner.
 * @behavior Adds damage times 18 times the direction factor to the swing speed, negated when
 *   p->yaw is at least 180.
 * @param p Prop that was hit.
 * @param damage Damage dealt.
 * @param source Ignored.
 * @param pos Ignored.
 * @param hitPart Ignored.
 * @param hitType Ignored.
 * @param direction Hit direction.
 */
void bannerDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    float *data = (float *)p->door;
    SwingVector axis = swingAxisY;
    SwingVector angle = bannerDamageAngle;
    float directionMultiplier = getSwingDirectionMultiplier(direction, &axis, &angle);
    /* Preserve the float assignment under ee-gcc. */
    float current = data[5];
    float impulse;

    if (p->yaw >= 180.0f) {
        impulse = current + (-directionMultiplier * damage * 18.0f);
        data[5] = impulse;
        return;
    }
    impulse = current + (directionMultiplier * damage * 18.0f);
    data[5] = impulse;
}

/**
 * Handles a hit on the lantern.
 * @behavior Adds damage times 18 times the direction factor to the swing speed of both axes.
 * @param p Prop that was hit.
 * @param damage Damage dealt.
 * @param source Ignored.
 * @param pos Ignored.
 * @param hitPart Ignored.
 * @param hitType Ignored.
 * @param direction Hit direction.
 */
void lanternDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axisX = swingAxisX;
    SwingVector axisZ = swingAxisZ;
    SwingVector angle;
    float *data;
    float scale;

    memset(&angle, 0, sizeof(angle));
    scale = 18.0f;
    data = (float *)p->door;
    data[5] += getSwingDirectionMultiplier(direction, &axisX, &angle) * damage * scale;
    data[7] += getSwingDirectionMultiplier(direction, &axisZ, &angle) * damage * scale;
}

/**
 * Handles a hit on the chandelier.
 * @behavior Adds damage times a scale times the direction factor to both axes. The scale is 24
 *   on US 1.10 and 10 elsewhere.
 * @param p Prop that was hit.
 * @param damage Damage dealt.
 * @param source Ignored.
 * @param pos Ignored.
 * @param hitPart Ignored.
 * @param hitType Ignored.
 * @param direction Hit direction.
 */
void chandelierDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axisX = swingAxisX;
    SwingVector axisZ = swingAxisZ;
    SwingVector angle;
    float *data;
    float scale;

    memset(&angle, 0, sizeof(angle));
#ifdef VERSION_US_1_1
    scale = 24.0f;
#else
    scale = 10.0f;
#endif
    data = (float *)p->door;
    data[5] += getSwingDirectionMultiplier(direction, &axisX, &angle) * damage * scale;
    data[7] += getSwingDirectionMultiplier(direction, &axisZ, &angle) * damage * scale;
}

float weatherCalcWindStrengthInDir(float *pos, int room, float *direction);

/**
 * Swings the pub sign.
 * @behavior Adds wind except on US 1.10, steps the swing once per frame and rotates the sign.
 * @param p Pub sign prop.
 */
void pubsignPropTick(SpecialProp *p) {
#ifndef VERSION_US_1_1
    float *data = (float *)p->door;
    SwingVector direction = swingAxisY;
#endif
    int frame;

    sceVu0UnitMatrix(p->ob->mtx[0]);
#ifndef VERSION_US_1_1
    data[5] += weatherCalcWindStrengthInDir(p->pos, p->room, &direction.x) * 0.25f * updateframesf;
#endif
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.0f, 0.9f, 0.0f);
    }
    matrixRotX(p->ob->mtx[1], ((float *)p->door)[2] * 3.1415927f / 180.0f);
}

/**
 * Swings the boat sign.
 * @behavior Steps the swing once per frame and rotates the sign around x.
 * @param p Boat sign prop.
 */
void boatsignPropTick(SpecialProp *p) {
    int frame;
    float *data;

    sceVu0UnitMatrix(p->ob->mtx[0]);
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.0f, 0.85f, 90.0f);
    }
    data = (float *)p->door;
    matrixRotX(p->ob->mtx[1], data[2] * 3.1415927f / 180.0f);
}

/**
 * Swings the gong.
 * @behavior Steps the swing once per frame and rotates the gong around x.
 * @param p Gong prop.
 */
void gongPropTick(SpecialProp *p) {
    int frame;
    float *data;

    sceVu0UnitMatrix(p->ob->mtx[0]);
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.5f, 0.8f, 20.0f);
    }
    data = (float *)p->door;
    matrixRotX(p->ob->mtx[1], data[2] * 3.1415927f / 180.0f);
}

/**
 * Swings the banner under wind.
 * @behavior Adds wind, reversed when p->yaw is at least 180, steps the swing and rotates the
 *   banner. US 1.10 uses a stiffer, windier swing.
 * @param p Banner prop.
 */
void bannerPropTick(SpecialProp *p) {
    float *data = (float *)p->door;
#ifdef VERSION_US_1_1
    SwingVector axis = swingAxisX;
    float stiffness = 3.0f;
#else
    SwingVector axis = swingAxisY;
    float stiffness = 2.0f;
#endif
    float wind = weatherCalcWindStrengthInDir(p->pos, p->room, &axis.x);
    float current = data[5];
    float impulse;
    int frame;

    if (p->yaw >= 180.0f) {
        impulse = -wind * BANNER_WIND_SCALE * updateframesf;
    } else {
        impulse = wind * BANNER_WIND_SCALE * updateframesf;
    }
    data[5] = current + impulse;
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, stiffness, BANNER_DAMPING, 70.0f);
    }
    matrixRotX(p->ob->mtx[0], ((float *)p->door)[2] * 3.1415927f / 180.0f);
}

void weatherGetWindAtPosition(float *position, int room, float wind[3]);
void matrixRotZXY(float (*matrix)[4], float x, float y, float z);

/**
 * Swings the lantern under wind.
 * @behavior Adds wind, steps both swing axes and rebuilds the matrix.
 * @param p Lantern prop.
 */
void lanternPropTick(SpecialProp *p) {
    float wind[3];
    float *data = (float *)p->door;
    int frame;
    float windScale;
    const float *angles;

    weatherGetWindAtPosition(p->pos, p->room, wind);
#ifdef VERSION_US_1_1
    windScale = 0.2f;
#else
    windScale = 0.25f;
#endif
    data[5] += wind[0] * windScale * updateframesf;
    data[6] += wind[1] * windScale * updateframesf;
    data[7] += wind[2] * windScale * updateframesf;
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.0f, 0.9f, 80.0f);
        swingProp(p, 2, 3.0f, 0.9f, 80.0f);
    }
    angles = (const float *)p->door;
    matrixRotZXY(p->ob->mtx[0], angles[2] * 3.1415927f / 180.0f, 0.0f,
            angles[4] * 3.1415927f / 180.0f);
}

/**
 * Swings the chandelier under wind.
 * @behavior Adds wind, steps both swing axes and rebuilds the matrix.
 * @param p Chandelier prop.
 */
void chandelierPropTick(SpecialProp *p) {
    float wind[3];
    float *data = (float *)p->door;
    float windScale;
    float frameDelta;
    int frame;
    const float *angles;

    weatherGetWindAtPosition(p->pos, p->room, wind);
    windScale = 0.2f;
    frameDelta = updateframesf;
    data[5] += wind[0] * windScale * frameDelta;
    data[6] += wind[1] * windScale * frameDelta;
    data[7] += wind[2] * windScale * frameDelta;
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 2.7f, CHANDELIER_DAMPING, 80.0f);
        swingProp(p, 2, 2.7f, CHANDELIER_DAMPING, 80.0f);
    }
    angles = (const float *)p->door;
    matrixRotZXY(p->ob->mtx[0], angles[2] * 3.1415927f / 180.0f, 0.0f,
            angles[4] * 3.1415927f / 180.0f);
}

/**
 * Advances one pendulum step on one axis.
 * @behavior Clamps the speed to 90, applies damping and a restoring force by quadrant, wraps
 *   the angle and enforces the limit.
 * @param p Prop with swing data.
 * @param part Axis index in the swing data.
 * @param stiffness Restoring force scale.
 * @param damping Speed scale per step.
 * @param limit Largest swing angle in degrees; 0 means no limit.
 */
void swingProp(SpecialProp *p, int part, float stiffness, float damping, float limit) {
    SpecialData *data = (SpecialData *)p->door;
    float old;
    float force;
    float angle;

    if (data->velocity[part] > 90.0f) {
        data->velocity[part] = 90.0f;
    }
    if (data->velocity[part] < -90.0f) {
        data->velocity[part] = -90.0f;
    }
    old = data->angle[part];
    angle = old + data->velocity[part] * damping;
    data->angle[part] = angle;
    if (angle < 90.0f) {
        force = (90.0f - angle) - 90.0f;
    } else if (angle >= 90.0f && angle < 180.0f) {
        force = (angle - 90.0f) * 0.9 - 90.0;
    } else if (data->angle[part] >= 180.0f && data->angle[part] < 270.0f) {
        force = (data->angle[part] - 180.0f) * 0.9 + 9.0;
    } else {
        force = 360.0f - data->angle[part];
    }
    data->angle[part] += force / 90.0f * stiffness;
    if (data->angle[part] >= 360.0f) {
        data->angle[part] -= 360.0f;
        old -= 360.0f;
    }
    if (data->angle[part] < 0.0f) {
        data->angle[part] += 360.0f;
        old += 360.0f;
    }
    if (limit != 0.0f && data->angle[part] > limit && data->angle[part] < 180.0) {
        data->angle[part] = limit;
    }
    if (limit != 0.0f) {
        limit = 360.0f - limit;
        if (data->angle[part] < limit && data->angle[part] >= 180.0) {
            data->angle[part] = limit;
        }
    }
    data->velocity[part] = data->angle[part] - old;
}
/**
 * Spins the pole.
 * @behavior Turns the y angle by 1.5 degrees per frame and wraps it once.
 * @param p Pole prop.
 */
void polePropTick(SpecialProp *p) {
    p->yaw += updateframesf * 1.5f;
    if (p->yaw >= 360.0f) {
        p->yaw -= 360.0f;
    }
}

int newrnd(void);

/**
 * Animates the electric arcs.
 * @behavior Jitters and scrolls the active arcs, ends them at random and starts new ones so
 *   that four are on, each with a zap sound.
 * @param p Electricity prop.
 * @bug Part 0 tests electricityOn[-1], one entry before the array.
 */
void electricityPropTick(SpecialProp *p) {
    int count;
    int numOn = 0;
    PropObModel *model = p->ob->model;
    const ObPart *parts = (const ObPart *)model - model->numparts;
    int i;
    int j;

    for (i = 0; i < p->ob->model->numparts; i++) {
        const ObPart *part = &parts[i];
        float (*pos)[4];
        float (*st)[4];

        if (electricityOn[i - 1] == 0) {
            continue;
        }
        allocateOverrideChunk(p, i, 1, 3);
        pos = getOverrideChunk(p, i, 1, 1, &count);
        st = getOverrideChunk(p, i, 1, 2, &count);
        if (pos != 0) {
            if (st != 0) {
                float *dst = (float *)pos;
                float *dstST = (float *)st;
                float time = (float)gameframe * 12.0f * 0.05f;
                const float *src = (const float *)part->geometry[1].xyz;
                const float *srcST = (const float *)(const float (*)[4])part->geometry[1].st;

                if (updateframesi) {
                    electricityTextureOffset[i - 1] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
                }
                for (j = 0; j < count; j++) {
                    int a = (int)((src[2] * 8.0f + time) * 325.94931f + 0.5f);
                    int b = (int)((src[0] * 8.0f + time) * 325.94931f + 0.5f);
                    float sinA = g_SinTable[b & 2047] * 0.1f;
                    float sinB = g_SinTable[(a + 512) & 2047] * 0.1f;

                    dst[0] = src[0];
                    dst[1] = src[1] + sinA + sinB;
                    dst[2] = src[2];
                    src += 3;
                    dst += 3;
                    dstST[0] = srcST[0] + electricityTextureOffset[i - 1];
                    dstST[1] = srcST[1];
                    dstST[2] = 1.0f;
                    dstST[3] = 1.0f;
                    srcST += 4;
                    dstST += 4;
                }
            }
        }
    }
    p->ob->flags = 0;
    for (j = 0; j < 12; j++) {
        if (electricityOn[j] == 1) {
            float *t = &electricityTime[j];
            p->ob->flags |= 1 << (j + 1);
#ifdef VERSION_EU
            *t += updateframesf / 50.0f;
#else
            *t += updateframesf / 60.0f;
#endif
            numOn++;
            if (updateframesi && (float)(unsigned int)newrnd() * 2.3283064e-10f / updateframesf * 0.6f + 0.6f <= *t) {
                electricityOn[j] = 0;
            }
        }
    }
    for (j = 0; j < 4 - numOn; j++) {
        unsigned int r;

        do {
            r = (unsigned int)newrnd() % 12;
        } while (electricityOn[r] == 1);
        electricityOn[r] = 1;
        electricityTime[r] = 0.0f;
        switch ((unsigned int)newrnd() % 3) {
        case 0:
            soundStartRange(18, p->pos, 0, 25.0f);
            break;
        case 1:
            soundStartRange(19, p->pos, 0, 25.0f);
            break;
        case 2:
            soundStartRange(20, p->pos, 0, 25.0f);
            break;
        }
    }
}


/**
 * Bobs the outer wheel.
 * @behavior Sets y on a sine of the frame counter around the base height plus 0.16.
 * @param p Wheel prop.
 */
void outerwheelsPropTick(SpecialProp *p) {
    float phase = (float)gameframe * 0.1f * 325.94931f;
    float base = p->basePos[1] + 0.16f;
    int index = (int)(phase + 0.5f) & 2047;
    p->pos[1] = base + g_SinTable[index] * 0.2f;
}

/**
 * Bobs an inner wheel.
 * @behavior Sets y on a sine phased by the base height; a negative base height reverses the
 *   direction.
 * @param p Wheel prop.
 */
void innerwheelsPropTick(SpecialProp *p) {
    float base = p->basePos[1];
    float height = base;
    float direction = 1.0f;
    float frame = gameframe * 2.5f;
    float phase;
    int index;

    if (base < 0.0f) {
        height = -base;
        direction = -1.0f;
    }
    phase = height * 3.5f + frame * 0.05f;
    index = (int)(phase * 325.94931f + 0.5f) & 2047;
    p->pos[1] = base + g_SinTable[index] * 0.2f * direction;
}
int newrnd(void);
void allocateOverrideChunk(SpecialProp *p, int part, int stream, int buffer);
float (*getOverrideChunk(SpecialProp *p, int part, int stream, int buffer, int *count))[4];

/**
 * Moves the first spaceship.
 * @behavior Follows sine paths, rolls, and scrolls a texture. A new random motion scale is
 *   drawn when the roll crosses zero downwards.
 * @param p Spaceship prop.
 */
void spaceship1PropTick(SpecialProp *p) {
    float frame = (float)gameframe;
    float *data;
    int ix, iy, iz;
    float rz;
    float previous;
    const float *old;
    PropObModel *model;
    const ObPart *part;
    float (*chunk)[4];
    int count;

    ix = (int)(frame * 0.1f * 325.94931f + 0.5f) & 2047;
    iy = (int)(frame * 0.15f * 325.94931f + 0.5f) & 2047;
    data = (float *)p->door;
    model = p->ob->model;
    part = (const ObPart *)model - model->numparts;
    p->pos[0] = p->basePos[0] + g_SinTable[ix] * 0.07f * data[8];
    old = &g_SinTable[(int)((float)(gameframe - updateframesi) * 0.04f * 325.94931f + 0.5f) & 2047];
    p->pos[1] = p->basePos[1] + g_SinTable[iy] * 0.09f * data[8];
    iz = (int)(frame * 0.04f * 325.94931f + 0.5f) & 2047;
    p->pos[2] = p->basePos[2] + g_SinTable[iz] * 1.5f * data[8];
    rz = g_SinTable[iz];
    *(volatile float *)&p->rollOffset = rz;
    previous = *old;
    if (rz <= 0.0f) {
        if (previous > 0.0f) {
            data[8] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
        }
    }
    p->rollOffset *= data[8];
    allocateOverrideChunk(p, 0, 1, 2);
    chunk = getOverrideChunk(p, 0, 1, 2, &count);
    if (chunk != 0) {
        float (*destination)[4] = chunk;
        const float (*source)[4] = (const float (*)[4])part->geometry[1].st;
        int i;

        for (i = 0; i < count; i++) {
            (*destination)[0] = (*source)[0] + g_SinTable[(int)((float)gameframe * 0.01f * 325.94931f + 0.5f) & 2047];
            (*destination)[1] = (*source)[1];
            (*destination)[2] = (*source)[2];
            (*destination)[3] = (*source)[3];
            source++;
            destination++;
        }
    }
}
/**
 * Moves the second spaceship.
 * @behavior Sets x, y and z on three sine paths around the base position.
 * @param p Spaceship prop.
 */
void spaceship2PropTick(SpecialProp *p) {
    p->pos[0] = p->basePos[0] + g_SinTable[(int)(gameframe * 0.005f * 325.94931f + 0.5f) & 2047] * 3.0f;
    p->pos[1] = p->basePos[1] + g_SinTable[(int)(gameframe * 0.003f * 325.94931f + 0.5f) & 2047];
    p->pos[2] = p->basePos[2] + g_SinTable[(int)(gameframe * 0.01f * 325.94931f + 0.5f) & 2047] * 10.0f;
}
/**
 * Bobs the third spaceship.
 * @behavior Sets y on a sine of the frame counter.
 * @param p Spaceship prop.
 */
void spaceship3PropTick(SpecialProp *p) {
    float phase = (float)gameframe * 0.15f * 325.94931f;
    int index = (int)(phase + 0.5f) & 2047;
    p->pos[1] = p->basePos[1] + g_SinTable[index] * 0.15f;
}

/**
 * Bobs the big ship.
 * @behavior Sets y on a slow sine of the frame counter.
 * @param p Ship prop.
 */
void bigshipPropTick(SpecialProp *p) {
    float phase = (float)gameframe * 0.008f * 325.94931f;
    int index = (int)(phase + 0.5f) & 2047;
    p->pos[1] = p->basePos[1] + g_SinTable[index] * 0.15f;
}

/**
 * Ripples the green thing outward.
 * @behavior Lowers or raises each vertex of part 0 by a radial sine wave that fades out at
 *   radius 2.6 and reverses beyond it.
 * @param p Green thing prop.
 */
void greenthingPropTick(SpecialProp *p) {
    PropObModel *model = p->ob->model;
    const ObPart *part = (const ObPart *)model - model->numparts;
    void *override;
    int count;

    allocateOverrideChunk(p, 0, 1, 1);
    override = getOverrideChunk(p, 0, 1, 1, &count);
    if (override != 0) {
        float (*destination)[3] = override;
        const float (*source)[3] = (const float (*)[3])part->geometry[1].xyz;
        int i;

        for (i = 0; i < count; i++) {
            float x = (*source)[0];
            float z = (*source)[2];
            float radius = sqrtf(x * x + z * z);
            float time = (float)gameframe * 0.1f;
            float wave;

            (*destination)[0] = x;
            wave = g_SinTable[(int)((radius + radius + time) * 325.94931f + 0.5f) & 2047];
            (*destination)[1] = (*source)[1] - (2.6f - radius) * ((wave + 0.5f) * 0.07f);
            (*destination)[2] = z;
            source++;
            destination++;
        }
    }
}

/* specialPropTick dispatches the two waterfall modes, 0 and 1. */
/**
 * Scrolls a waterfall texture.
 * @behavior Writes the coordinates with the current scroll added, then advances the scroll and
 *   wraps it at 1.
 * @param p Waterfall prop.
 * @param mode 0 for the fast scroll, 1 for the slow scroll.
 * @hazard On US 1.10 any other mode leaves the speed uninitialized.
 */
void waterfallPropTick(SpecialProp *p, int mode) {
    float *data = (float *)p->door;
    PropObModel *model = p->ob->model;
    const ObPart *part = (const ObPart *)model - model->numparts;
    float (*destination)[4];
    int count;
    float speed;

    allocateOverrideChunk(p, 0, 1, 2);
    destination = getOverrideChunk(p, 0, 1, 2, &count);
    if (destination != 0) {
        const float (*source)[4] = (const float (*)[4])part->geometry[1].st;
        int remaining = count;
        if (remaining > 0) {
            do {
                (*destination)[0] = (*source)[0];
                (*destination)[1] = (*source)[1] + data[10];
                (*destination)[2] = (*source)[2];
                (*destination)[3] = (*source)[3];
                source++;
                destination++;
            } while (--remaining != 0);
        }
    }
#ifdef VERSION_US_1_1
    switch (mode) {
    case 0:
        speed = 0.01f;
        break;
    case 1:
        speed = 0.005f;
        break;
    }
#else
    speed = 0.005f;
    if (mode == 0) {
        speed = 0.01f;
    }
#endif
    data[10] += updateframesf * speed;
    if (data[10] > 1.0f) {
        data[10] -= 1.0f;
    }
}

float sqrtf(float value);

/**
 * Fades and spins the hologram.
 * @behavior Fades in while a live character is within 8 units and out otherwise, writes the
 *   alpha into the vertex colors and spins the prop.
 * @param p Hologram prop.
 * @bug Every part writes the color chunk of part 0.
 */
void hologramPropTick(SpecialProp *p) {
    int i;
    int near = 0;
    unsigned int alpha;
    PropObModel *model;
    const ObPart *part;
    float level;
    int k;

    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        float dx, dz;

        if (chrinfo[i].behavior == 8192 || chrinfo[i].behavior == 0) {
            continue;
        }
        dx = chrinfo[i].prop->pos[0] - p->pos[0];
        dz = chrinfo[i].prop->pos[2] - p->pos[2];
        if (sqrtf(dx * dx + dz * dz) < 8.0f) {
            near = 1;
        }
    }
    level = hologramAlpha;
    if (near) {
        level += 0.02f;
        hologramAlpha = level;
        if (level > 1.0f) {
            level = 1.0f;
            hologramAlpha = 1.0f;
        }
    } else {
        level -= 0.015f;
        hologramAlpha = level;
        if (level < 0.0f) {
            level = 0.0f;
            hologramAlpha = 0.0f;
        }
    }
    alpha = (unsigned int)(level * 127.0f);
    model = p->ob->model;
    part = (const ObPart *)model - model->numparts;
    for (k = 0; k < p->ob->model->numparts; k++) {
        unsigned int *source;
        unsigned int *colors;
        int count;
        int j;
        const ObPart *current = &part[k];

        allocateOverrideChunk(p, 0, 1, 4);
        colors = (unsigned int *)getOverrideChunk(p, 0, 1, 4, &count);
        source = (unsigned int *)current->geometry[1].rgba;
        for (j = 0; j < count; j++) {
            unsigned int color = *source++;

            *colors++ = (color & 0xffffff) | ((color & 0xff) + (alpha << 24));
        }
    }
    p->yaw = p->pitch = (float)gameframe * 0.6f;
}
/**
 * Animates the laser.
 * @behavior Writes the hologram alpha into the vertex colors, sweeps x and pulses the y scale.
 * @param p Laser prop.
 * @bug Every part writes the color chunk of part 0.
 */
void laserPropTick(SpecialProp *p) {
    unsigned int alpha = (unsigned int)(hologramAlpha * 127.0f);
    PropObModel *model = p->ob->model;
    const ObPart *part = (const ObPart *)model - model->numparts;
    int k;
    float t;

    for (k = 0; k < p->ob->model->numparts; k++) {
        unsigned int *source;
        unsigned int *colors;
        int count;
        int j;
        const ObPart *current = &part[k];

        allocateOverrideChunk(p, 0, 1, 4);
        colors = (unsigned int *)getOverrideChunk(p, 0, 1, 4, &count);
        source = (unsigned int *)current->geometry[1].rgba;
        for (j = 0; j < count; j++) {
            unsigned int color = *source++;

            *colors++ = (color & 0xffffff) | ((color & 0xff) + (alpha << 24));
        }
        for (j = 0; j < current->numlights; j++) {
        }
    }
    t = (float)gameframe * 0.6f;
    p->pitch = g_SinTable[(int)(t * 3.1415927f / 180.0f * 325.94931f + 0.5f) & 2047] * 70.0f;
    matrixScaleSet(p->ob->mtx[0], 1.0f,
            g_SinTable[(int)((t + t + 135.0f) * 3.1415927f / 180.0f * 325.94931f + 0.5f) & 2047] * 0.25f + 0.75f,
            1.0f);
}

float cosf(float x);

/**
 * Runs the lift.
 * @behavior A player within 1 unit starts it. It then cycles with cosine easing: 4 s to the target,
 *   3 s held there, 4 s back and 3 s held at the base.
 * @param p Lift prop.
 */
void liftPropTick(SpecialProp *p) {
    SpecialData *data = (SpecialData *)p->door;
#ifdef VERSION_EU
    float step = updateframesf / 50.0f;
#else
    float step = updateframesf / 60.0f;
#endif
    float delta[3];
    float t;
    int i;
    int moving;

    moving = data->moving;
    __asm__ ("" : : "f" (step), "r" (moving));
    if (moving != 0) {
        data->scaleOrTime += step;
        delta[0] = data->target[0] - p->basePos[0];
        delta[1] = data->target[1] - p->basePos[1];
        delta[2] = data->target[2] - p->basePos[2];
        if (data->scaleOrTime > 11.0f) {
            data->scaleOrTime = -3.0f;
        }
        t = data->scaleOrTime;
        if (t < 0.0f) {
            p->pos[0] = p->basePos[0];
            p->pos[1] = p->basePos[1];
            p->pos[2] = p->basePos[2];
        } else if (t >= 4.0f && t < 7.0f) {
            p->pos[0] = data->target[0];
            p->pos[1] = data->target[1];
            p->pos[2] = data->target[2];
        } else if (t >= 0.0f && t < 4.0f) {
            float k = 1.0f - (cosf(t * 0.25f * 3.141592653589793) + 1.0f) * 0.5f;

            p->pos[0] = p->basePos[0] + delta[0] * k;
            p->pos[1] = p->basePos[1] + delta[1] * k;
            p->pos[2] = p->basePos[2] + delta[2] * k;
        } else if (t >= 7.0f) {
            float k = (cosf((t - 7.0f) * 0.25f * 3.141592653589793) + 1.0f) * 0.5f;

            p->pos[0] = p->basePos[0] + delta[0] * k;
            p->pos[1] = p->basePos[1] + delta[1] * k;
            p->pos[2] = p->basePos[2] + delta[2] * k;
        }
    } else {
        for (i = 0; i < lvnumplayers; i++) {
            float dx, dz;

            if (chrinfo[i].behavior == 8192 || chrinfo[i].behavior == 0) {
                continue;
            }
            dx = chrinfo[i].prop->pos[0] - p->pos[0];
            dz = chrinfo[i].prop->pos[2] - p->pos[2];
            if (sqrtf(dx * dx + dz * dz) < 1.0f) {
                data->moving = 1;
            }
        }
    }
}

/**
 * Colors and scales the planet spawn.
 * @behavior Writes a color gradient by vertex height from the spawn data and sets the y scale.
 * @param p Planet spawn prop.
 */
void planetspawnPropTick(SpecialProp *p) {
    PropObModel *model = p->ob->model;
    SpecialData *data = (SpecialData *)p->door;
    const ObPart *part = (const ObPart *)model - model->numparts;
    unsigned int *chunk;
    int count;

    allocateOverrideChunk(p, 0, 1, 4);
    chunk = (unsigned int *)getOverrideChunk(p, 0, 1, 4, &count);
    if (chunk != 0) {
        unsigned int *colors = chunk;
        const float (*source)[3] = (const float (*)[3])part->geometry[1].xyz;
        int i;
        float topA = data->topAlpha;
        float topB = data->bottomAlpha;

        for (i = 0; i < count; i++) {
            float high = (*source)[1] * 0.25f;
            float low = 1.0f - high;
            unsigned char alpha = (unsigned int)((topA * high + topB * low) * 127.0f);
            float redF = (low * data->lowColor[0] + high * data->highColor[0]) * 127.0f;
            float greenF = (low * data->lowColor[1] + high * data->highColor[1]) * 127.0f;
            float blueF = (low * data->lowColor[2] + high * data->highColor[2]) * 127.0f;
            unsigned int red = (unsigned int)redF;
            unsigned int green = (unsigned int)greenF;
            unsigned int blue = (unsigned int)blueF;
            unsigned int upper, lower;

            source++;
            upper = red | (alpha << 24);
            lower = (blue << 16) | (green << 8);
            *colors++ = upper | lower;
        }
    }
    matrixScaleSet(p->ob->mtx[0], 1.0f, data->scaleOrTime, 1.0f);
}

/**
 * Handles the second planet spawn.
 * @behavior Does nothing.
 * @param p Ignored.
 */
void planetspawn2PropTick(SpecialProp *p) {
}

/**
 * Animates the rotating spawn.
 * @behavior Scales every part by the spawn size and turns x and y by 8 degrees per frame.
 * @param p Rotating spawn prop.
 */
void rotatespawnPropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->door;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx[i], d[11], d[11], d[11]);
    }
    p->pitch += updateframesf * 8.0f;
    p->yaw += updateframesf * 8.0f;
}
/**
 * Animates the blast spawn.
 * @behavior Turns y by 10 degrees per frame and scales every part from the spawn data.
 * @param p Blast spawn prop.
 */
void blastspawnPropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->door;
    p->yaw += updateframesf * 10.0f;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx[i], d[12], d[11], d[12]);
    }
}

/**
 * Animates the ring spawn.
 * @behavior Scales every part with width 0.9 and the spawn height and turns y by 6 degrees per
 *   frame.
 * @param p Ring spawn prop.
 */
void ringspawnPropTick(SpecialProp *p) {
    int i;
    float *data = (float *)p->door;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx[i], 0.9f, data[11], 0.9f);
    }
    p->yaw += updateframesf * 6.0f;
}
/**
 * Animates the splitter dome.
 * @behavior Scales every part by the spawn height and turns y by -2 degrees per frame.
 * @param p Splitter dome prop.
 */
void splitterdomePropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->door;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx[i], 1.0f, d[11], 1.0f);
    }
    p->yaw -= updateframesf * 2.0f;
}
/**
 * Animates the tomb torch.
 * @behavior Scrolls the flame coordinates of part 1, wraps the scroll below 0 and turns y by
 *   0.5 degrees per call.
 * @param p Tomb torch prop.
 */
void tombtorchPropTick(SpecialProp *p) {
    float *data = (float *)p->door;
    PropObModel *model = p->ob->model;
    const ObPart *part = (const ObPart *)model - model->numparts + 1;
    float (*destination)[4];
    int count;
    float nextScroll;

    allocateOverrideChunk(p, 1, 1, 2);
    destination = getOverrideChunk(p, 1, 1, 2, &count);
    if (destination != 0) {
        const float (*source)[4] = (const float (*)[4])part->geometry[1].st;
        int remaining = count;
        if (remaining > 0) {
            do {
                (*destination)[0] = (*source)[0];
                (*destination)[1] = (*source)[1] + data[10];
                (*destination)[2] = (*source)[2];
                (*destination)[3] = (*source)[3];
                source++;
                destination++;
            } while (--remaining != 0);
        }
    }
    nextScroll = data[10] - updateframesf * 0.06f;
    data[10] = nextScroll;
    if (nextScroll < 0.0f) {
        data[10] = nextScroll + 1.0f;
    }
    p->yaw += 0.5f;
}
void electricityPropTick(SpecialProp *p);
void spaceship1PropTick(SpecialProp *p);
void hologramPropTick(SpecialProp *p);
void laserPropTick(SpecialProp *p);
void liftPropTick(SpecialProp *p);

void greenthingPropTick(SpecialProp *p);
void reflectionsPropTick(SpecialProp *p);
void streamersPropTick(SpecialProp *p);
void planetspawnPropTick(SpecialProp *p);
/**
 * Runs one frame of a special prop.
 * @behavior Dispatches to the tick of its id. Ids without a tick do nothing.
 * @param p Special prop.
 */
void specialPropTick(SpecialProp *p) {
    switch (p->id) {
    case 246:
        scannerPropTick(p);
        break;
    case 247:
        clockPropTick(p);
        break;
    case 271:
        mallclockPropTick(p);
        break;
    case 248:
        pubsignPropTick(p);
        break;
    case 250:
        gongPropTick(p);
        break;
    case 249:
        boatsignPropTick(p);
        break;
    case 251:
        fanPropTick(p);
        break;
    case 252:
        fanshadowPropTick(p);
        break;
    case 253:
        fanscifiPropTick(p);
        break;
    case 289:
        mallfan1PropTick(p);
        break;
    case 290:
        mallfan2PropTick(p);
        break;
    case 273:
        fanChinesePropTick(p);
        break;
    case 254:
        bannerPropTick(p);
        break;
    case 256:
        lanternPropTick(p);
        break;
    case 270:
        chandelierPropTick(p);
        break;
    case 255:
        streamersPropTick(p);
        break;
    case 319:
        reflectionsPropTick(p);
        break;
    case 259:
        outerwheelsPropTick(p);
        break;
    case 260:
    case 261:
    case 262:
    case 263:
        innerwheelsPropTick(p);
        break;
    case 264:
        polePropTick(p);
        break;
    case 258:
        electricityPropTick(p);
        break;
    case 265:
        spaceship1PropTick(p);
        break;
    case 266:
        spaceship2PropTick(p);
        break;
    case 267:
        spaceship3PropTick(p);
        break;
    case 268:
        greenthingPropTick(p);
        break;
    case 269:
        bigshipPropTick(p);
        break;
    case 276:
        waterfallPropTick(p, 0);
        break;
    case 277:
        waterfallPropTick(p, 1);
        break;
    case 274:
        hologramPropTick(p);
        break;
    case 275:
        laserPropTick(p);
        break;
    case 278:
        liftPropTick(p);
        break;
    case 294:
        planetspawnPropTick(p);
        break;
    case 295:
        planetspawn2PropTick(p);
        break;
    case 296:
    case 297:
    case 298:
    case 299:
        rotatespawnPropTick(p);
        break;
    case 300:
    case 301:
    case 302:
    case 303:
        blastspawnPropTick(p);
        break;
    case 304:
    case 305:
    case 306:
    case 307:
        ringspawnPropTick(p);
        break;
    case 308:
        splitterdomePropTick(p);
        break;
    case 283:
        tombtorchPropTick(p);
        break;
    }
}
