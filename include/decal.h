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

extern DecalCreateItem s_DecalCreateList[];
extern int s_DecalCreateListRead;
extern int s_DecalCreateListWrite;
extern DecalTex s_DecalTextures[];
extern Decal *s_Decals;
extern int s_DecalsToGroup;
extern int s_MaxNumDecals;
extern int s_MovingPropRoom;
extern int s_NextDecal[];
extern int s_NumGroups;
extern Decal *s_pDecalDrawList[];

extern int unlockedcheats;
extern int selectedcheats;
extern int allowedcheats;
extern DmaTagPtr *gfxtag;
#endif
