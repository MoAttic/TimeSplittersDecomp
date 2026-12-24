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

extern const char *flareTexturenames[8];
extern ZBPoint *zbval[4];
extern int flareTextureNum[8];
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
extern FlareFx flares[9];
#endif
#endif
#ifdef VERSION_US_2_0
#else
#ifdef VERSION_US_1_1
#else
extern FlareFx flares[9];
#endif
#endif
extern GSWord init_mp3[2];
extern FlareData flaredata[3];
extern int *currentplayer;
extern GlowTexBuffer *thistexbuf;
#endif
