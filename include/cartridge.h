#ifndef CARTRIDGE_H
#define CARTRIDGE_H

#include "cartridge_layout.h"

void cartridgesRestart(void);
void cartridgesReset(void);
void cartridgesEnd(void);
void addCartridge(int player, int remote, int type, CaseHand *hand, CaseModelState *view, CaseGun *gun, CaseChr *chr);
void cartridgesTick(void);
extern CartridgePlayer *currentplayer;

extern const int cartridge_table[5];

extern void cartridgePropDelete(void *prop) __asm__("propDelete");

#endif
