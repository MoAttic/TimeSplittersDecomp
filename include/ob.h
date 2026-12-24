#ifndef OB_H
#define OB_H

#include "ob_layout.h"
#include "bullet_layout.h"

void bglightRestart(void);
void bglightReset(void);

extern Bullet MuzzleFlashBullet;
extern ObBgLight *bglights[];
extern int cycles;
extern int doclip;
extern float lighty[4][3];
extern int max_instances;
extern int num_deleted_instances;
extern int num_instances;
extern int numbglights;
extern void obPreloadTextures(int id);
extern void *obinstances;
extern int s_LastHitChunk;
extern int s_LastHitPart;
extern int s_LastHitPoly;
extern int s_PossibleLastHitChunk;
extern int s_PossibleLastHitPart;
extern int s_PossibleLastHitPoly;
extern void *s_pLastHitInst;
extern void *s_pPossibleLastHitInst;
extern void *tbuffers[];
extern LightTest test1;
extern LightTest test2;
extern LightTest test3;
extern int tests;
extern int totalcycles;
extern int totaltests;

extern ObPlayer *players;
extern float theta[][3];
extern float phi[][3];
extern float frontambient;
extern int ucode_loadgif[6];
extern int ucode_loadxyzw[6];
extern int ucode_loadst[6];
extern int ucode_loadrgba[6];
extern int ucode_loadnorm[6];
extern int ucode_loadbind[6];
extern ObDmaTag *gfxtag;
extern ObTextureBuffer *thistexbuf;
extern int startucode[6][8];
extern ObSkeleton skeletons[];
extern int *currentplayer;
extern void obPrecalcGfxData(ObModel *ob);
extern void partSetTextureOffset2(ObTex *t, int off) __asm__("partSetTextureOffset");
extern void getBoneMatrixNum(ObModel *model, ObBones *bones);
extern void v3NormalizeFaster(float *dst, const float *src);
#endif
