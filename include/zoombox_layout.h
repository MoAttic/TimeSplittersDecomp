#ifndef ZOOMBOX_LAYOUT_H
#define ZOOMBOX_LAYOUT_H

typedef struct {
	int x0, y0, x1, y1;
} Rect;

typedef struct {
	Rect rect;
	int fill;
	int x, y, w, h;
	int timer;
} ZoomboxState;

typedef struct {
	int pad0[5];
	int tex;
} ZoomboxTexName;

#endif
