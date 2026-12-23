#ifndef DEBUGMENU_LAYOUT_H
#define DEBUGMENU_LAYOUT_H

typedef struct {
	int pad[16];
	int mode;
	int pad2[11];
} DeferedResetArg;

typedef struct {
	int pad[96];
	int viewTarget;
	int pad2[129];
	int viewprop;
} Player;

typedef struct DebugmenuMenuItem {
	char *text;
	int enabled;
	void *onLeft;
	int reserved0c;
	void *onRight;
	int flags;
	void *func;
	void *arg;
} DebugmenuMenuItem;

typedef struct DebugmenuMenu {
	char *title;
	int numitems;
	void *parent;
	void *reserved0c;
} DebugmenuMenu;

#endif
