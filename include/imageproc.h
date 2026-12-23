#ifndef IMAGEPROC_H
#define IMAGEPROC_H

#include "dmatag.h"
#include "imageproc_layout.h"

void ipMotionBlur(int alpha);

extern void ipFishEye(float p1, float p2);
extern int ipblur[];

extern DmaTag *gfxtag;
extern ImageRect window;
extern int *ipCurrentPlayer __asm__("currentplayer");
#endif
