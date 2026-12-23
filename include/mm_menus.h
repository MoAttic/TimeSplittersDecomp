#ifndef MM_MENUS_H
#define MM_MENUS_H

#include "mm_menus_layout.h"

int mmGetTuneNum(void);
void mmSetTuneNum(int tune);
void mmStartMessage(unsigned char *msg, int colour, int (*func)(void));
void mmStartMainMenu(void);
void padact_pageDraw(PageInfo *page);
void padact_pageTick(PageInfo *page);

#endif
