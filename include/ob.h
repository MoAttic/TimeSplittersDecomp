#ifndef OB_H
#define OB_H

#include "ob_layout.h"
#include "bullet_layout.h"

void bglightRestart(void);
void bglightReset(void);
void obInstLightUpdate(ObInst *obj);
void obRestart(void);
void obReset(void);
void obCalcBounds(ObModel *ob, void *bounds);
void obRelocate(ObModel *ob, int base);
void obLoadSetClip(int clip);
void obResetTextures(void);
void obFreeTextures(ObTex *tex);
void *obLoad(int id);
void obPrecalcDbufGfxData(ObInst *input);
void obSetTexList(ObTex *tex, void *list);
void obTransform(void *a, void *b);
void obColour(void *a, void *b);
ObInst *obInstNew(int *owner, ObSkeletalModel *model);
void obInstResetOverride(ObInst *o);
void obInstDelete(ObInst *inst);
void obInstSetAnim(ObInst *o, int anim, float speed);
void obInstGfx(ObInst *inst, int flag);
void transformHead(void *ob, ObPart *part, float *mtx);
void obConfirmLastHitInst(void);
void obSetLastHitInst(void *inst, int part, int chunk, int poly);
void *obGetLastHitInst(int *part, int *chunk, int *poly);
int obInstLineTest(ObInst *inst, float *start, float *dir, int ray, float *hit, float *normal);
void obInstSetOverrideStates(ObInst *o, int a, int b, int c, unsigned char d);
void obInstSetOverrideCol(ObInst *o, float f, int a, int b, int c);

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

extern struct PlayerRecord *players;
extern float theta[][3];
extern float phi[][3];
extern float frontambient;
extern int window[];
extern int ucodetris;
extern int bgtris;
extern int bgcurtris;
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
