#ifndef BG_GLOBALS_H
#define BG_GLOBALS_H

#include "bg.h"

/* The program globals bg.c reads, with the types it reads them through. */
extern int *currentplayer;
extern GlassTag *gfxtag;
extern unsigned char *mmtempbuffer;
extern BgInitialLight *roomlightinitial;
extern BgRoomProps *roomprops;
extern void *tilepaddata[21];
extern float tilerotmtx[4][16];
extern int window[];

#endif
