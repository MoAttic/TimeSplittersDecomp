#ifndef ANIM_H
#define ANIM_H

#include "anim_layout.h"

#ifndef VERSION_US_1_1
struct AnimChr;
int curAnimBases(struct AnimChr *a, int slot);
#endif

void animUpdate(AnimUpdateOb *ob);
void calPropMatrices(PropOb *ob, float scale);
void loadAnimation(const char *name, int index);
void setAnimProp(int idx, int prop);
void calDoubleFillets(CalDoubleOb *ob, int idx, float t);
void calDoubleFilletTrans(CalDoubleOb *ob, int idx);
void animLoadMatrix(int idx);
void animSetMatrixArray(void *arr);
void animSetModelview(void *mtx, int mode);
void animPopModelview(void);
float *animGetModelview(void);
void animHitReact(AnimHitReact *anim);
void animHitReactUpdate(AhuOb *a);
void loadSkeleton(int idx, int arg);
void animRestart(void);
void animReset(void);
void animMake(void);
void animTest(void *object);

extern float animMTX[][16];
extern int animMTX_offset;
extern int animMTX_stackpos;
extern void *animMTXarray;
extern int animRightTag[];

extern AnimEntry *animPAnimations[] __asm__("pAnimations");
extern Skeleton animSkeletons[] __asm__("skeletons");
extern int *animCurrentplayer __asm__("currentplayer");

#endif
