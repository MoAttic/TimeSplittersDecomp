#ifndef FRONT_H
#define FRONT_H

#include "front_layout.h"

char *gvGetStringValue(FrontGameVar *gv);
void gvSetValue(FrontGameVar *gv, int val);
void frontGetPageSize(Page *p, int *rect);
Box *frontGetBox(Page *p, unsigned short id);
FrontDef *frontGet(int idx);
void frontPageSet(int idx, PageDef *page);
void frontControlsTick(int player);
void frontMouseTick(void);
void frontRestart(void);
void frontReset(void);
void frontSet(int idx);
void frontTick(void);
void frontGfx(void);
void frontEnd(void);

extern GVDisp disp_none[2];
extern GVDisp disp_off[2];
extern GVDisp disp_onoff[3];
extern FrontDef frontdefs[4];
extern char gvFmtFloat[];
extern char gvFmtFloatName[];
extern char gvFmtInt[];
extern char gvFmtIntName[];

extern char **languages[];
#if defined(VERSION_US_1_1)
extern GVDisp disp_off[2];
extern GVDisp disp_none[2];
extern GVDisp disp_onoff[3];
extern GVDisp disp_yesno[3];
extern FrontDef frontdefs[4];
extern signed char btnticks[4][4] __asm__("btnticks.105");
#endif
extern Box boxes[512];
extern Page pages[16];
extern float speed_x __asm__("speed_x.109");
extern float speed_y __asm__("speed_y.110");

extern unsigned int frontFptodp(float f) __asm__("fptodp");
extern char *frontVafmt(const char *fmt, ...) __asm__("vafmt");
extern FrontDef *frontFront __asm__("front");

#endif
