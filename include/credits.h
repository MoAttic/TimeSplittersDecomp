#ifndef CREDITS_H
#define CREDITS_H

#include "credits_layout.h"

void creditsPreload(void);
void creditsReset(void);
void creditsEnd(void);
void creditsTick(void);
void creditsGfx(void);

extern int creditalpha[3];
extern int creditsPageSize;
extern float creditsStartPos;
extern int creditsTextIndex;
extern int credits_giftags[4];
extern int credits_vif_entry_loadm[4];
extern int credits_vif_load_giftags[4];
extern int credits_vif_load_mmtx[4];
extern int credits_vif_load_rgba[4];
extern int credits_vif_load_stnorm[4];
extern int credits_vif_load_xyzw[4];
extern float creditscamdir[4];
extern float creditscampos[3];
extern float creditscamrotz;
extern float creditscamup[4];
extern int creditsmatrix;
extern float creditspagetime;
extern float creditstexttime;
extern float creditstime;
extern float creditswaittime;
extern TunnelData *currenttunneldata;
extern int currenttunnelsection;
extern float dirvec[2];
extern float layerMultiplier[3];
extern float layerrot[4];
extern float randomsinewaveintensity;
extern float randomsinewavetime;
extern TunnelPoint tunnel[];
extern TunnelData *tunnelDataHead;
extern int tunneltexnum[];
extern const char *tunneltexturename[];

extern Window window;
extern unsigned int ucode_loadgif[6];
extern unsigned int ucode_loadxyzw[6];
extern unsigned int ucode_loadst[6];
extern unsigned int ucode_loadrgba[6];
extern CreditTag *gfxtag;
extern CreditBuffer *thistexbuf;
extern int *players;
extern int startucode[];
#ifdef VERSION_US_1_1
extern CreditsTextEntry creditsText[];
extern int blur __asm__("blur.123");
#endif
#ifdef VERSION_US_1_1
#else
extern LocalizedCreditsTextEntry creditsText[];
extern const char **languages[];
#endif
#endif
