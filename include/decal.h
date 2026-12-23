#ifndef DECAL_H
#define DECAL_H

#include "decal_layout.h"

void decalPreload(void);
void decalRestart(void);
#ifndef VERSION_US_1_1
void decalReset(void);
#endif
void decalEnd(void);
void decalNewDecal(int kind, int room, DecalProp *prop, float *pos, float *normal);
int decalNewGlassDecal(int type, int room, float *pos, float *normal, Point *vertices, int count);
#ifndef VERSION_US_1_1
int decalRemoveDecal(int idx);
#endif
void decalRemoveDecalsFromProp(void *p);
void decalSetAlphaScale(int idx, float alpha);
void decalTick(void);
#ifndef VERSION_US_1_1
void decalGfx(int room);
void decalGfxMoving(void);
#endif
extern DecalPlayer *currentplayer;

#endif
