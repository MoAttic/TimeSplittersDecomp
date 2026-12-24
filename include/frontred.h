#ifndef FRONTRED_H
#define FRONTRED_H
#include "text.h"



typedef struct {
	const char *name;
	int lvl;
} LevelEntry;
void frontredReset(void);
void frontredEnd(void);
void frontredTick(void);
void frontredGfx(void);

extern int curselect;
extern const char frontred_dash[];
extern const char textbox_dash[];

extern int numlevels;
extern const char frontred_title[];

extern LevelEntry levels[6];

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} frontredWindow2;

extern frontredWindow2 window;
extern void frontredDlSetBlend(int mode) __asm__("dlSetBlend");

#endif
