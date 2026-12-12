/* TimeSplitters (USA) v2.00, fx/specialfx.c. */

void specialfxRestart(void);
void spawnfxTick(void);
void specialfxGroupsTick(void);

typedef struct {
    unsigned char pad0[8];
    int type;
} SpecialFxProp;

typedef struct {
    int type;
    unsigned char pad4[8];
    float pos[3];
    float dir[3];
    float vel[3];
    float time;
    unsigned char pad34[4];
    SpecialFxProp *props[4];
    void *particles[2];
    unsigned char pad50[12];
} SpecialFxGroup;

void propDelete(SpecialFxProp *p);
void specialPropDelete(SpecialFxProp *p);
void propDeleteCorpse(SpecialFxProp *p);
void particleFree(void *p);

extern SpecialFxGroup fxgroups[];
extern const char tsElectricTexture[];
extern const char tsBlastTexture[];
void propAddPreLoad(int type);
void preloadAddTexName(const char *name, int flags);
typedef struct {
    int type;
    unsigned char pad[28];
} SpawnFxGroup;

typedef struct {
    unsigned char pad[20];
    int texnum;
} SpecialFxTexture;

extern SpawnFxGroup spawngroups[];
extern int tselecnum;
extern int tsblastnum;
SpecialFxTexture *preloadGetTexName(const char *name);
void *memset(void *dest, int value, unsigned int size);
typedef struct {
    float x, y, z;
} SpecialFxVector;

extern const SpecialFxVector outdoorsDirection;
int bgLineTest(int room, SpecialFxVector *start, SpecialFxVector *end, int type,
    float *distance, float *normal, int index, int flags, int arg8, int arg9);
void specialfxTimeSplitterHandsGfx(int idx);
void *bgGetWalls(int room);
float DistFromWallSq(SpecialFxVector *pos, void *wall, int a2, float a3, float a4);
void specialfxTimeSplitterRadiusGfx(int idx);

__asm__(".include \"asm/data/fx/specialfx.c.0/data.s\"");
#ifdef VERSION_US_1_1
__asm__(".pushsection .rodata,\"a\",@progbits\n.set outdoorsDirection, . + 0x150\n.popsection");
#else
__asm__(".pushsection .rodata,\"a\",@progbits\n.set outdoorsDirection, . + 0x170\n.popsection");
#endif
__asm__(".pushsection .rodata,\"a\",@progbits\n.set tsElectricTexture, .\n.set tsBlastTexture, . + 0x20\n.popsection");
__asm__(".include \"asm/data/fx/specialfx.c.0/rodata.s\"");
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/fx/specialfx.c.0/lit4.0000_00ac.s\"");
#else
/* The last word, 1.2f, is the constant specialfxCalcDistSqFromWall loads; the compiler emits it there. */
__asm__(".include \"asm/data/fx/specialfx.c.0/lit4.0000_00b0.s\"");
#endif
__asm__(".include \"asm/data/fx/specialfx.c.0/sbss.s\"");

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
void specialfxRestart(void) {
    int i;
    memset(fxgroups, 0, 56 * sizeof(*fxgroups));
    for (i = 55; i >= 0; i--) {
        fxgroups[i].type = -1;
    }
    __asm__ volatile(".set push\n.set noreorder\n.set pop");
    memset(spawngroups, 0, 14 * sizeof(*spawngroups));
    for (i = 13; i >= 0; i--) {
        spawngroups[i].type = -1;
    }
    __asm__ volatile(".set push\n.set noreorder\n.set pop");
    tselecnum = preloadGetTexName(tsElectricTexture)->texnum;
    tsblastnum = preloadGetTexName(tsBlastTexture)->texnum;
}
void specialfxReset(void) {
    specialfxRestart();
}

void specialfxFree(int idx);
void specialfxEnd(void) {
    int i;
    for (i = 0; i < 56; i++) {
        specialfxFree(i);
    }
}
__asm__(".include \"asm/fn/specialfxCreate.s\"");
void *specialfxCreate(int type, const float *pos, const float *dir, const float *vel,
    int room, int owner, void *arg, int group);

void *specialfxNew(int type, const float *pos, const float *dir, const float *vel,
    int room, int owner, void *arg) {
#ifndef VERSION_US_1_1
    register void *effect __asm__("$17") = 0;
#else
    void *effect;
#endif
    int group = -1;
    register int slot __asm__("$3") = 0;
    int i;
    SpecialFxGroup *entry = fxgroups;
#ifndef VERSION_US_1_1
    __asm__("" : : "r"(entry));
    __asm__("" : "+r"(effect));
    slot = (int)effect;
#endif

    do {
        __asm__("" : "+r"(slot), "+r"(entry));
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
__asm__(".include \"asm/fn/quadRenderAligned.s\"");
__asm__(".include \"asm/fn/specialfxTimeSplitterRadiusGfx.s\"");
__asm__(".include \"asm/fn/specialfxTimeSplitterHandsGfx.s\"");
typedef struct {
    unsigned char pad[1764];
    void *viewMatrix;
} SpecialFxPlayer;

extern SpecialFxPlayer *currentplayer;
void quadRenderAligned(int texture, void *matrix, float points[4][4], int width, int height,
    unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3, float u, float v);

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
        quadRenderAligned(tsblastnum, currentplayer->viewMatrix, points, 128, 128,
            color, color, color, color, 0.0f, 0.0f);
    }
}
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
__asm__(".include \"asm/fn/spawnfxTick.s\"");
__asm__(".include \"asm/fn/specialfxBlastShardTick.s\"");
__asm__(".include \"asm/fn/specialfxOccasionalRocketSmokeTick.s\"");
__asm__(".include \"asm/fn/specialfxPlanetSpawnTick.s\"");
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
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/fx/specialfx.c.0/lit4.00b0_00f0.s\"");
#else
__asm__(".include \"asm/data/fx/specialfx.c.0/lit4.00b4_00fc.s\"");
#endif
__asm__(".include \"asm/fn/specialfxRotateSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxBlastSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxRingSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxSphereSpawnTick.s\"");
__asm__(".include \"asm/fn/specialfxPickupSpawnTick.s\"");
#ifndef TS_TICK_DECLS
#define TS_TICK_DECLS
void *ts_particleNewStream(void *owner, int type, float *pos, int flag, float f, int rate) __asm__("particleNewStream");
void particleUpdatePos(void *p, float *pos);
void particleUpdateRate(void *p, float rate);
extern unsigned int newrnd(void);
extern int updateframesi;
typedef struct {
    unsigned char pad0[52];
    float rnd;
    unsigned char pad38[92 - 56];
} TsGroup;
#endif
void specialfxTimesplitterRadiusTick(int idx) {
    if (fxgroups[idx].time >= 1.5f && fxgroups[idx].time < 2.0f && !fxgroups[idx].particles[0] && !fxgroups[idx].particles[1]) {
        fxgroups[idx].particles[0] = ts_particleNewStream(&fxgroups[idx].particles[0], 21, fxgroups[idx].dir, 0, 0.0f, 20);
        fxgroups[idx].particles[1] = ts_particleNewStream(&fxgroups[idx].particles[1], 21, fxgroups[idx].vel, 0, 0.0f, 20);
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
        SpecialFxGroup *tsg = fxgroups;
        char *tsb;
        unsigned int tsr;
        int tso;
        tsr = newrnd();
        {
        register int tsv __asm__("$3") = idx * 92;
        register char *tsw __asm__("$2") = (char *)fxgroups;
        register float *tsa __asm__("$4");
        tsw += 52;
        tsa = (float *)(tsv + tsw);
        *tsa = (float)tsr * 2.3283064e-10f;
        }
        (void)0;
    }
}
#ifndef TS_TICK_DECLS
#define TS_TICK_DECLS
void *ts_particleNewStream(void *owner, int type, float *pos, int flag, float f, int rate) __asm__("particleNewStream");
void particleUpdatePos(void *p, float *pos);
void particleUpdateRate(void *p, float rate);
extern unsigned int newrnd(void);
extern int updateframesi;
typedef struct {
    unsigned char pad0[52];
    float rnd;
    unsigned char pad38[92 - 56];
} TsGroup;
#endif
void specialfxTimesplitterHandsTick(int idx) {
    if (fxgroups[idx].time >= 1.5f && fxgroups[idx].time < 2.0f && !fxgroups[idx].particles[0] && !fxgroups[idx].particles[1]) {
        fxgroups[idx].particles[0] = ts_particleNewStream(&fxgroups[idx].particles[0], 20, fxgroups[idx].dir, 0, 0.0f, 40);
        fxgroups[idx].particles[1] = ts_particleNewStream(&fxgroups[idx].particles[1], 20, fxgroups[idx].vel, 0, 0.0f, 40);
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
        SpecialFxGroup *tsg = fxgroups;
        char *tsb;
        unsigned int tsr;
        int tso;
        tsr = newrnd();
        {
        register int tsv __asm__("$3") = idx * 92;
        register char *tsw __asm__("$2") = (char *)fxgroups;
        register float *tsa __asm__("$4");
        tsw += 52;
        tsa = (float *)(tsv + tsw);
        *tsa = (float)tsr * 2.3283064e-10f;
        }
        (void)0;
    }
}
__asm__(".include \"asm/fn/specialfxGroupsTick.s\"");
void specialfxTick(void) {
    spawnfxTick();
    specialfxGroupsTick();
}

__asm__(".include \"asm/fn/specialfxNewSpawn.s\"");
void specialfxFreeSpawn(int *p) {
    if (p != 0) {
        *p = -1;
    }
}

int specialfxIsOutdoors(SpecialFxVector *position, int room) {
    SpecialFxVector direction = outdoorsDirection;
    return !bgLineTest(room, position, &direction, 1, 0, 0, 0, 4089, 0, 0);
}
#ifndef VERSION_US_1_1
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
            d = DistFromWallSq(pos, w, 0, 1.2f, 4.0f);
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
#endif
__asm__(".include \"asm/fn/specialfxIsSpace.s\"");
__asm__(".include \"asm/fn/specialfxGetBestSpawnType.s\"");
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
