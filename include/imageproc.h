#ifndef IMAGEPROC_H
#define IMAGEPROC_H

#include "credits_layout.h"

void ipMotionBlur(int alpha);
void ipTick(void);
void ipGfx(void);

extern void ipFishEye(float p1, float p2);
extern int ipblur[];

/* A unit that reads these two globals through its own types defines IMAGEPROC_NO_GLOBALS. */
#ifndef IMAGEPROC_NO_GLOBALS
extern Window window;
extern int *currentplayer;
#endif
#endif
