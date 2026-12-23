#ifndef MM_DRAW_H
#define MM_DRAW_H

#include "mm_draw_layout.h"

void mmDrawLine(int x1, int y1, int x2, int y2, int col);
void mmInitView(void);
void mmPanWindow(int dx, int dy);
TileDoor *mmFindPlug(FbObj *o, TileDoor *src, int x, int z, int level);
void mmDrawTile(int x, int z, FbTile *t, int col, FbObj *o);
void mmDrawPad(int x, int y);
void mmDrawPopup(char *label, int x1, int y1, int x2, int y2, int col, char *value, int icon);
void mapmakerGfx(void);
int FMul(int a, int b);
int FDiv(int a, int b);

#endif
