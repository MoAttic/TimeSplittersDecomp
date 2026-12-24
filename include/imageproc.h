#ifndef IMAGEPROC_H
#define IMAGEPROC_H

#include "credits_layout.h"

void ipMotionBlur(int alpha);

extern void ipFishEye(float p1, float p2);
extern int ipblur[];

extern Window window;
extern int *currentplayer;
#endif
