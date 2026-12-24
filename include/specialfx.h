#ifndef SPECIALFX_H
#define SPECIALFX_H

#include "specialfx_layout.h"

void specialfxPreload(void);
void specialfxRestart(void);
void specialfxReset(void);
void specialfxEnd(void);
extern SpecialfxGameParms curgameparms;

extern SpecialFxGroup fxgroups[];
extern const SpecialFxVector outdoorsDirection;
extern float planetspawncolours[3][6];
extern float spawnfadeouttime[];
extern SpawnFxGroup spawngroups[];
extern const char tsBlastTexture[];
extern const char tsElectricTexture[];
extern int tsblastnum;
extern int tselecnum;

extern FxTag *gfxtag;
extern FxBuffer *thistexbuf;
extern unsigned int ucode_loadxyzw[];
extern unsigned int ucode_loadst[];
extern unsigned int ucode_loadrgba[];
extern int startucode[];
extern SpecialFxPlayer *currentplayer;
extern float spawnfadeintime[];
extern float spawnlockedtime[];
extern float updateframesf;
extern int vif_load_mmtx[];
extern int vif_entry_loadm[];
#endif
