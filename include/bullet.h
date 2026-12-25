#ifndef BULLET_H
#define BULLET_H

#include "bullet_layout.h"

void bulletRestart(void);
void bulletReset(void);
int bulletTypeExplosive(int type);
Bullet *bulletNew(int type);
void bulletExplodeMines(float *pos, float radius);
void bulletGetMinesAttachedToProp(void *prop, int *a, int *b, int *c);
void bulletExplodeRemoteMine(Bullet *b);
void bulletGfx(void);
void bulletEnd(void);
void bulletGetBulletColour(int type, float *rgb);
Bullet *bulletGetClosest(float *pos, float *distance);
void bulletMakeAttachedMinesInvisible(void *prop);
void bulletTick(void);

extern const float bulletMaxDistance[];
extern int bullethead[2];
extern Bullet *bullets;
extern int bullettail[2];
extern int *ricochetsoundarrays[];

extern int glasshitreverse;
extern BulletRoomProp **roomprops;
extern BulletPlayer *players;
extern BulletChr *chrinfo;
#endif
