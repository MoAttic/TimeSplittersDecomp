#ifndef LOADING_H
#define LOADING_H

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
#endif
