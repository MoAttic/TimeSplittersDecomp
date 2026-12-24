#ifndef LOADING_H
#define LOADING_H


#include "loading_layout.h"
void loadingReset(void);
void loadingPreload(void);
#ifdef VERSION_EU
void loadingTick(void);
#endif
#ifndef VERSION_EU
void loadingTick(void);
#endif
void loadingGfx(void);

extern char **languages[];
extern unsigned char fontflags;
#if defined(VERSION_EU)
extern unsigned char flashalpha;
#endif

extern LoadingPlayer *currentplayer;
extern LoadRect window;
#if defined(VERSION_EU)
extern MenuFont *curfont;
#endif

#endif
