#ifndef MENUS_LAYOUT_H
#define MENUS_LAYOUT_H

typedef struct MenusMenuItem {
	unsigned short unk00[4];
	unsigned short id;
	unsigned short flags;
	void *data;
	unsigned short dir[4];
	int unk18[2];
} MenusMenuItem;

typedef struct {
	unsigned short numitems;
	unsigned short unk02[7];
	MenusMenuItem items[1];
} MenuList;

typedef struct {
	int numitems;
	int unk04[3];
	MenusMenuItem items[1];
} MenusMenu;

typedef struct {
	int pad0[3];
	int h;
} MenusMenuFont;

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
	int pad28[12];
	int xshift;
	int yshift;
} MenusWindow;

typedef struct {
	short x, y, w, h;
	unsigned short id;
	unsigned short flags;
	void (*gfx)(void *);
	int unk10;
	int unk14;
} MenusBox;

typedef struct {
	void *def;
	unsigned short curbox;
	short unk06;
	MenusBox *boxes;
	int numboxes;
} MenusPage;

typedef struct {
	int index;
	void *pages;
	MenusBox *boxes;
	int flags, repeat;
} MenusFrontDef;

#endif
