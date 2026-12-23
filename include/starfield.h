#ifndef STARFIELD_H
#define STARFIELD_H

#include "starfield_layout.h"

void starfieldPreload(void);
void starfieldRestart(void);
void starfieldReset(void);
void starfieldTick(void);
void starfieldGfx(void);

extern Fire spacefires[50];
extern int spacefiretexnum;
extern const StarOrigin starOrigin11;
extern const char starfield_tex1[];
extern const char starfield_tex2[];
extern int starfieldtexnum;
extern Star stars[200];

extern const float fireOrigin[3] __asm__("spacefirestart");
extern DmaTag *gfxtag;
extern StarWindow window;
extern StarPlayer *currentplayer;
extern const StarOrigin starOrigin47;
extern const StarOrigin starOrigin16;
#endif
