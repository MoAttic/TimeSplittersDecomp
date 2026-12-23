#include "../../include/special_layout.h"
/* TimeSplitters (USA) v2.00, prop/special.c. */

extern int restart;
extern int lvlevelnum;
extern char *watertexnames[];
extern void *levelspecials;
extern int numspecials;
extern int tmpSpecialDataUsed[50];
extern int updateframesi;
extern float updateframesf;
extern int gameframe;
extern float g_SinTable[2048];

void preloadAddTexName(char *name, int flag);
void matrixScaleSet(float *mtx, float sx, float sy, float sz);
void matrixRotX(float *mtx, float radians);
void sceVu0UnitMatrix(float *mtx);
void swingProp(SpecialProp *p, int part, float stiffness, float damping, float limit);

void *memAlloc(int size, int align);
void *memset(void *s, int c, unsigned int n);
void propDelete(SpecialProp *p);
int soundStart(int sound, float *pos);

__asm__(".include \"asm/data/prop/special.c.0/data.s\"");
__asm__(".pushsection .rodata,\"a\",@progbits\n"
        ".set waterPeriodTable, . + 0x3b8\n"
        ".set waterSpeedTable, . + 0x3c8\n"
        ".set waterAmplitudeTable, . + 0x3d8\n"
        ".set waterReductionTable, . + 0x3e8\n"
        ".set waterMinXTable, . + 0x3f8\n"
        ".set waterMaxXTable, . + 0x408\n"
        ".set waterMinZTable, . + 0x418\n"
        ".set waterMaxZTable, . + 0x428\n"
        ".set swingAxisX, . + 0x438\n"
        ".set swingAxisY, . + 0x448\n"
        ".set bannerDamageAngle, . + 0x458\n"
        ".set swingAxisZ, . + 0x468\n"
        ".popsection");
__asm__(".include \"asm/data/prop/special.c.0/rodata.0000_0280.s\"");

/* Anchor the existing literals to .sdata so GNU as emits GP-relative loads. */
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
#if defined(VERSION_US_1_1)
        ".set specialLiterals, . - 0x2a24\n"
#elif defined(VERSION_EU)
        ".set specialLiterals, . - 0x41f0\n"
#else
        ".set specialLiterals, . - 0x2b10\n"
#endif
        ".set boatSignDamping, specialLiterals + 0x60\n"
        ".set pubSignDamping, specialLiterals + 0x58\n"
        ".set pubSignPi, specialLiterals + 0x5c\n"
        ".set boatSignPi, specialLiterals + 0x64\n"
        ".set gongDamping, specialLiterals + 0x68\n"
        ".set gongPi, specialLiterals + 0x6c\n"
        ".set reflectionLiterals, specialLiterals + 0x38\n"
        ".set reflectionRate, reflectionLiterals\n"
        ".set reflectionXRate, reflectionLiterals + 4\n"
        ".set reflectionPhaseScale, reflectionLiterals + 8\n"
        ".set reflectionXAmplitude, reflectionLiterals + 12\n"
        ".set reflectionZRate, reflectionLiterals + 16\n"
        ".set reflectionZAmplitude, reflectionLiterals + 20\n"
        ".set bannerReverseWind, specialLiterals + 0x70\n"
        ".set bannerWind, specialLiterals + 0x74\n"
        ".set bannerDamping, specialLiterals + 0x78\n"
        ".set bannerPi, specialLiterals + 0x7c\n"
        ".set clockPi, specialLiterals + 0x50\n"
#ifdef VERSION_US_1_1
        ".set motionLiterals, specialLiterals + 4\n"
#else
        ".set motionLiterals, specialLiterals\n"
#endif
        ".set lanternDamping, motionLiterals + 0x80\n"
        ".set lanternPi, motionLiterals + 0x84\n"
        ".set lanternWind, specialLiterals + 0x80\n"
        ".set chandelierWind, motionLiterals + 0x88\n"
        ".set chandelierStiffness, motionLiterals + 0x8c\n"
        ".set chandelierDamping, motionLiterals + 0x90\n"
        ".set chandelierPi, motionLiterals + 0x94\n"
        ".set outerWheelRate, motionLiterals + 0xa8\n"
        ".set outerWheelPhaseScale, motionLiterals + 0xac\n"
        ".set outerWheelHeight, motionLiterals + 0xb0\n"
        ".set outerWheelAmplitude, motionLiterals + 0xb4\n"
        ".set innerWheelRate, motionLiterals + 0xb8\n"
        ".set innerWheelAmplitude, motionLiterals + 0xbc\n"
        ".set innerWheelPhaseScale, motionLiterals + 0xc0\n"
        ".set spaceship3Rate, motionLiterals + 0xf4\n"
        ".set spaceship3PhaseScale, motionLiterals + 0xf8\n"
        ".set bigshipRate, motionLiterals + 0xfc\n"
        ".set bigshipPhaseScale, motionLiterals + 0x100\n"
        ".set bigshipAmplitude, motionLiterals + 0x104\n"
        ".set greenWaveRate, motionLiterals + 0x108\n"
        ".set greenWavePhaseScale, motionLiterals + 0x10c\n"
        ".set greenWaveRadius, motionLiterals + 0x110\n"
        ".set greenWaveAmplitude, motionLiterals + 0x114\n"
        ".set ringSpawnWidth, motionLiterals + 0x138\n"
#ifdef VERSION_US_1_1
        ".set fastWaterfallScroll, motionLiterals + 0x118\n"
        ".set slowWaterfallScroll, motionLiterals + 0x11c\n"
#else
        ".set fastWaterfallScroll, motionLiterals + 0x11c\n"
        ".set slowWaterfallScroll, motionLiterals + 0x118\n"
#endif
        ".popsection");
__asm__(".include \"asm/data/prop/special.c.0/sdata.s\"");
__asm__(".include \"asm/data/prop/special.c.0/sbss.s\"");

/**
 * Preloads the sixteen water animation textures on the levels that use animated water. Only levels
 * 2, 21 and 24 queue the textures.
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
 * Clears the temporary special data slots and the level special count for a level restart.
 */
void specialRestart(void) {
    int i;
    for (i = 49; i >= 0; i--) {
        tmpSpecialDataUsed[i] = 0;
    }
    numspecials = 0;
}

/**
 * Allocates the level special data block and zeroes it, then restarts the special bookkeeping. The
 * block holds 25 records of 148 bytes.
 */
void specialReset(void) {
    levelspecials = memAlloc(3712, 1);
    memset(levelspecials, 0, 3712);
    specialRestart();
}
/**
 * Drops the level special data pointer at level end unless the level is restarting.
 */
void specialEnd(void) {
    if (!restart) {
        levelspecials = 0;
    }
}
typedef void SpecialDamageFunc(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction);

extern unsigned char tmpSpecialData[50][148];
extern int electricityOn[12];
extern float electricityTextureOffset[12];
extern int clockChimed;
extern float hologramAlpha;
extern int curgameparms[];
SpecialProp *propNew(int id, float x, float y, float z, float angle);
void allocateOverridePointers(SpecialProp *p);
void nullOverridePointers(SpecialProp *p);
void obInstSetAnim(void *ob, int anim, float speed);
void obInstSetOverrideStates(void *ob, int, int, int, int);
int soundStartLoopRange(int sound, float *pos, float range);
void calculateClockTime(void);
int newrnd(void);
SpecialDamageFunc pubsignDamage, boatsignDamage, gongDamage, bannerDamage, lanternDamage, chandelierDamage;

#ifdef VERSION_US_1_1
#define SPECIAL_LOCKED_STATE 0
#define SPECIAL_OPEN_STATE 3
#else
#define SPECIAL_LOCKED_STATE -1
#define SPECIAL_OPEN_STATE 2
#endif
#define SPECIAL_DAMAGE(p) (*(SpecialDamageFunc **)((unsigned char *)(p) + 400))
#define SPECIAL_OB_FLAGS(p) (*(unsigned short *)((unsigned char *)(p)->ob + 292))
#define SPECIAL_OB_OVERRIDES(p) (*(void **)((unsigned char *)(p)->ob + 248))

/**
 * Creates a special prop and gives it a 148 byte data record, then applies the per id setup for
 * its flags, mode, sounds and damage hook. Props flagged 0x800 take one of 50 temporary slots.
 * Others take the next of 25 level slots.
 *
 * @param id Prop id that picks the special behavior.
 * @param arg Extra argument stored in the data record.
 * @param x World x position.
 * @param y World y position.
 * @param z World z position.
 * @param angle Initial angle.
 * @return The new prop, or 0 when no data slot is free.
 * @note Quirk: case 276 falls into 277 and case 294 falls into 295 on purpose.
 */
SpecialProp *specialPropNew(int id, int arg, float x, float y, float z, float angle) {
    SpecialProp *p = propNew(id, x, y, z, angle);
    int *data;
    int slot;
    int i;

    if (p->flags & 0x800) {
        for (i = 0; i < 50; i++) {
            if (tmpSpecialDataUsed[i] == 0) {
                slot = i;
                tmpSpecialDataUsed[i] = 1;
                p->data = (int *)tmpSpecialData[slot];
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
        p->data = (int *)((unsigned char *)levelspecials + numspecials++ * 148);
        slot = -1;
    }
    data = p->data;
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
        soundStartLoopRange(12, &p->x, 25.0f);
        p->flags |= 0x40000000;
        break;
    case 247:
    case 271:
        obInstSetAnim(p->ob, 1, 0.0f);
        calculateClockTime();
        clockChimed = 0;
        p->flags |= 0x40000000;
        break;
    case 250:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = gongDamage;
        p->flags |= 0x40000010;
        break;
    case 248:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = pubsignDamage;
        p->flags |= 0x40000010;
        break;
    case 249:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = boatsignDamage;
        p->flags |= 0x40000010;
        break;
    case 251:
    case 252:
        p->flags |= 0x40000000;
        p->mode = 1;
        break;
    case 253:
        p->mode = 2;
        p->flags |= 0x40000200;
        soundStartLoopRange(6, &p->x, 40.0f);
        break;
    case 289:
    case 290:
        p->flags |= 0x40000000;
        p->mode = 2;
        SPECIAL_OB_FLAGS(p) = 2;
        break;
    case 273:
        p->flags |= 0x40000200;
        p->mode = 2;
        break;
    case 272:
    case 284:
    case 285:
    case 286:
    case 314:
    case 318:
        p->room = 211;
        p->flags |= 0x40000400;
        obInstSetOverrideStates(p->ob, SPECIAL_LOCKED_STATE, 0, -1, 0);
        break;
    case 319:
        p->flags |= 0x200;
        allocateOverridePointers(p);
        p->flags |= 0x40000400;
        p->room = 9;
        break;
    case 255:
        allocateOverridePointers(p);
        p->mode = 2;
        p->rz = 25.0f;
        p->flags |= 0x40000200;
        break;
    case 254:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = bannerDamage;
        p->flags |= 0x40000010;
        break;
    case 256:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = lanternDamage;
        p->flags |= 0x40000010;
        break;
    case 270:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_DAMAGE(p) = chandelierDamage;
        p->flags |= 0x40000010;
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
        p->flags |= 0x600;
        soundStartLoopRange(17, &p->x, 25.0f);
        p->flags |= 0x40000000;
        break;
    case 265:
        allocateOverridePointers(p);
        p->room = 16;
        p->mode = 2;
        p->flags |= 0x40000200;
        ((float *)data)[8] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
        p->flags |= 0x40000000;
        break;
    case 266:
        p->flags |= 0x40000000;
        p->room = 16;
        p->mode = 2;
        ((float *)data)[8] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
        p->flags |= 0x40000000;
        break;
    case 267:
        p->flags |= 0x40000000;
        p->room = 47;
        p->mode = 2;
        ((float *)data)[8] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
        p->flags |= 0x40000000;
        break;
    case 268:
        allocateOverridePointers(p);
        p->flags |= 0x40000600;
        break;
    case 276: {
        float position[3] = {5.434f, -13.597f, 21.62f};

        soundStartLoopRange(21, &p->x, 100.0f);
    }
    case 277:
        p->flags |= 0x600;
        allocateOverridePointers(p);
        p->flags |= 0x40000000;
        p->room = 28;
        break;
    case 274:
        p->mode = 2;
        p->flags |= 0x400;
        hologramAlpha = 0.0f;
        allocateOverridePointers(p);
        p->flags |= 0x40000000;
        break;
    case 275:
        p->flags |= 0x400;
        p->mode = 2;
        obInstSetAnim(p->ob, 1, 0.0f);
        allocateOverridePointers(p);
        p->flags |= 0x40000000;
        break;
    case 257:
        p->flags |= 0x40000220;
        break;
    case 278:
        p->flags |= 0x20;
        ((float *)data)[11] = 5.5f;
        data[18] = curgameparms[18] != 7;
        ((float *)data)[15] = -14.939f;
        ((float *)data)[16] = 26.003f;
        ((float *)data)[17] = 2.175f;
        p->flags |= 0x40000000;
        break;
    case 294:
        obInstSetAnim(p->ob, 1, 0.0f);
        SPECIAL_OB_OVERRIDES(p) = &data[25];
        ((float *)data)[11] = 0.0f;
        nullOverridePointers(p);
        obInstSetOverrideStates(p->ob, SPECIAL_OPEN_STATE, 0, -1, 0);
    case 295:
        p->flags |= 0x400;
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
        p->flags |= 0x400;
        obInstSetAnim(p->ob, 1, 0.0f);
        ((float *)data)[11] = 0.0f;
        obInstSetOverrideStates(p->ob, SPECIAL_OPEN_STATE, 0, -1, 0);
        p->mode = 2;
        break;
    case 308:
        p->flags |= 0x400;
        obInstSetAnim(p->ob, 1, 0.0f);
        ((float *)data)[11] = 0.0f;
        obInstSetOverrideStates(p->ob, SPECIAL_OPEN_STATE, 0, -1, 0);
        break;
    case 283:
        p->flags = (p->flags & ~0x21) | 0x40000400;
        allocateOverridePointers(p);
        break;
    }
    return p;
}
__asm__(".include \"asm/data/prop/special.c.0/rodata.03b8_0478.s\"");
/**
 * Releases the temporary data slot of a special prop and deletes the prop.
 *
 * @param p Prop to delete. A null pointer is ignored.
 */
void specialPropDelete(SpecialProp *p) {
    if (p == 0) {
        return;
    }
    if (p->data != 0 && p->data[0] != -1) {
        tmpSpecialDataUsed[p->data[0]] = 0;
    }
    propDelete(p);
}
extern float *waterMemory[2];
extern float waterperiodx, waterperiodz, waterspeedx, waterspeedz, wateramplitude, waterreduction;
float sqrtf(float value);

typedef struct {
    float values[3];
} WaterParameters;

extern const WaterParameters waterPeriodTable, waterSpeedTable, waterAmplitudeTable, waterReductionTable;
extern const WaterParameters waterMinXTable, waterMaxXTable, waterMinZTable, waterMaxZTable;

/**
 * Prepares the water wave parameters for one water kind and fills the per vertex wave reduction
 * table. The kind comes from the prop id minus 315. The table is memory allocated once and skipped
 * on restart.
 *
 * @param index Vertex list to use, 0 for the main vertices and 1 for the alternate ones.
 * @param p Water prop.
 * @note Quirk: pinned registers and inline asm keep the original instruction order.
 */
void vtxlistWaterxyzPre(int index, SpecialProp *p) {
    SpecialObModel *model = p->ob->model;
    WaterPart *part = (WaterPart *)model - model->numparts;
    register WaterGroup *src __asm__("$2");
    register WaterGroup *group __asm__("$4");
    register int length __asm__("$3");
    register float (*points)[3] __asm__("$17");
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
    register float (*vertex)[3] __asm__("$19");
    register int i __asm__("$17");

    waterperiodx = periodX.values[kind];
    waterperiodz = periodZ.values[kind];
    waterspeedx = speedX.values[kind];
    waterspeedz = speedZ.values[kind];
    wateramplitude = amplitude.values[kind];
    waterreduction = reduction.values[kind];
    if (index == 1 && (src = part->groups[1]) != 0) {
        group = src;
        points = part->alternate;
        if (group->marker < 0 || group[1].marker < 0) goto single;
        do {
            group++;
        } while (group[1].marker >= 0);
        length = group->count;
        goto found;
    } else if (index == 0 && (src = part->groups[0]) != 0) {
        group = src;
        points = part->vertices;
        if (group->marker < 0 || group[1].marker < 0) goto single;
        do {
            group++;
        } while (group[1].marker >= 0);
        length = group->count;
        goto found;
    }
    goto allocate;
single:
    __asm__("lw %0,%1" : "=r" (length) : "m" (group->count));
found:
    vertex = points;
    __asm__("" : : "r" (vertex), "r" (length));
    count = group->start + length;
allocate:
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
 * Writes the animated water surface positions. Each point gets two summed sine waves along x and
 * z, scaled by the stored reduction value.
 *
 * @param source Rest positions.
 * @param destination Output positions.
 * @param count Number of points.
 * @param mode Index of the reduction table to read.
 * @param p Water prop, unused.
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
extern float waterOffsets, waterOffsett;
/* The compatibility pass adds a delay after mfc1 that this cast does not need. */
__asm__(".macro nop\n.endm");
/**
 * Scrolls the water texture coordinates with a small sine wobble and advances the scroll offsets.
 *
 * @param source Rest texture coordinates.
 * @param destination Output texture coordinates.
 * @param count Number of coordinates.
 * @note Quirk: the scroll offsets wrap back into the range once they pass -1.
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
__asm__(".purgem nop");

typedef struct {
    int texture;
    int flags;
    int width;
    int height;
} WaterTextureInfo;

extern WaterTextureInfo watertexinfo[16];
SpecialProp *propNew(int id, float x, float y, float z, float angle);
void allocateOverridePointers(SpecialProp *p);
WaterPreloadTexture *preloadGetTexName(const char *name);
void vtxlistWaterxyzPre(int index, SpecialProp *p);

/**
 * Creates a water prop, picks its room from its id, loads the water animation textures and builds
 * the wave tables.
 *
 * @param id Water prop id, 315 to 317.
 * @param x World x position.
 * @param y World y position.
 * @param z World z position.
 * @param angle Initial angle.
 * @return The new prop.
 */
SpecialProp *waterPropNew(int id, float x, float y, float z, float angle) {
    SpecialProp *p = propNew(id, x, y, z, angle);
    char **name;
    WaterTextureInfo *info;
    int remaining;

    p->flags |= 0x40000000;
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
        info[remaining].texture = preloadGetTexName(name[remaining])->texture;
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
 * Animates a water prop. It rewrites every part's positions and texture coordinates and cycles the
 * surface texture every five frames across sixteen textures.
 *
 * @param p Water prop.
 */
void waterPropTick(SpecialProp *p) {
    SpecialObModel *model = p->ob->model;
    const SpecialModelPart *part = (const SpecialModelPart *)model - model->numparts;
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
            vtxlistWaterxyz(part->positions, vertices, count, 1, p);
        }
        coordinates = getOverrideChunk(p, i, 1, 2, &count);
        if (coordinates != 0) {
            vtxlistWaterst(part->vertices, coordinates, count);
        }
    }
    activeTexture = p->ob->model->texture;
    animationFrame = gameframe / framesPerTexture;
    frameIndex = animationFrame % 16;
    texture = watertexinfo[frameIndex].texture;
    *activeTexture = texture;
}
/**
 * Waves the streamer vertices with three sine terms scaled by each vertex x, offset by a per prop
 * phase.
 *
 * @param p Streamer prop.
 */
void streamersPropTick(SpecialProp *p) {
    int *data = p->data;
    SpecialObModel *model = p->ob->model;
    const SpecialModelPart *part = (const SpecialModelPart *)model - model->numparts;
    float (*chunk)[3];
    int count;

    allocateOverrideChunk(p, 0, 1, 1);
    chunk = (float (*)[3])getOverrideChunk(p, 0, 1, 1, &count);
    if (chunk != 0) {
        float (*destination)[3] = chunk;
        float time = (float)gameframe + (float)(data[1] << 5);
        float time2 = time + time;
        const float (*source)[3] = part->positions;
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
__asm__(".include \"asm/data/prop/special.c.0/lit4.0038_0054.s\"");
extern float reflectionRate, reflectionXRate, reflectionPhaseScale;
extern float reflectionXAmplitude, reflectionZRate, reflectionZAmplitude;

/* The compatibility pass adds a delay after mfc1 that these casts do not need. */
__asm__(".macro nop\n.endm");
/**
 * Wobbles the reflection vertices in x and z with sine terms driven by the frame counter.
 *
 * @param p Reflection prop.
 * @note Quirk: register pinned asm keeps the original instruction schedule.
 */
void reflectionsPropTick(SpecialProp *p) {
    SpecialObModel *model = p->ob->model;
    const SpecialModelPart *part = (const SpecialModelPart *)model - model->numparts;
    void *override;
    int count;

    allocateOverrideChunk(p, 0, 1, 1);
    override = getOverrideChunk(p, 0, 1, 1, &count);
    if (override != 0) {
        register int length __asm__("$9") = count;
        float (*destination)[3] = override;
        const float (*source)[3] = part->positions;
        register int frame __asm__("$8");
        register unsigned int sineBase __asm__("$10");
        register int more __asm__("$4");
        register int i __asm__("$7");
        __asm__("" : "+r"(length));
        i = 0;
        if (length > 0) {
            __asm__("" : "+r"(i));
            frame = gameframe;
            __asm__("" : "+r"(frame));
            __asm__("lui %0,%%hi(g_SinTable)" : "=r"(sineBase) : "r"(frame));
            do {
                register const float *sineTable __asm__("$3");
                register float framePhase __asm__("$f4");
                register float rate __asm__("$f2");
                register float yPhase __asm__("$f0");
                register float yScale __asm__("$f8");
                register float xOffset __asm__("$f1");
                register float zRate __asm__("$f2");
                register float phaseScale __asm__("$f6");
                register float rounding __asm__("$f7");
                register float xAmplitude __asm__("$f5");
                register float x __asm__("$f3");
                register float zAmplitude __asm__("$f9");
                int xIndex, zIndex;

                __asm__("" : "+r"(frame));
                framePhase = (float)frame;
                __asm__("lwc1 %0,%1" : "=f"(rate) : "m"(reflectionRate), "f"(framePhase));
                __asm__("lwc1 %0,%1" : "=f"(yPhase) : "m"((*source)[1]), "f"(rate));
                __asm__("addiu %0,%1,%%lo(g_SinTable)" : "=r"(sineTable) : "r"(sineBase), "f"(framePhase), "f"(rate), "f"(yPhase));
                __asm__("li.s %0,8.0" : "=f"(yScale), "+r"(i) : "r"(sineTable));
                i++;
                __asm__("" : "+f"(framePhase) : "r"(i));
                framePhase *= rate;
                __asm__("lwc1 %0,%2" : "=f"(xOffset), "+f"(yPhase) : "m"(reflectionXRate), "f"(framePhase));
                yPhase *= yScale;
                __asm__("lwc1 %0,%1" : "=f"(phaseScale) : "m"(reflectionPhaseScale), "f"(yPhase));
                __asm__("li.s %0,0.5" : "=f"(rounding), "+r"(i) : "f"(phaseScale), "f"(yPhase));
                more = i < length;
                __asm__("" : "+r"(more), "+f"(xOffset));
                xOffset = framePhase * xOffset;
                __asm__("lwc1 %0,%1" : "=f"(xAmplitude) : "m"(reflectionXAmplitude), "f"(xOffset));
                __asm__("lwc1 %0,%1" : "=f"(x) : "m"((*source)[0]), "f"(xAmplitude));
                __asm__("lwc1 %0,%2" : "=f"(zRate), "+f"(yPhase) : "m"(reflectionZRate), "f"(x));
                yPhase += xOffset;
                __asm__("lwc1 %0,%2" : "=f"(zAmplitude), "+f"(framePhase) : "m"(reflectionZAmplitude), "f"(yPhase));
                framePhase *= zRate;
                __asm__("" : "+f"(phaseScale), "+f"(xAmplitude), "+f"(zAmplitude), "+f"(x), "+f"(yPhase));
                xIndex = (int)(yPhase * phaseScale + rounding) & 2047;
                (*destination)[0] = x + sineTable[xIndex] * xAmplitude;
                (*destination)[1] = (*source)[1];
                zIndex = (int)(((*source)[1] * yScale + framePhase) * phaseScale + rounding) & 2047;
                (*destination)[2] = (*source)[2] + sineTable[zIndex] * zAmplitude;
                source++;
                destination++;
            } while (more);
        }
    }
}
__asm__(".purgem nop");
/**
 * Spins the scanner around x and sets mode 2.
 *
 * @param p Scanner prop.
 */
void scannerPropTick(SpecialProp *p) {
    p->mode = 2;
    p->rx += updateframesf * 0.5f;
    if (p->rx >= 360.0f) {
        p->rx -= 360.0f;
    }
}

/**
 * Spins the fan around y at 5 degrees per frame.
 *
 * @param p Fan prop.
 */
void fanPropTick(SpecialProp *p) {
    p->ry += updateframesf * 5.0f;
    if (p->ry >= 360.0f) {
        p->ry -= 360.0f;
    }
}

/**
 * Spins the fan shadow around y at 5 degrees per frame, matching the fan.
 *
 * @param p Fan shadow prop.
 */
void fanshadowPropTick(SpecialProp *p) {
    p->ry += updateframesf * 5.0f;
    if (p->ry >= 360.0f) {
        p->ry -= 360.0f;
    }
}

/**
 * Spins the sci-fi fan around x in the negative direction at 2.5 degrees per frame.
 *
 * @param p Sci-fi fan prop.
 */
void fanscifiPropTick(SpecialProp *p) {
    p->rx -= updateframesf * 2.5f;
    if (p->rx < 0.0f) {
        p->rx += 360.0f;
    }
}

/**
 * Spins the Chinese level fan around y in the negative direction at 7 degrees per frame.
 *
 * @param p Fan prop.
 */
void fanChinesePropTick(SpecialProp *p) {
    p->ry -= updateframesf * 7.0f;
    if (p->ry <= 0.0f) {
        p->ry += 360.0f;
    }
}

/**
 * Spins the first mall fan around z in the negative direction at 4 degrees per frame.
 *
 * @param p Mall fan prop.
 */
void mallfan1PropTick(SpecialProp *p) {
    p->rz -= updateframesf * 4.0f;
    if (p->rz <= 0.0f) {
        p->rz += 360.0f;
    }
}

/**
 * Spins the second mall fan around z in the negative direction at 10 degrees per frame.
 *
 * @param p Mall fan prop.
 */
void mallfan2PropTick(SpecialProp *p) {
    p->rz -= updateframesf * 10.0f;
    if (p->rz <= 0.0f) {
        p->rz += 360.0f;
    }
}
extern const float clockPi; /* specialLiterals + 0x50 */
extern float clockRadHours, clockRadMinutes, clockRadSeconds;
extern int clockHours, clockMinutes, clockSeconds, clockChimed;

void getHoursMinutesSeconds(int *hours, int *minutes, int *seconds);
void matrixRotZ(float *mtx, float radians);
int soundStartRange(int sound, float *pos, int range, float dist);

/**
 * Reads the wall clock and stores hours, minutes and seconds along with the hand angles in
 * radians.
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
    clockRadHours = hoursDegrees * clockPi / 180.0f;
    clockRadSeconds = secondsDegrees * clockPi / 180.0f;
    clockRadMinutes = minutesDegrees * clockPi / 180.0f;
}

/**
 * Updates the clock hand matrices from the current time and plays the chime once at the top of
 * each hour.
 *
 * @param p Clock prop.
 */
void clockPropTick(SpecialProp *p) {
    if (updateframesi != 0) {
        calculateClockTime();
    }
    sceVu0UnitMatrix(p->ob->mtx);
    matrixRotX(p->ob->mtx + 16, clockRadHours);
    matrixRotX(p->ob->mtx + 32, clockRadMinutes);
    matrixRotX(p->ob->mtx + 48, clockRadSeconds);
    if (updateframesi != 0) {
        if (clockMinutes == 0 && clockSeconds == 0) {
            if (clockChimed == 0) {
                clockChimed = 1;
                soundStart(28, &p->x);
            }
        } else {
            clockChimed = 0;
        }
    }
}

/**
 * Updates the mall clock hand matrices from the current time and ticks a sound each new second.
 *
 * @param p Mall clock prop.
 */
static void mallclockPropTick(SpecialProp *p) {
    if (updateframesi != 0) {
        calculateClockTime();
    }
    sceVu0UnitMatrix(p->ob->mtx);
    matrixRotZ(p->ob->mtx + 16, clockRadHours);
    matrixRotZ(p->ob->mtx + 32, clockRadMinutes);
    matrixRotZ(p->ob->mtx + 48, clockRadSeconds);
    if (updateframesi != 0 && clockChimed != clockSeconds) {
        clockChimed = clockSeconds;
        soundStartRange(30, &p->x, 0, 8.0f);
    }
}
typedef struct {
    float x, y, z;
} SwingVector;

extern const SwingVector swingAxisX, swingAxisY, swingAxisZ;
extern const SwingVector bannerDamageAngle;
float sqrtf(float value);
float acosf(float value);
void matrixRotZXY(float *matrix, float x, float y, float z);
void matrixVecRot(float *matrix, float *vector);

/* The original square root uses the R5900 operand encoding. */
__asm__(".macro sqrt.s destination, source\n.word 0x460c0084\n.endm");
/**
 * Turns a hit direction into a swing push factor. It rotates the direction by the prop angles and
 * measures the angle to an axis.
 *
 * @param direction Hit direction vector.
 * @param axis Swing axis to compare against.
 * @param angle Prop rotation in degrees.
 * @return A factor from -1 to 1.
 * @note Quirk: the sqrt.s macro emits the R5900 encoding.
 */
float getSwingDirectionMultiplier(const float *direction, SwingVector *axis, SwingVector *angle) {
    float matrix[16];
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
__asm__(".purgem sqrt.s");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.0058_00c8.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.0058_00c4.s\"");
#endif

/**
 * Pushes the pub sign swing when it is hit and plays a hit sound.
 *
 * @param p Sign prop.
 * @param damage Damage dealt.
 * @param source Attacker, unused.
 * @param pos Hit position, unused.
 * @param hitPart Hit part, unused.
 * @param hitType Hit type, unused.
 * @param direction Hit direction.
 */
void pubsignDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 24.0f;
    soundStart(34, &p->x);
}

/**
 * Pushes the boat sign swing when it is hit.
 *
 * @param p Sign prop.
 * @param damage Damage dealt.
 * @param source Attacker, unused.
 * @param pos Hit position, unused.
 * @param hitPart Hit part, unused.
 * @param hitType Hit type, unused.
 * @param direction Hit direction.
 */
void boatsignDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 18.0f;
}

/**
 * Pushes the gong swing when it is hit and plays the gong sound.
 *
 * @param p Gong prop.
 * @param damage Damage dealt.
 * @param source Attacker, unused.
 * @param pos Hit position, unused.
 * @param hitPart Hit part, unused.
 * @param hitType Hit type, unused.
 * @param direction Hit direction.
 */
void gongDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    SwingVector axis = swingAxisX;
    SwingVector angle;
    float *data;

    memset(&angle, 0, sizeof(angle));
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axis, &angle) * damage * 9.0f;
    soundStart(14, &p->x);
}

extern const SwingVector bannerDamageAngle;

/**
 * Pushes the banner swing when it is hit. The push reverses when the banner faces the other way.
 *
 * @param p Banner prop.
 * @param damage Damage dealt.
 * @param source Attacker, unused.
 * @param pos Hit position, unused.
 * @param hitPart Hit part, unused.
 * @param hitType Hit type, unused.
 * @param direction Hit direction.
 */
void bannerDamage(SpecialProp *p, float damage, void *source, const float *pos,
        int hitPart, int hitType, const float *direction) {
    float *data = (float *)p->data;
    SwingVector axis = swingAxisY;
    SwingVector angle = bannerDamageAngle;
    float directionMultiplier = getSwingDirectionMultiplier(direction, &axis, &angle);
    /* Preserve the float assignment under ee-gcc. */
    float current = data[5];
    float impulse;

    if (p->ry >= 180.0f) {
        impulse = current + (-directionMultiplier * damage * 18.0f);
        data[5] = impulse;
        return;
    }
    impulse = current + (directionMultiplier * damage * 18.0f);
    data[5] = impulse;
}

/**
 * Pushes the lantern swing on both axes when it is hit.
 *
 * @param p Lantern prop.
 * @param damage Damage dealt.
 * @param source Attacker, unused.
 * @param pos Hit position, unused.
 * @param hitPart Hit part, unused.
 * @param hitType Hit type, unused.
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
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axisX, &angle) * damage * scale;
    data[7] += getSwingDirectionMultiplier(direction, &axisZ, &angle) * damage * scale;
}

/**
 * Pushes the chandelier swing on both axes when it is hit.
 *
 * @param p Chandelier prop.
 * @param damage Damage dealt.
 * @param source Attacker, unused.
 * @param pos Hit position, unused.
 * @param hitPart Hit part, unused.
 * @param hitType Hit type, unused.
 * @param direction Hit direction.
 * @note Quirk: the push scale is 24 on US 1.1 and 10 on the other versions.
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
    data = (float *)p->data;
    data[5] += getSwingDirectionMultiplier(direction, &axisX, &angle) * damage * scale;
    data[7] += getSwingDirectionMultiplier(direction, &axisZ, &angle) * damage * scale;
}
extern const float pubSignDamping, pubSignPi;
float weatherCalcWindStrengthInDir(float *pos, int room, float *direction);

/**
 * Swings the pub sign. It adds wind on versions after US 1.1, steps the swing once per frame and
 * rotates the sign.
 *
 * @param p Pub sign prop.
 */
void pubsignPropTick(SpecialProp *p) {
#ifndef VERSION_US_1_1
    float *data = (float *)p->data;
    SwingVector direction = swingAxisY;
#endif
    int frame;

    sceVu0UnitMatrix(p->ob->mtx);
#ifndef VERSION_US_1_1
    data[5] += weatherCalcWindStrengthInDir(&p->x, p->room, &direction.x) * 0.25f * updateframesf;
#endif
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.0f, pubSignDamping, 0.0f);
    }
    matrixRotX(p->ob->mtx + 16, ((float *)p->data)[2] * pubSignPi / 180.0f);
}
extern const float boatSignDamping, boatSignPi;
extern const float gongDamping, gongPi;

/**
 * Swings the boat sign with its damping and rotates it around x.
 *
 * @param p Boat sign prop.
 */
void boatsignPropTick(SpecialProp *p) {
    int frame;
    float *data;

    sceVu0UnitMatrix(p->ob->mtx);
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.0f, boatSignDamping, 90.0f);
    }
    data = (float *)p->data;
    matrixRotX(p->ob->mtx + 16, data[2] * boatSignPi / 180.0f);
}

/**
 * Swings the gong with its damping and rotates it around x.
 *
 * @param p Gong prop.
 */
void gongPropTick(SpecialProp *p) {
    int frame;
    float *data;

    sceVu0UnitMatrix(p->ob->mtx);
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, 3.5f, gongDamping, 20.0f);
    }
    data = (float *)p->data;
    matrixRotX(p->ob->mtx + 16, data[2] * gongPi / 180.0f);
}
extern const float bannerReverseWind, bannerWind, bannerDamping, bannerPi;

/**
 * Swings the banner under wind and rotates it. Wind pushes the other way when the banner faces
 * back.
 *
 * @param p Banner prop.
 * @note Quirk: stiffness is 3 on US 1.1 and 2 on other versions.
 */
void bannerPropTick(SpecialProp *p) {
    float *data = (float *)p->data;
#ifdef VERSION_US_1_1
    SwingVector axis = swingAxisX;
    float stiffness = 3.0f;
#else
    SwingVector axis = swingAxisY;
    float stiffness = 2.0f;
#endif
    float wind = weatherCalcWindStrengthInDir(&p->x, p->room, &axis.x);
    float current = data[5];
    float impulse;
    int frame;

    if (p->ry >= 180.0f) {
        impulse = -wind * bannerReverseWind * updateframesf;
    } else {
        impulse = wind * bannerWind * updateframesf;
    }
    data[5] = current + impulse;
    for (frame = 0; frame < updateframesi; frame++) {
        swingProp(p, 0, stiffness, bannerDamping, 70.0f);
    }
    matrixRotX(p->ob->mtx, ((float *)p->data)[2] * bannerPi / 180.0f);
}
extern const volatile float lanternDamping;
extern const float lanternPi, lanternWind;
void weatherGetWindAtPosition(float *position, int room, float wind[3]);
void matrixRotZXY(float *matrix, float x, float y, float z);

/**
 * Swings the lantern on two axes under wind and applies the angles to its matrix.
 *
 * @param p Lantern prop.
 */
void lanternPropTick(SpecialProp *p) {
    float wind[3];
    float *data = (float *)p->data;
    register int frame __asm__("$18") = 0;
    float windScale;
    const float *angles;

    weatherGetWindAtPosition(&p->x, p->room, wind);
#ifdef VERSION_US_1_1
    windScale = lanternWind;
#else
    windScale = 0.25f;
#endif
    data[5] += wind[0] * windScale * updateframesf;
    data[6] += wind[1] * windScale * updateframesf;
    data[7] += wind[2] * windScale * updateframesf;
    if (updateframesi > 0) {
        register float stiffness __asm__("$f22") = 3.0f;
        register float damping __asm__("$f21") = lanternDamping;
        register float limit __asm__("$f20") = 80.0f;
        register int moreFrames __asm__("$2");

        do {
            swingProp(p, 0, stiffness, damping, limit);
            swingProp(p, 2, stiffness, damping, limit);
            moreFrames = ++frame < updateframesi;
        } while (moreFrames);
    }
    angles = (const float *)p->data;
    matrixRotZXY(p->ob->mtx, angles[2] * lanternPi / 180.0f, 0.0f,
            angles[4] * lanternPi / 180.0f);
}
extern const float chandelierWind, chandelierStiffness, chandelierDamping, chandelierPi;

/**
 * Swings the chandelier on two axes under wind and applies the angles to its matrix.
 *
 * @param p Chandelier prop.
 */
void chandelierPropTick(SpecialProp *p) {
    float wind[3];
    float *data = (float *)p->data;
    float windScale;
    float frameDelta;
    register int frame __asm__("$18") = 0;
    const float *angles;

    weatherGetWindAtPosition(&p->x, p->room, wind);
    windScale = chandelierWind;
    frameDelta = updateframesf;
    data[5] += wind[0] * windScale * frameDelta;
    data[6] += wind[1] * windScale * frameDelta;
    data[7] += wind[2] * windScale * frameDelta;
    if (updateframesi > 0) {
        register float stiffness __asm__("$f22") = chandelierStiffness;
        register float damping __asm__("$f21") = chandelierDamping;
        register float limit __asm__("$f20") = 80.0f;
        register int moreFrames __asm__("$2");

        do {
            swingProp(p, 0, stiffness, damping, limit);
            swingProp(p, 2, stiffness, damping, limit);
            moreFrames = ++frame < updateframesi;
        } while (moreFrames);
    }
    angles = (const float *)p->data;
    matrixRotZXY(p->ob->mtx, angles[2] * chandelierPi / 180.0f, 0.0f,
            angles[4] * chandelierPi / 180.0f);
}

/* The R5900 needs no delay after a zero move to the FPU. */
__asm__(".macro mtc1 source, destination\n"
        ".ifnc \\source,$0\n.error \"unexpected swing zero source\"\n.endif\n"
        ".irp f,0,1,2,3,4,5,6,7\n"
        ".ifc \\destination,$f\\f\n.word 0x44800000 | (\\f << 11)\n.endif\n"
        ".endr\n"
        ".endm");
/**
 * Advances one pendulum step on one axis. It clamps the velocity, adds a restoring force by angle
 * quadrant, wraps the angle and enforces the swing limit.
 *
 * @param p Prop with swing data.
 * @param part Axis index in the swing data.
 * @param stiffness Restoring force scale.
 * @param damping Velocity scale per step.
 * @param limit Largest swing angle in degrees. Zero means no limit.
 * @note Quirk: a local mtc1 macro avoids the delay after a zero move.
 */
void swingProp(SpecialProp *p, int part, float stiffness, float damping, float limit) {
    SwingData *data = (SwingData *)p->data;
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
__asm__(".purgem mtc1");
/**
 * Spins the pole around y at 1.5 degrees per frame.
 *
 * @param p Pole prop.
 */
void polePropTick(SpecialProp *p) {
    p->ry += updateframesf * 1.5f;
    if (p->ry >= 360.0f) {
        p->ry -= 360.0f;
    }
}
__asm__(".pushsection .sdata,\"aw\",@progbits\n"
        ".set electricityRate, motionLiterals + 0x98\n"
        ".set electricityPhaseScale, motionLiterals + 0x9c\n"
        ".set electricityAmplitude, motionLiterals + 0xa0\n"
        ".set electricityLife, motionLiterals + 0xa4\n"
        ".popsection");
extern float electricityRate, electricityPhaseScale, electricityAmplitude;
extern const float electricityLife;
extern int electricityOn[12];
extern float electricityTime[12];
extern float electricityTextureOffset[12];
int newrnd(void);

/* The part pointer uses the three-operand R5900 madd, which the mips4 assembler lacks. */
__asm__(".macro electricityRegister symbol, register\n"
        ".irp n,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31\n"
        ".ifc \\register,$\\n\n.set \\symbol,\\n\n.endif\n"
        ".endr\n"
        ".endm\n"
        ".macro madd rd, rs, rt\n"
        "electricityRegister maddD, \\rd\n"
        "electricityRegister maddS, \\rs\n"
        "electricityRegister maddT, \\rt\n"
        ".word 0x70000000 | (maddS << 21) | (maddT << 16) | (maddD << 11)\n"
        ".endm");
/**
 * Animates the electric arcs. Active arcs get a jittered surface and scrolling texture. Arcs time
 * out at random and new ones start so about four stay on, with a random zap sound.
 *
 * @param p Electricity prop.
 * @note Quirk: the lifetime step is 1/50 s on EU and 1/60 s elsewhere. A local madd macro supplies
 *     the R5900 form.
 */
void electricityPropTick(SpecialProp *p) {
    int count;
    int numOn = 0;
    SpecialObModel *model = p->ob->model;
    const SpecialModelPart *parts = (const SpecialModelPart *)model - model->numparts;
    int i;
    int j;

    for (i = 0; i < p->ob->model->numparts; i++) {
        const SpecialModelPart *part = &parts[i];
        float (*pos)[4];
        float (*st)[4];

        if (electricityOn[i - 1] == 0) {
            continue;
        }
        allocateOverrideChunk(p, i, 1, 3);
        pos = getOverrideChunk(p, i, 1, 1, &count);
        st = getOverrideChunk(p, i, 1, 2, &count);
        if (pos != 0) {
            float *dst = (float *)pos;
            if (st != 0) {
            float g = (float)gameframe;
            float k = 12.0f;
            float rt = electricityRate;
            int upd = updateframesi;
            float time;
            float *dstST;
            const float *src;
            const float *srcST;

            __asm__ volatile("" : "+f"(g), "+f"(k), "+f"(rt), "+r"(upd));
            dstST = (float *)st;
            __asm__ volatile("");
            time = g * k * rt;
            src = (const float *)part->positions;
            srcST = (const float *)part->vertices;
            if (upd) {
                electricityTextureOffset[i - 1] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
            }
            for (j = 0; j < count; j++) {
                int a = (int)((src[2] * 8.0f + time) * electricityPhaseScale + 0.5f);
                int b = (int)((src[0] * 8.0f + time) * electricityPhaseScale + 0.5f);
                float sinA = g_SinTable[b & 2047] * electricityAmplitude;
                float sinB = g_SinTable[(a + 512) & 2047] * electricityAmplitude;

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
            if (updateframesi && (float)(unsigned int)newrnd() * 2.3283064e-10f / updateframesf * electricityLife + electricityLife <= *t) {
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
            soundStartRange(18, &p->x, 0, 25.0f);
            break;
        case 1:
            soundStartRange(19, &p->x, 0, 25.0f);
            break;
        case 2:
            soundStartRange(20, &p->x, 0, 25.0f);
            break;
        }
    }
}
__asm__(".purgem madd\n.purgem electricityRegister");
extern const float outerWheelRate;
extern const float outerWheelPhaseScale;
extern const float outerWheelHeight;
extern const float outerWheelAmplitude;
extern const float spaceship3Rate;
extern const float spaceship3PhaseScale;
extern const float bigshipRate;
extern const float bigshipPhaseScale;
extern const float bigshipAmplitude;

/* The compatibility pass adds a delay after mfc1 that these R5900 casts do not need. */
__asm__(".macro nop\n.endm");

/**
 * Bobs the outer wheel up and down on a sine wave.
 *
 * @param p Wheel prop.
 */
void outerwheelsPropTick(SpecialProp *p) {
    float phase = (float)gameframe * outerWheelRate * outerWheelPhaseScale;
    float base = p->baseY + outerWheelHeight;
    int index = (int)(phase + 0.5f) & 2047;
    p->y = base + g_SinTable[index] * outerWheelAmplitude;
}
extern const float innerWheelRate, innerWheelAmplitude, innerWheelPhaseScale;

/**
 * Bobs the inner wheel on a sine wave with the phase set by its height and the direction set by
 * the height sign.
 *
 * @param p Wheel prop.
 */
void innerwheelsPropTick(SpecialProp *p) {
    float base = p->baseY;
    float height = base;
    float direction = 1.0f;
    float frame = gameframe * 2.5f;
    float phase;
    int index;

    if (base < 0.0f) {
        height = -base;
        direction = -1.0f;
    }
    phase = height * 3.5f + frame * innerWheelRate;
    index = (int)(phase * innerWheelPhaseScale + 0.5f) & 2047;
    p->y = base + g_SinTable[index] * innerWheelAmplitude * direction;
}
__asm__(".purgem nop");
int newrnd(void);
void allocateOverrideChunk(SpecialProp *p, int part, int stream, int buffer);
float (*getOverrideChunk(SpecialProp *p, int part, int stream, int buffer, int *count))[4];

/**
 * Moves the first spaceship on slow sine paths, rolls it and scrolls its texture. The roll scale
 * is picked at random when the roll swings through zero.
 *
 * @param p Spaceship prop.
 */
void spaceship1PropTick(SpecialProp *p) {
    float frame = (float)gameframe;
    float *data;
    int ix, iy, iz;
    float rz;
    float previous;
    const float *old;
    SpecialObModel *model;
    const Spaceship1Part *part;
    float (*chunk)[4];
    int count;

    ix = (int)(frame * 0.1f * 325.94931f + 0.5f) & 2047;
    iy = (int)(frame * 0.15f * 325.94931f + 0.5f) & 2047;
    data = (float *)p->data;
    model = p->ob->model;
    part = (const Spaceship1Part *)model - model->numparts;
    p->x = p->baseX + g_SinTable[ix] * 0.07f * data[8];
    old = &g_SinTable[(int)((float)(gameframe - updateframesi) * 0.04f * 325.94931f + 0.5f) & 2047];
    p->y = p->baseY + g_SinTable[iy] * 0.09f * data[8];
    iz = (int)(frame * 0.04f * 325.94931f + 0.5f) & 2047;
    p->z = p->baseZ + g_SinTable[iz] * 1.5f * data[8];
    rz = g_SinTable[iz];
    *(volatile float *)&p->rz = rz;
    previous = *old;
    if (rz <= 0.0f) {
        if (previous > 0.0f) {
            data[8] = (float)(unsigned int)newrnd() * 2.3283064e-10f;
        }
    }
    p->rz *= data[8];
    allocateOverrideChunk(p, 0, 1, 2);
    chunk = getOverrideChunk(p, 0, 1, 2, &count);
    if (chunk != 0) {
        float (*destination)[4] = chunk;
        const float (*source)[4] = part->vertices;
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
 * Moves the second spaceship on three slow sine paths.
 *
 * @param p Spaceship prop.
 */
void spaceship2PropTick(SpecialProp *p) {
    p->x = p->baseX + g_SinTable[(int)(gameframe * 0.005f * 325.94931f + 0.5f) & 2047] * 3.0f;
    p->y = p->baseY + g_SinTable[(int)(gameframe * 0.003f * 325.94931f + 0.5f) & 2047];
    p->z = p->baseZ + g_SinTable[(int)(gameframe * 0.01f * 325.94931f + 0.5f) & 2047] * 10.0f;
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.00f8_0124.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.00f4_0120.s\"");
#endif
__asm__(".macro nop\n.endm");
/**
 * Bobs the third spaceship up and down on a sine wave.
 *
 * @param p Spaceship prop.
 */
void spaceship3PropTick(SpecialProp *p) {
    float phase = (float)gameframe * spaceship3Rate * spaceship3PhaseScale;
    int index = (int)(phase + 0.5f) & 2047;
    p->y = p->baseY + g_SinTable[index] * spaceship3Rate;
}

/**
 * Bobs the big ship up and down on a sine wave.
 *
 * @param p Ship prop.
 */
void bigshipPropTick(SpecialProp *p) {
    float phase = (float)gameframe * bigshipRate * bigshipPhaseScale;
    int index = (int)(phase + 0.5f) & 2047;
    p->y = p->baseY + g_SinTable[index] * bigshipAmplitude;
}
__asm__(".purgem nop");
extern float greenWaveRate, greenWavePhaseScale, greenWaveRadius, greenWaveAmplitude;

/* Preserve the R5900 square root and the cast schedule. */
__asm__(".macro sqrt.s destination, source\n.word 0,0,0x460c01c4\n.endm\n"
        ".macro nop\n.endm");
/**
 * Ripples the green thing vertices outward from its center with a radial sine wave.
 *
 * @param p Green thing prop.
 * @note Quirk: heavy register pinning and a custom sqrt.s encoding keep the original code.
 */
void greenthingPropTick(SpecialProp *p) {
    register SpecialObModel *model __asm__("$3") = p->ob->model;
    register unsigned int partBytes __asm__("$2") = model->numparts * sizeof(SpecialModelPart);
    register const SpecialModelPart *part __asm__("$18");
    register float (*destination)[3] __asm__("$17");
    void *override;
    int count;
    register int i __asm__("$18");

    __asm__("" : "+r"(model), "+r"(partBytes));
    part = (const SpecialModelPart *)((const unsigned char *)model - partBytes);
    __asm__("" : "+r"(part));
    allocateOverrideChunk(p, 0, 1, 1);
    override = getOverrideChunk(p, 0, 1, 1, &count);
    if (override != 0) {
        register const float (*source)[3] __asm__("$16") = part->positions;
        register int more __asm__("$4");
        register unsigned int sineBase __asm__("$19");
        destination = override;
        __asm__("" : "+r"(source), "+r"(destination));
        if (count <= 0) {
            return;
        }
        i = 0;
        __asm__("lui %0,%%hi(g_SinTable)" : "=r"(sineBase));
        do {
            float x = (*source)[0];
            float z = (*source)[2];
            float radius = sqrtf(x * x + z * z);
            register float phase __asm__("$f0");
            float sinusoid;
            register float timePhase __asm__("$f1");
            register float rate __asm__("$f2");
            register float displacement __asm__("$f2");
            register float y __asm__("$f3");
            register float scale __asm__("$f4");
            register float rounding __asm__("$f5");
            register float amplitude __asm__("$f6");
            register const float *sineTable __asm__("$3");
            int index;

            timePhase = (float)gameframe;
            __asm__("lwc1 %0,%1" : "=f"(rate) : "m"(greenWaveRate), "f"(timePhase));
            __asm__("add.s %0,%1,%1" : "=f"(phase) : "f"(radius), "f"(rate));
            __asm__("lwc1 %0,%1" : "=f"(scale) : "m"(greenWavePhaseScale), "f"(phase));
            __asm__("li.s %0,0.5" : "=f"(rounding) : "f"(timePhase), "f"(rate), "f"(phase), "f"(scale));
            __asm__("addiu %0,%2,%%lo(g_SinTable)" : "=r"(sineTable), "+f"(timePhase) : "r"(sineBase), "f"(rounding));
            timePhase *= rate;
            __asm__("" : "+f"(x) : "f"(timePhase));
            (*destination)[0] = x;
            displacement = greenWaveRadius;
            __asm__("" : "+f"(displacement), "+r"(i));
            i++;
            __asm__("lwc1 %0,%1" : "=f"(amplitude) : "m"(greenWaveAmplitude), "r"(i));
            more = i < count;
            __asm__("" : "+r"(more), "+f"(phase), "+f"(amplitude));
            phase += timePhase;
            __asm__("lwc1 %0,%2" : "=f"(y), "+f"(displacement) : "m"((*source)[1]), "f"(phase));
            displacement -= radius;
            __asm__("" : "+r"(source) : "f"(displacement));
            source++;
            __asm__("" : "+f"(scale), "+f"(rounding), "+f"(amplitude) : "r"(source));
            __asm__("" : "+f"(y), "+f"(displacement));
            index = (int)(phase * scale + rounding) & 2047;
            sinusoid = sineTable[index];
            (*destination)[2] = z;
            (*destination)[1] = y - displacement * ((sinusoid + rounding) * amplitude);
            destination++;
        } while (more);
    }
}
__asm__(".purgem nop\n.purgem sqrt.s");
extern const volatile float fastWaterfallScroll, slowWaterfallScroll;

/* specialPropTick dispatches the two waterfall modes, 0 and 1. */
/**
 * Scrolls the waterfall texture vertically. The scroll wraps at 1.
 *
 * @param p Waterfall prop.
 * @param mode 0 for the fast scroll, 1 for the slow scroll.
 * @note Quirk: the US 1.1 build keeps a goto layout for the original register use.
 */
void waterfallPropTick(SpecialProp *p, int mode) {
    float *data = (float *)p->data;
    SpecialObModel *model = p->ob->model;
    const SpecialModelPart *part = (const SpecialModelPart *)model - model->numparts;
    float (*destination)[4];
    int count;
#ifdef VERSION_US_1_1
    register float speed __asm__("$f20");
#else
    register float speed __asm__("$f2");
#endif
    register float frames __asm__("$f0");
    register float current __asm__("$f1");
    register float increment __asm__("$f0");
    register float wrap __asm__("$f2");
    register float nextScroll __asm__("$f0");

    allocateOverrideChunk(p, 0, 1, 2);
    destination = getOverrideChunk(p, 0, 1, 2, &count);
    if (destination != 0) {
        const float (*source)[4] = part->vertices;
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
    if (mode == 0) {
        goto fast;
    }
    frames = updateframesf;
    if (mode == 1) {
        goto slow;
    }
    /* The dispatcher supplies modes 0 and 1. Keep the original fallback register. */
    __asm__ ("" : "=f" (speed));
    current = data[10];
    goto scroll;
fast:
    speed = fastWaterfallScroll;
    frames = updateframesf;
    goto loadScroll;
slow:
    speed = slowWaterfallScroll;
loadScroll:
#else
    speed = slowWaterfallScroll;
    frames = updateframesf;
    if (mode == 0) {
        speed = fastWaterfallScroll;
        __asm__ ("" : "+f" (speed) : "f" (frames));
    }
#endif
    current = data[10];
#ifdef VERSION_US_1_1
scroll:
#endif
    __asm__ ("" : "+f" (speed) : "f" (current));
    increment = frames * speed;
#ifdef VERSION_US_1_1
    /* Keep the product ahead of the wrap threshold load. */
    __asm__ ("li.s %0,1.0" : "=f" (wrap) : "f" (increment));
#else
    wrap = 1.0f;
    __asm__ ("" : "+f" (wrap) : "f" (increment));
#endif
    nextScroll = current + increment;
    __asm__ ("" : "+f" (nextScroll));
    data[10] = nextScroll;
    if (nextScroll > wrap) {
        nextScroll -= wrap;
        __asm__ ("" : "+f" (nextScroll));
        data[10] = nextScroll;
    }
}

extern int lvnumplayers;
extern int numactivechars;
extern float hologramAlpha;
extern HologramChr *chrinfo;
float sqrtf(float value);

__asm__(".macro sqrt.s destination, source\n.word 0x460c0004\n.endm");
/**
 * Fades the hologram in when a live character is within 8 units and out otherwise, writes the
 * alpha into the vertex colors and spins the prop.
 *
 * @param p Hologram prop.
 */
void hologramPropTick(SpecialProp *p) {
    int i;
    int near = 0;
    unsigned int alpha;
    SpecialObModel *model;
    const SpecialModelPart *part;
    float level;
    int k;

    for (i = 0; i < lvnumplayers + numactivechars; i++) {
        float dx, dz;

        if (chrinfo[i].state == 8192 || chrinfo[i].state == 0) {
            continue;
        }
        dx = chrinfo[i].prop->x - p->x;
        dz = chrinfo[i].prop->z - p->z;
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
    part = (const SpecialModelPart *)model - model->numparts;
    for (k = 0; k < p->ob->model->numparts; k++) {
        unsigned int *source;
        unsigned int *colors;
        int count;
        int j;
        const SpecialModelPart *current = &part[k];

        allocateOverrideChunk(p, 0, 1, 4);
        colors = (unsigned int *)getOverrideChunk(p, 0, 1, 4, &count);
        source = (unsigned int *)current->colors;
        for (j = 0; j < count; j++) {
            unsigned int color = *source++;

            *colors++ = (color & 0xffffff) | ((color & 0xff) + (alpha << 24));
        }
    }
    p->ry = p->rx = (float)gameframe * 0.6f;
}
__asm__(".purgem sqrt.s");
/**
 * Applies the shared hologram alpha to the laser colors, sweeps its angle and pulses its scale.
 *
 * @param p Laser prop.
 */
void laserPropTick(SpecialProp *p) {
    unsigned int alpha = (unsigned int)(hologramAlpha * 127.0f);
    SpecialObModel *model = p->ob->model;
    const SpecialModelPart *part = (const SpecialModelPart *)model - model->numparts;
    int k;
    float t;

    for (k = 0; k < p->ob->model->numparts; k++) {
        unsigned int *source;
        unsigned int *colors;
        int count;
        int j;
        const SpecialModelPart *current = &part[k];

        allocateOverrideChunk(p, 0, 1, 4);
        colors = (unsigned int *)getOverrideChunk(p, 0, 1, 4, &count);
        source = (unsigned int *)current->colors;
        for (j = 0; j < count; j++) {
            unsigned int color = *source++;

            *colors++ = (color & 0xffffff) | ((color & 0xff) + (alpha << 24));
        }
        for (j = 0; j < current->count; j++) {
        }
    }
    t = (float)gameframe * 0.6f;
    p->rx = g_SinTable[(int)(t * 3.1415927f / 180.0f * 325.94931f + 0.5f) & 2047] * 70.0f;
    matrixScaleSet(p->ob->mtx, 1.0f,
            g_SinTable[(int)((t + t + 135.0f) * 3.1415927f / 180.0f * 325.94931f + 0.5f) & 2047] * 0.25f + 0.75f,
            1.0f);
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/prop/special.c.0/lit4.013c_0140.s\"");
#else
__asm__(".include \"asm/data/prop/special.c.0/lit4.0138_013c.s\"");
#endif

float cosf(float x);

__asm__(".macro sqrt.s destination, source\n.word 0x460c0004\n.endm");
/* The R5900 needs no delay after a zero move to the FPU. */
__asm__(".macro mtc1 source, destination\n"
        ".ifnc \\source,$0\n.error \"unexpected lift zero source\"\n.endif\n"
        ".irp f,0,1,2,3,4,5,6,7\n"
        ".ifc \\destination,$f\\f\n.word 0x44800000 | (\\f << 11)\n.endif\n"
        ".endr\n"
        ".endm");
/**
 * Runs the lift. Once a player stands near, it eases between the base and target positions with a
 * cosine curve and holds at each end.
 *
 * @param p Lift prop.
 * @note Quirk: the time step is 1/50 s on EU and 1/60 s elsewhere.
 */
void liftPropTick(SpecialProp *p) {
    LiftData *data = (LiftData *)p->data;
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
        data->time += step;
        delta[0] = data->target[0] - p->baseX;
        delta[1] = data->target[1] - p->baseY;
        delta[2] = data->target[2] - p->baseZ;
        if (data->time > 11.0f) {
            data->time = -3.0f;
        }
        t = data->time;
        if (t < 0.0f) {
            p->x = p->baseX;
            p->y = p->baseY;
            p->z = p->baseZ;
        } else if (t >= 4.0f && t < 7.0f) {
            p->x = data->target[0];
            p->y = data->target[1];
            p->z = data->target[2];
        } else if (t >= 0.0f && t < 4.0f) {
            float k = 1.0f - (cosf(t * 0.25f * 3.141592653589793) + 1.0f) * 0.5f;

            p->x = p->baseX + delta[0] * k;
            p->y = p->baseY + delta[1] * k;
            p->z = p->baseZ + delta[2] * k;
        } else if (t >= 7.0f) {
            float k = (cosf((t - 7.0f) * 0.25f * 3.141592653589793) + 1.0f) * 0.5f;

            p->x = p->baseX + delta[0] * k;
            p->y = p->baseY + delta[1] * k;
            p->z = p->baseZ + delta[2] * k;
        }
    } else {
        for (i = 0; i < lvnumplayers; i++) {
            float dx, dz;

            if (chrinfo[i].state == 8192 || chrinfo[i].state == 0) {
                continue;
            }
            dx = chrinfo[i].prop->x - p->x;
            dz = chrinfo[i].prop->z - p->z;
            if (sqrtf(dx * dx + dz * dz) < 1.0f) {
                data->moving = 1;
            }
        }
    }
}
__asm__(".purgem sqrt.s\n.purgem mtc1");

/**
 * Colors the planet vertices with a gradient from the spawn data and sets its vertical scale.
 *
 * @param p Planet spawn prop.
 */
void planetspawnPropTick(SpecialProp *p) {
    SpecialObModel *model = p->ob->model;
    PlanetSpawnData *data = (PlanetSpawnData *)p->data;
    const SpecialModelPart *part = (const SpecialModelPart *)model - model->numparts;
    unsigned int *chunk;
    int count;

    allocateOverrideChunk(p, 0, 1, 4);
    chunk = (unsigned int *)getOverrideChunk(p, 0, 1, 4, &count);
    if (chunk != 0) {
        unsigned int *colors = chunk;
        const float (*source)[3] = part->positions;
        int i;
        float topA = data->topA;
        float topB = data->topB;

        for (i = 0; i < count; i++) {
            float high = (*source)[1] * 0.25f;
            float low = 1.0f - high;
            unsigned char alpha = (unsigned int)((topA * high + topB * low) * 127.0f);
            float redF = (low * data->redLow + high * data->redHigh) * 127.0f;
            float greenF = (low * data->greenLow + high * data->greenHigh) * 127.0f;
            float blueF = (low * data->blueLow + high * data->blueHigh) * 127.0f;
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
    matrixScaleSet(p->ob->mtx, 1.0f, data->scale, 1.0f);
}

/**
 * Does nothing. The second planet spawn needs no per frame work.
 *
 * @param p Planet spawn prop, unused.
 */
void planetspawn2PropTick(SpecialProp *p) {
}

/**
 * Scales every part from the spawn data and spins the prop on x and y.
 *
 * @param p Rotating spawn prop.
 */
void rotatespawnPropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->data;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx + i * 16, d[11], d[11], d[11]);
    }
    p->rx += updateframesf * 8.0f;
    p->ry += updateframesf * 8.0f;
}
/**
 * Spins the blast spawn on y and scales every part from the spawn data.
 *
 * @param p Blast spawn prop.
 */
void blastspawnPropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->data;
    p->ry += updateframesf * 10.0f;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx + i * 16, d[12], d[11], d[12]);
    }
}
extern const float ringSpawnWidth;

/**
 * Scales every ring part with a fixed width and spawn height and spins the ring on y.
 *
 * @param p Ring spawn prop.
 */
void ringspawnPropTick(SpecialProp *p) {
    int i = 0;
    float *data = (float *)p->data;
    if (p->ob->model->numparts > 0) {
        float width = ringSpawnWidth;
        for (i = 0; i < p->ob->model->numparts; i++) {
            matrixScaleSet(p->ob->mtx + i * 16, width, data[11], width);
        }
    }
    p->ry += updateframesf * 6.0f;
}
/**
 * Scales the dome parts by the spawn height and turns the dome slowly on y.
 *
 * @param p Splitter dome prop.
 */
void splitterdomePropTick(SpecialProp *p) {
    int i;
    float *d = (float *)p->data;
    for (i = 0; i < p->ob->model->numparts; i++) {
        matrixScaleSet(p->ob->mtx + i * 16, 1.0f, d[11], 1.0f);
    }
    p->ry -= updateframesf * 2.0f;
}
/**
 * Scrolls the torch flame texture, wraps the scroll back into range and turns the torch.
 *
 * @param p Tomb torch prop.
 */
void tombtorchPropTick(SpecialProp *p) {
    float *data = (float *)p->data;
    SpecialObModel *model = p->ob->model;
    const SpecialModelPart *part = (const SpecialModelPart *)model - model->numparts + 1;
    float (*destination)[4];
    int count;
    float nextScroll;

    allocateOverrideChunk(p, 1, 1, 2);
    destination = getOverrideChunk(p, 1, 1, 2, &count);
    if (destination != 0) {
        const float (*source)[4] = part->vertices;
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
    p->ry += 0.5f;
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
 * Dispatches the per frame update of a special prop by its id.
 *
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
