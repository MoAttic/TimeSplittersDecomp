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

extern UnlockDef unlock_bank;
extern UnlockDef unlock_botset1;
extern UnlockDef unlock_botset2;
extern UnlockDef unlock_botset3;
extern UnlockDef unlock_botset4;
extern UnlockDef unlock_botset5;
extern UnlockDef unlock_botset6;
extern UnlockDef unlock_botset7;
extern UnlockDef unlock_botsetup_duckman;
extern UnlockDef unlock_botsetup_funbunny;
extern UnlockDef unlock_botsetup_gingerbread;
extern UnlockDef unlock_botsetup_impersonator;
extern UnlockDef unlock_botsetup_robofish;
extern UnlockDef unlock_challengemode;
extern UnlockDef unlock_compound;
extern UnlockDef unlock_future;
extern UnlockDef unlock_graveyard;
extern UnlockDef unlock_lab;
extern UnlockDef unlock_mall;
extern UnlockDef unlock_playable_chrs[];
extern UnlockDef unlock_site;
extern UnlockDef unlock_spaceship;
extern UnlockDef unlock_story123;
extern UnlockDef unlock_story456;
extern UnlockDef unlock_story789;
extern UnlockDef unlock_streets;

extern UnlockDef unlock_playable_chrs[];
extern signed char pcarray[];
extern int chrpresets[];
extern UnlockDef unlock_botsetup_duckman;
extern UnlockDef unlock_botsetup_robofish;
extern UnlockDef unlock_botsetup_impersonator;
extern UnlockDef unlock_botsetup_gingerbread;
extern UnlockDef unlock_botsetup_funbunny;
extern UnlockDef unlock_story123;
extern UnlockDef unlock_story456;
extern UnlockDef unlock_story789;
extern UnlockDef unlock_graveyard;
extern UnlockDef unlock_site;
extern UnlockDef unlock_streets;
extern UnlockDef unlock_lab;
extern UnlockDef unlock_bank;
extern UnlockDef unlock_spaceship;
extern UnlockDef unlock_mall;
extern UnlockDef unlock_compound;
extern UnlockDef unlock_future;
extern UnlockDef unlock_botset1;
extern UnlockDef unlock_botset2;
extern UnlockDef unlock_botset3;
extern UnlockDef unlock_botset4;
extern UnlockDef unlock_botset5;
extern UnlockDef unlock_botset6;
extern UnlockDef unlock_botset7;
extern UnlockDef unlock_challengemode;

extern UnlockStoryEntry unlockStorydata[] __asm__("storydata");

#endif
