#ifndef ZOOMBOX_H
#define ZOOMBOX_H

void zoomboxPreload(void);
void zoomboxReset(void);
void zoomboxDraw(int x0, int y0, int x1, int y1, int fill, int col);
void zoomboxTick(int idx);
void zoomboxGfx(int n);

#endif
