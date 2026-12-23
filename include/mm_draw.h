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
int floatMul(int a, int b);
int floatDiv(int a, int b);

extern int cursor_savepos[2];
extern char lightFormat[];
extern int m_h;
extern int m_w;
extern int m_x;
extern int m_x2;
extern int m_y;
extern int m_y2;
extern int max_h;
extern int max_w;
extern int max_x;
extern int max_y;
extern int min_h;
extern int min_w;
extern int min_x;
extern int min_y;
extern char mmMemFreeText[];
extern char padClose[];
extern char padOpen[];
extern char phaseText[];
extern int scale_mtowx;
extern int scale_mtowy;
extern int scale_wtomx;
extern int scale_wtomy;
extern int w_h;
extern int w_w;
extern int w_x;
extern int w_y;

#if defined(VERSION_US_1_1)
extern char *editmode_desc[];
#endif
#if !(defined(VERSION_US_1_1))
extern s16 editmode_desc[];
#endif
extern u8 flashalpha;
extern PadBlock *tilepaddata[];
extern float tilerotmtx[][4][4];
extern u8 quickflash;
extern int menuitem_fgcol;
extern u8 quickflash;
extern int tickframenum;
extern u8 fontflags;
extern int *curfont;

extern MmWindow mmDrawWindow __asm__("window");
extern u8 mmDrawMapdesc[128] __asm__("mapdesc");
extern char *mmDrawButton_text[5] __asm__("button_text");
extern int mmDrawPanning __asm__("panning");
extern MmDrawFront *mmDrawFront __asm__("front");
extern FbObj *mmDrawMapobjects __asm__("mapobjects");
extern FbTile mmDrawTileset1[] __asm__("tileset1");
extern int mmDrawItemdefs[][4] __asm__("itemdefs");
extern FbObj *mmDrawMmcellobject __asm__("mmcellobject");
extern FbObj *mmDrawHighlightobj __asm__("highlightobj");
extern FbObj *mmDrawUsedobj __asm__("usedobj");

extern u8 mmDrawLighttype __asm__("lighttype");
extern u8 mmDrawLightphase __asm__("lightphase");

#endif
