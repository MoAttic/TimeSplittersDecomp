#ifndef MENUS_H
#define MENUS_H

#include "menus_layout.h"
#include "types.h"

void makebox(MenusBox *b, short x, short y, short w, short h, unsigned short id, unsigned char flags, void (*gfx)(void *));
void stdMenuitemmake(MenusBox *b, short *p, MenusMenuItem *it);
int stdMenumake(MenusBox *b, MenusMenu *m);
void menuitemHighlight(MenusPage *p);
void drawSlider(int x, int y, int value, int max, int enabled);
void drawMenuitem(void *arg);
void stdMenugetmargins(MenusMenuItem *it, int n, short x, short *margins);
MenusMenuItem *menuitem(MenusMenu *m, unsigned short id);
MenusMenuItem *menuitemGetSelect(MenusMenu *m);
void menuitemSelect(MenusMenu *m, unsigned short id);
MenuList *isinlist(MenusMenu *m, unsigned short id);

extern int menuitem_bigfont;
extern int menuitem_normalfont;
extern u8 menuitemflash;
extern int menujoy;
extern int stdMenulistmake(MenusBox *b, MenuList *list);

#endif
