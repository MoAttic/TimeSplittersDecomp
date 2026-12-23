#ifndef INGAME_H
#define INGAME_H

#include "ingame_layout.h"

void topmenuTick(MenuPage *page);
void topmenuGfx(MenuPage *page);
void inPage(int player, IgmItem *item);
void outPage(int player, IgmItem *item);
void ingame_menutick(MenuPage *page, void *menu);
void drawRankingsTable(int cur);
void controlOnChange(GameVar *var);

#endif
