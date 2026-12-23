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
extern int planetspawncolours[3][6];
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
#ifdef VERSION_US_1_1
extern int fxLoad[] __asm__("vif_load_mmtx__00361220");
extern int fxEntry[] __asm__("vif_entry_loadm__00361230");
#endif
#ifdef VERSION_US_1_1
#elif defined(VERSION_EU)
extern int fxLoad[] __asm__("vif_load_mmtx__0036c530");
extern int fxEntry[] __asm__("vif_entry_loadm__0036c540");
#endif
#ifdef VERSION_US_1_1
#elif defined(VERSION_EU)
#else
extern int fxLoad[] __asm__("vif_load_mmtx__0036c1a0");
extern int fxEntry[] __asm__("vif_entry_loadm__0036c1b0");
#endif
#endif
