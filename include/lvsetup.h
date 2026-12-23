#ifndef LVSETUP_H
#define LVSETUP_H

#include "lvsetup_layout.h"

void lvTileSetLevelPreload(void);
void lvAllocTileSetSetup(LvTileSetSetup *s);
void lvCreateTileSetSetup(LvTileSetSetup *s);
int *lvGetLevelChrTypeNums(int level);
void lvGetChrTypeNumFromSetup(int slot, int *selected, int *levelDefault);
int lvGetGunComboNums(int param0);
int lvIsValidGunCombo(int combo, int param1);
void *lvGetARCADESetup(int level);
void *lvGetSTORYSetup(int level);
void *lvGetLevelSetup(int level);
int lvGetPropNum(int propid);
LastStandSpawn *lvGetRandomLastStandNPC(int group);
int lvGetRandomPad(int chr, int input);
int lvGetRandomPlayerSpawn(int param0);
int lvGetRandomAiSpawn(int param0);
int lvGetRandomPadExtref(int flags, float *pos);
int lvGetPseudoRandomPadExtref(int flags);
int lvGetPadExtrefFromData(int data);
void lvLevelSetPadNumbers(void);
void setupProp(LvsetupLvSetupProp *p);
int lvCheckCreateFlags(unsigned int flags);
int lvCheckCreateFlagsChallenge(unsigned int flags);
void lvLevelSetupPreload(void);
void lvLevelSetup(void);
int lvGetOverseerState(void);
float lvGetOverseerBackSleepTime(void);
void lvInitStoryState(void);

extern int challenge9cChrset[];
extern int gunpresets[][5];
extern int levelDefaultChrset[];
extern int setup_prison[];
extern int story_state1;
extern LastStandSpawn *tmparray[];

extern unsigned char *mmtempbuffer;
extern unsigned char *mmtempbuffer;
extern TilePads *tilepaddata[];
extern int chrpresets[][11];
extern int allowedcheats;
extern int selectedcheats;
extern int unlockedcheats;
extern int unlockedcheats;
extern int selectedcheats;
extern int tmpguns[] __asm__("tmpguns.107");
extern unsigned char setup_tileset[];
extern LvGun guns[];
extern LastStandCharacter *chrinfo;
extern LvsetupPlayer *players;

extern int lvsetupCurgameparms[] __asm__("curgameparms");
extern LvItemDef lvsetupItemdefs[] __asm__("itemdefs");
extern LvGunCombo lvsetupGuncombos[] __asm__("guncombos");
extern LvPad *lvsetupLevelpads __asm__("levelpads");

#endif
