#ifndef MENU_LAYOUT_H
#define MENU_LAYOUT_H

typedef struct MenuMenuItem {
	void *text;
	unsigned char xalign;
	unsigned char pad05;
	unsigned short x;
	struct MenuMenuItem *xref;
	unsigned char yalign;
	unsigned char pad0d;
	unsigned short y;
	struct MenuMenuItem *yref;
	unsigned char flags;
	unsigned char pad15[3];
	void *func;
	void *arg;
} MenuMenuItem;

typedef struct Menu {
	char *title;
	unsigned char numitems;
	unsigned char pad05[3];
	MenuMenuItem *focus;
	void *reserved0c;
} Menu;

typedef struct {
	int joynum;
	int pad[199];
	int crosshair;
	int pad204[2];
	float crosshair_x;
	float crosshair_y;
} MenuPlayer;

typedef struct {
	int x;
	int y;
	int pad08;
	int w;
	int xoff;
	int yoff;
	int pad18[2];
	int h;
	int w2;
} MenuWindow;

#endif
