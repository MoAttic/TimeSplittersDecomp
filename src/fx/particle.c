/* TimeSplitters (USA) v2.00, fx/particle.c. */

typedef struct ParticleList {
    unsigned char pad0[8];
    unsigned int flags;
    unsigned char padc[16];
    float x, y, z;
    unsigned char pad28[4];
    int rate;
    int viewmask;
    float fade;
    unsigned char pad38[12];
    struct ParticleList *next;
} ParticleList;

int particleGetNum(int n);

typedef struct {
    char *name;
    unsigned char pad[12];
} ParticleTex;

extern ParticleTex particletextures[];
extern ParticleList *freepgroups;
extern ParticleList *usedpgroups[];
void preloadAddTexName(char *name, int flag);

typedef struct {
    unsigned char pad0[12];
    float radius;
    unsigned char pad10[12];
    float pos[3];
    unsigned char pad28[932 - 40];
    int arg6;
    float vec936[3];
    float vec948[3];
    int arg9;
    int arg4;
} ParticleExp;

extern int *currentplayer;
extern int restart;
extern void *pgroups;

float particleGetScale(void);
int ilinkGetNumLocalPlayers(void);
void *memAlloc(int size, int align);
void particleRestart(void);
void explosionDamage(int arg4, float *pos, int arg6, float *v936, float *v948, int arg9, float radius);

__asm__(".include \"asm/data/fx/particle.c.0/data.s\"");
__asm__(".include \"asm/data/fx/particle.c.0/rodata.s\"");
__asm__(".include \"asm/data/fx/particle.c.0/lit4.0000_0034.s\"");
__asm__(".include \"asm/data/fx/particle.c.0/sdata.s\"");
#if !defined(VERSION_US_1_1) && !defined(VERSION_EU)
__asm__(".include \"asm/data/fx/particle.c.0/sdata.p1.s\"");
#endif
__asm__(".include \"asm/data/fx/particle.c.0/sbss.s\"");
__asm__(".include \"asm/data/fx/particle.c.0/bss.s\"");

float particleGetScale(void) {
    switch (ilinkGetNumLocalPlayers()) {
    case 1:
        return 1.0f;
    case 2:
        return 0.5f;
    case 3:
    case 4:
        return 0.25f;
    }
    return 1.0f;
}
int particleGetNum(int n) {
    return (int)(particleGetScale() * n);
}
void particlePreload(void) {
    int i;
    for (i = 0; i < 11; i++) {
        preloadAddTexName(particletextures[i].name, 0);
    }
}
typedef struct PRGroup {
    int type;
    unsigned char pad4[52];
    int unk38;
    int unk3c;
    struct PRGroup *prev;
    struct PRGroup *next;
    unsigned char pad48[6048 - 72];
} PRGroup;
typedef struct {
    char *name;
    int pad4[2];
    int tex;
} PRTex;
typedef struct {
    int pad0[5];
    int tex;
} PRTexName;
extern PRTex prtextures[] __asm__("particletextures");
extern int usedpgroupSizes[];
extern int sparktexnum, spritesparktexnum, explosiontexnum, tracertexnum, raytexnum, smoketexnum, gunsparktexnum;
PRTexName *preloadGetTexName(char *name);
void *memset(void *s, int c, unsigned int n);
void particleRestart(void)
{
    int i, j, k;
    PRGroup *pg;
    PRGroup *last;
    memset(pgroups, 0, 0x93a80);
    pg = pgroups;
    last = &pg[99];
    for (i = 0; i < 100; i++) {
        pg[i].type = -1;
        pg[i].unk3c = 0;
        pg[i].unk38 = 0;
        if (i == 0) {
            pg[0].prev = 0;
        } else {
            pg[i].prev = &pg[i - 1];
        }
        if (i == 99) {
            last->next = 0;
        } else {
            pg[i].next = &pg[i + 1];
        }
    }
    freepgroups = pgroups;
    for (j = 0; j < 16; j++) {
        usedpgroups[j] = 0;
        usedpgroupSizes[j] = 0;
    }
    for (k = 0; k < 11; k++) {
        prtextures[k].tex = preloadGetTexName(prtextures[k].name)->tex;
    }
    spritesparktexnum = prtextures[2].tex;
    explosiontexnum = prtextures[4].tex;
    tracertexnum = prtextures[7].tex;
    raytexnum = prtextures[6].tex;
    sparktexnum = prtextures[1].tex;
    smoketexnum = prtextures[0].tex;
    gunsparktexnum = prtextures[1].tex;
}
void particleReset(void) {
    pgroups = memAlloc(0x93a80, 1);
    particleRestart();
}
void particleEnd(void) {
    if (!restart) {
        pgroups = 0;
    }
}
void particleprintlist(ParticleList *p) {
    while (p != 0) {
        p = p->next;
    }
}

#ifndef VERSION_US_1_1
void particleprintsizes(void) {
    int i;
    for (i = 0; i < 16; i++) {
    }
}
#endif
typedef struct PFree {
    int type;
    unsigned char pad4[16];
    struct PFree **owner;
    unsigned char pad18[36];
    struct PFree *link;
    struct PFree *prev;
    struct PFree *next;
} PFree;
void enemyRemoveFromExplosionList(void *p);
void particleFree(ParticleList *pl) {
    PFree *p = (PFree *)pl;
    if (p == 0 || p->type == -1) {
        return;
    }
    if (p->type == 12) {
        enemyRemoveFromExplosionList(p);
    }
    if (p->owner) {
        *p->owner = 0;
    }
    p->owner = 0;
    if (p->next) {
        p->next->prev = p->prev;
    }
    if (p->prev) {
        p->prev->next = p->next;
    }
    if (p->prev == 0) {
        usedpgroups[p->type] = (ParticleList *)p->next;
    }
    usedpgroupSizes[p->type]--;
    p->prev = 0;
    p->next = (PFree *)freepgroups;
    if (freepgroups) {
        ((PFree *)freepgroups)->prev = p;
    }
    freepgroups = (ParticleList *)p;
    p->type = -1;
    particleFree((ParticleList *)p->link);
}
ParticleList *getlastinusedlist(int idx) {
    ParticleList *p = usedpgroups[idx];
    if (p != 0) {
        while (p->next != 0) {
            p = p->next;
        }
    }
    return p;
}

void particledebug(void) {
    int i;
    particleprintlist(freepgroups);
    for (i = 0; i < 16; i++) {
        particleprintlist(usedpgroups[i]);
    }
}
#ifdef VERSION_US_1_1
__asm__(".include \"asm/fn/getgroup.s\"");
#else
typedef struct PGet {
    int type;
    unsigned char pad4[16];
    int unk14;
    unsigned char pad18[24];
    int unk30;
    unsigned char pad34[4];
    int busy;
    struct PGet *child;
    struct PGet *prev;
    struct PGet *next;
} PGet;
typedef struct {
    int unk0;
    int child;
    int unk8;
    int max;
} PTypeInfo;
extern PTypeInfo particletypeinfos[];
void *getgroup(int type) {
    PGet *p;
    int j;
    if (particletypeinfos[type].max != -1 && usedpgroupSizes[type] >= particletypeinfos[type].max) {
        particleFree(getlastinusedlist(type));
    } else {
        p = (PGet *)freepgroups;
        if (!p) {
            j = 0;
            do {
                p = (PGet *)getlastinusedlist(j);
                while (p && p->busy) {
                    p = p->prev;
                }
                j++;
            } while (!p);
            particleFree((ParticleList *)p);
        }
    }
    p = (PGet *)freepgroups;
    freepgroups = (ParticleList *)p->next;
    if (freepgroups) {
        ((PGet *)freepgroups)->prev = 0;
    }
    p->next = (PGet *)usedpgroups[type];
    if (usedpgroups[type]) {
        ((PGet *)usedpgroups[type])->prev = p;
    }
    usedpgroups[type] = (ParticleList *)p;
    usedpgroupSizes[type]++;
    p->type = type;
    p->busy = 1;
    p->unk30 = 0;
    p->prev = 0;
    {
        int c = particletypeinfos[type].child;
        p->child = 0;
        p->unk14 = 0;
        if (c != -1) {
            p->child = getgroup(c);
        }
    }
    p->busy = 0;
    return p;
}
#endif
void particleSetViewmask(int *p, int m) {
    if (p != 0) {
        p[12] = m;
    }
}

void particleUpdateRate(ParticleList *p, float rate) {
    if (p != 0) {
        int n = (int)rate;
        p->rate = particleGetNum(n);
    }
}
void particleUpdatePos(ParticleList *p, float *pos) {
    if (p != 0) {
        p->x = pos[0];
        p->y = pos[1];
        p->z = pos[2];
    }
}
void particleUpdateGroundHeight(float *p, float h) {
    if (p != 0) {
        p[10] = h;
    }
}

__asm__(".include \"asm/fn/particleNewSparks.s\"");
__asm__(".include \"asm/fn/particleNewGunSparks.s\"");
__asm__(".include \"asm/fn/particleNewSpriteSparks.s\"");
__asm__(".include \"asm/fn/particleNewExplosion.s\"");
__asm__(".include \"asm/fn/particleNewSmoke.s\"");
__asm__(".include \"asm/fn/particleNewPulse.s\"");
typedef struct {
    int pad0;
    int unk04;
    int unk08;
    float unk0c;
    float unk10;
    int unk14;
    int unk18;
    unsigned char pad1c[0x2c - 0x1c];
    int unk2c;
    int unk30;
    float unk34;
    unsigned char pad38[928 - 0x38];
    float pos[3];
    float vec[3];
} PGroup;

void *getgroup(int type);

PGroup *particleNewRay(int a, float *pos, float *vec, int d)
{
    register int ra __asm__("$18") = a;
    PGroup *g = getgroup(13);
    g->unk0c = 0.0f;
    g->unk10 = 5.0f;
    g->unk34 = 0.0f;
    g->unk14 = ra;
    g->unk30 = d;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    g->unk04 = -1;
    g->vec[0] = vec[0];
    g->vec[1] = vec[1];
    g->vec[2] = vec[2];
    g->unk08 = 0;
    g->unk18 = 0;
    g->unk2c = 0;
    return g;
}

PGroup *particleNewTracer(int a, float *pos, float *vec, int d)
{
    register int ra __asm__("$18") = a;
    PGroup *g = getgroup(3);
    g->unk0c = 0.0f;
    g->unk10 = 0.4f;
    g->unk34 = 0.0f;
    g->unk14 = ra;
    g->unk30 = d;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    g->unk04 = -1;
    g->vec[0] = vec[0];
    g->vec[1] = vec[1];
    g->vec[2] = vec[2];
    g->unk08 = 0;
    g->unk18 = 0;
    g->unk2c = 0;
    return g;
}
#if defined(VERSION_EU)
__asm__(".include \"asm/data/fx/particle.c.0/lit4.0038_0140.s\"");
#else
__asm__(".include \"asm/data/fx/particle.c.0/lit4.0038_0134.s\"");
#endif
__asm__(".include \"asm/fn/particleNewTrail.s\"");
__asm__(".include \"asm/fn/particleNewManual.s\"");
__asm__(".include \"asm/fn/particleNewBurst.s\"");
__asm__(".include \"asm/fn/particleNewStream.s\"");
__asm__(".include \"asm/fn/glassSetQuad.s\"");
__asm__(".include \"asm/fn/particleNewGlass.s\"");
__asm__(".include \"asm/fn/particleTrailTick.s\"");
void particleManualTick(void) {
}

__asm__(".include \"asm/fn/particleBurstTick.s\"");
__asm__(".include \"asm/fn/particleStreamTick.s\"");
__asm__(".include \"asm/fn/particleGlassTick.s\"");
__asm__(".include \"asm/fn/particleTick.s\"");
__asm__(".include \"asm/fn/particleSparkGroupGfx.s\"");
__asm__(".include \"asm/fn/particleGunSparkGroupGfx.s\"");
__asm__(".include \"asm/fn/particleSpriteSparkGroupGfx.s\"");
void particleExplosionTick(ParticleExp *p) {
    explosionDamage(p->arg4, p->pos, p->arg6, p->vec936, p->vec948, p->arg9, p->radius);
}
__asm__(".include \"asm/fn/particleExplosionGfx.s\"");
__asm__(".include \"asm/fn/particleSmokeGfx.s\"");
__asm__(".include \"asm/fn/particleTracerGfx.s\"");
__asm__(".include \"asm/fn/particlePulseGfx.s\"");
__asm__(".include \"asm/fn/particleRayGfx.s\"");
__asm__(".include \"asm/fn/particleTrailGfx.s\"");
__asm__(".include \"asm/fn/particleBurstGfx.s\"");
__asm__(".include \"asm/fn/particleStreamGfx.s\"");
__asm__(".include \"asm/fn/particleManualGfx.s\"");
__asm__(".include \"asm/fn/particleRender.s\"");
__asm__(".include \"asm/fn/particleGlassGfx.s\"");
#ifndef VERSION_US_1_1
int particleGroupIsVisible(ParticleList *g, int viewmask) {
    if (g->fade == 0.0f) {
        if (g->viewmask == 0 || ((g->viewmask >> *currentplayer) & 1)) {
            if (!(g->flags & 4) || (g->flags & viewmask) || !(g->flags & 0x80)) {
                return 1;
            }
        }
    }
    return 0;
}
#endif
__asm__(".include \"asm/fn/particleGfx.s\"");
__asm__(".include \"asm/fn/particleGetClosestExplosion.s\"");

__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
