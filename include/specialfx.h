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

#endif
