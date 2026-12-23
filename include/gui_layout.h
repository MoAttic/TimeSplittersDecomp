#ifndef GUI_LAYOUT_H
#define GUI_LAYOUT_H

#include "types.h"

typedef struct {
	int texture;
	int charSet;
	int w;
	int h;
} Font;

typedef struct {
	int pad;
	unsigned short *texinfos;
} GuiTexBuf;

typedef struct {
	int x1;
	int x2;
	int cx;
	int reserved0c;
	int cyPrev;
	int y1;
	int y2;
	int reserved1c;
	int w;
	int cy;
} GuiWindow;

#endif
