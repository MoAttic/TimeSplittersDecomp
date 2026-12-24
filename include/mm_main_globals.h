#ifndef MM_MAIN_GLOBALS_H
#define MM_MAIN_GLOBALS_H

#include "mm_main.h"

/* The program globals mm_main.c reads, with the types it reads them through. */
extern HelpText button_text[5];
extern MmMainFront *front;
extern int *languages[];
extern char mapname[];
extern MmObj *mapobjects;
extern MmMargins pagemargins;
extern MmTileDef tileset1[];

#endif
