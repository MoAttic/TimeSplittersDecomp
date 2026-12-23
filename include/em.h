#ifndef EM_H
#define EM_H

#include "em_layout.h"

void emResetTexBuffer(int idx);
void emSelectTexBuffer(int idx);
void emRestart(void);
void emReset(void);
void emPrintStats(void);
void emLoadTextureAddr(int name, int texData, int *outid);
void emLoadTextureNum(int num, u8 *tex, int *outid);
void emLoadTextureName(char *name, void *tex, int *outid);

extern char emDmaTimeoutMsg1[];
extern char emDmaTimeoutMsg2[];
extern int li1;
extern int li2;
extern TexSize tsizes[];

#endif
