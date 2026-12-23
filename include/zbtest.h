#ifndef ZBTEST_H
#define ZBTEST_H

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

#endif
