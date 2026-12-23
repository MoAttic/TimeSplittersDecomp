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

extern MenusFrontDef *front;
extern int highlightitem[4];
#if !defined(MENUS_STD_DECLS)
extern MenusWindow window;
extern MenusMenuFont *curfont;
extern unsigned char fontflags;
#endif
extern unsigned int menuitem_fgcol;
extern unsigned int menuitem_bgcol;
extern unsigned char flashalpha;
extern char menus_joyglyph[] __asm__("menujoy+8");
extern char menus_number[] __asm__("menujoy+16");
extern void restoreMenuFont(int) __asm__("textSelect");
extern char **languages[];
#if !defined(MENUS_STD_DECLS)
extern MenusWindow window;
extern MenusMenuFont *curfont;
extern unsigned char fontflags;
#endif

extern MenusBox *menusFrontGetBox(MenusPage *p, unsigned short id) __asm__("frontGetBox");
extern char *menusGvGetStringValue(MenuVariable *) __asm__("gvGetStringValue");

#endif
