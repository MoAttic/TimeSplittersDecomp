#include "../../include/particle_layout.h"
#include "../../include/particle.h"
/* TimeSplitters (USA) v2.00, fx/particle.c. */
#include "../../include/boss.h"
int particleGetNum(int n);
#include "../../include/rnd.h"
#include "../../include/timer.h"
#include "../../include/trig.h"

void preloadAddTexName(char *name, int flag);

float particleGetScale(void);
int ilinkGetNumLocalPlayers(void);
void *memAlloc(int size, int align);
void particleRestart(void);
void explosionDamage(int, float *pos, int, float *v936, float *v948, int, float radius);

/* dlSetBlend mode of the first particle draw pass, and the live group limits of the spark and smoke pools. */
#ifdef VERSION_US_1_1
#define PARTICLE_BLEND 2
#define SPARK_LIMIT -1
#define SMOKE_LIMIT -1
#else
#define PARTICLE_BLEND 1
#define SPARK_LIMIT 15
#define SMOKE_LIMIT 35
#endif

/* VIF commands that unpack a model matrix and start the VU programs that load it and draw a pass. */
int vif_load_mmtx[4] __attribute__((section(".data"))) = { 0, 0, 0x01000404, 0x6c048004 };
int vif_entry_loadm[4] __attribute__((section(".data"))) = { 0x140007a8, 0, 0, 0x11000000 };
int vif_entry_pass[4] __attribute__((section(".data"))) = { 0x140007fc, 0x11000000, 0, 0 };

/* Allocation and expiry rules of the 16 pool types; the first word of each entry is the type name. */
PTypeInfo particletypeinfos[16] __attribute__((section(".data"))) = {
    { (int)"Sparks", -1, 1, SPARK_LIMIT },
    { (int)"Spritesparks", -1, 1, -1 },
    { (int)"Smoke", -1, 1, SMOKE_LIMIT },
    { (int)"Tracer", -1, 1, -1 },
    { (int)"Burst", -1, 1, -1 },
    { (int)"Stream", -1, 0, -1 },
    { (int)"Trail", -1, 0, 10 },
    { (int)"Glass", 8, 1, 12 },
    { (int)"Glass2", 9, 0, -1 },
    { (int)"Glass3", 10, 0, -1 },
    { (int)"Glass4", -1, 0, -1 },
    { (int)"Manual", -1, 1, -1 },
    { (int)"Explosion", -1, 1, 10 },
    { (int)"Ray", -1, 1, -1 },
    { (int)"Pulse", -1, 1, -1 },
    { (int)"Gunsparks", -1, 1, -1 },
};

/* Name and pixel size of each particle texture; particleRestart fills in the texture numbers. */
ParticleTex particletextures[11] __attribute__((section(".data"))) = {
    { "host0:textures/misc/smoke01b.qpm", 128, 64, -1 },
    { "host0:textures/misc/ellipse2_col_128x64c.qpm", 128, 64, -1 },
    { "host0:textures/misc/glow_004b.qpm", 128, 64, -1 },
    { "host0:textures/misc/explo_02b.qpm", 128, 64, -1 },
    { "host0:textures/misc/explo_03c.qpm", 128, 64, -1 },
    { "host0:textures/misc/glow_redc.qpm", 128, 64, -1 },
    { "host0:textures/misc/plasma_001b.qpm", 64, 64, -1 },
    { "host0:textures/misc/beam_soft_col1_128x64c.qpm", 128, 64, -1 },
    { "host0:textures/misc/star.qpm", 64, 64, -1 },
    { "host0:textures/misc/star2.qpm", 32, 32, -1 },
    { "host0:textures/misc/glow_128.qpm", 128, 128, -1 },
};

/* Parameters of each burst, stream, trail and manual effect. */
ParticleInfo particleinfos[22] __attribute__((section(".data"))) = {
    { 0, PARTICLE_BLEND, 50, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x004f4f4f, 70.0f, 100.0f, 1.2f, 1.2f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 50, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x003f4f6f, 100.0f, 100.0f, 1.2f, 1.2f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.002f, 0.005f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 50, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x004f4f5f, 70.0f, 100.0f, 1.2f, 1.2f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 8, PARTICLE_BLEND, 100, 0.7f, { 0, 0 }, 0.0f, 0.7f,
      0x002f6f5f, 70.0f, 4.0f, 1.0f, 1.0f, -1.15f,
      { 0.0f, 0.0f, 0.0f }, { 0.5f, 0.0f, 0.5f },
      { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 50, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x003f3f5f, 70.0f, 100.0f, 1.2f, 1.2f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 50, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x005f3f5f, 70.0f, 100.0f, 1.2f, 1.2f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 50, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x005f3f3f, 70.0f, 100.0f, 1.2f, 1.2f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 50, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x004f4f4f, 70.0f, 100.0f, 1.2f, 1.2f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 50, 4.0f, { 0, 0 }, 0.5f, 3.5f,
      0x006f6f6f, 70.0f, 200.0f, 2.0f, 2.0f, 0.4f,
      { 0.0f, -1.0f, 0.0f }, { 3.0f, 0.0f, 3.0f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 2, PARTICLE_BLEND + 1, 20, 2.3f, { 0, 0 }, 0.05f, 1.7f,
      0x00ffffff, 75.0f, 60.0f, 1.0f, 1.0f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    { 2, PARTICLE_BLEND + 1, 35, 3.5f, { 0, 0 }, 0.4f, 3.0f,
      0x00ffffff, 75.0f, 40.0f, 1.2f, 1.2f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    { 2, PARTICLE_BLEND + 1, 20, 1.8f, { 0, 0 }, 0.4f, 1.5f,
      0x00ffffff, 75.0f, 40.0f, 1.1f, 1.1f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    { 8, PARTICLE_BLEND + 1, 20, 1.8f, { 0, 0 }, 0.4f, 1.5f,
      0x00ffffff, 75.0f, 40.0f, 1.1f, 1.1f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 5, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x004f4f4f, 70.0f, 100.0f, 2.0f, 2.0f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 1.1f, 1.2f, 1.1f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.65f },
    { 3, PARTICLE_BLEND + 1, 5, 1.0f, { 0, 0 }, 0.0f, 0.3f,
      0x002f4f7f, 70.0f, 20.0f, 1.0f, 1.0f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 5, 5.0f, { 0, 0 }, 0.5f, 3.0f,
      0x004f4f4f, 70.0f, 120.0f, 1.0f, 1.0f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.7f, 0.7f, 0.7f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.5f },
    { 8, PARTICLE_BLEND + 1, 35, 3.5f, { 0, 0 }, 0.4f, 3.0f,
      0x00ffffff, 75.0f, 20.0f, 1.0f, 1.0f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f },
    { 0, PARTICLE_BLEND, 10, 5.0f, { 0, 0 }, 0.0f, 3.0f,
      0x004f4f4f, 70.0f, 300.0f, 1.0f, 1.0f, 0.0f,
      { 0.0f, 0.0f, 0.0f }, { 0.7f, 0.7f, 0.7f },
      { 0.002f, 0.015f, 0.002f }, 0.0f, 0.0f, 0.0f },
    { 3, PARTICLE_BLEND, 25, 2.0f, { 0, 0 }, 0.0f, 1.6f,
      0x002f7f2f, 70.0f, 10.0f, 1.0f, 1.0f, -0.02f,
      { 0.0f, 0.3f, 0.0f }, { 0.1f, 0.3f, 0.1f },
      { 0.0f, 0.0f, 0.0f }, 0.7f, 0.5f, 0.0f },
    { 9, PARTICLE_BLEND + 1, 40, 1.4f, { 0, 0 }, 0.0f, 1.0f,
      0x00251515, 70.0f, 10.0f, 1.0f, 1.0f, -0.02f,
      { 0.0f, 0.3f, 0.0f }, { 0.1f, 0.3f, 0.1f },
      { 0.0f, 0.0f, 0.0f }, 0.7f, 0.5f, 0.0f },
    { 3, PARTICLE_BLEND, 40, 1.0f, { 0, 0 }, 0.0f, 0.5f,
      0x007f6f6f, 0.0f, 10.0f, 1.0f, 1.0f, -3.5f,
      { 0.0f, 0.0f, 0.0f }, { 1.25f, 0.1f, 1.25f },
      { 0.0f, 0.0f, 0.0f }, 0.7f, 0.5f, 0.0f },
    { 10, PARTICLE_BLEND, 40, 1.0f, { 0, 0 }, 0.0f, 0.5f,
      0x002f4f7f, 0.0f, 20.0f, 1.0f, 1.0f, -3.5f,
      { 0.0f, 0.0f, 0.0f }, { 1.25f, 0.1f, 1.25f },
      { 0.0f, 0.0f, 0.0f }, 0.7f, 0.5f, 0.0f },
};

/**
 * Colour and texture of each pulse and sprite spark type.
 * @behavior Indexed by the type word of a pulse or sprite spark group.
 */
struct {
    /** Packed 0xBBGGRR colour. */
    int colour;
    /** Index into particletextures. */
    int texture;
} pulsedefs[3] __attribute__((section(".data"))) = {
    { 0x003030ff, 5 },
    { 0x0030ff30, 6 },
    { 0x00ff8060, 2 },
};

/* Colour and size of each explosion kind. */
ExplosionDef explosiondefs[6] __attribute__((section(".data"))) = {
    { 0x003858ff, 500.0f },
    { 0x003858ff, 200.0f },
    { 0x00ff5838, 500.0f },
    { 0x00ff2828, 500.0f },
    { 0x002828ff, 400.0f },
    { 0x0028ff28, 400.0f },
};

/* The particle pool, and the distance limit of the explosion lighting search. */
void *pgroups __attribute__((section(".sdata"))) = 0;
float explosionMaxDistance __attribute__((section(".sdata.p1"))) = 3.40282347e+38f;

/* Head of the free slot list and the texture numbers particleRestart looks up. */
ParticleList *freepgroups __attribute__((section(".sbss"))) = 0;
int sparktexnum __attribute__((section(".sbss"))) = 0;
int spritesparktexnum __attribute__((section(".sbss"))) = 0;
int explosiontexnum __attribute__((section(".sbss"))) = 0;
int tracertexnum __attribute__((section(".sbss"))) = 0;
int raytexnum __attribute__((section(".sbss"))) = 0;
int smoketexnum __attribute__((section(".sbss"))) = 0;
int gunsparktexnum __attribute__((section(".sbss"))) = 0;

/* Used list head and live count of each pool type. */
ParticleList *usedpgroups[16] __attribute__((section(".bss"))) = { 0 };
int usedpgroupSizes[16] __attribute__((section(".bss"))) = { 0 };

/**
 * Gets the particle density scale for the current number of local players.
 * @behavior Returns 1 for one player, 0.5 for two, 0.25 for three or four, and 1 for any other count.
 * @return The scale factor.
 */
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
/**
 * Scales a particle count or rate for split screen.
 * @behavior Multiplies by particleGetScale and truncates toward zero, so small counts MAY become 0.
 * @param n Count for a single player.
 * @return The scaled count.
 */
int particleGetNum(int n) {
    return (int)(particleGetScale() * n);
}
/**
 * Queues the particle textures for preloading.
 * @behavior Passes the 11 names of particletextures to preloadAddTexName. The level preload MUST finish before
 * particleRestart looks the textures up.
 */
void particlePreload(void) {
    int i;
    for (i = 0; i < 11; i++) {
        preloadAddTexName(particletextures[i].name, 0);
    }
}

Preload *preloadGetTexName(char *name);
void *memset(void *s, int c, unsigned int n);
/**
 * Frees every slot of the particle pool and looks up the particle textures.
 * @behavior Zeroes the 100 slots, links them into freepgroups, empties the 16 used lists and stores the texture numbers.
 * Requires the pool from particleReset. Owner handles of live groups are not cleared, so holders MUST drop them.
 */
void particleRestart(void)
{
    int i, j, k;
    ParticleList *pg;
    ParticleList *last;
    memset(pgroups, 0, 0x93a80);
    pg = pgroups;
    last = &pg[99];
    for (i = 0; i < 100; i++) {
        pg[i].type = -1;
        pg[i].child = 0;
        pg[i].busy = 0;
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
        prtextures[k].tex = preloadGetTexName(prtextures[k].name)->loaded;
    }
    spritesparktexnum = prtextures[2].tex;
    explosiontexnum = prtextures[4].tex;
    tracertexnum = prtextures[7].tex;
    raytexnum = prtextures[6].tex;
    sparktexnum = prtextures[1].tex;
    smoketexnum = prtextures[0].tex;
    gunsparktexnum = prtextures[1].tex;
}
/**
 * Allocates the particle pool for a new level.
 * @behavior Takes 0x93a80 bytes from memory bank 1 and then calls particleRestart. It MUST run before any group is
 * created.
 */
void particleReset(void) {
    pgroups = memAlloc(0x93a80, 1);
    particleRestart();
}
/**
 * Drops the particle pool at the end of a level.
 * @behavior Sets pgroups to null unless a restart is in progress. The memory bank reclaims the storage.
 */
void particleEnd(void) {
    if (!restart) {
        pgroups = 0;
    }
}
/**
 * Walks a particle list without output.
 * @behavior Reads each next link to the end of the list. Any print statement of the debug build is gone.
 * @param p Head of the list, or null.
 */
void particleprintlist(ParticleList *p) {
    while (p != 0) {
        p = p->next;
    }
}

#ifndef VERSION_US_1_1
/**
 * Runs an empty loop left from a debug print of the pool sizes.
 * @behavior Has no effect. Not built for US 1.1.
 */
void particleprintsizes(void) {
    int i;
    for (i = 0; i < 16; i++) {
    }
}
#endif
void enemyRemoveFromExplosionList(void *p);
/**
 * Returns a slot and its child slots to the free list.
 * @behavior Stores 0 through the owner handle, unlinks the slot from its used list, pushes it on freepgroups, marks it
 * free and recurses into the child. A null or already free slot is ignored.
 * @hazard The owner handle address MUST still be valid when the slot is freed.
 * @param pl Slot to free, or null.
 */
void particleFree(ParticleList *pl) {
    ParticleList *p = pl;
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
        usedpgroups[p->type] = p->next;
    }
    usedpgroupSizes[p->type]--;
    p->prev = 0;
    p->next = freepgroups;
    if (freepgroups) {
        freepgroups->prev = p;
    }
    freepgroups = p;
    p->type = -1;
    particleFree(p->child);
}
/**
 * Finds the oldest slot of one pool type.
 * @behavior Follows the used list of the type to its tail. New slots are added at the head.
 * @param idx Pool type, 0 to 15.
 * @return The tail slot, or null when the list is empty.
 */
ParticleList *getlastinusedlist(int idx) {
    ParticleList *p = usedpgroups[idx];
    if (p != 0) {
        while (p->next != 0) {
            p = p->next;
        }
    }
    return p;
}

/**
 * Walks every particle list without output.
 * @behavior Calls particleprintlist on the free list and the 16 used lists. Has no visible effect.
 */
void particledebug(void) {
    int i;
    particleprintlist(freepgroups);
    for (i = 0; i < 16; i++) {
        particleprintlist(usedpgroups[i]);
    }
}
#ifdef VERSION_US_1_1
void exit(int status);
#endif

/**
 * Takes a slot from the pool for one pool type, recycling a live one when needed.
 * @behavior When the type is at its limit, frees its oldest slot first. When the pool is full, frees the oldest slot
 * that is not busy, searching the types from 0 upward. Child types of the slot are allocated recursively.
 * @note In US 1.1 a search past the 16 types calls exit; other versions have no bound.
 * @param type Pool type, 0 to 15.
 * @return The slot; never null.
 */
void *getgroup(int type) {
    ParticleList *p;
    int j;
    if (particletypeinfos[type].max != -1 && usedpgroupSizes[type] >= particletypeinfos[type].max) {
        particleFree(getlastinusedlist(type));
    } else {
        p = freepgroups;
        if (!p) {
            j = 0;
            do {
#ifdef VERSION_US_1_1
                if (j >= 16) exit(0);
#endif
                p = getlastinusedlist(j);
                while (p && p->busy) {
                    p = p->prev;
                }
                j++;
            } while (!p);
            particleFree(p);
        }
    }
    p = freepgroups;
    freepgroups = p->next;
    if (freepgroups) {
        freepgroups->prev = 0;
    }
    p->next = usedpgroups[type];
    if (usedpgroups[type]) {
        usedpgroups[type]->prev = p;
    }
    usedpgroups[type] = p;
    usedpgroupSizes[type]++;
    p->type = type;
    p->busy = 1;
    p->viewmask = 0;
    p->prev = 0;
    {
        int c = particletypeinfos[type].child;
        p->child = 0;
        p->owner = 0;
        if (c != -1) {
            p->child = getgroup(c);
        }
    }
    p->busy = 0;
    return p;
}
/**
 * Sets which local players see a group.
 * @behavior Writes word 12 of the slot, the view mask. A null handle is ignored; a mask of 0 shows the group to all.
 * @param p Group handle, or null.
 * @param m Bit mask of local player indices.
 */
void particleSetViewmask(int *p, int m) {
    if (p != 0) {
        p[12] = m;
    }
}

/**
 * Changes the emit rate of a stream or trail group.
 * @behavior Truncates the rate and scales it with particleGetNum. A null handle is ignored.
 * @param p Group handle, or null.
 * @param rate Particles per second for a single player.
 */
void particleUpdateRate(ParticleList *p, float rate) {
    if (p != 0) {
        int n = (int)rate;
        p->rate = particleGetNum(n);
    }
}
/**
 * Moves the origin of a group.
 * @behavior Copies three floats into the slot origin. Particles already emitted keep their positions. A null handle is
 * ignored.
 * @param p Group handle, or null.
 * @param pos New origin in world units.
 */
void particleUpdatePos(ParticleList *p, float *pos) {
    if (p != 0) {
        p->origin[0] = pos[0];
        p->origin[1] = pos[1];
        p->origin[2] = pos[2];
    }
}
/**
 * Sets the floor height stored in a group.
 * @behavior Writes float 10 of the slot, the ground height or floor word. A null handle is ignored.
 * @param p Group handle, or null.
 * @param h Height in world units.
 */
void particleUpdateGroundHeight(float *p, float h) {
    if (p != 0) {
        p[10] = h;
    }
}

void *getgroup(int type);

void bgCalcRoomArray(void *, float, float, float, float, float, float);

/**
 * Per-particle array of a slot, viewed from the place where a constructor's array starts.
 * @behavior The spark, smoke and pulse constructors and the burst, trail and stream ticks write their arrays through it. Slot payloads of different group types
 * share the same bytes, so these writes MUST be visible as possible writes to the group header.
 */
typedef union {
    /** Velocity of each spark or burst particle in units per second. */
    float velocity[100][3];
    /** Start angle in degrees of each smoke puff (5) or pulse segment (20). */
    float angle[20];
    /** Position of each burst particle in world units; the fourth word is not used by the tick. */
    float pos[100][4];
    /** Position of each trail or stream particle in world units. */
    float point[100][3];
    /** Random side offset of each trail particle. */
    float offset[100];
} ParticleArrays;

/**
 * First payload word of a slot, whose meaning depends on the group type.
 * @behavior particleNewSpriteSparks and particleNewPulse store their colour type through it.
 */
typedef union {
    /** Colour type of a sprite spark or pulse group. */
    int type;
    /** Spawn x of the other group types. */
    float x;
} ParticlePayloadWord;

/**
 * Creates a burst of impact spark streaks.
 * @behavior Takes a type 0 slot with a 0.4 s lifetime, gives each spark a random velocity around dir and records the
 * rooms the burst can reach. The count is 46 before split-screen scaling, 50 in US 1.1.
 * @param owner Handle address to clear on free, or 0.
 * @param pos Spawn point in world units.
 * @param dir Spray direction.
 * @return The new group.
 */
PGroup *particleNewSparks(int owner, float *pos, float *dir)
{
    int i;
    Spark *g = getgroup(0);
    g->owner = owner;
    g->time = 0.0f;
    g->fade = 0.0f;
    g->flags = 4;
    g->lifetime = 0.4f;
    g->groupType = -1;
#ifdef VERSION_US_1_1
    g->count = particleGetNum(50);
#else
    g->count = particleGetNum(46);
#endif
    g->rate = 0;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    for (i = 0; i < g->count; ) {
        ((ParticleArrays *)g->velocity)->velocity[i][0] = (newrnd() * 2.3283064e-10f + dir[0]) * 3.0f - 1.5f;
        ((ParticleArrays *)g->velocity)->velocity[i][1] = (newrnd() * 2.3283064e-10f + dir[1]) * 3.0f - 0.5f;
        ((ParticleArrays *)g->velocity)->velocity[i][2] = (newrnd() * 2.3283064e-10f + dir[2]) * 3.0f - 1.5f;
        ++i;
    }
    bgCalcRoomArray(g->rooms,
        pos[0] + ((dir[0] + 0.0f) * 3.0f - 1.5f) * 0.415f - 1.0f,
        pos[0] + ((dir[0] + 1.0f) * 3.0f - 1.5f) * 0.415f + 1.0f,
        pos[1] + ((dir[1] + 0.0f) * 3.0f - 0.5f) * 0.415f + (-0.4305625f) - 1.0f,
        pos[1] + ((dir[1] + 1.0f) * 3.0f - 0.5f) * 0.415f + 1.0f,
        pos[2] + ((dir[2] + 0.0f) * 3.0f - 1.5f) * 0.415f - 1.0f,
        pos[2] + ((dir[2] + 1.0f) * 3.0f - 1.5f) * 0.415f + 1.0f);
    return (PGroup *)g;
}

/**
 * Creates a burst of muzzle spark streaks.
 * @behavior Takes a type 15 slot with a 0.3 s lifetime and 10 sparks before split-screen scaling, gives each a random
 * velocity around dir and records the rooms the burst can reach. The start delay word is not written.
 * @param owner Handle address to clear on free, or 0.
 * @param pos Spawn point in world units.
 * @param dir Spray direction.
 * @return The new group.
 */
PGroup *particleNewGunSparks(int owner, float *pos, float *dir)
{
    int i;
    Spark *g = getgroup(15);
    g->owner = owner;
    g->time = 0.0f;
    g->flags = 4;
    g->lifetime = 0.3f;
    g->groupType = -1;
    g->count = particleGetNum(10);
    g->rate = 0;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    for (i = 0; i < g->count; ) {
        ((ParticleArrays *)g->velocity)->velocity[i][0] = dir[0] + newrnd() * 2.3283064e-10f * 1.5f - 0.75f;
        ((ParticleArrays *)g->velocity)->velocity[i][1] = dir[1] + newrnd() * 2.3283064e-10f * 1.5f;
        ((ParticleArrays *)g->velocity)->velocity[i][2] = dir[2] + newrnd() * 2.3283064e-10f * 1.5f - 0.75f;
        ++i;
    }
    bgCalcRoomArray(g->rooms,
        pos[0] + (dir[0] + 0.0f - 0.75f) * 0.33f - 1.0f,
        pos[0] + (dir[0] + 1.5f - 0.75f) * 0.33f + 1.0f,
        pos[1] + (dir[1] + 0.0f) * 0.33f + (-0.16335f) - 1.0f,
        pos[1] + (dir[1] + 1.5f) * 0.33f + 1.0f,
        pos[2] + (dir[2] + 0.0f - 0.75) * 0.33f - 1.0,
        pos[2] + (dir[2] + 1.5f - 0.75) * 0.33f + 1.0);
    return (PGroup *)g;
}

/**
 * Creates a burst of sprite sparks in a pulse colour.
 * @behavior Takes a type 1 slot with a 0.4 s lifetime and 30 sparks before split-screen scaling, gives each a random
 * velocity around dir and records the rooms the burst can reach.
 * @param owner Handle address to clear on free, or 0.
 * @param type Index into pulsedefs that picks the colour.
 * @param pos Spawn point in world units.
 * @param dir Spray direction.
 * @return The new group.
 */
PGroup *particleNewSpriteSparks(int owner, int type, float *pos, float *dir)
{
    int i;
    SpriteSpark *g = getgroup(1);
    g->owner = owner;
    g->time = 0.0f;
    g->fade = 0.0f;
    g->flags = 4;
    g->lifetime = 0.4f;
    g->groupType = -1;
    g->count = particleGetNum(30);
    ((ParticlePayloadWord *)&g->type)->type = type;
    g->rate = 0;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    for (i = 0; i < g->count; ) {
        ((ParticleArrays *)g->velocity)->velocity[i][0] = (newrnd() * 2.3283064e-10f + dir[0]) * 3.0f - 1.5f;
        ((ParticleArrays *)g->velocity)->velocity[i][1] = (newrnd() * 2.3283064e-10f + dir[1]) * 3.0f - 0.5f;
        ((ParticleArrays *)g->velocity)->velocity[i][2] = (newrnd() * 2.3283064e-10f + dir[2]) * 3.0f - 1.5f;
        ++i;
    }
    bgCalcRoomArray(g->rooms,
        pos[0] + ((dir[0] + 0.0f) * 3.0f - 1.5f) * 0.4f - 1.0f,
        pos[0] + ((dir[0] + 1.0f) * 3.0f - 1.5f) * 0.4f + 1.0f,
        pos[1] + ((dir[1] + 0.0f) * 3.0f - 0.5f) * 0.4f + -0.8f - 1.0f,
        pos[1] + ((dir[1] + 1.0f) * 3.0f - 0.5f) * 0.4f + 1.0f,
        pos[2] + ((dir[2] + 0.0f) * 3.0f - 1.5f) * 0.4f - 1.0f,
        pos[2] + ((dir[2] + 1.0f) * 3.0f - 1.5f) * 0.4f + 1.0f);
    return (PGroup *)g;
}

void enemyAddToExplosionList(float *pos, ExplosionGroup *group);

/**
 * Creates an explosion of expanding sprites and registers it with the enemies.
 * @behavior Takes a type 12 slot with a 2.1 s lifetime. The first third of the sprites sit closer to the centre and
 * start within 0.5 s; the rest start within 1 s. The blast data is stored for particleExplosionTick.
 * @param owner Handle address to clear on free, or 0.
 * @param kind Index into explosiondefs for colour and size.
 * @param pos Centre of the blast in world units.
 * @param source Value passed to explosionDamage to choose the blast radius.
 * @param a First vector passed on to explosionDamage.
 * @param b Second vector passed on to explosionDamage.
 * @param arg Source prop passed on to explosionDamage.
 * @param target Kept only when its word at index 4 has bit 0x10; MAY be null.
 * @return The new group.
 */
ExplosionGroup *particleNewExplosion(int owner, int kind, float *pos, int source,
                                     float *a, float *b, int arg, int *target)
{
    ExplosionGroup *g;
    float radius;
    int i;
    register int more __asm__("$2");
    register int limit __asm__("$7");
    int count;
    register int divisor __asm__("$3");
    g = getgroup(12);
    g->time = 0.0f;
    g->owner = owner;
    g->flags = 4;
    g->origin[0] = pos[0];
    g->type = -1;
    g->origin[1] = pos[1];
    g->origin[2] = pos[2];
    g->fade = 0.0f;
    g->lifetime = 2.1f;
    g->count = particleGetNum(EXPLOSION_PARTICLES);
    ((ParticlePayloadWord *)&g->kind)->type = kind;
    ((ParticlePayloadWord *)&g->source)->type = source;
    g->rate = 0;
    g->a[0] = a[0];
    g->a[1] = a[1];
    g->a[2] = a[2];
    g->b[0] = b[0];
    g->b[1] = b[1];
    g->b[2] = b[2];
    ((ParticlePayloadWord *)&g->arg)->type = arg;
    ((ParticlePayloadWord *)&g->target)->type = 0;
    if (target && (target[4] & 0x10))
        g->target = target;
    radius = explosiondefs[kind].radius / 500.0f;

    count = g->count;
    limit = count / 3;
    __asm__ volatile ("" : : "r"(limit));
    i = 0;
    if (limit > 0) do {
        g->scale[i] = newrnd() * 2.3283064e-10f * 0.5f;
        g->pos[i][0] = pos[0] + (newrnd() * 2.3283064e-10f - 0.5f) * 0.6f * radius;
        g->pos[i][1] = pos[1] + (newrnd() * 2.3283064e-10f - 0.5f) * 0.6f * radius;
        g->pos[i][2] = pos[2] + (newrnd() * 2.3283064e-10f - 0.5f) * 0.6f * radius;
        ++i;
        /* Reload the count between the EE division guard and the divide. */
        divisor = 3;
        __asm__(".set push\n\t.set noreorder\n\t"
                "beql %2,$0,1f\n\tbreak 0,7\n"
                "1:\tlw %1,%3\n\tdiv $0,%1,%2\n\tmflo %0\n\t.set pop"
                : "=r"(limit), "=&r"(count)
                : "r"(divisor), "m"(g->count) : "hi", "lo", "memory");
        more = i < limit;
    } while (more);
    if (i < count) do {
        g->scale[i] = newrnd() * 2.3283064e-10f;
        g->pos[i][0] = pos[0] + (newrnd() * 2.3283064e-10f - 0.5f) * radius;
        g->pos[i][1] = pos[1] + (newrnd() * 2.3283064e-10f - 0.5f) * radius;
        ((ParticleArrays *)g->pos)->point[i][2] = pos[2] + (newrnd() * 2.3283064e-10f - 0.5f) * radius;
        ++i;
    } while (i < g->count);
    bgCalcRoomArray(g->rooms, pos[0] + -0.5f - 3.0f, pos[0] + 0.5f + 3.0f,
                    pos[1] + -0.5f - 3.0f, pos[1] + 0.5f + 3.0f,
                    pos[2] + -0.5f - 3.0f, pos[2] + 0.5f + 3.0f);
    enemyAddToExplosionList(pos, g);
    return g;
}

/**
 * Creates a cloud of smoke puffs.
 * @behavior Takes a type 2 slot with a 2 s lifetime and 5 puffs before split-screen scaling, gives each a random start
 * angle and records the rooms the cloud can reach.
 * @param owner Handle address to clear on free, or 0.
 * @param pos Spawn point in world units.
 * @return The new group.
 */
PGroup *particleNewSmoke(int owner, float *pos) {
    int i;
    Smoke *g = getgroup(2);
    g->owner = owner;
    g->time = 0.0f;
    g->fade = 0.0f;
    g->flags = 4;
    g->lifetime = 2.0f;
    g->groupType = -1;
    g->count = particleGetNum(5);
    g->rate = 0;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    for (i = 0; i < g->count; ) {
        ((ParticleArrays *)g->angle)->angle[i] = (newrnd() * 2.3283064e-10f - 0.5f) * 180.0f;
        ++i;
    }
    bgCalcRoomArray(g->rooms, pos[0] - 2.0f, pos[0] + 2.0f, pos[1] - 2.0f, pos[1] + 1.5f + 2.0f, pos[2] - 2.0f, pos[2] + 2.0f);
    return (PGroup *)g;
}

/**
 * Creates a moving energy pulse drawn as 20 sprites.
 * @behavior Takes a type 14 slot with a 5 s lifetime and gives each sprite a random angle. particleTick moves it by dir
 * each frame.
 * @param owner Handle address to clear on free, or 0.
 * @param type Index into pulsedefs for colour and texture.
 * @param pos Start point in world units.
 * @param dir Movement per frame.
 * @param mask Bit mask of local player indices that may see the pulse.
 * @return The new group.
 */
PGroup *particleNewPulse(int owner, int type, float *pos, float *dir, int mask) {
    int i;
    Pulse *g = getgroup(14);

    ((ParticlePayloadWord *)&g->type)->type = type;
    g->lifetime = 5.0f;
    g->flags = 0;
    g->time = 0.0f;
    g->fade = 0.0f;
    g->owner = owner;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    g->groupType = -1;
    g->count = 20;
    g->dir[0] = dir[0];
    g->dir[1] = dir[1];
    g->dir[2] = dir[2];
    g->mask = mask;
    g->rate = 0;
    for (i = 0; i < g->count; i++) {
        ((ParticleArrays *)g->angle)->angle[i] = newrnd() * 2.3283064e-10f * 360.0f;
    }
    return (PGroup *)g;
}

/**
 * Creates a beam group.
 * @behavior Takes a type 13 slot with a 5 s lifetime and stores the start point and beam vector. The sprite count is
 * set to 0.
 * @param owner Handle address to clear on free, or 0.
 * @param pos Start point in world units.
 * @param vec Beam direction and length.
 * @param mask Bit mask of local player indices that may see the beam.
 * @return The new group.
 */
PGroup *particleNewRay(int owner, float *pos, float *vec, int mask)
{
    PGroup *g = getgroup(13);
    g->time = 0.0f;
    g->lifetime = 5.0f;
    g->fade = 0.0f;
    g->owner = owner;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    g->groupType = -1;
    g->mask = mask;
    g->vec[0] = vec[0];
    g->vec[1] = vec[1];
    g->vec[2] = vec[2];
    g->flags = 0;
    g->count = 0;
    g->rate = 0;
    return g;
}

/**
 * Creates a bullet tracer streak.
 * @behavior Takes a type 3 slot with a 0.4 s lifetime. particleTick moves it by vec each frame.
 * @param owner Handle address to clear on free, or 0.
 * @param pos Start point in world units.
 * @param vec Movement per frame, also the streak direction.
 * @param mask Bit mask of local player indices that may see the tracer.
 * @return The new group.
 */
PGroup *particleNewTracer(int owner, float *pos, float *vec, int mask)
{
    PGroup *g = getgroup(3);
    g->time = 0.0f;
    g->lifetime = 0.4f;
    g->fade = 0.0f;
    g->owner = owner;
    g->pos[0] = pos[0];
    g->pos[1] = pos[1];
    g->pos[2] = pos[2];
    g->groupType = -1;
    g->mask = mask;
    g->vec[0] = vec[0];
    g->vec[1] = vec[1];
    g->vec[2] = vec[2];
    g->flags = 0;
    g->count = 0;
    g->rate = 0;
    return g;
}
/**
 * Creates a trail group that emits particles behind a moving point.
 * @behavior Takes a type 6 slot with no particles. particleTrailTick emits them at the origin, which the owner moves
 * with particleUpdatePos.
 * @param owner Handle address to clear on free, or 0.
 * @param index Index into particleinfos.
 * @param pos Start origin in world units.
 * @param rate Particles per second for a single player.
 * @return The new group.
 */
PGroup *particleNewTrail(int owner, int index, float *pos, int rate)
{
    PGroup *g = getgroup(6);
    g->time = 0.0f;
    g->owner = owner;
    g->flags = 0;
    g->groupType = index;
    g->fade = particleinfos[index].fade;
    g->lifetime = particleinfos[index].lifetime + particleinfos[index].duration;
    g->rate = particleGetNum(rate);
    g->count = 0;
    g->origin[0] = pos[0];
    g->origin[1] = pos[1];
    g->origin[2] = pos[2];
    return g;
}
/**
 * Creates a group whose particles the owner places each frame.
 * @behavior Takes a type 11 slot with the lifetime, delay and split-screen scaled count of the particle info.
 * @param owner Handle address to clear on free, or null.
 * @param index Index into particleinfos.
 * @param pos Group origin in world units.
 * @return The new group.
 */
PGroup *particleNewManual(void *owner, int index, float *pos)
{
    PGroup *g = getgroup(11);
    g->time = 0.0f;
    g->groupType = index;
    g->flags = 0;
    g->rate = 0;
    /* Manual groups store the owner pointer in this slot. */
    *(void **)&g->owner = owner;
    g->fade = particleinfos[index].fade;
    g->lifetime = particleinfos[index].lifetime;
    g->count = particleGetNum(particleinfos[index].count);
    g->origin[0] = pos[0];
    g->origin[1] = pos[1];
    g->origin[2] = pos[2];
    g->groundHeight = 0.0f;
    return g;
}


/**
 * Creates a burst of textured particles flying from one point.
 * @behavior Takes a type 4 slot and gives each particle the info velocity plus a random variation. The count and
 * lifetime come from particleinfos.
 * @invariant The scaled count of the info entry MUST NOT exceed 100; it is not checked.
 * @param owner Handle address to clear on free, or 0.
 * @param type Index into particleinfos.
 * @param pos Spawn point in world units.
 * @param flag Non-zero makes particleBurstTick integrate the particles and bounce them off the floor.
 * @param floor Floor height in world units.
 * @return The new group.
 */
BurstGroup *particleNewBurst(int owner, int type, float *pos, int flag, float floor)
{
    float range[3], half[3];
    int i;
    BurstGroup *g = getgroup(4);
    g->time = 0;
    g->flags = flag != 0;
    g->type = type;
    g->rate = 0;
    g->owner = (void *)owner;
    g->lifetime = particleinfos[type].lifetime;
    g->count = particleGetNum(particleinfos[type].count);
    g->fade = particleinfos[g->type].fade;
    g->origin[0] = pos[0];
    g->origin[1] = pos[1];
    g->origin[2] = pos[2];
    g->floor = floor;
    range[0] = particleinfos[g->type].variation[0];
    range[1] = particleinfos[g->type].variation[1];
    range[2] = particleinfos[g->type].variation[2];
    half[0] = range[0] * 0.5f;
    half[1] = range[1] * 0.5f;
    half[2] = range[2] * 0.5f;
    for (i = 0; i < g->count; i++) {
        g->pos[i][0] = pos[0];
        g->pos[i][1] = pos[1];
        g->pos[i][2] = pos[2];
        g->velocity[i][0] = particleinfos[g->type].velocity[0] + (newrnd() * 2.3283064e-10f * range[0] - half[0]);
        g->velocity[i][1] = particleinfos[g->type].velocity[1] + (newrnd() * 2.3283064e-10f * range[1] - half[1]);
        g->velocity[i][2] = particleinfos[g->type].velocity[2] + (newrnd() * 2.3283064e-10f * range[2] - half[2]);
        ((ParticleArrays *)g->offset)->offset[i] = (newrnd() * 2.3283064e-10f - 0.5f) * particleinfos[g->type].spread;
    }
    return g;
}
/**
 * Creates a continuous emitter such as a fountain.
 * @behavior Takes a type 5 slot with no particles. particleStreamTick fills its ring of 100 particles over time.
 * @param owner Handle address to clear on free, or 0.
 * @param index Index into particleinfos.
 * @param pos Emitter origin in world units.
 * @param flag Non-zero sets group flag bit 0x1.
 * @param height Floor height stored in the group.
 * @param rate Particles per second for a single player.
 * @return The new group.
 */
PGroup *particleNewStream(int owner, int index, float *pos, int flag, float height, int rate)
{
    PGroup *g = getgroup(5);
    g->flags = flag != 0;
    g->groupType = index;
    g->owner = owner;
    g->time = 0.0f;
    g->lifetime = particleinfos[index].lifetime;
    g->rate = particleGetNum(rate);
    g->count = 0;
    g->fade = particleinfos[g->groupType].fade;
    g->origin[0] = pos[0];
    g->origin[1] = pos[1];
    g->origin[2] = pos[2];
    g->pos[0] = 0.0f;
    g->groundHeight = height;
    return g;
}
float sqrtf(float);
void matrixTrans(float *m, float x, float y, float z);

#define GLASS_RANDOM (newrnd() * 2.3283064e-10f)
/* Component k of the pane at the pane coordinates m, less what corner d misses of the parallelogram. */
#define PANE_POINT(k, m) \
    (a[k] + du[k] * m[0] + dv[k] * m[1] \
     - ((c[k] + du[k] - d[k]) * m[1] + (b[k] + dv[k] - d[k]) * m[0]))
#define PANE_VERTEX(out, m) \
    out[0] = PANE_POINT(0, m); \
    out[1] = PANE_POINT(1, m); \
    out[2] = PANE_POINT(2, m)
#define SHARD_NUDGE(out, m) \
    out[0] = m[0] + offset[0] * 0.01f; \
    out[1] = m[1] + offset[1] * 0.01f
#define SHARD_VERTEX(n, p) \
    xyz->v[i][n][0] = p[0] - centre[0]; \
    xyz->v[i][n][1] = p[1] - centre[1]; \
    xyz->v[i][n][2] = p[2] - centre[2]; \
    xyz->v[i][n][3] = 1.0f
/* Blend texture component k of the four corners. */
#define SHARD_BLEND(n, k, m) \
    left = a[k + 3] * (1.0f - m[0]) + b[k + 3] * m[0]; \
    right = c[k + 3] * (1.0f - m[0]) + d[k + 3] * m[0]; \
    st->v[i][n][k] = left * (1.0f - m[1]) + right * m[1]
#define SHARD_TEXTURE(n, m) \
    SHARD_BLEND(n, 0, m); \
    SHARD_BLEND(n, 1, m); \
    SHARD_BLEND(n, 2, m); \
    st->v[i][n][3] = 1.0f
#define SHARD_FLAT_TEXTURE(n, m) \
    st->v[i][n][0] = a[3] + across[0] * m[0] + down[0] * m[1]; \
    st->v[i][n][1] = a[4] + across[1] * m[0] + down[1] * m[1]; \
    st->v[i][n][2] = 1.0f; \
    st->v[i][n][3] = 1.0f
#define SHARD_CLEAR(field) \
    data->field[i][0] = 0; \
    data->field[i][1] = 0; \
    data->field[i][2] = 0
/**
 * Fills one shard of a breaking pane: its corners, texture coordinates and motion.
 * @behavior Places the corners around the centre of the first three, writes the centre as the shard's matrix and sends
 * the shard along the impact with a speed that falls with the distance from the hit. Texture coordinates blend all four
 * pane corners when the data mode is set, else only the edges from corner a.
 * @param matrix Matrices of the group, one per shard.
 * @param xyz Corner positions relative to the shard centre.
 * @param st Texture coordinates of the corners.
 * @param data Motion, colour and mode of the group.
 * @param i Shard number, 0 to 79.
 * @param a First pane corner: x, y, z and three texture components. b, c and d are the other corners.
 * @param du Edge from corner a to corner b.
 * @param dv Edge from corner a to corner c.
 * @param p First shard corner in pane coordinates from 0 to 1. q, r and s are the other corners.
 * @param hit Impact point in pane coordinates.
 * @param dir Impact direction, length 1.
 * @param offset Direction of the wedge in pane coordinates. The corners move along it by a hundredth.
 * @param delay Nonzero lets one shard in eight hang for 0.5 to 0.7 seconds with no motion.
 * @param flags Bit 0x200 turns the delay off.
 * @param speed Shard speed in world units per second.
 */
void glassSetQuad(float matrix[][16], GlassQuads *xyz, GlassQuads *st, GlassData *data,
                  int i, float *a, float *b, float *c, float *d, float *du, float *dv,
                  float *p, float *q, float *r, float *s, float *hit, float *dir,
                  float *offset, int delay, int flags, float speed)
{
    float middle[2], pp[2], qq[2], rr[2], ss[2];
    float first[3], second[3], third[3], fourth[3], centre[3];
    float across[2], down[2], away[2], tilt[2];
    float ratio, near, force, turn, left, right;

    middle[0] = (p[0] + q[0] + r[0]) / 3.0f;
    middle[1] = (p[1] + q[1] + r[1]) / 3.0f;
    SHARD_NUDGE(pp, p);
    SHARD_NUDGE(qq, q);
    SHARD_NUDGE(rr, r);
    SHARD_NUDGE(ss, s);
    PANE_VERTEX(centre, middle);
    matrixTrans(matrix[i], centre[0], centre[1], centre[2]);
    PANE_VERTEX(first, pp);
    PANE_VERTEX(second, qq);
    PANE_VERTEX(third, rr);
    PANE_VERTEX(fourth, ss);
    SHARD_VERTEX(0, first);
    SHARD_VERTEX(1, second);
    SHARD_VERTEX(2, third);
    SHARD_VERTEX(3, fourth);
    if (data->mode) {
        SHARD_TEXTURE(0, p);
        SHARD_TEXTURE(1, q);
        SHARD_TEXTURE(2, r);
        SHARD_TEXTURE(3, s);
    } else {
        across[0] = b[3] - a[3];
        across[1] = b[4] - a[4];
        down[0] = c[3] - a[3];
        down[1] = c[4] - a[4];
        SHARD_FLAT_TEXTURE(0, p);
        SHARD_FLAT_TEXTURE(1, q);
        SHARD_FLAT_TEXTURE(2, r);
        SHARD_FLAT_TEXTURE(3, s);
    }
    away[0] = middle[0] - hit[0];
    away[1] = middle[1] - hit[1];
    ratio = sqrtf(away[0] * away[0] + away[1] * away[1]) / sqrtf(2.0f);
    near = (1.0f - ratio) * (1.0f - ratio) * (1.0f - ratio);
    force = near * 14.0f * speed;
    data->velocity[i][0] = dir[0] * force + (GLASS_RANDOM - 0.5f) * 0.1f * ratio;
    data->velocity[i][1] = dir[1] * force + (GLASS_RANDOM - 0.5f) * 0.1f * ratio;
    data->velocity[i][2] = dir[2] * force + (GLASS_RANDOM - 0.5f) * 0.1f * ratio;
    SHARD_CLEAR(rotation);
    data->age[i] = -(ratio * 0.35f);
    tilt[0] = 1.0f - away[0];
    if (away[0] < 0)
        tilt[0] = -1.0f - away[0];
    tilt[1] = 1.0f - away[1];
    if (away[1] < 0)
        tilt[1] = -1.0f - away[1];
    turn = speed * 18.0f * near;
    tilt[0] *= turn;
    tilt[1] *= turn;
    data->spin[i][0] = tilt[1] * dir[1] + tilt[1] * dir[2];
    data->spin[i][1] = tilt[0] * dir[0] + tilt[0] * dir[2];
    data->spin[i][2] = tilt[1] * dir[0] + tilt[0] * dir[1];
    if (delay && !(flags & 0x200) && !(newrnd() & 7)) {
        data->age[i] = -(GLASS_RANDOM * 0.2f + 0.5f);
        SHARD_CLEAR(velocity);
        SHARD_CLEAR(rotation);
        SHARD_CLEAR(spin);
    }
}
#undef PANE_POINT
#undef PANE_VERTEX
#undef SHARD_NUDGE
#undef SHARD_VERTEX
#undef SHARD_BLEND
#undef SHARD_TEXTURE
#undef SHARD_FLAT_TEXTURE
#undef SHARD_CLEAR

double atan2(double, double);

#ifdef VERSION_US_1_1
#define GLASS_FLAGS 4
#else
#define GLASS_FLAGS 0
#endif
#define GLASS_MIN(x,y) ((x) < (y) ? (x) : (y))
#define GLASS_MAX(x,y) ((x) > (y) ? (x) : (y))
#define GLASS_LOW(k) (GLASS_MIN(a[k], GLASS_MIN(b[k], GLASS_MIN(c[k], d[k]))) - ((k) == 1 ? 6 : 3))
#define GLASS_HIGH(k) (GLASS_MAX(a[k], GLASS_MAX(b[k], GLASS_MAX(c[k], d[k]))) + 3)
#define GLASS_JITTER(n,k) \
    edge[n][k] = hit[k] + (GLASS_RANDOM - 0.5f) * 0.1f; \
    if (edge[n][k] <= 0 || edge[n][k] >= 1) edge[n][k] = hit[k]
#define GLASS_LAYER(l,r,u,v) \
    l[0] = hit[0] + ray[i][0] * (u) * cx; \
    l[1] = hit[1] + ray[i][1] * (u) * cy; \
    r[0] = hit[0] + ray[j][0] * (v) * nx; \
    r[1] = hit[1] + ray[j][1] * (v) * ny
#define GLASS_QUAD(k,w,x,y,z,late) \
    glassSetQuad(matrix, xyz, st, data, i * 5 + k, a, b, c, d, du, dv, \
                 w, x, y, z, hit, dir, offset, late, flags, speed)

/* Keep the first group's age and fade before its index, and the last
   group's age before its owner. Only reorder the compiler's stores. */
#ifdef VERSION_US_1_1
#define GLASS_LAST "$21"
#else
#define GLASS_LAST "$4"
#endif
#undef GLASS_LAST
/**
 * Breaks a pane into 80 spinning glass shards.
 * @behavior Takes a type 7 slot and its three child slots, cuts the pane into 16 wedges of 5 quads around the hit
 * point, and fills the shard quads, texture coordinates, motion data and colours. Records the rooms the shards can
 * reach.
 * @param owner Handle address to clear on free, or 0.
 * @param flags Bit 0x100 reflects the impact direction off the pane, halves the speed and draws the shards grey.
 * @param texture Texture index of the pane in the current texture buffer.
 * @param mode Material value; 1 selects the second microcode table.
 * @param a First corner of the pane.
 * @param b Second corner of the pane.
 * @param c Third corner of the pane.
 * @param d Fourth corner of the pane.
 * @param hit Impact point in pane coordinates from 0 to 1.
 * @param vec Impact direction, which MUST NOT be zero.
 * @param colour Tint of the shards, unused with flag 0x100.
 * @param normal Unit normal of the pane, read only with flag 0x100.
 * @param speed Shard speed in world units per second.
 * @return The head slot of the group.
 */
GlassGroup *particleNewGlass(int owner, int flags, int texture, int mode,
                             float *a, float *b, float *c, float *d,
                             float *hit, float *vec, float *colour, float *normal, float speed)
{
    float du[4], dv[4], dir[4], edge[16][2], ray[16][2];
    float offset[4], p[4], q[4], r[4], s[4];
    GlassGroup *g = getgroup(7), *g1, *g2, *g3;
    float (*matrix)[16] = g->matrix;
    GlassQuads *xyz, *st;
    GlassData *data;
    int i, red, green, blue;
    float length;

    g->flags = 4;
    g1 = g->child;
    xyz = (GlassQuads *)g1->matrix;
    g1->flags = GLASS_FLAGS;
    g2 = g1->child;
    st = (GlassQuads *)g2->matrix;
    g2->flags = GLASS_FLAGS;
    g3 = g2->child;
    data = (GlassData *)g3->matrix;
    g3->flags = GLASS_FLAGS;
    g->age = 0;
    g->life = 1.7f;
    g->fade = 0;
    g->index = -1;
    g->rate = 0;
    g->state = 0;
    g->owner = (void *)owner;
#ifdef VERSION_US_1_1
    g1->age = 0;
    g1->fade = 0;
    g1->life = 0;
    g1->index = -1;
    g1->rate = 0;
    g1->state = 0;
    g1->owner = 0;
    g2->age = 0;
    g2->life = 0;
    g2->fade = 0;
    g2->owner = 0;
    g2->index = -1;
    g2->rate = 0;
    g2->state = 0;
#else
    g1->fade = 0;
    g1->life = 0;
    g1->state = 0;
    g1->index = -1;
    g1->rate = 0;
    g1->owner = 0;
    g1->age = 0;
    g2->state = 0;
    g2->owner = 0;
    g2->life = 0;
    g2->index = -1;
    g2->fade = 0;
    g2->rate = 0;
    g2->age = 0;
#endif
    g3->index = -1;
    g3->age = 0;
    g3->owner = 0;
    g3->life = 0;
    g3->fade = 0;
    g3->rate = 0;
    data->texture = texture;
    data->mode = mode;
    if (mode == 1) data->program = 2;
    else data->program = 0;
    du[0] = b[0] - a[0];
    du[1] = b[1] - a[1];
    du[2] = b[2] - a[2];
    dv[0] = c[0] - a[0];
    dv[1] = c[1] - a[1];
    dv[2] = c[2] - a[2];
    length = 1 / sqrtf(vec[0]*vec[0] + vec[1]*vec[1] + vec[2]*vec[2]);
    dir[0] = vec[0] * length;
    dir[1] = vec[1] * length;
    dir[2] = vec[2] * length;
    if (flags & 256) {
        float dot = 2 * (dir[0]*normal[0] + dir[1]*normal[1] + dir[2]*normal[2]);
        dir[0] -= dot * normal[0];
        dir[1] -= dot * normal[1];
        dir[2] -= dot * normal[2];
        g->flags |= 256;
        speed *= 0.5f;
    }
    data->count = 80;
    GLASS_JITTER(0,0);
    edge[0][1] = 0;
    edge[2][0] = 1;
    edge[2][1] = 0;
    edge[4][0] = 1;
    GLASS_JITTER(4,1);
    edge[6][0] = 1;
    edge[6][1] = 1;
    GLASS_JITTER(8,0);
    edge[8][1] = 1;
    edge[10][0] = 0;
    edge[10][1] = 1;
    edge[12][0] = 0;
    GLASS_JITTER(12,1);
    edge[14][0] = 0;
    edge[14][1] = 0;
    {
        int i;
        for (i = 1; i < 16; i += 2) {
            int j = (i + 1) % 16;
            edge[i][0] = edge[i-1][0] + (edge[j][0] - edge[i-1][0]) * 0.5f;
            edge[i][1] = edge[i-1][1] + (edge[j][1] - edge[i-1][1]) * 0.5f;
        }
    }
    for (i = 0; i < 16; i++) {
        ray[i][0] = edge[i][0] - hit[0];
        ray[i][1] = edge[i][1] - hit[1];
    }
    for (i = 0; i < 16; i++) {
        int j = (i + 1) % 16;
        float angle = atan2(ray[i][1], ray[i][0]);
        float unitsPerRadian = 325.94931f;
        float next = atan2(ray[j][1], ray[j][0]);
        int k = (int)(angle * unitsPerRadian + 0.5f);
        int n = (int)(next * 325.94931f + 0.5f);
        float cx = g_SinTable[(k+512)&2047], cy = g_SinTable[k&2047];
        float nx = g_SinTable[(n+512)&2047], ny = g_SinTable[n&2047];
        float inner = GLASS_RANDOM * 0.05f + 0.1f;
        float near = GLASS_RANDOM * 0.05f + 0.2f;
        float middle = GLASS_RANDOM * 0.05f + 0.3f;
        float far = middle + GLASS_RANDOM * 0.05f;
        float outer = GLASS_RANDOM * 0.05f + 0.5f;
        float last = GLASS_RANDOM * 0.05f + 0.7f;
        offset[0] = ray[i][0] + (ray[j][0] - ray[i][0]) * 0.5f;
        offset[1] = ray[i][1] + (ray[j][1] - ray[i][1]) * 0.5f;
        {
            float norm = sqrtf(offset[0]*offset[0] + offset[1]*offset[1]);
            offset[0] /= norm;
            offset[1] /= norm;
        }
        if (cx < 0) cx = -cx;
        if (cy < 0) cy = -cy;
        if (nx < 0) nx = -nx;
        if (ny < 0) ny = -ny;
        p[0] = hit[0];
        p[1] = hit[1];
        GLASS_LAYER(q,r,inner,near);
        GLASS_QUAD(0,p,q,r,r,0);
        GLASS_LAYER(p,s,middle,far);
        GLASS_QUAD(1,q,p,r,s,0);
        GLASS_LAYER(q,r,outer,outer);
        GLASS_QUAD(2,q,p,r,s,0);
        GLASS_LAYER(p,s,last,last);
        GLASS_QUAD(3,q,p,r,s,0);
        q[0] = hit[0] + ray[i][0];
        q[1] = hit[1] + ray[i][1];
        r[0] = hit[0] + ray[j][0];
        r[1] = hit[1] + ray[j][1];
        GLASS_QUAD(4,q,p,r,s,1);
    }
    if (flags & 256) {
        green = 127; red = 127; blue = 127;
    } else {
        red = colour[0] * 27 + 100;
        green = colour[1] * 27 + 100;
        blue = colour[2] * 27 + 100;
    }
    {
        int i;
        for (i = 0; i < 80; i++) {
            unsigned int col = 0x7f000000 | (blue << 16) | (green << 8) | red;
            data->colour[i][0] = col;
            data->colour[i][1] = col;
            data->colour[i][2] = col;
            data->colour[i][3] = col;
        }
    }
    {
        float x0 = GLASS_LOW(0), x1 = GLASS_HIGH(0);
        float y0 = GLASS_LOW(1), y1 = GLASS_HIGH(1);
        float z0 = GLASS_LOW(2), z1 = GLASS_HIGH(2);
        bgCalcRoomArray(g->rooms,x0,x1,y0,y1,z0,z1);
#ifdef VERSION_US_1_1
        bgCalcRoomArray(g1->rooms,x0,x1,y0,y1,z0,z1);
        bgCalcRoomArray(g2->rooms,x0,x1,y0,y1,z0,z1);
        bgCalcRoomArray(g3->rooms,x0,x1,y0,y1,z0,z1);
#endif
    }
    return g;
}
#undef GLASS_LOW
#undef GLASS_HIGH
#undef GLASS_FLAGS
#undef GLASS_MIN
#undef GLASS_MAX
#undef GLASS_QUAD
#undef GLASS_LAYER
#undef GLASS_JITTER
#undef GLASS_RANDOM

#define PARTICLE_JITTER() (newrnd() * 2.3283064e-10f - 0.5f)
/**
 * Emits new trail particles for one frame.
 * @behavior Frees the group when its rate is 0 and no particle is left alive. Otherwise appends one particle, or as
 * many as the rate calls for since the last emission, until the group holds 100.
 * @param g Trail group.
 */
void particleTrailTick(TrailGroup *g)
{
    int i, count = 0;
    if (!g->rate && (!g->count || g->time >= g->last + g->lifetime)) {
        particleFree((ParticleList *)g);
        return;
    }
    if (!g->count)
        count = 1;
    else if (g->count < 100)
        count = (g->time - g->last) / (1.0f / g->rate);
    for (i = 0; i < count && g->count < 100; i++) {
        ((ParticleArrays *)g->pos)->point[g->count][0] = g->origin[0];
        ((ParticleArrays *)g->pos)->point[g->count][1] = g->origin[1];
        ((ParticleArrays *)g->pos)->point[g->count][2] = g->origin[2];
        g->last = g->time;
        ((ParticleArrays *)g->offset)->offset[g->count] = PARTICLE_JITTER() * particleinfos[g->type].spread;
        ((ParticleArrays *)g->velocity)->velocity[g->count][0] = particleinfos[g->type].velocity[0] +
            particleinfos[g->type].variation[0] * PARTICLE_JITTER();
        ((ParticleArrays *)g->velocity)->velocity[g->count][1] = particleinfos[g->type].velocity[1] +
            particleinfos[g->type].variation[1] * PARTICLE_JITTER() + particleinfos[g->type].gravity;
        ((ParticleArrays *)g->velocity)->velocity[g->count][2] = particleinfos[g->type].velocity[2] +
            particleinfos[g->type].variation[2] * PARTICLE_JITTER();
        g->count++;
    }
}
/**
 * Does nothing for a manual group.
 * @behavior The owner of a manual group moves its particles itself.
 * @param group Manual group.
 */
void particleManualTick(void *group) {
}

#ifdef VERSION_EU
#define BURST_STEP(value) ((value) * updateframesf * 1.2f)
#else
#define BURST_STEP(value) ((value) * updateframesf)
#endif

/**
 * Integrates a burst group that has floor physics.
 * @behavior With flag bit 0x1, moves each particle, applies gravity and bounces it off the floor with friction. Other
 * bursts are not stepped; their positions are computed when drawn.
 * @param g Burst group.
 */
void particleBurstTick(BurstGroup *g) {
    int i;
    if (g->flags & 1) {
        for (i = 0; i < g->count; i++) {
            ParticleInfo *info;
            ((ParticleArrays *)g->pos)->pos[i][0] += BURST_STEP(g->velocity[i][0]);
            ((ParticleArrays *)g->pos)->pos[i][1] += BURST_STEP(g->velocity[i][1]);
            ((ParticleArrays *)g->pos)->pos[i][2] += BURST_STEP(g->velocity[i][2]);
            info = particleinfos;
            ((ParticleArrays *)g->velocity)->velocity[i][1] += BURST_STEP(particleinfos[g->type].gravity);
            if (g->pos[i][1] < g->floor && updateframesi > 0) {
                float *drag = &info->friction;
                ((ParticleArrays *)g->pos)->pos[i][1] = g->floor;
                ((ParticleArrays *)g->velocity)->velocity[i][1] = -g->velocity[i][1] * info[g->type].bounce;
                ((ParticleArrays *)g->velocity)->velocity[i][0] *= drag[g->type * (int)(sizeof(ParticleInfo) / sizeof(float))];
                ((ParticleArrays *)g->velocity)->velocity[i][2] *= drag[g->type * (int)(sizeof(ParticleInfo) / sizeof(float))];
            }
        }
    }
}
#undef BURST_STEP

#ifdef VERSION_EU
#define PARTICLE_FPS 50.0f
#else
#define PARTICLE_FPS 60.0f
#endif

/**
 * Emits and moves the particles of a stream group.
 * @behavior Frees the group when its rate is 0 and the newest particle has expired. Otherwise writes new particles into
 * the ring of 100 as the rate calls for, then applies gravity and velocity to every particle in use.
 * @param g Stream group.
 */
void particleStreamTick(StreamGroup *g)
{
    ParticleInfo *info = &particleinfos[g->type];
    int i = g->cursor;
    int j;
    int prev = i - 1;
    float dt = updateframesf / PARTICLE_FPS;
    if (prev < 0)
        prev += 100;
    if (!g->rate && (!g->count || g->time >= g->start[prev] + g->lifetime)) {
        particleFree((ParticleList *)g);
        return;
    }
    g->cursor += g->rate * (updateframesi / PARTICLE_FPS);
    if (g->count < (int)g->cursor)
        g->count = g->cursor;
    if ((int)g->cursor >= 100) {
        g->count = 100;
        g->cursor -= 100.0f;
    }
    while (i != (int)g->cursor) {
        ((ParticleArrays *)g->pos)->point[i][0] = g->origin[0];
        ((ParticleArrays *)g->pos)->point[i][1] = g->origin[1];
        ((ParticleArrays *)g->pos)->point[i][2] = g->origin[2];
        ((ParticleArrays *)g->velocity)->velocity[i][0] = info->velocity[0] + info->variation[0] * PARTICLE_JITTER();
        ((ParticleArrays *)g->velocity)->velocity[i][1] = info->velocity[1] + info->variation[1] * PARTICLE_JITTER();
        ((ParticleArrays *)g->velocity)->velocity[i][2] = info->velocity[2] + info->variation[2] * PARTICLE_JITTER();
        g->start[i] = g->time;
        g->offset[i] = PARTICLE_JITTER() * info->spread;
        if (++i >= 100)
            i = 0;
    }
    for (j = 0; j < g->count; j++) {
        ((ParticleArrays *)g->velocity)->velocity[j][1] += info->gravity * dt;
        ((ParticleArrays *)g->pos)->point[j][0] += g->velocity[j][0] * dt;
        ((ParticleArrays *)g->pos)->point[j][1] += g->velocity[j][1] * dt;
        ((ParticleArrays *)g->pos)->point[j][2] += g->velocity[j][2] * dt;
    }
}
#undef PARTICLE_JITTER
void matrixTransRotZXY(float *matrix, float x, float y, float z, float rx, float ry, float rz);

#ifdef VERSION_EU
#define GLASS_DRAG 0.96f
#else
#define GLASS_DRAG 0.97f
#endif
/**
 * Moves, spins and fades the glass shards.
 * @behavior For each shard whose age is not negative, rebuilds its world matrix, applies gravity and drag and sets the
 * alpha of its colours.
 * @param g Head slot of a glass group, with its three child slots.
 */
void particleGlassTick(GlassGroup *g)
{
    float dt = updateframesf / PARTICLE_FPS;
    float (*matrices)[16] = g->matrix;
    GlassGroup *next = g->child;
    GlassData *d;
    int i, j;
    d = (GlassData *)next->child->child->matrix;
    for (i = 0; i < d->count; i++) {
        float x = g->matrix[i][12] + d->velocity[i][0] * dt;
        float y = g->matrix[i][13] + d->velocity[i][1] * dt;
        float z = g->matrix[i][14] + d->velocity[i][2] * dt;
        d->age[i] += dt;
        if (d->age[i] >= 0.0f) {
            float fade;
            unsigned int alpha;
            matrixTransRotZXY(matrices[i], x, y, z, d->rotation[i][0], d->rotation[i][1], d->rotation[i][2]);
            d->velocity[i][1] += dt * -7.5f;
            for (j = 0; j < updateframesi; j++) {
                d->velocity[i][0] *= GLASS_DRAG;
                d->velocity[i][2] *= GLASS_DRAG;
            }
            d->rotation[i][0] += d->spin[i][0] * dt;
            d->rotation[i][1] += d->spin[i][1] * dt;
            d->rotation[i][2] += d->spin[i][2] * dt;
            fade = 1.0f;
            if (g->flags & 0x100) {
                if (d->age[i] > 0.7f)
                    fade = 0.7f - (d->age[i] - 1.0f) * 4.0f;
            } else {
                fade = 1.0f - d->age[i] / 0.9f;
            }
            if (fade < 0.0f)
                fade = 0.0f;
            alpha = (unsigned int)(int)(fade * 127.0f) << 24;
#ifdef VERSION_US_1_1
            d->colour[i][0] = (d->colour[i][0] & 0xffffff) | alpha;
            d->colour[i][1] = (d->colour[i][1] & 0xffffff) | alpha;
            d->colour[i][2] = (d->colour[i][2] & 0xffffff) | alpha;
            d->colour[i][3] = (d->colour[i][3] & 0xffffff) | alpha;
#else
            d->colour[i][0] &= 0xffffff;
            d->colour[i][1] &= 0xffffff;
            d->colour[i][2] &= 0xffffff;
            d->colour[i][3] &= 0xffffff;
            d->colour[i][0] |= alpha;
            d->colour[i][1] |= alpha;
            d->colour[i][2] |= alpha;
            d->colour[i][3] |= alpha;
#endif
        }
    }
}
#undef GLASS_DRAG

void particleExplosionTick(ExplosionGroup *g);
int bgIsAnyRoomsVisibleByPlayer(int *rooms, int player);
#ifdef VERSION_EU
#define MOVE_PARTICLE(v) ((v) * updateframesf * 1.2f)
#else
#define MOVE_PARTICLE(v) ((v) * updateframesf)
#endif

#ifdef VERSION_EU
/* The EU program keeps the switch table in $20 and the type table in $19. The compiler ties the two and picks the
   other way round, so their address loads and uses trade registers here. */
__asm__(".macro lui table,types:vararg\n.purgem lui\n"
        ".macro sd saved,slot\n.purgem sd\n"
        ".macro lui second,target:vararg\n.purgem lui\n"
        "lui \\table,\\target\nsd \\saved,\\slot\nlui \\second,\\types\ntickBase\n.endm\n.endm\n.endm\n"
        ".macro tickBase\n.macro addiu dst,base,low:vararg\n.purgem addiu\n"
        ".ifc \\base,$20\naddiu \\dst,$19,\\low\ntickBase\n.exitm\n.endif\n"
        ".ifc \\base,$19\naddiu \\dst,$20,\\low\n.purgem tickBase\n.exitm\n.endif\n"
        "addiu \\dst,\\base,\\low\ntickBase\n.endm\n.endm");
#endif
/**
 * Ages every particle group and runs its per-type update.
 * @behavior Ends start delays, frees expired groups of types that do not respawn, refreshes the room visibility flags
 * and calls the tick of each type. It MUST run once per game frame.
 */
void particleTick(void)
{
    int i, j;
    for (i = 0; i < 100; i++) {
        TickGroup *g = &((TickGroup *)pgroups)[i];
        if (g->type == -1)
            continue;
        g->age += updateframesf / PARTICLE_FPS;
        if (g->delay > 0 && g->age >= g->delay) {
            g->age -= g->delay;
            g->delay = 0;
        }
        if (g->age >= g->life && particletypeinfos[g->type].respawns)
            particleFree((ParticleList *)g);
        if (g->type == -1 || g->delay != 0)
            continue;
        /* The EE reads flags and age together but writes only the flag word. */
        if (*(volatile unsigned long long *)&g->flags & 6) {
            g->flags &= ~0x78;
            if (bgIsAnyRoomsVisibleByPlayer(g->rooms, 0)) g->flags |= 8;
            if (bgIsAnyRoomsVisibleByPlayer(g->rooms, 1)) g->flags |= 16;
            if (bgIsAnyRoomsVisibleByPlayer(g->rooms, 2)) g->flags |= 32;
            if (bgIsAnyRoomsVisibleByPlayer(g->rooms, 3)) g->flags |= 64;
        }
        ((volatile TickGroup *)g)->flags = g->flags | 0x80;
        if ((*(volatile unsigned long long *)&g->flags & 0x7a) == 2)
            continue;
        switch (g->type) {
        case 12:
            particleExplosionTick((ExplosionGroup *)g);
            break;
        case 14:
            if (g->age > updateframesf / PARTICLE_FPS || !(g->viewmask & (g->viewmask - 1))) {
                g->data.pulse.pos[0] += MOVE_PARTICLE(g->data.pulse.vel[0]);
                g->data.pulse.pos[1] += MOVE_PARTICLE(g->data.pulse.vel[1]);
                g->data.pulse.pos[2] += MOVE_PARTICLE(g->data.pulse.vel[2]);
                if (updateframesi > 0) {
                    for (j = 0; j < 20; j++)
                        g->data.pulse.angle[j] = newrnd() * 2.3283064e-10f * 360.0f;
                }
            }
            break;
        case 3:
            if (g->age > updateframesf / PARTICLE_FPS || !(g->viewmask & (g->viewmask - 1))) {
                g->data.tracer.pos[0] += MOVE_PARTICLE(g->data.tracer.vel[0]);
                g->data.tracer.pos[1] += MOVE_PARTICLE(g->data.tracer.vel[1]);
                g->data.tracer.pos[2] += MOVE_PARTICLE(g->data.tracer.vel[2]);
            }
            break;
        case 6:
            particleTrailTick((TrailGroup *)g);
            break;
        case 4:
            particleBurstTick((BurstGroup *)g);
            break;
        case 11:
            particleManualTick(g);
            break;
        case 5:
            particleStreamTick((StreamGroup *)g);
            break;
        case 7:
            particleGlassTick((GlassGroup *)g);
            break;
        }
    }
}
#undef MOVE_PARTICLE
#undef PARTICLE_FPS
void dlSelectTextureKick(int texture);
int dlSetDitherMatrix(int mode);
void matrixVec3Mul4Aligned(float *m, float *in, float *out);

void *memdbAlloc(int);

#define PARTICLE_WORD(reg, value) { \
    register unsigned int word __asm__(reg) = (value); \
    *p++ = word; \
}

/* Write UV and XYZ using the depth selected by this effect. */
#define PARTICLE_VERTEX(v, depth) PARTICLE_XYZ(v, depth, 5)
#define PARTICLE_XYZ(v, depth, reg) \
    *p++ = 0; \
    *p++ = 3; \
    *p++ = 0; \
    *p++ = ((((int)v[0] << 4) + 27648) & 65535) | ((((int)v[1] << 4) + yOffset) << 16); \
    *p++ = (int)depth[2]; \
    *p++ = reg; \
    *p++ = 0

#define SPRITE_FLUSH(n) { \
    *header++ = 0; \
    *header++ = 0; \
    *header++ = 0; \
    *header++ = 0x6c008000 | ((9 * (n) + 1) << 16); \
    *header++ = 0x8000 | (n); \
    *header++ = 0x90ae4000; \
    *header++ = 0xeeeeeeee; \
    *header++ = 14; \
    gfxtag->id = 48; \
    gfxtag->next = vif_entry_pass; \
    gfxtag->qwc = 1; \
    gfxtag++; \
}

#define HOLD(op, name) \
    ".macro " #op " " #name ":vararg\n.purgem " #op "\n" \
    ".macro " #name "\n.purgem " #name "\n" #op " \\" #name "\n.endm\n"
#define END4 ".endm\n.endm\n.endm\n.endm\n"
#ifdef VERSION_US_1_1
/* The US 1.1 program loads the count before it spills the colour and starts the gravity products. */
__asm__(HOLD(sw, spillColour)
        HOLD(add.s, tailAge)
        HOLD(mul.s, fallGravity)
        ".macro lw count,slot\n.purgem lw\nlw \\count,\\slot\ntailAge\nspillColour\nfallGravity\n"
        END4);
#endif
/**
 * Draws a spark group as streaks.
 * @behavior Computes both ends of each streak from the group age with gravity, clips them and queues the visible quads
 * in batches of 23. Alpha fades over 0.4 s.
 * @param g Spark group.
 * @param colour Packed 0xBBGGRR colour.
 * @param offset Time in seconds from the head of a streak to its tail.
 * @param width Streak width as a fraction of its screen length.
 * @param m World to clip matrix.
 */
void particleSparkGroupGfx(Spark *g, int colour, float offset, float width, float *m)
{
    float from[4], to[4], u[4], v[4], a[4], b[4], c[4], d[4];
    float age = g->time;
    float tail = age + offset;
#ifdef VERSION_US_1_1
    float fall = -2.5f * age * age;
#else
    float fall = -2.5f * age * age;
#endif
    float drop = -2.5f * tail * tail;
#ifndef VERSION_US_1_1
    unsigned int alpha = (int)((0.4f - age) / 0.4f * 127) & 255;
#endif
#ifdef VERSION_US_1_1
    unsigned int *header;
#else
    unsigned int *header = 0;
#endif
    int count = 0, i;

    for (i = 0; i < g->count; i++) {
        float age = g->time;
        from[0] = g->pos[0] + g->velocity[i][0] * age;
        from[1] = g->pos[1] + g->velocity[i][1] * age + fall;
        from[2] = g->pos[2] + g->velocity[i][2] * age;
        to[0] = g->pos[0] + g->velocity[i][0] * tail;
        to[1] = g->pos[1] + g->velocity[i][1] * tail + drop;
        to[2] = g->pos[2] + g->velocity[i][2] * tail;
        matrixVec3Mul4Aligned(m, from, u);
        matrixVec3Mul4Aligned(m, to, v);
        if (u[0] >= -u[3] && u[0] <= u[3] &&
            u[1] >= -u[3] && u[1] <= u[3] &&
            u[2] >= -u[3] && u[2] <= u[3] &&
            v[0] >= -v[3] && v[0] <= v[3] &&
            v[1] >= -v[3] && v[1] <= v[3] &&
            v[2] >= -v[3] && v[2] <= v[3]) {
#ifdef VERSION_US_1_1
            unsigned int alpha = (int)((0.4f - g->time) / 0.4f * 127) & 255;
#endif
            float inv0, inv1;
            float dx, dy, x0, y0, z0, x1, y1, z1;
            if (!count) {
                header = memdbAlloc(32);
                gfxtag->id = 48;
                gfxtag->qwc = 2;
                gfxtag->next = header;
                gfxtag++;
            }
            inv0 = 1.0f / u[3];
            inv1 = 1.0f / v[3];
            u[0] *= inv0;
            u[1] *= inv0;
            u[2] *= inv0;
            v[0] *= inv1;
            v[1] *= inv1;
            v[2] *= inv1;
            x0 = window.xc + window.hw * u[0];
            y0 = window.yc + -window.hh * u[1];
            z0 = u[2] * -32767.0f + 32768.0f;
            x1 = window.xc + window.hw * v[0];
            y1 = window.yc + -window.hh * v[1];
            z1 = v[2] * -32767.0f + 32768.0f;
            dx = width * (x1 - x0) * 0.5f;
            dy = width * (y1 - y0) * 0.5f;
            /* Offset each end along the perpendicular to the streak. */
            c[0] = x0 + dy;
            c[1] = y0 - dx;
            d[0] = x1 + dy;
            d[1] = y1 - dx;
            a[0] = x0 - dy;
            a[1] = y0 + dx;
            a[2] = z0;
            b[0] = x1 - dy;
            b[1] = y1 + dx;
            b[2] = z1;
            {
#ifdef VERSION_EU
                const int yOffset = 30720;
#else
                const int yOffset = 30976;
#endif
                unsigned int *p;
                p = memdbAlloc(144);
                gfxtag->id = 48;
                *p = colour | (alpha << 24);
                gfxtag->next = p;
                p++;
                { int amount = 9; gfxtag->qwc = amount; }
                gfxtag++;
                *p++ = 0x3f800000;
                *p++ = 1;
                *p++ = 0;
                *p++ = 0;
                PARTICLE_XYZ(a, a, 13);
                *p++ = 64 << 20;
                PARTICLE_XYZ(c, a, 13);
                *p++ = 128 << 4;
                PARTICLE_VERTEX(b, a);
                *p++ = (128 << 4) | (64 << 20);
                PARTICLE_VERTEX(d, a);
            }
            if (++count == 23) {
                SPRITE_FLUSH(23);
                count = 0;
            }
        }
    }
    if (count)
        SPRITE_FLUSH(count);
}

#ifdef VERSION_US_1_1
/* The US 1.1 program loads the count before it spills the colour and starts the gravity products. */
__asm__(HOLD(sw, spillColour)
        HOLD(add.s, tailAge)
        HOLD(mul.s, fallGravity)
        ".macro lw count,slot\n.purgem lw\nlw \\count,\\slot\ntailAge\nspillColour\nfallGravity\n"
        END4);
#endif
/**
 * Draws a gun spark group as streaks.
 * @behavior Works as particleSparkGroupGfx with weaker gravity and a 0.3 s fade, and sends one packet per streak.
 * @param g Spark group.
 * @param colour Packed 0xBBGGRR colour.
 * @param offset Time in seconds from the head of a streak to its tail.
 * @param width Streak width as a fraction of its screen length.
 * @param m World to clip matrix.
 */
void particleGunSparkGroupGfx(Spark *g, int colour, float offset, float width, float *m)
{
    float from[4], to[4], u[4], v[4], a[4], b[4], c[4], d[4];
    float age = g->time;
    float tail = age + offset;
    float fall = -1.5f * age * age;
    float drop = -1.5f * tail * tail;
#ifndef VERSION_US_1_1
    unsigned int alpha = (int)((0.3f - age) / 0.3f * 127) & 255;
#endif
    int i;

    for (i = 0; i < g->count; i++) {
        float age = g->time;
        from[0] = g->pos[0] + g->velocity[i][0] * age;
        from[1] = g->pos[1] + g->velocity[i][1] * age + fall;
        from[2] = g->pos[2] + g->velocity[i][2] * age;
        to[0] = g->pos[0] + g->velocity[i][0] * tail;
        to[1] = g->pos[1] + g->velocity[i][1] * tail + drop;
        to[2] = g->pos[2] + g->velocity[i][2] * tail;
        matrixVec3Mul4Aligned(m, from, u);
        matrixVec3Mul4Aligned(m, to, v);
        if (u[0] >= -u[3] && u[0] <= u[3] &&
            u[1] >= -u[3] && u[1] <= u[3] &&
            u[2] >= -u[3] && u[2] <= u[3] &&
            v[0] >= -v[3] && v[0] <= v[3] &&
            v[1] >= -v[3] && v[1] <= v[3] &&
            v[2] >= -v[3] && v[2] <= v[3]) {
#ifdef VERSION_US_1_1
            unsigned int alpha = (int)((0.3f - g->time) / 0.3f * 127) & 255;
#endif
            float inv0 = 1.0f / u[3];
            float inv1 = 1.0f / v[3];
            float dx, dy, x0, y0, z0, x1, y1, z1;
            u[0] *= inv0;
            u[1] *= inv0;
            u[2] *= inv0;
            v[0] *= inv1;
            v[1] *= inv1;
            v[2] *= inv1;
            x0 = window.xc + window.hw * u[0];
            y0 = window.yc + -window.hh * u[1];
            z0 = u[2] * -32767.0f + 32768.0f;
            x1 = window.xc + window.hw * v[0];
            y1 = window.yc + -window.hh * v[1];
            z1 = v[2] * -32767.0f + 32768.0f;
            dx = width * (x1 - x0) * 0.5f;
            dy = width * (y1 - y0) * 0.5f;
            /* Offset each end along the perpendicular to the streak. */
            c[0] = x0 + dy;
            c[1] = y0 - dx;
            d[0] = x1 + dy;
            d[1] = y1 - dx;
            a[0] = x0 - dy;
            a[1] = y0 + dx;
            a[2] = z0;
            b[0] = x1 - dy;
            b[1] = y1 + dx;
            b[2] = z1;
            {
#ifdef VERSION_EU
                const int yOffset = 30720;
#else
                const int yOffset = 30976;
#endif
                unsigned int *p = memdbAlloc(176);
#ifdef VERSION_US_1_1
                register unsigned int format = 14;
                { unsigned int id = 48; gfxtag->id = id; }
                { unsigned int cmd = 0x6c0a8000; *p = cmd; }
                {
                    DmaTagPtr *packet = gfxtag;
                    packet->next = p;
                    p++;
                    { int count = 11; packet->qwc = count; }
                    { DmaTagPtr *next = packet + 1; gfxtag = next; }
                    *p++ = 0x8001;
                }
                PARTICLE_WORD("$3", 0x90ae4000);
                *p++ = 0xeeeeeeee;
                *p++ = format;
                *p++ = colour | (alpha << 24);
                *p++ = 0x3f800000;
#else
                unsigned int tag = 0x8001;
                gfxtag->id = 48;
                *p = 0x6c0a8000;
                gfxtag->next = p;
                p++;
                { int count = 11; gfxtag->qwc = count; }
                { DmaTagPtr *next = gfxtag + 1; gfxtag = next; }
                *p++ = tag;
                *p++ = 0x90ae4000;
                *p++ = 0xeeeeeeee;
                *p++ = 14;
                *p++ = colour | (alpha << 24);
                PARTICLE_WORD("$6", 0x3f800000);
#endif
                *p++ = 1;
                *p++ = 0;
                *p++ = 0;
                PARTICLE_VERTEX(a, a);
#ifdef VERSION_US_1_1
                *p++ = 64 << 20;
#else
                PARTICLE_WORD("$14", 64 << 20);
#endif
                PARTICLE_VERTEX(c, a);
                PARTICLE_WORD("$13", 128 << 4);
                PARTICLE_VERTEX(b, a);
                *p++ = (128 << 4) | (64 << 20);
                PARTICLE_VERTEX(d, a);
                *p++ = 0x140007fc;
                PARTICLE_WORD("$9", 0x11000000);
                *p++ = 0;
            }
        }
    }
}

/* The first two vertices set up the strip without drawing. */
#define SPRITE_QUAD() { \
    a[0] = screen[0] - size; \
    a[1] = screen[1] - size / 2; \
    a[2] = screen[2]; \
    b[0] = screen[0] + size; \
    b[1] = screen[1] - size / 2; \
    b[2] = screen[2]; \
    c[0] = screen[0] - size; \
    c[1] = screen[1] + size / 2; \
    c[2] = screen[2]; \
    d[0] = screen[0] + size; \
    d[1] = screen[1] + size / 2; \
    d[2] = screen[2]; \
    p = memdbAlloc(144); \
    gfxtag->id = 48; \
    *p = colour | (alpha << 24); \
    gfxtag->next = p; \
    p++; \
    { int amount = 9; gfxtag->qwc = amount; } \
    gfxtag++; \
    *p++ = 0x3f800000; \
    *p++ = 1; \
    *p++ = 0; \
    *p++ = 0; \
    PARTICLE_XYZ(a, a, 13); \
    *p++ = 64 << 20; \
    PARTICLE_XYZ(c, b, 13); \
    *p++ = 128 << 4; \
    PARTICLE_VERTEX(b, c); \
    *p++ = (128 << 4) | (64 << 20); \
    PARTICLE_VERTEX(d, d); \
}

/**
 * Draws a sprite spark group as textured quads.
 * @behavior Computes each spark from the group age with gravity and queues the visible sprites in batches of 23.
 * @param g Sprite spark group.
 * @param colour Packed 0xBBGGRR colour.
 * @param matrix World to clip matrix.
 */
void particleSpriteSparkGroupGfx(SpriteSpark *g, int colour, float *matrix)
{
    float screen[4], clip[4], a[4], b[4], c[4], d[4];
    float age = g->time;
#ifdef VERSION_US_1_1
    float fall = -2.5f * age * age;
    float scale = 60.0f / currentplayer->fov;
    unsigned int *header;
    int count = 0, i;
#else
    float scale = 60.0f / currentplayer->fov;
    float fall = -2.5f * age * age;
    unsigned int alpha = (int)((0.4f - age) / 0.4f * 32) & 255;
    unsigned int *header = 0;
    int count = 0, i;
#endif

    for (i = 0; i < g->count; i++) {
        float age = g->time;
        screen[0] = g->pos[0] + g->velocity[i][0] * age;
        screen[1] = g->pos[1] + g->velocity[i][1] * age + fall;
        screen[2] = g->pos[2] + g->velocity[i][2] * age;
        matrixVec3Mul4Aligned(matrix, screen, clip);
        if (clip[0] >= -clip[3] && clip[0] < clip[3] &&
            clip[1] >= -clip[3] && clip[1] < clip[3] &&
            clip[2] >= -clip[3] && clip[2] < clip[3]) {
#ifdef VERSION_EU
            const int yOffset = 30720;
#else
            const int yOffset = 30976;
#endif
#ifdef VERSION_US_1_1
            unsigned int alpha = (int)((0.4f - g->time) / 0.4f * 32) & 255;
#endif
            unsigned int *p;
            float inv;
            int size;
            if (!count) {
                header = memdbAlloc(32);
                gfxtag->id = 48;
                gfxtag->qwc = 2;
                gfxtag->next = header;
                gfxtag++;
            }
            size = scale * 100 / clip[2];
            inv = 1.0f / clip[3];
            clip[0] *= inv;
            clip[1] *= inv;
            clip[2] *= inv;
            screen[0] = window.xc + window.hw * clip[0];
            screen[1] = window.yc + -window.hh * clip[1];
            screen[2] = clip[2] * -32767.0f + 32768.0f;
            SPRITE_QUAD();
            if (++count == 23) {
                SPRITE_FLUSH(23);
                count = 0;
            }
        }
    }
    if (count)
        SPRITE_FLUSH(count);
}

/**
 * Applies the blast damage of an explosion for one frame.
 * @behavior Passes the stored blast data and the explosion age to explosionDamage.
 * @param g Explosion group.
 */
void particleExplosionTick(ExplosionGroup *g) {
    explosionDamage((int)g->target, g->origin, g->source, g->a, g->b, g->arg, g->time);
}

/**
 * Draws the sprites of an explosion.
 * @behavior Shows each sprite for 0.5 s after its start delay, growing with age and fading in the second half.
 * @param g Explosion group.
 * @param colour Packed 0xBBGGRR colour.
 * @param matrix World to clip matrix.
 */
void particleExplosionGfx(ExplosionGroup *g, int colour, float *matrix)
{
    float screen[4], clip[4], a[4], b[4], c[4], d[4];
    float scale = 60.0f / currentplayer->fov;
#ifdef VERSION_US_1_1
    unsigned int *header;
#else
    unsigned int *header = 0;
#endif
    int count = 0, i;

    for (i = 0; i < g->count; i++) {
        float age = (g->time - g->scale[i]) * 2;
        if (age > 0 && age <= 1) {
            float opacity;
            if (age > 0.5f)
                opacity = (1 - age) * 2;
            else
                opacity = 1;
            opacity *= 0.75f;
            screen[0] = g->pos[i][0];
            screen[1] = g->pos[i][1];
            screen[2] = g->pos[i][2];
            matrixVec3Mul4Aligned(matrix, screen, clip);
            if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
                clip[1] >= -clip[3] && clip[1] <= clip[3] &&
                clip[2] >= -clip[3] && clip[2] <= clip[3]) {
#ifdef VERSION_EU
                const int yOffset = 30720;
#else
                const int yOffset = 30976;
#endif
                unsigned int alpha = (int)(opacity * 127) & 255;
                unsigned int *p;
                float inv;
                int size;
                if (!count) {
                    header = memdbAlloc(32);
                    gfxtag->id = 48;
                    gfxtag->qwc = 2;
                    gfxtag->next = header;
                    gfxtag++;
                }
                size = age * scale * explosiondefs[g->kind].radius / clip[2];
                inv = 1.0f / clip[3];
                clip[0] *= inv;
                clip[1] *= inv;
                clip[2] *= inv;
                screen[0] = window.xc + window.hw * clip[0];
                screen[1] = window.yc + -window.hh * clip[1];
                screen[2] = clip[2] * -32767.0f + 32768.0f;
                SPRITE_QUAD();
                if (++count == 23) {
                    SPRITE_FLUSH(23);
                    count = 0;
                            continue;
                }
            }
        }
    }
    if (count)
        SPRITE_FLUSH(count);
}
#undef SPRITE_QUAD

/**
 * Draws the puffs of a smoke group.
 * @behavior Starts the puffs 0.1 s apart. Each rises, turns and grows for 1.5 s while fading in and out.
 * @param g Smoke group.
 * @param colour Packed 0xBBGGRR colour.
 * @param matrix World to clip matrix.
 */
void particleSmokeGfx(Smoke *g, int colour, float *matrix)
{
    float screen[4], clip[4], a[4], b[4], c[4], d[4];
    float scale = 60.0f / currentplayer->fov;
    int i;

    for (i = 0; i < g->count; i++) {
        float age = g->time - i * 0.5f / 5;
        if (age >= 0 && age < 1.5f) {
            float spin = g->angle[i];
            float opacity = 1;
            if (age < 0.5f)
                opacity = age * 2;
            else if (age > 1)
                opacity = (1.5f - age) * 2;
            if (spin < 0)
                spin = -spin;
            screen[0] = g->pos[0];
            screen[1] = g->pos[1] + spin * age * 0.01f;
            screen[2] = g->pos[2];
            matrixVec3Mul4Aligned(matrix, screen, clip);
            if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
                clip[1] >= -clip[3] && clip[1] <= clip[3] &&
                clip[2] >= -clip[3] && clip[2] <= clip[3]) {
                float inv = 1.0f / clip[3];
                float z = clip[2], angle, x, y;
#ifdef VERSION_US_1_1
                int size = scale * 120 / z * (age + 1), index;
#else
                int size = scale * 150 / z * (age + 1), index;
#endif
                int alpha;
                clip[0] *= inv;
                clip[1] *= inv;
                clip[2] *= inv;
                screen[0] = window.xc + window.hw * clip[0];
                screen[1] = window.yc + -window.hh * clip[1];
                angle = g->angle[i] * age * 3.14159265f / 180;
                index = (int)(angle * 325.94931f + 0.5f);
                y = size * g_SinTable[index & 2047];
                x = size * g_SinTable[(index + 512) & 2047];
                alpha = (int)(opacity * 40) & 255;
                screen[2] = clip[2] * -32767.0f + 32768.0f + 100;
                a[0] = screen[0] + x;
                a[1] = screen[1] + y * 0.5f;
                a[2] = screen[2];
                b[0] = screen[0] + y;
                b[1] = screen[1] - x * 0.5f;
                b[2] = screen[2];
                c[0] = screen[0] - y;
                c[1] = screen[1] + x * 0.5f;
                c[2] = screen[2];
                d[0] = screen[0] - x;
                d[1] = screen[1] - y * 0.5f;
                d[2] = screen[2];
                {
#ifdef VERSION_EU
                    const int yOffset = 30720;
#else
                    const int yOffset = 30976;
#endif
                    int qwc = 11;
                    unsigned int *p = memdbAlloc(qwc * 16);
                    gfxtag->id = 48;
                    *p = 0x6c0a8000;
                    gfxtag->next = p;
                    p++;
                    gfxtag->qwc = qwc;
                    gfxtag++;
                    *p++ = 0x8001;
                    *p++ = 0x90ae4000;
                    *p++ = 0xeeeeeeee;
                    *p++ = 14;
                    *p++ = colour | (alpha << 24);
                    *p++ = 0x3f800000;
                    *p++ = 1;
                    *p++ = 0;
                    *p++ = 0;
                    PARTICLE_VERTEX(a, a);
                    *p++ = 64 << 20;
                    PARTICLE_VERTEX(c, b);
                    *p++ = 128 << 4;
                    PARTICLE_VERTEX(b, c);
                    *p++ = (128 << 4) | (64 << 20);
                    PARTICLE_VERTEX(d, d);
                    *p++ = 0x140007fc;
                    *p++ = 0x11000000;
                    *p++ = 0;
                }
            }
        }
    }
}
float sqrtf(float);

/* Write the packet count before advancing the DMA tag. */
#define TRACER_VERTEX(v, z) *p++ = 2; *p++ = 0; \
    *p++ = ((((int)v[0] << 4) + 27648) & 65535) | ((((int)v[1] << 4) + yOffset) << 16); \
    *p++ = (int)z[2]; *p++ = 5; *p++ = 0
/**
 * Draws a tracer as a tapered streak.
 * @behavior Projects the start point and a point 1.1 times vec ahead, and sends one packet when both are in view.
 * @param group Tracer group.
 * @param colour Packed 0xBBGGRR colour.
 * @param m World to clip matrix.
 */
void particleTracerGfx(void *group, int colour, float *m)
{
    PGroup *g = group;
    float from[4], to[4], u[4], v[4], s[4], t[4], a[4], b[4], c[4], d[4];
    float width0, width1;
    float scale = 60.0f / currentplayer->fov;
    from[0] = g->pos[0];
    from[1] = g->pos[1];
    from[2] = g->pos[2];
    to[0] = g->pos[0] + g->vec[0] * 1.1f;
    to[1] = g->pos[1] + g->vec[1] * 1.1f;
    to[2] = g->pos[2] + g->vec[2] * 1.1f;
    matrixVec3Mul4Aligned(m, from, u);
    matrixVec3Mul4Aligned(m, to, v);
    width0 = 2 * u[3];
    width1 = 2 * v[3];
    if (u[0] >= -width0 && u[0] <= width0 &&
        u[1] >= -width0 && u[1] <= width0 &&
        u[2] >= -u[3] && u[2] <= u[3] &&
        v[0] >= -width1 && v[0] <= width1 &&
        v[1] >= -width1 && v[1] <= width1 &&
        v[2] >= -v[3] && v[2] <= v[3]) {
        float q0 = 1.0f / u[3], q1 = 1.0f / v[3];
        float dx, dy, inv;
        float length;
        float size0, size1;
        float deltax, deltay;
        float z0 = u[2], z1 = v[2];
        unsigned int *p;
        unsigned int rgba;
#ifdef VERSION_EU
        const int yOffset = 30720;
#else
        const int yOffset = 30976;
#endif
        size0 = scale * 30 / (z0 + 5);
        size1 = scale * 30 / (z1 + 5);
        u[0] *= q0;
        u[1] *= q0;
        u[2] *= q0;
        v[0] *= q1;
        v[1] *= q1;
        v[2] *= q1;
        s[0] = window.xc + window.hw * u[0];
        s[1] = window.yc + -window.hh * u[1];
        s[2] = u[2] * -32767.0f + 32768.0f;
        t[1] = window.yc + -window.hh * v[1];
        t[0] = window.xc + window.hw * v[0];
        t[2] = v[2] * -32767.0f + 32768.0f;
        deltax = t[0] - s[0];
        deltay = t[1] - s[1];
        length = sqrtf(deltax * deltax + deltay * deltay);
        inv = 1.0f / length;
        dy = deltay * inv;
        dx = deltax * inv;
        a[0] = s[0] + size0 * (-dx + dy);
        a[1] = s[1] + size0 * (-dy - dx) * 0.5f;
        b[0] = s[0] + size0 * (-dx - dy);
        b[1] = s[1] + size0 * (-dy + dx) * 0.5f;
        c[0] = t[0] + size1 * (dx + dy);
        c[1] = t[1] + size1 * (dy - dx) * 0.5f;
        d[0] = t[0] + size1 * (dx - dy);
        d[1] = t[1] + size1 * (dx + dy) * 0.5f;
        p = memdbAlloc(192);
        rgba = colour | 0x80000000;
        gfxtag->id = 48;
        *p = 0x6c0b8000;
        gfxtag->next = p;
        p++;
        { int count = 12; gfxtag->qwc = count; }
        { DmaTagPtr *next = gfxtag + 1; gfxtag = next; }
        *p++ = 0x8001;
        *p++ = 0xa02e4000;
        *p++ = 0xeeeeeeee;
        *p++ = 238;
        *p++ = rgba;
        *(float *)p++ = q0;
        *p++ = 1;
        *p++ = 0;
        *(float *)p++ = q0 * 0;
        *(float *)p++ = q0 * 0;
        TRACER_VERTEX(a, s);
        *(float *)p++ = q0 * 0;
        *(float *)p++ = q0;
        TRACER_VERTEX(b, s);
        *p++ = rgba;
        *(float *)p++ = q1;
        *p++ = 1;
        *p++ = 0;
        *(float *)p++ = q1;
        *(float *)p++ = q1 * 0;
        TRACER_VERTEX(c, t);
        *(float *)p++ = q1;
        *(float *)p++ = q1;
        TRACER_VERTEX(d, t);
        *p++ = 0x140007fc;
        *p++ = 0x11000000;
        *p++ = 0;
    }
}

#undef TRACER_VERTEX
/**
 * Draws a pulse as a line of rotated sprites.
 * @behavior Places the sprites along dir from the pulse position, using the colour and texture size of its pulsedefs
 * entry.
 * @param g Pulse group.
 * @param m World to clip matrix.
 */
void particlePulseGfx(Pulse *g, float *m)
{
    float scale = 60.0f / currentplayer->fov;
    int colour = pulsedefs[g->type].colour;
    float screen[4], clip[4], a[4], b[4], c[4], d[4];
    int i;
    for (i = 0; i < g->count; i++) {
        int type = g->type;
        screen[0] = g->pos[0] + g->dir[0] * i / 20;
        screen[1] = g->pos[1] + g->dir[1] * i / 20;
        screen[2] = g->pos[2] + g->dir[2] * i / 20;
        matrixVec3Mul4Aligned(m, screen, clip);
        if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
            clip[1] >= -clip[3] && clip[1] <= clip[3] &&
            clip[2] >= -clip[3] && clip[2] <= clip[3]) {
            float inv = 1.0f / clip[3];
            float z = clip[2], angle, x, y;
            int size, index;
            angle = g->angle[i] * 3.14159265f / 180;
            index = (int)(angle * 325.94931f + 0.5f);
            size = (i + 50.0f) * scale / z;
            clip[0] *= inv;
            clip[1] *= inv;
            clip[2] *= inv;
            screen[0] = window.xc + window.hw * clip[0];
            screen[2] = clip[2] * -32767.0f + 32768.0f;
            screen[1] = window.yc + -window.hh * clip[1];
            y = size * g_SinTable[index & 2047];
            x = size * g_SinTable[(index + 512) & 2047];
            a[0] = screen[0] + x;
            a[1] = screen[1] + y * 0.5f;
            a[2] = screen[2];
            b[0] = screen[0] + y;
            b[1] = screen[1] - x * 0.5f;
            b[2] = screen[2];
            c[0] = screen[0] - y;
            c[1] = screen[1] + x * 0.5f;
            c[2] = screen[2];
            d[0] = screen[0] - x;
            d[1] = screen[1] - y * 0.5f;
            d[2] = screen[2];
            {
#ifdef VERSION_EU
                const int yOffset = 30720;
#else
                const int yOffset = 30976;
#endif
                unsigned int *p = memdbAlloc(176);
                unsigned int tag = 0x8001;
                gfxtag->id = 48;
                *p = 0x6c0a8000;
                gfxtag->next = p;
                p++;
                gfxtag->qwc = 11;
                { DmaTagPtr *next = gfxtag+1; gfxtag = next; }
                *p++ = tag;
                *p++ = 0x90ae4000;
                *p++ = 0xeeeeeeee;
                *p++ = 14;
                *p++ = colour | 0x7f000000;
                PARTICLE_WORD("$6", 0x3f800000);
                *p++ = 1;
                *p++ = 0;
                *p++ = 0;
                PARTICLE_VERTEX(a, a);
                *p++ = particletextures[pulsedefs[type].texture].h << 20;
                PARTICLE_VERTEX(c, b);
                *p++ = particletextures[pulsedefs[type].texture].w << 4;
                PARTICLE_VERTEX(b, c);
                *p++ = (particletextures[pulsedefs[type].texture].w << 4) | (particletextures[pulsedefs[type].texture].h << 20);
                PARTICLE_VERTEX(d, d);
                *p++ = 0x140007fc;
                *p++ = 0x11000000;
                *p++ = 0;
            }
        }
    }
}
/**
 * Draws a beam as a line of randomly rotated sprites.
 * @behavior Places count sprites along vec from the start point, one fortieth of vec apart.
 * @param group Ray group.
 * @param input Packed 0xBBGGRR colour.
 * @param matrix World to clip matrix.
 */
void particleRayGfx(void *group, int input, float *matrix)
{
    int colour = input;
    float *m = matrix;
    PGroup *g = group;
    float screen[4], clip[4], a[4], b[4], c[4], d[4];
    float scale = 60.0f / currentplayer->fov;
    int i;
    for (i = 0; i < g->count; i++) {
        screen[0] = g->pos[0] + g->vec[0] * i / 40;
        screen[1] = g->pos[1] + g->vec[1] * i / 40;
        screen[2] = g->pos[2] + g->vec[2] * i / 40;
        matrixVec3Mul4Aligned(m, screen, clip);
        if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
            clip[1] >= -clip[3] && clip[1] <= clip[3] &&
            clip[2] >= -clip[3] && clip[2] <= clip[3]) {
            float inv = 1.0f / clip[3];
            float z = clip[2], angle, x, y;
            int size, index;
            int alpha = 127;
            clip[0] *= inv;
            size = (i + 50.0f) * scale / z;
            clip[1] *= inv;
            clip[2] *= inv;
            screen[0] = window.xc + window.hw * clip[0];
            screen[2] = clip[2] * -32767.0f + 32768.0f;
            screen[1] = window.yc + -window.hh * clip[1];
            angle = newrnd() * 2.3283064e-10f * 360 * 3.14159265f / 180;
            index = (int)(angle * 325.94931f + 0.5f);
            y = size * g_SinTable[index & 2047];
            x = size * g_SinTable[(index + 512) & 2047];
            a[0] = screen[0] + x;
            a[1] = screen[1] + y * 0.5f;
            a[2] = screen[2];
            b[0] = screen[0] + y;
            b[1] = screen[1] - x * 0.5f;
            b[2] = screen[2];
            c[0] = screen[0] - y;
            c[1] = screen[1] + x * 0.5f;
            c[2] = screen[2];
            d[0] = screen[0] - x;
            d[1] = screen[1] - y * 0.5f;
            d[2] = screen[2];
            {
#ifdef VERSION_EU
                const int yOffset = 30720;
#else
                const int yOffset = 30976;
#endif
                unsigned int *p = memdbAlloc(176);
                unsigned int tag = 0x8001;
                gfxtag->id = 48;
                *p = 0x6c0a8000;
                gfxtag->next = p;
                p++;
                { int count = 11; gfxtag->qwc = count; }
                { DmaTagPtr *next = gfxtag + 1; gfxtag = next; }
                *p++ = tag;
                *p++ = 0x90ae4000;
                *p++ = 0xeeeeeeee;
                *p++ = 14;
                *p++ = colour | (alpha << 24);
                PARTICLE_WORD("$6", 0x3f800000);
                *p++ = 1;
                *p++ = 0;
                *p++ = 0;
                PARTICLE_VERTEX(a, a);
                PARTICLE_WORD("$12", 64 << 20);
                PARTICLE_VERTEX(c, b);
                PARTICLE_WORD("$13", 64 << 4);
                PARTICLE_VERTEX(b, c);
                *p++ = (64 << 4) | (64 << 20);
                PARTICLE_VERTEX(d, d);
                *p++ = 0x140007fc;
                PARTICLE_WORD("$8", 0x11000000);
                *p++ = 0;
            }
        }
    }
}
#undef PARTICLE_WORD
#define TAKE(op, args...) ".macro " #op " " #args "\n.purgem " #op "\n"
#define PASS(op, name) TAKE(op, name:vararg) #op " \\" #name "\n"
#define END ".endm\n"
#define START(name, op, reg) \
    ".macro " #name "\n" TAKE(op, dst,rest:vararg) \
    ".ifnc \\dst," #reg "\n" #op " \\dst,\\rest\n" #name "\n.exitm\n.endif\n"
#define ARM(name) END END #name "\n"

/* The assembler puts the trail setup in the order of the program: the particle table first, the timing fields on their own
   bases, both scale constants in loop registers, one copy of the count for the test and the division, and the packet
   length after the second vertex. */
__asm__(HOLD(lui, textureBase)
        HOLD(sd, saveInfo)
        HOLD(daddu, clearIndex)
        HOLD(sd, saveGroup)
        HOLD(sd, saveTexture)
        HOLD(daddu, copyGroup)
        HOLD(s.s, saveScale)
        TAKE(lui, table,high)
        TAKE(sd, link,linkSlot)
        TAKE(addiu, tableOut,tableIn,low)
        HOLD(sd, saveFrame)
        "lui $3,\\high\nsaveInfo\naddiu $3,$3,\\low\nsaveGroup\ntextureBase\n"
        "saveTexture\ncopyGroup\nsaveScale\n"
        PASS(addiu, textureLow)
        "sd \\link,\\linkSlot\nclearIndex\nsaveFrame\n"
        END4 END4 END4);
__asm__(TAKE(lw, player,current)
        "lw $6,\\current\n"
        TAKE(lw, type,field)
        "lw $4,\\field\n"
        TAKE(l.s, fov,offset)
        "l.s \\fov,260(\\type)\n"
        TAKE(mult, product,kind,stride)
        "mult $4,$4,\\stride\n"
        TAKE(addu, info,index,base)
        "addu \\info,\\base,\\player\n"
        TAKE(addu, timing,from,step)
        "addu \\timing,\\player,\\base\n"
        PASS(lw, trailColour)
        HOLD(sw, saveColour)
        TAKE(daddu, texturePtr,src,zero)
        TAKE(lw, texture,textureSlot)
        TAKE(daddu, risePtr,lifePtr,nil)
        "daddu \\type,\\src,\\zero\ndaddu \\player,\\src,\\nil\nsaveColour\n"
        "lw \\texturePtr,\\textureSlot\n"
        TAKE(l.s, rise,riseOffset)
        TAKE(sll, texOff,texIdx,shift)
        TAKE(l.s, life,lifeOffset)
        "l.s \\life,12(\\src)\nsll \\texturePtr,\\texturePtr,\\shift\nl.s \\rise,24(\\type)\n"
        TAKE(addu, tex,baseTex,idxTex)
        "addu \\texturePtr,\\baseTex,\\texturePtr\n"
        TAKE(l.s, decay,decayOffset)
        "l.s \\decay,28(\\player)\n"
        TAKE(lw, arg,textureAddress)
        "lw \\arg,12(\\texturePtr)\n"
        END4 END4 END4 END4 END);
__asm__(".macro trailProject divide\n"
        TAKE(li.s, one,unit)
        TAKE(li.s, half,scale)
        "li.s \\half,\\unit\nli.s \\one,\\scale\n"
        START(trailRadians, li.s, $f2)
        "li.s \\dst,\\rest\n"
        TAKE(l.s, tmp,lifeSlot)
        "l.s $f1,\\lifeSlot\n"
        TAKE(l.s, spin,spinSlot)
        "l.s \\tmp,\\spinSlot\n"
        TAKE(div.s, fraction,age,life)
        "\\divide \\fraction,\\age,$f1\n"
        TAKE(mul.s, product,raw,time)
        "mul.s \\product,\\tmp,\\time\n"
        TAKE(div.s, angle:vararg)
        "\\divide \\angle\ntrailPerspective div.s\n"
        END4 END ARM(trailRadians)
        END END END);
__asm__(".macro trailPerspective divide\n"
        ".macro trailInv\n"
        TAKE(div.s, dest,num,den)
        ".ifnc \\dest,$f6\n\\divide \\dest,\\num,\\den\ntrailInv\n.exitm\n.endif\n"
        "\\divide \\dest,$f26,\\den\n"
        TAKE(add.s, idx,radians,bias)
        "add.s \\idx,\\radians,\\num\n"
        TAKE(add.s, w,width,unitX)
        "add.s \\w,\\width,\\bias\n"
        TAKE(add.s, h,height,unitY)
        "add.s \\h,\\height,\\bias\n"
        TAKE(lw, tw,heightSlot)
        "lw $21,\\heightSlot\n"
        TAKE(lw, th,widthSlot)
        "lw \\tw,\\widthSlot\n"
        PASS(li.s, depthScale)
        PASS(li.s, depthCentre)
        TAKE(li.s, alpha,opacityValue)
        HOLD(mul.s, rotatedX)
        TAKE(li.s, depth,depthValue)
        "li.s \\alpha,\\depthValue\nrotatedX\nli.s \\depth,\\opacityValue\n"
        PASS(mul.s, depthProduct)
        TAKE(mul.s, halfY,yRadius,yHalf)
        "mul.s \\halfY,\\yRadius,\\num\n"
        TAKE(mul.s, halfX,xRadius,xHalf)
        "mul.s \\halfX,\\xRadius,\\num\n"
        PASS(add.s, centredDepth)
        PASS(add.s, leftEdge)
        PASS(add.s, topEdge)
        PASS(add.s, otherEdge)
        TAKE(add.s, z,scaledZ,depthBias)
        "add.s \\z,\\scaledZ,\\alpha\n"
        TAKE(mul.s, opacity,fade,opacityScale)
        "mul.s \\opacity,\\fade,\\depth\n"
        PASS(s.s, leftPoint)
        PASS(s.s, topPoint)
        PASS(s.s, storeDepth)
        HOLD(s.s, screenDepth)
        PASS(mov.s, convertOpacity)
        "screenDepth\n"
        PASS(sll, opacityBits)
        TAKE(sll, maxV,heightBits,shiftV)
        "sll \\maxV,\\th,\\shiftV\n"
        TAKE(sll, maxU,widthBits,shiftU)
        "sll \\maxU,\\tw,\\shiftU\n"
        END4 END4 END4 END4 END4 END4 END4
        END "trailInv\n" END);
__asm__(TAKE(blez, count,empty)
        "trailPacket\ntrailProject div.s\ndaddu $5,\\count,$0\nblez $5,\\empty\n"
        TAKE(mtc1, countArg,fpCount)
        "mtc1 \\countArg,\\fpCount\n"
        TAKE(mtc1, countReg,fpLimit)
        "mtc1 $5,\\fpLimit\n"
        TAKE(slt, result,index,limit)
        "daddu $5,\\limit,$0\nslt \\result,\\index,$5\n"
        END4);
__asm__(START(trailPacket, addu, $13)
        HOLD(l.s, firstCoord)
        TAKE(li, length,amount)
        "addu \\length,\\rest\nfirstCoord\n"
        PASS(sw, formatWord)
        TAKE(sw, next,dest)
        "sw \\length,\\dest\n"
        TAKE(sh, count,tag)
        HOLD(sw, padding)
        PASS(addu, offsetXTrail)
        "padding\n"
        HOLD(addu, nextU)
        PASS(addu, offsetYTrail)
        "nextU\n"
        HOLD(sw, textureU)
        PASS(sll, shiftYTrail)
        "textureU\n"
        HOLD(addu, nextV)
        PASS(andi, maskXTrail)
        "nextV\n"
        HOLD(sw, textureV)
        TAKE(or, xy,x,y)
        "or \\xy,\\x,\\y\ntextureV\nli \\y,\\amount\n"
        PASS(addu, nextXYZTrail)
        "sh \\y,\\tag\n"
        HOLD(li, endTag)
        PASS(sw, vertexTag)
        "endTag\n"
        END4 END4 END4 END4 END4);
/**
 * Draws the particles of a trail group as rotated sprites.
 * @behavior Selects the info texture, staggers the particle ages by the info fadeIn time and draws the live, visible
 * ones with size growth and fade.
 * @param group Trail group.
 * @param m World to clip matrix.
 */
void particleTrailGfx(void *group, float *m)
{
    TrailGroup *g = group;
    float screen[4], clip[4], a[4], b[4], c[4], d[4];
    ParticleInfo *info = &particleinfos[g->type];
    float scale = 60.0f / currentplayer->fov;
    unsigned int colour = info->colour;
    float life = particleinfos[g->type].lifetime;
    float rise = particleinfos[g->type].fadeIn;
    float decay = particleinfos[g->type].duration;
    int i, limit;

    dlSelectTextureKick(particletextures[info->texture].tex);
    dlSetDitherMatrix(2);
    limit = g->count;
    for (i = 0; i < limit; i++) {
        float age = g->time - i * rise / limit;
        if (age >= 0 && age < life) {
            float fraction = age / info->lifetime;
            register float spin __asm__("$f5") = g->offset[i] * age;
            register float rad __asm__("$f2") = 3.14159265f;
            float angle = spin * rad / 180;
            float alpha = 1;
            register float vertical __asm__("$f1") = spin;
            if (age < rise)
                alpha = age / rise;
            else if (age > life - decay)
                alpha = (life - age) / decay;
            if (spin < 0)
                vertical = -spin;
            screen[0] = g->pos[i][0] + info->trailOffset[0] * spin + g->velocity[i][0] * age;
            screen[1] = g->pos[i][1] + info->trailOffset[1] * vertical + g->velocity[i][1] * age;
            screen[2] = g->pos[i][2] + info->trailOffset[2] * spin + g->velocity[i][2] * age;
            matrixVec3Mul4Aligned(m, screen, clip);
            if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
                clip[1] >= -clip[3] && clip[1] <= clip[3] &&
                clip[2] >= -clip[3] && clip[2] <= clip[3]) {
#ifdef VERSION_EU
                const int yOffset = 30720;
#else
                const int yOffset = 30976;
#endif
                int w, h, index, width, height;
                float size, x, y;
                float inv = 1.0f / clip[3];
                unsigned int opacity;
                unsigned int *p;
                clip[0] *= inv;
                clip[1] *= inv;
                clip[2] *= inv;
                size = info->size / clip[2] * scale;
                w = size * (1 + fraction * info->growthX);
                h = size * (1 + fraction * info->growthY);
                width = particletextures[info->texture].w;
                height = particletextures[info->texture].h;
                fraction = alpha * 300;
                screen[0] = window.xc + window.hw * clip[0];
                screen[1] = window.yc + -window.hh * clip[1];
                screen[2] = clip[2] * -32767.0f + 32768.0f + 100.0f;
                index = (int)(angle * 325.94931f + 0.5f);
                y = h * g_SinTable[index & 2047];
                x = w * g_SinTable[(index + 512) & 2047];
                a[0] = screen[0] + x;
                a[1] = screen[1] + y * 0.5f;
                a[2] = screen[2];
                b[0] = screen[0] + y;
                b[1] = screen[1] - x * 0.5f;
                b[2] = screen[2];
                c[0] = screen[0] - y;
                c[1] = screen[1] + x * 0.5f;
                c[2] = screen[2];
                d[0] = screen[0] - x;
                d[1] = screen[1] - y * 0.5f;
                d[2] = screen[2];
                opacity = fraction * (screen[2] * (1.0 / 32768)) > 127.0 ? 127 :
                    (unsigned int)(fraction * (screen[2] * (1.0 / 32768))) & 255;
                p = memdbAlloc(176);
                gfxtag->id = 48;
                *p = 0x6c0a8000;
                gfxtag->next = p;
                p++;
                gfxtag->qwc = 11;
                gfxtag++;
                *p++ = 0x8001;
                *p++ = 0x90ae4000;
                *p++ = 0xeeeeeeee;
                *p++ = 14;
                *p++ = colour | (opacity << 24);
                *p++ = 0x3f800000;
                *p++ = 1;
                *p++ = 0;
                *p++ = 0;
                PARTICLE_VERTEX(a, a);
                *p++ = height << 20;
                PARTICLE_VERTEX(c, b);
                *p++ = width << 4;
                PARTICLE_VERTEX(b, c);
                *p++ = (width << 4) | (height << 20);
                PARTICLE_VERTEX(d, d);
                *p++ = 0x140007fc;
                *p++ = 0x11000000;
                *p++ = 0;
            }
            limit = g->count;
        }
    }
}
__asm__(".purgem trailRadians\n.purgem trailPacket");
__asm__(".purgem trailProject\n.purgem trailInv\n.purgem trailPerspective");
void particleRender(int w, int h, unsigned int colour, float *a, float *b, float *c, float *d);

/**
 * Draws the particles of a burst group.
 * @behavior With flag bit 0x1 draws the stored positions; otherwise computes them from the group age.
 * @param g Burst group.
 * @param m World to clip matrix.
 */
void particleBurstGfx(BurstGroup *g, float *m)
{
    float screen[4], clip[4], a[4], b[4], c[4], d[4];
    ParticleInfo *info = &particleinfos[g->type];
    float scale = 60.0f / currentplayer->fov;
    int i;
    dlSelectTextureKick(particletextures[info->texture].tex);
    dlSetDitherMatrix(2);
    for (i = 0; i < g->count; i++) {
        float age = g->time;
        if (age >= 0.0f && age < info->lifetime) {
            float fraction = age / info->lifetime;
            float angle = g->offset[i] * age * 3.14159265f / 180.0f;
            float alpha = 1.0f;
            unsigned int colour = info->colour;
            int flags;
            if (age < info->fadeIn) {
                alpha = age / info->fadeIn;
                flags = g->flags;
            } else {
                flags = g->flags;
                if (age > info->lifetime - info->duration)
                    alpha = (info->lifetime - age) / info->duration;
            }
            if (flags & 1) {
                matrixVec3Mul4Aligned(m, g->pos[i], clip);
            } else {
                screen[0] = g->pos[i][0] + g->velocity[i][0] * age;
                screen[1] = g->pos[i][1] + g->velocity[i][1] * age;
                screen[2] = g->pos[i][2] + g->velocity[i][2] * age;
                matrixVec3Mul4Aligned(m, screen, clip);
            }
            if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
                clip[1] >= -clip[3] && clip[1] <= clip[3] &&
                clip[2] >= -clip[3] && clip[2] <= clip[3]) {
                float inv = 1.0f / clip[3];
                float size, x, y;
                int w, h, index;
                clip[0] *= inv;
                clip[1] *= inv;
                clip[2] *= inv;
                size = info->size / clip[2] * scale;
                w = size * (1.0f + fraction * info->growthX);
                h = size * (1.0f + fraction * info->growthY);
                screen[0] = window.xc + window.hw * clip[0];
                screen[1] = window.yc + -window.hh * clip[1];
                screen[2] = clip[2] * -32767.0f + 32768.0f + 100.0f;
                index = (int)(angle * 325.94931f + 0.5f);
                y = h * g_SinTable[index & 2047];
                x = w * g_SinTable[(index + 512) & 2047];
                a[0] = screen[0] + x;
                a[1] = screen[1] + y * 0.5f;
                a[2] = screen[2];
                b[0] = screen[0] + y;
                b[1] = screen[1] - x * 0.5f;
                b[2] = screen[2];
                c[0] = screen[0] - y;
                c[1] = screen[1] + x * 0.5f;
                c[2] = screen[2];
                d[0] = screen[0] - x;
                d[1] = screen[1] - y * 0.5f;
                d[2] = screen[2];
                particleRender(particletextures[info->texture].w, particletextures[info->texture].h,
                    colour | ((int)(alpha * 40.0f) << 24), a, b, c, d);
            }
        }
    }
}

/**
 * Draws the particles of a stream group.
 * @behavior Offsets each stored position by the info velocity and the particle age and draws the live, visible ones.
 * @param g Stream group.
 * @param m World to clip matrix.
 */
void particleStreamGfx(StreamGroup *g, float *m)
{
    float screen[4], clip[4], a[4], b[4], c[4], d[4];
    ParticleInfo *info = &particleinfos[g->type];
    float scale = 60.0f / currentplayer->fov;
    int i;
    dlSelectTextureKick(particletextures[info->texture].tex);
    dlSetDitherMatrix(2);
    for (i = 0; i < g->count; i++) {
        float age = g->time - g->start[i];
        if (age >= 0.0f && age < info->lifetime) {
            float fraction = age / info->lifetime;
            float angle = g->offset[i] * age * 3.14159265f / 180.0f;
            float alpha = 1.0f;
            unsigned int colour = info->colour;
            if (age < info->fadeIn)
                alpha = age / info->fadeIn;
            else if (age > info->lifetime - info->duration)
                alpha = (info->lifetime - age) / info->duration;
            screen[0] = g->pos[i][0] + info->velocity[0] * age;
            screen[1] = g->pos[i][1] + info->velocity[1] * age;
            screen[2] = g->pos[i][2] + info->velocity[2] * age;
            matrixVec3Mul4Aligned(m, screen, clip);
            if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
                clip[1] >= -clip[3] && clip[1] <= clip[3] &&
                clip[2] >= -clip[3] && clip[2] <= clip[3]) {
                float inv = 1.0f / clip[3];
                float size, x, y;
                int w, h, index;
                clip[0] *= inv;
                clip[1] *= inv;
                clip[2] *= inv;
                size = info->size / clip[2] * scale;
                w = size * (1.0f + fraction * info->growthX);
                h = size * (1.0f + fraction * info->growthY);
                index = (int)(angle * 325.94931f + 0.5f);
                y = h * g_SinTable[index & 2047];
                x = w * g_SinTable[(index + 512) & 2047];
                screen[0] = window.xc + window.hw * clip[0];
                screen[1] = window.yc + -window.hh * clip[1];
                screen[2] = clip[2] * -32767.0f + 32768.0f + 100.0f;
                a[0] = screen[0] + x;
                a[1] = screen[1] + y * 0.5f;
                a[2] = screen[2];
                b[0] = screen[0] + y;
                b[1] = screen[1] - x * 0.5f;
                b[2] = screen[2];
                c[0] = screen[0] - y;
                c[1] = screen[1] + x * 0.5f;
                c[2] = screen[2];
                d[0] = screen[0] - x;
                d[1] = screen[1] - y * 0.5f;
                d[2] = screen[2];
                particleRender(particletextures[info->texture].w, particletextures[info->texture].h,
                    colour | ((int)(alpha * 40.0f) << 24), a, b, c, d);
            }
        }
    }
}
void sceVu0MulMatrix(float *, float *, float *);

/* Spill the combined texture size after both loop constants, and store the address of the flush tag in the delay slot of
   the branch back to the loop. */
__asm__(".macro manualStore\n.macro sw reg,slot:vararg\n.purgem sw\n"
        ".ifc \\slot,168($sp)\n"
        ".macro li.s half,value\n.purgem li.s\nli.s \\half,\\value\nsw \\reg,\\slot\nmanualStore\n.endm\n.exitm\n.endif\n"
        ".ifc \\reg:\\slot,$5:4($2)\n"
        ".macro b target\n.purgem b\n"
        ".macro sw tag,place\n.purgem sw\nsw \\tag,\\place\nb \\target\nsw \\reg,\\slot\n.endm\n.endm\n.exitm\n.endif\n"
        "sw \\reg,\\slot\nmanualStore\n.endm\n.endm\nmanualStore");
/**
 * Draws the particles of a manual group.
 * @behavior Projects through the group matrix, fades by the group age and queues the visible sprites in batches of 23.
 * @param g Manual group.
 * @param matrix World to clip matrix.
 */
void particleManualGfx(ManualGroup *g, float *matrix)
{
    float m[16], screen[4], clip[4], a[4], b[4], c[4], d[4];
    ParticleInfo *info = &particleinfos[g->type];
    float scale = 60.0f / currentplayer->fov;
    int width = particletextures[info->texture].w;
    int height = particletextures[info->texture].h;
#ifdef VERSION_US_1_1
    unsigned int *header;
#else
    unsigned int *header = 0;
#endif
    int count = 0, i;

    dlSelectTextureKick(particletextures[info->texture].tex);
    dlSetDitherMatrix(2);
    sceVu0MulMatrix(m, matrix, g->matrix);
    for (i = 0; i < g->count; i++) {
        float age = g->age;
        if (age >= 0.0f && age < info->lifetime) {
            float rot = g->spin[i] * age;
            float angle;
            float alpha = 1;
            unsigned int colour = g->colour[i];

            angle = rot * 3.14159265f / 180;
            if (age < info->fadeIn)
                alpha = age / info->fadeIn;
            else if (age > info->lifetime - info->duration)
                alpha = (info->lifetime - age) / info->duration;
            screen[0] = g->pos[i][0];
            screen[1] = g->pos[i][1];
            screen[2] = g->pos[i][2];
            matrixVec3Mul4Aligned(m, screen, clip);
            if (clip[0] >= -clip[3] && clip[0] <= clip[3] &&
                clip[1] >= -clip[3] && clip[1] <= clip[3] &&
                clip[2] >= -clip[3] && clip[2] <= clip[3]) {
#ifdef VERSION_EU
                const int yOffset = 30720;
#else
                const int yOffset = 30976;
#endif
                float inv, size, x, y;
                int w, h, index;
                unsigned int *p;
                unsigned int rgba;
                int qwc = 9;
                DmaTagPtr *packet;
                if (!count) {
                    int n = 2;
                    header = memdbAlloc(n * 16);
                    gfxtag->id = 48;
                    gfxtag->next = header;
                    gfxtag->qwc = n;
                    gfxtag++;
                }

                size = info->size / clip[2] * scale;
                w = size * (1 + age * info->growthX);
                h = size * (1 + age * info->growthY);
                inv = 1.0f / clip[3];
                index = (int)(angle * 325.94931f + 0.5f);
                clip[0] *= inv;
                clip[1] *= inv;
                clip[2] *= inv;
                screen[0] = window.xc + window.hw * clip[0];
                screen[1] = window.yc + -window.hh * clip[1];
                screen[2] = clip[2] * -32767.0f + 32768.0f + 100.0f;

                y = h * g_SinTable[index & 2047];
                x = w * g_SinTable[(index + 512) & 2047];
                a[0] = screen[0] + x;
                a[1] = screen[1] + y * 0.5f;
                a[2] = screen[2];
                b[0] = screen[0] + y;
                b[1] = screen[1] - x * 0.5f;
                b[2] = screen[2];
                c[0] = screen[0] - y;
                c[1] = screen[1] + x * 0.5f;
                c[2] = screen[2];
                d[0] = screen[0] - x;
                d[1] = screen[1] - y * 0.5f;
                d[2] = screen[2];
                rgba = colour | ((int)(alpha * 40) << 24);
                p = memdbAlloc(qwc * 16);
                gfxtag->id = 48;
                *p = rgba;
                gfxtag->next = p;
                p++;
                gfxtag->qwc = qwc;
                gfxtag++;
                *p++ = 0x3f800000;
                *p++ = 1;
                *p++ = 0;
                *p++ = 0;
                PARTICLE_XYZ(a, a, 13);
                *p++ = height << 20;
                PARTICLE_XYZ(c, b, 13);
                *p++ = width << 4;
                PARTICLE_VERTEX(b, c);
                *p++ = (width << 4) | (height << 20);
                PARTICLE_VERTEX(d, d);
                if (++count == 23) {
                        *header++ = 0;
                        *header++ = 0;
                        *header++ = 0;
                        { register unsigned int word __asm__("$3") = 0x6cd08000; *header++ = word; }
                        { register unsigned int word __asm__("$5") = 0x8017; *header++ = word; }
                        { register unsigned int word __asm__("$4") = 0x90ae4000; *header++ = word; }
                        { register unsigned int word __asm__("$2") = 0xeeeeeeee; *header++ = word; }
                        { register unsigned int word __asm__("$3") = 14; *header++ = word; }
                        gfxtag->id = 48;
                        gfxtag->next = vif_entry_pass;
                        gfxtag->qwc = 1;
                        gfxtag++;
                        count = 0;
                }
            }
        }
    }
    if (count)
        SPRITE_FLUSH(count);
}
#undef START
#undef ARM
#undef END
#undef PASS
#undef TAKE
#undef END4
#undef HOLD
#undef SPRITE_FLUSH
#undef PARTICLE_XYZ
#undef PARTICLE_VERTEX
/**
 * Queues one textured particle quad.
 * @behavior Builds a packet in frame memory and appends its tag to gfxtag. The caller MUST have selected the texture
 * and MUST pass corners that are already in screen coordinates.
 * @param w Texture width.
 * @param h Texture height.
 * @param colour Packed 0xAABBGGRR colour.
 * @param a First corner, screen x, y and depth.
 * @param b Second corner.
 * @param c Third corner.
 * @param d Fourth corner.
 */
void particleRender(int w, int h, unsigned int colour, float *a, float *b, float *c, float *d)
{
#ifdef VERSION_EU
    const int yOffset = 30720;
#else
    const int yOffset = 30976;
#endif
    unsigned int *p = memdbAlloc(176);
    gfxtag->id = 48;
    *p = 0x6c0a8000;
    gfxtag->next = p;
    p++;
    gfxtag->qwc = 11;
    gfxtag++;
    *p++ = 0x8001;
    *p++ = 0x90ae4000;
    *p++ = 0xeeeeeeee;
    *p++ = 14;
    *p++ = colour;
    *p++ = 0x3f800000;
    *p++ = 1;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    *p++ = 3;
    *p++ = 0;
    *p++ = ((((int)a[0] << 4) + 27648) & 65535) | ((((int)a[1] << 4) + yOffset) << 16);
    *p++ = (int)a[2];
    *p++ = 5;
    *p++ = 0;
    *p++ = h << 20;
    *p++ = 0;
    *p++ = 3;
    *p++ = 0;
    *p++ = ((((int)c[0] << 4) + 27648) & 65535) | ((((int)c[1] << 4) + yOffset) << 16);
    *p++ = (int)c[2];
    *p++ = 5;
    *p++ = 0;
    *p++ = w << 4;
    *p++ = 0;
    *p++ = 3;
    *p++ = 0;
    *p++ = ((((int)b[0] << 4) + 27648) & 65535) | ((((int)b[1] << 4) + yOffset) << 16);
    *p++ = (int)b[2];
    *p++ = 5;
    *p++ = 0;
    *p++ = (w << 4) | (h << 20);
    *p++ = 0;
    *p++ = 3;
    *p++ = 0;
    *p++ = ((((int)d[0] << 4) + 27648) & 65535) | ((((int)d[1] << 4) + yOffset) << 16);
    *p++ = (int)d[2];
    *p++ = 5;
    *p++ = 0;
    *p++ = 0x140007fc;
    *p++ = 0x11000000;
    *p++ = 0;
}

void sceVu0MulMatrix(float *, float *, float *);

/**
 * Appends a DMA tag that sends a block of memory by reference.
 * @behavior Writes an id 48 tag to gfxtag and advances it. The block MUST stay unchanged until the frame has been sent.
 * @param addr Address of the block.
 * @param count Length of the block in quadwords.
 */
static __inline__ void glassRef(void *addr, int count)
{
    gfxtag->id = 48;
    gfxtag->next = addr;
    gfxtag->qwc = count;
    gfxtag++;
}

#define GLASS_VERTEX(v) \
    *(float *)p++ = v[0]; \
    *(float *)p++ = v[1]; \
    *(float *)p++ = v[2]

/**
 * Draws the shards of a glass group.
 * @behavior For each shard, combines its world matrix with the player view matrix and queues the matrix, texture and
 * vertex data for the microcode.
 * @param group Head slot of a glass group.
 * @param m Not used.
 */
void particleGlassGfx(void *group, float *m)
{
    GlassGroup *g = group;
    GlassGroup *xyz = g->child;
    GlassGroup *st = xyz->child;
    GlassGroup *meta = st->child;
    float (*matrices)[16] = g->matrix;
    GlassQuads *points = (void *)xyz->matrix;
    GlassQuads *textures = (void *)st->matrix;
    GlassData *data = (GlassData *)meta->matrix;
    int i;
    for (i = 0; i < data->count; i++) {
        float *matrix = memdbAlloc(64);
        unsigned int *p;
        sceVu0MulMatrix(matrix, currentplayer->view, matrices[i]);
        p = memdbAlloc(144);
        glassRef(vif_load_mmtx, 1);
        glassRef(matrix, 4);
        glassRef(vif_entry_loadm, 1);
        if (i < 2) {
            int tex = data->texture;
            if (tex < 0) tex = 0;
            glassRef(thistexbuf->entries[tex].kick, 8);
        }
        gfxtag->id = 48;
        gfxtag->next = p;
        *p++ = 0x6c018000 | ucode_loadgif[data->program];
        *p++ = 0x8004;
        *p++ = 0x302e4000;
        *p++ = 0x412;
        *p++ = 0;
        *p++ = ucode_loadxyzw[data->program] | 0x68048000;
        GLASS_VERTEX(points->v[i][0]);
        GLASS_VERTEX(points->v[i][1]);
        gfxtag->qwc = 9;
        gfxtag++;
        GLASS_VERTEX(points->v[i][2]);
        GLASS_VERTEX(points->v[i][3]);
        *p++ = ucode_loadst[data->program] | 0x68048000;
        GLASS_VERTEX(textures->v[i][0]);
        GLASS_VERTEX(textures->v[i][1]);
        GLASS_VERTEX(textures->v[i][2]);
        GLASS_VERTEX(textures->v[i][3]);
        *p++ = ucode_loadrgba[data->program] | 0x6e048000;
        *p++ = data->colour[i][0];
        *p++ = data->colour[i][1];
        *p++ = data->colour[i][2];
        *p++ = data->colour[i][3];
        glassRef(startucode[data->program], 1);
    }
}
#undef GLASS_VERTEX
#ifndef VERSION_US_1_1
/**
 * Tests whether a group may be drawn for the current player.
 * @behavior Requires no start delay, a view mask that is 0 or holds the player, and, for a room culled group that has
 * been ticked, a matching flag bit. Not built for US 1.1, which does the same test inline.
 * @param g Group slot.
 * @param viewmask Room visibility flag bit of the current player, 8 to 64.
 * @return Non-zero when visible.
 */
int particleGroupIsVisible(ParticleList *g, int viewmask) {
    if (g->delay == 0.0f) {
        if (g->viewmask == 0 || ((g->viewmask >> currentplayer->index) & 1)) {
            if (!(g->flags & 4) || (g->flags & viewmask) || !(g->flags & 0x80)) {
                return 1;
            }
        }
    }
    return 0;
}
#endif
void sceVu0MulMatrix(float *out, float *left, float *right);
int dlSetZB(int mode);
void dlSetBlend(int mode);

/* dlSetBlend mode of the first particle draw pass, and the live group limits of the spark and smoke pools. */
#ifdef VERSION_US_1_1
#define PARTICLE_BLEND 2
#define PARTICLE_ADD 3
#define VISIBLE(g) ((g)->delay == 0.0f && (!(g)->viewmask || (((int)(g)->viewmask >> currentplayer->index) & 1)) && \
                    (!((g)->flags & 4) || ((g)->flags & viewmask) || !((g)->flags & 0x80)))
#else
#define PARTICLE_BLEND 1
#define PARTICLE_ADD 2
#define VISIBLE(g) particleGroupIsVisible((ParticleList *)(g), viewmask)
#endif

/**
 * Draws every visible particle group for the current player.
 * @behavior Draws all groups in two passes, one per blend mode, and restores the depth buffer mode. It MUST run once
 * per player view.
 */
void particleGfx(void)
{
    float matrix[16];
    int zb, viewmask, i;
    sceVu0MulMatrix(matrix, currentplayer->projection, currentplayer->view);
    zb = dlSetZB(2);
    switch (currentplayer->index) {
    case 0: viewmask = 8; break;
    case 1: viewmask = 16; break;
    case 2: viewmask = 32; break;
    case 3: viewmask = 64; break;
    }
    dlSetBlend(PARTICLE_BLEND);
    for (i = 0; i < 100; i++) {
        TickGroup *g = &((TickGroup *)pgroups)[i];
        if (g->type == -1 || !VISIBLE(g))
            continue;
        switch (g->type) {
        case 2:
            dlSelectTextureKick(smoketexnum);
            dlSetDitherMatrix(2);
            particleSmokeGfx((Smoke *)g, 0x2f2f2f, matrix);
            break;
        case 6:
            if (particleinfos[g->index].blend == PARTICLE_BLEND)
                particleTrailGfx(g, matrix);
            break;
        case 4:
            if (particleinfos[g->index].blend == PARTICLE_BLEND)
                particleBurstGfx((BurstGroup *)g, matrix);
            break;
        case 11:
            if (particleinfos[g->index].blend == PARTICLE_BLEND)
                particleManualGfx((ManualGroup *)g, matrix);
            break;
        case 5:
            if (particleinfos[g->index].blend == PARTICLE_BLEND)
                particleStreamGfx((StreamGroup *)g, matrix);
            break;
        case 7:
            particleGlassGfx(g, matrix);
            break;
        case 0:
        case 1:
        case 3:
        case 8:
        case 9:
        case 10:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        }
    }
    dlSetBlend(PARTICLE_ADD);
    for (i = 0; i < 100; i++) {
        TickGroup *g = &((TickGroup *)pgroups)[i];
        if (g->type == -1 || !VISIBLE(g))
            continue;
        switch (g->type) {
        case 0:
            dlSelectTextureKick(sparktexnum);
            dlSetDitherMatrix(2);
            particleSparkGroupGfx((Spark *)g, 0xffffff, -0.03f, 0.075f, matrix);
            break;
        case 15:
            dlSelectTextureKick(gunsparktexnum);
            dlSetDitherMatrix(2);
            particleGunSparkGroupGfx((Spark *)g, 0xffffff, -0.06f, 0.075f, matrix);
            break;
        case 1:
            dlSelectTextureKick(spritesparktexnum);
            dlSetDitherMatrix(0);
            particleSpriteSparkGroupGfx((SpriteSpark *)g, pulsedefs[g->data.pulse.type].colour, matrix);
            break;
        case 12:
            dlSelectTextureKick(explosiontexnum);
            dlSetDitherMatrix(0);
            particleExplosionGfx((ExplosionGroup *)g, explosiondefs[g->data.explosion.kind].colour, matrix);
            break;
        case 14:
            if (g->age > 0 || !(g->viewmask & (g->viewmask - 1))) {
                dlSelectTextureKick(particletextures[pulsedefs[g->data.pulse.type].texture].tex);
                dlSetDitherMatrix(0);
                particlePulseGfx((Pulse *)g, matrix);
            }
            break;
        case 13:
            dlSelectTextureKick(raytexnum);
            dlSetDitherMatrix(0);
            particleRayGfx(g, 0x30ff30, matrix);
            break;
        case 3:
            if (g->age > 0 || !(g->viewmask & (g->viewmask - 1))) {
                dlSelectTextureKick(tracertexnum);
                dlSetDitherMatrix(2);
                particleTracerGfx(g, 0xffffff, matrix);
            }
            break;
        case 6:
            if (particleinfos[g->index].blend == PARTICLE_ADD)
                particleTrailGfx(g, matrix);
            break;
        case 4:
            if (particleinfos[g->index].blend == PARTICLE_ADD)
                particleBurstGfx((BurstGroup *)g, matrix);
            break;
        case 11:
            if (particleinfos[g->index].blend == PARTICLE_ADD)
                particleManualGfx((ManualGroup *)g, matrix);
            break;
        case 5:
            if (particleinfos[g->index].blend == PARTICLE_ADD)
                particleStreamGfx((StreamGroup *)g, matrix);
            break;
        }
    }
    dlSetZB(zb);
}
#undef VISIBLE
#undef PARTICLE_ADD
#undef PARTICLE_BLEND

/* The distance sentinel follows the group pointer in small data. */

#define EXPLOSION_COLOUR(g) ((unsigned int)explosiondefs[((TickGroup *)(g))->data.explosion.kind].colour)

/**
 * Finds the explosion that lights a point the most among the two nearest.
 * @behavior Considers explosions within explosionMaxDistance and weights their sprite brightness by distance. The
 * outputs are written only when one is found.
 * @bug In US 1.1 the previous nearest explosion is not kept as second when a nearer one is found.
 * @param point Point to light.
 * @param pos Receives the explosion centre.
 * @param dist Receives the distance to it.
 * @param rgb Receives the light colour, each part capped at 1.
 * @return 1 when an explosion was found, otherwise 0.
 */
int particleGetClosestExplosion(float *point, float *pos, float *dist, float *rgb)
{
    float limit;
    ParticleList *p;
    ExplosionGroup *first = 0, *second = 0;
    register float d1 __asm__("$f12");
    float d2;
    register float light1 __asm__("$f20");
    register float light2 __asm__("$f22");
    float range1, range2, weight1, weight2;
    int i;

    d2 = d1 = explosionMaxDistance;
#ifdef VERSION_US_1_1
    for (i = 0; i < 100; i++) {
        TickGroup *group = &((TickGroup *)pgroups)[i];
        float x, y, z, d;
        if (group->type != 12)
            continue;
        p = (ParticleList *)group;
        x = point[0] - p->origin[0];
        y = point[1] - p->origin[1];
        z = point[2] - p->origin[2];
        d = x * x + y * y + z * z;
#else
    for (p = usedpgroups[12]; p; p = p->next) {
        float x = point[0] - p->origin[0];
        float y = point[1] - p->origin[1];
        float z = point[2] - p->origin[2];
        float d = x * x + y * y + z * z;
#endif
        if (d < d1) {
#ifndef VERSION_US_1_1
            if (d1 < d2) {
                d2 = d1;
                second = first;
            }
#endif
            d1 = d;
            first = (ExplosionGroup *)p;
        } else if (d < d2) {
            d2 = d;
            second = (ExplosionGroup *)p;
        }
    }

    limit = explosionMaxDistance;
    if (d1 < limit || d2 < limit) {
        light1 = 0;
        light2 = 0;
        range1 = limit;
        range2 = limit;
        weight1 = limit;
        weight2 = limit;

        if (d1 < limit) {
            for (i = 0; i < EXPLOSION_PARTICLES; i++) {
                float age = (first->time - first->scale[i]) * 2;
                if (age > 0 && age <= 1)
                    light1 += age > 0.5f ? (1 - age) * 2 : 1;
            }
            light1 *= 4.0f / EXPLOSION_PARTICLES;
            range1 = sqrtf(d1);
#ifdef VERSION_US_1_1
            weight1 = range1 <= 3 ? 1 : 1 / (range1 - 2);
#else
            weight1 = range1 * 0.5f <= 2 ? 1 : 1 / (range1 * 0.5f - 1);
#endif
        }
        if (d2 < explosionMaxDistance) {
            for (i = 0; i < EXPLOSION_PARTICLES; i++) {
                float age = (second->time - second->scale[i]) * 2;
                if (age > 0 && age <= 1)
                    light2 += age > 0.5f ? (1 - age) * 2 : 1;
            }
            light2 *= 4.0f / EXPLOSION_PARTICLES;
            range2 = sqrtf(d2);
#ifdef VERSION_US_1_1
            weight2 = range2 <= 3 ? 1 : 1 / (range2 - 2);
#else
            weight2 = range2 * 0.5f <= 2 ? 1 : 1 / (range2 * 0.5f - 1);
#endif
        }

        if (d2 < explosionMaxDistance && light2 * weight2 > light1 * weight1) {
            pos[0] = second->origin[0];
            pos[1] = second->origin[1];
            pos[2] = second->origin[2];
            *dist = range2;
            rgb[0] = light2 * (1.0f / 255) * (EXPLOSION_COLOUR(second) & 255);
            rgb[1] = light2 * (1.0f / 255) * ((EXPLOSION_COLOUR(second) >> 8) & 255);
            {
                register float factor __asm__("$f0") = 1.0f / 255;
                register float intensity __asm__("$f1");
                intensity = light2 * factor;
                factor = intensity * ((EXPLOSION_COLOUR(second) >> 16) & 255);
                rgb[2] = factor;
            }
        } else {
            pos[0] = first->origin[0];
            pos[1] = first->origin[1];
            pos[2] = first->origin[2];
            *dist = range1;
            rgb[0] = light1 * (1.0f / 255) * (EXPLOSION_COLOUR(first) & 255);
            rgb[1] = light1 * (1.0f / 255) * ((EXPLOSION_COLOUR(first) >> 8) & 255);
            {
                register float factor __asm__("$f0") = 1.0f / 255;
                register float intensity __asm__("$f1");
                intensity = light1 * factor;
                factor = intensity * ((EXPLOSION_COLOUR(first) >> 16) & 255);
                rgb[2] = factor;
            }
        }

        if (rgb[0] > 1)
            rgb[0] = 1;
        if (rgb[1] > 1)
            rgb[1] = 1;
        if (rgb[2] > 1)
            rgb[2] = 1;
        return 1;
    }
    return 0;
}
#undef EXPLOSION_COLOUR
