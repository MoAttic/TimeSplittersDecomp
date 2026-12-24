#ifndef FRONTRED_H
#define FRONTRED_H
#include "text.h"



/**
 * One row of the temporary level selection menu: the label and the level it selects.
 * @behavior The static levels array of six entries ends with a null name. frontredReset counts it, frontredGfx draws
 * the labels and frontredTick reads the selected level.
 * @note Only the US 1.1 data has real level names; the other versions use a placeholder label.
 */
typedef struct {
	/** Label to print, or null to end the list. Points to static text. */
	const char *name;
	/** Level number stored into lvend when the row is chosen. */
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

/**
 * View of the screen window rectangle used to place the temporary level menu.
 * @behavior The type given to the window global in frontred.h. The window is maintained elsewhere; the menu only reads
 * its top left corner.
 */
typedef struct {
	/**
	 * x0: Left edge of the window in pixels. The list starts 50 to its right. x1: Right edge. Not read by the menu. xc:
	 * Horizontal centre. Not read by the menu. w: Width. Not read by the menu. hw: Half width. Not read by the menu.
	 */
	int x0, x1, xc, w, hw;
	/**
	 * y0: Top edge of the window in pixels. The list starts 50 below it. y1: Bottom edge. Not read by the menu. yc:
	 * Vertical centre. Not read by the menu. h: Height. Not read by the menu. hh: Half height. Not read by the menu.
	 */
	int y0, y1, yc, h, hh;
} frontredWindow2;

extern frontredWindow2 window;

#endif
