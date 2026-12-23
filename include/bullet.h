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

#endif
