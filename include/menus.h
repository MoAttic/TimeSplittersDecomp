#ifndef MENUS_H
#define MENUS_H

#include "menus_layout.h"

void makebox(MenusBox *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *));
void std_menuitemmake(MenusBox *b, short *p, MenusMenuItem *it);
int std_menumake(MenusBox *b, MenusMenu *m);
void menuitemHighlight(MenusPage *p);
void draw_slider(int x, int y, int value, int max, int enabled);
void draw_menuitem(void *arg);
void std_menugetmargins(MenusMenuItem *it, int n, short x, short *margins);
MenusMenuItem *menuitem(MenusMenu *m, unsigned short id);
MenusMenuItem *menuitemGetSelect(MenusMenu *m);
void menuitemSelect(MenusMenu *m, unsigned short id);
MenuList *isinlist(MenusMenu *m, unsigned short id);

#endif
