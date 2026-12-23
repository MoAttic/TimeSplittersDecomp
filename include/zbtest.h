#ifndef ZBTEST_H
#define ZBTEST_H

#include "zbtest_layout.h"

void zbtestPreload(void);
void zbtestRestart(void);
void zbtestReset(void);
void zbtestRestartAfter(void);
void zbtestResetAfter(void);
void zbtestEnd(void);
void zbtestGfx(void);
void zbtestAdvanceAddPtr(void);
void zbtestAdvanceTestPtr(void);
void zbtestAdvanceDrawPtr(void);
void zbtestCopyZB(void);
void zbtestDoTest(void);

extern int CurrentAddIndex;
extern int addptr;
extern int drawptr;
extern int glowtexnum;
extern const char *glowtextures[];
extern int gs_simagenum;
extern int li3;
extern volatile int li4;
extern int numflarefx;
extern int numglows;
extern int numtorches;
extern int testptr;
extern const char torchTextureName[];
extern void *zbuffer;

#ifdef VERSION_US_2_0
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0036a290");
extern ZBPoint *zbval[4];
extern int flareTextureNum[8] __asm__("flareTextureNum__0036a5b8");
#endif
#ifdef VERSION_US_2_0
#elif defined(VERSION_US_1_1)
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0035f310");
extern ZBPoint *zbval[4];
extern int flareTextureNum[8] __asm__("flareTextureNum__0035f638");
#endif
#ifdef VERSION_US_2_0
#elif defined(VERSION_US_1_1)
#else
extern const char *flareTexturenames[8] __asm__("flareTexturenames__0036a620");
extern ZBPoint *zbval[4];
extern int flareTextureNum[8] __asm__("flareTextureNum__0036a948");
#endif
#ifdef VERSION_US_2_0
#else
extern TorchProp *torchprop;
extern int numzbvals[4];
extern Glow glows[60];
extern Torch torches[];
#endif
#ifdef VERSION_US_2_0
#else
#ifdef VERSION_US_1_1
extern FlareFx flares[9] __asm__("flares__01fe2a00");
#endif
#endif
#ifdef VERSION_US_2_0
#else
#ifdef VERSION_US_1_1
#else
extern FlareFx flares[9] __asm__("flares__01fe71c0");
#endif
#endif
extern GSWord initImage[2] __asm__("init_mp3.111");
extern FlareData flaredata[3];
extern int *currentplayer;
extern GlowTexBuffer *thistexbuf;
#endif
