#ifndef ZOOMBOX_H
#define ZOOMBOX_H

#include "zoombox_layout.h"

void zoomboxInit(int idx, Rect *rect, int fill);
void zoomboxSet(int idx, Rect *rect, int fill);
void zoomboxPreload(void);
void zoomboxReset(void);
void zoomboxDraw(int x0, int y0, int x1, int y1, int fill, int col);
void zoomboxTick(int idx);
void zoomboxGfx(int n);

extern void zoomboxPreloadAddTexName(char *name, int flags) __asm__("preloadAddTexName");
extern ZoomboxTexName *zoomboxPreloadGetTexName(char *name) __asm__("preloadGetTexName");
extern void zoomboxDlFillRectangle(int x0, int y0, int x1, int y1) __asm__("dlFillRectangle");
extern void zoomboxDlSelectTextureKick(int tex) __asm__("dlSelectTextureKick");
extern void zoomboxDlTextureRectangle(int x0, int y0, int x1, int y1, int texU0, int texV0, int texU1, int texV1, int col) __asm__("dlTextureRectangle");

#endif
