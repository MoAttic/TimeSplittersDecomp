#ifndef CHEATS_H
#define CHEATS_H

#include "cheats_layout.h"

void cheatsUpdate(void);
int cheatsChrSelect(void);
int cheatsArcade(void);
int cheatsStory(void);
void cheatsMake(void);
void cheatsReset(void);

extern signed char pcarray[];

extern int cheatsUnlockedset(cheatsUnlockDef *u) __asm__("unlockedset");
extern CheatsGameParms cheatsCurgameparms __asm__("curgameparms");

#endif
