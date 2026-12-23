#ifndef UNLOCK_H
#define UNLOCK_H

#include "unlock_layout.h"

int unlockedset(UnlockSet *set);
int unlockedEx(UnlockDef *def, int mode);
int chrPlayable(int chr);
int chrAvail(int chr);
int levelAvailSTORY(int lvl, int mode);
int levelAvail(int lvl);
int botsetAvail(int idx);
int challengeModeAvail(void);
int challengeAvail(int chal);

#endif
