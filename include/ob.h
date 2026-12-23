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

#endif
