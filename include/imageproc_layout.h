#ifndef IMAGEPROC_LAYOUT_H
#define IMAGEPROC_LAYOUT_H

#include "dmatag.h"

typedef struct {
	int x1;
	int x2;
	int pitch;
	int reserved0c;
	int cx;
	int y1;
	int y2;
	int reserved1c;
	int w;
	int cy;
} ImageRect;

#endif
