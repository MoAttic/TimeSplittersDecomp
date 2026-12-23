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

#endif
