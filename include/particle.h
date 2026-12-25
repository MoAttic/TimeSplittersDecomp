#ifndef PARTICLE_H
#define PARTICLE_H

#include "particle_layout.h"

void particlePreload(void);
void particleRestart(void);
void particleReset(void);
void particleEnd(void);
void particleFree(ParticleList *pl);
void particleSetViewmask(int *p, int m);
void particleUpdateRate(ParticleList *p, float rate);
void particleUpdatePos(ParticleList *p, float *pos);
PGroup *particleNewGunSparks(int owner, float *pos, float *dir);
ExplosionGroup *particleNewExplosion(int owner, int kind, float *pos, int source, float *a, float *b, int arg, int *target);
PGroup *particleNewSmoke(int owner, float *pos);
PGroup *particleNewPulse(int owner, int in_type, float *pos, float *dir, int mask);
PGroup *particleNewStream(int a, int in_index, float *pos, int in_flag, float height, int in_rate);
PGroup *particleNewTracer(int a, float *pos, float *vec, int d);
PGroup *particleNewTrail(int a, int index, float *pos, int in_rate);
BurstGroup *particleNewBurst(int in_owner, int in_type, float *pos, int in_flag, float floor);
GlassGroup *particleNewGlass(int owner, int flags, int texture, int mode, float *a, float *b, float *c, float *d, float *hit, float *vec, float *colour, float *normal, float speed);
void particleTick(void);
void particleRender(int w, int h, unsigned int colour, float *a, float *b, float *c, float *d);
void particleGfx(void);
int particleGetClosestExplosion(float *point, float *pos, float *dist, float *rgb);
PGroup *particleNewSparks(int owner, float *pos, float *dir);
PGroup *particleNewSpriteSparks(int owner, int type, float *pos, float *dir);

extern ParticlePlayer *currentplayer;

extern ExplosionDef explosiondefs[];
extern int explosiontexnum;
extern ParticleList *freepgroups;
extern int gunsparktexnum;
extern ParticleInfo particleinfos[];
extern ParticleTex particletextures[];
extern PTypeInfo particletypeinfos[];
extern void *pgroups;
extern int raytexnum;
extern int smoketexnum;
extern int sparktexnum;
extern int spritesparktexnum;
extern int tracertexnum;
extern int usedpgroupSizes[];
extern ParticleList *usedpgroups[];
extern int vif_entry_pass[4];

extern DmaTagPtr *gfxtag;
extern int vif_load_mmtx[4];
extern int vif_entry_loadm[4];
extern int startucode[][8];
extern unsigned int ucode_loadgif[];
extern unsigned int ucode_loadxyzw[];
extern unsigned int ucode_loadst[];
extern unsigned int ucode_loadrgba[];
/*
 * Squared distance beyond which particleGetClosestExplosion ignores an explosion. Its own section keeps the compiler
 * from addressing it through gp.
 */
extern float explosionMaxDistance __attribute__((section(".sdata.p1")));
extern PRTex prtextures[] __asm__("particletextures");

#endif
