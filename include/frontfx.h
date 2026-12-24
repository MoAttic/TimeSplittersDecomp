#ifndef FRONTFX_H
#define FRONTFX_H

#include "frontfx_layout.h"

void frontfxPreload(void);
void frontfxReset(void);
int frontfxFinished(int layer);
void frontfxTick(int state);
void frontfxGfx(int state);
void frontfxLogoGfx(int state);
void frontfxRenderLayer(int layer, float sx, float sy, float a, float b, float g, float r);
#ifdef VERSION_US_2_0
void frontfxPageIn(void);
void frontfxPageOut(void);
void frontfxBgTick(void);
#endif
#ifndef VERSION_US_2_0
#ifdef VERSION_US_1_1
void frontfxPageIn(void);
void frontfxPageOut(void);
#endif
#endif
#ifndef VERSION_US_2_0
#ifndef VERSION_US_1_1
void frontfxPageIn(void);
void frontfxPageOut(void);
#endif
#endif
#ifndef VERSION_US_2_0
void frontfxBgTick(void);
#endif
void frontfxWaveyTexture(int tex, unsigned int colour, int repeatX, int repeatY, float xx, float xy, float yx, float yy, float tx, float ty, float ux, float uy, float ampX, float ampY, float scrollX, float scrollY);
void frontfxBgGfx(void);
void frontfxGoodiesReset(void);
void frontfxGoodiesTick(void);
void frontfxGoodiesGfx(void);

extern int bgtexnum;
extern int bgtexnum2;
extern float flareintensity[6];
extern float flarescalarx;
extern float flarescalary;
extern const char frontGlowAltTexture[];
extern const char frontGlowTexture[];
extern const char frontLogoAltTexture[];
extern const char frontLogoTexture[];
extern float frontbgtime;
extern float frontbgtranslatex1;
extern float frontbgtranslatex2;
extern float frontbgtranslatex3;
extern float frontbgtranslatey1;
extern float frontbgtranslatey2;
extern float frontbgtranslatey3;
extern unsigned char frontfxalpha[512];
extern float frontfxgoodiestime;
extern int frontfxlpos;
extern float frontfxtime;
extern int frontstate;
extern float fronttime;
extern float globalscalex;
extern float globalscaley;
extern const char *logolayersname[3];
extern int logolayerstexnum[4];
extern int logoposx;
extern int logoposy;
extern int logotop1num;
extern int logotop2num;

extern const char *flareTexturenames[5];
extern int flareTextureNum[];
extern float g_SinTable[];
#if !(defined(VERSION_US_2_0)) && defined(VERSION_US_1_1)
extern void frontfxPageIn(void);
#endif

extern FrontTexBuf *frontfxThistexbuf __asm__("thistexbuf");
extern void frontfxDlSelectTextureKick(int tex) __asm__("dlSelectTextureKick");
extern void frontfxDlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, unsigned int col) __asm__("dlTextureRectangle");
extern FrontFlares flares;
extern LogoLayer logolayers[20];
extern WaveTag *frontfxGfxtag __asm__("gfxtag");

#endif
