#ifndef LV_GLOBALS_H
#define LV_GLOBALS_H

#include "lv.h"
#include "lv_layout.h"

/* The program globals lv.c reads, with the types it reads them through. */
extern LvPlayer *currentplayer;
extern LvTag *gfxtag;
extern char **languages[];
#ifdef VERSION_US_1_1
extern LvWindow window;
#endif

#endif
