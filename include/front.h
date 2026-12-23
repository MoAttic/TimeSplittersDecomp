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

#endif
