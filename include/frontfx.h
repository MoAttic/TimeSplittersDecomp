#ifndef FRONTFX_H
#define FRONTFX_H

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

#endif
