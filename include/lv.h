#ifndef LV_H
#define LV_H


#include "lv_layout.h"
int lvGetNumFromName(const char *name);
const char *lvGetNameFromNum(int level);
int lvGetTuneNum(void);
int lvGetSkyPropNum(void);
u32 lvGetBgCol(void);
void lvRestartBefore(void);
void lvResetBefore(void);
void lvPreload(void);
void lvRestartAfter(void);
void lvResetAfter(void);
void lvEnd(void);
void lvTickBefore(void);
void lvTickAfter(void);
void lvTickPlayer(void);
void lvGfx(void);
int lvGetDitherForXLU(void);

extern int challenge6a_barrel_pads[];
extern int lvGetGlowTexNum(void);
extern int lvgamenum;
extern int lvlevelnum;
extern int lvnumplayers;
extern unsigned char setup_bank_arcade[];
extern unsigned char setup_chinese_1up[];
extern unsigned char setup_chinese_arcade[];
extern unsigned char setup_compound_arcade[];
extern unsigned char setup_docks_1up[];
extern unsigned char setup_docks_arcade[];
extern unsigned char setup_future_arcade[];
extern unsigned char setup_graveyard_arcade[];
extern unsigned char setup_industrial_1up[];
extern unsigned char setup_industrial_arcade[];
extern unsigned char setup_lab_arcade[];
extern unsigned char setup_launch_1up[];
extern unsigned char setup_launch_arcade[];
extern unsigned char setup_mall_arcade[];
extern unsigned char setup_mansion_1up[];
extern unsigned char setup_mansion_arcade[];
extern unsigned char setup_planet_1up[];
extern unsigned char setup_planet_arcade[];
extern unsigned char setup_ron_ls[];
extern unsigned char setup_scifi_1up[];
extern unsigned char setup_scifi_arcade[];
extern unsigned char setup_site_dm[];
extern unsigned char setup_spaceship_arcade[];
extern unsigned char setup_streets_arcade[];
extern unsigned char setup_tech_arcade[];
extern unsigned char setup_tomb_1up[];
extern unsigned char setup_tomb_arcade[];
extern unsigned char setup_village_1up[];
extern unsigned char setup_village_arcade[];


#if defined(VERSION_US_1_1)
extern u8 fontflags;
#endif
extern const LvSoundPosition level11Ambient1;
extern const LvSoundPosition level11Ambient2;
extern const LvSoundPosition level11Ambient3;
extern const LvSoundPosition level21Ambient1;
extern const LvSoundPosition level21Ambient2;
extern const LvSoundPosition level21Ambient3;
extern const LvSoundPosition level17Ambient1;
extern const LvSoundPosition level17Ambient2;

#endif
