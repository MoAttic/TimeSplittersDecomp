#ifndef ANIM_CALLS_H
#define ANIM_CALLS_H

#include "anim_layout.h"

AnimEntry *getAnimation(int idx);
void calGlobalMatrices(CalOb *ob, float (*mtx)[16], int idx, int parent);
void setAnim(AnimProp *p, int n, float blend, float speed);
void extractAnimData(void *object, AnimEntry *animation, int track, int frame, float *out, float scale);
void extractAnimRoot(EarOb *ob, float *outx, float *outz, float *frames, int mode);
void extractAnimRootData(EarOb *ob, int anim, float *outx, float *outz, float *frames, int mode);
int curAnim(AnimChr *a, int slot);
int curAnimSlot1(AnimChr *a, int slot);
int curAnimSlot2(AnimChr *a, int slot);
int curAnimComplete(CurAnim *a);
void curAnimSpeed(CurAnim *a, float speed);

#endif
