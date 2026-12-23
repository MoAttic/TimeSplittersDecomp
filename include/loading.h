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

#endif
