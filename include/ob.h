#ifndef OB_H
#define OB_H

#include "ob_layout.h"

void bglightRestart(void);
void bglightReset(void);

extern ObBullet MuzzleFlashBullet;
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
extern int s_LastHitPart__003a3118;
extern int s_LastHitPart__003aeaa0;
extern int s_LastHitPart__003c8d08;
extern int s_LastHitPoly;
extern int s_PossibleLastHitChunk;
extern int s_PossibleLastHitPart__003a311c;
extern int s_PossibleLastHitPart__003aeaa4;
extern int s_PossibleLastHitPart__003c8d0c;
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
extern int *ogCurPlayer __asm__("currentplayer");
extern void obPrecalcGfxDataCall(ObModel *ob) __asm__("obPrecalcGfxData");
extern void partSetTextureOffset2(ObTex *t, int off) __asm__("partSetTextureOffset");
extern void getBoneMatrixNumCall(ObModel *model, ObBones *bones) __asm__("getBoneMatrixNum");
extern void normalizeDirection(float *dst, const float *src) __asm__("v3NormalizeFaster");
#endif
