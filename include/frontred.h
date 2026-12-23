#ifndef FRONTRED_H
#define FRONTRED_H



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

extern int curselect;
extern int numlevels;
extern const char frontred_title[];

extern LevelEntry levels[6];

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} frontredWindow2;

extern frontredWindow2 frontredWindow __asm__("window");
extern void frontredDlSetBlend(int mode) __asm__("dlSetBlend");
extern void frontredTextPrint(int *x, int *y, const char *str, unsigned int col) __asm__("textPrint");

#endif
