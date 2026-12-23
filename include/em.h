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

#endif
