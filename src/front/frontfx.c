#include "../../include/frontfx.h" /* TimeSplitters (USA) v2.00, front/frontfx.c. */
#include "../../include/game.h"
#include "../../include/libm_math.h"




#include "../../include/frontfx_layout.h"
void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, unsigned int col);
void dlSelectTextureKick(int tex);















void preloadAddTexName(const char *name, int flags);



FrontTexture *preloadGetTexName(const char *name);
void frontfxGoodiesReset(void);
int dlSetBlend(int mode);
int dlSetDitherMatrix(int mode);
void dlSetClip(int, int, int, int);
void dlTextureRectangleFloat(float, float, float, float, int, int, int, int, unsigned int);
void frontfxLogoGfx(int state);
void frontfxBgGfx(void);
void frontfxGoodiesGfx(void);

/**
 * Screen window as the front end effects read it.
 *
 * @behavior Describes the edges, center and size of the current window in pixels. The effects
 *     clip to its edges and scale the lens flare spread by its half sizes.
 */
extern struct {
	/** `x1`: left edge. `x2`: right edge. `xc`: horizontal center. `w`: width. `hw`: half width. */
	int x1, x2, xc, w, hw;
	/** `y1`: top edge. `y2`: bottom edge. `yc`: vertical center. `h`: height. `hh`: half height. */
	int y1, y2, yc, h, hh;
} window;
#ifdef VERSION_US_1_1
#define FRONT_BLEND 2
#elif defined(VERSION_EU)
#define FRONT_BLEND 1
#else
#define FRONT_BLEND 1
#endif
void frontfxWaveyTexture(int, unsigned int, int, int, float, float, float, float,
	float, float, float, float, float, float, float, float);

__asm__(".include \"asm/data/front/frontfx.c.0/data.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/sdata.s\"");
__asm__(".include \"asm/data/front/frontfx.c.0/bss.s\"");


/**
 * Makes the logo, lens flare and background art part of the front end preload.
 *
 * @behavior Queues 3 logo layers, the 2 logo halves, 5 flare textures and 2 glow textures with the
 *     preload system.
 */
void frontfxPreload(void)
{
	const char **flare;
	{
		int logoCount;
		const char **logo = logolayersname;
		__asm__("" : "+r"(logo));
		logoCount = 2;
		do {
			preloadAddTexName(*logo++, 0);
		} while (--logoCount >= 0);
	}
	{
		register int flareCount __asm__("$17") = 4;
		__asm__("" : "+r"(flareCount));
		preloadAddTexName(frontLogoTexture, 0);
		preloadAddTexName(frontLogoAltTexture, 0);
		flare = flareTexturenames;
		do {
			preloadAddTexName(*flare++, 0);
		} while (--flareCount >= 0);
	}
	preloadAddTexName(frontGlowTexture, 0);
	preloadAddTexName(frontGlowAltTexture, 0);
}
/**
 * Returns the front end backdrop and logo animation to the very start.
 *
 * @behavior Stores the texture slot of every queued effect texture, zeroes the clocks, flare
 *     strengths and background scroll, sets `frontstate` to -1 and calls `frontfxGoodiesReset`.
 * @hazard Texture lookups are not checked, so the preload pass MUST have finished.
 */
void frontfxReset(void)
{
	int j, k;
	for (k = 0; k < 3; k++) {
		logolayerstexnum[k] = preloadGetTexName(logolayersname[k])->id;
	}
	logotop1num = preloadGetTexName(frontLogoTexture)->id;
	logotop2num = preloadGetTexName(frontLogoAltTexture)->id;
	for (j = 0; j < 5; j++) {
		flareTextureNum[j] = preloadGetTexName(flareTexturenames[j])->id;
	}
	frontfxtime = 0.0f;
	fronttime = 0.0f;
	frontbgtime = 0.0f;
	globalscalex = 0.0f;
	globalscaley = 1.0f;
	flarescalarx = -2.0f;
	flarescalary = 0.0f;
	for (j = 5; j >= 0; j--) flareintensity[j] = 0.0f;
	bgtexnum = preloadGetTexName(frontGlowTexture)->id;
	bgtexnum2 = preloadGetTexName(frontGlowAltTexture)->id;
	frontbgtranslatex1 = 0.0f;
	frontbgtranslatex2 = 0.0f;
	frontbgtranslatey1 = 0.0f;
	frontbgtranslatey2 = 0.0f;
#ifndef VERSION_US_1_1
	frontbgtranslatex3 = 2.0f;
	frontbgtranslatey3 = 0.0f;
#endif
	frontstate = -1;
	frontfxGoodiesReset();
}
/**
 * Lets a menu wait for an animation before reacting.
 *
 * @behavior Reads `fronttime` for the logo intro. It has no side effects.
 * @param layer Effect to ask about. 1 is the logo intro, any other value counts as finished.
 * @return 1 when finished, 0 while the logo intro is younger than 2.3 seconds.
 */
int frontfxFinished(int layer)
{
	switch (layer) {
	case 0:
	case 4:
		return 1;
	case 1:
		if (!(fronttime < 2.3f)) {
			return 1;
		}
		return 0;
	}
	return 1;
}
__asm__(".include \"asm/data/front/frontfx.c.0/rodata.0000_01a0.s\"");

void frontfxBgTick(void);
void frontfxGoodiesTick(void);
#define FRONT_PI 3.141592653589793
#define FRONT_WAVE(x) g_SinTable[(int)((x) * 325.94931f + 0.5) & 2047]
#ifdef VERSION_EU
#define FRONT_STEP (1.0f / 50.0f)
#else
#define FRONT_STEP (1.0f / 60.0f)
#endif

/**
 * Animates the backdrop and logo to suit the menu page being shown.
 *
 * @behavior Scrolls the background, loops the logo clock every 3 seconds and, in state 4, advances
 *     the sweep over the goodies logo. State 1 centers the logo and plays its flare intro. Other
 *     states park a small logo at the top right with its flares off.
 * @param state 1 for the title screen, 4 for the goodies screen, any other value for ordinary
 *     pages.
 * @note Returning to state 1 from another state skips the intro. Entering state 4 restarts its
 *     sweep.
 */
void frontfxTick(int state)
{
	if (state != frontstate) {
		if (state == 1 && frontstate != -1) {
			fronttime = 100.0f;
			globalscalex = 1.5f;
			globalscaley = 0.8f;
		}
		if (state == 4)
			frontfxGoodiesReset();
	}
	frontstate = state;
	frontfxBgTick();
	if (state == 4)
		frontfxGoodiesTick();
	frontfxtime += FRONT_STEP;
	if (frontfxtime >= 3.0f)
		frontfxtime -= 3.0f;
	if (state == 1) {
		logoposx = 320;
#ifdef VERSION_EU
		logoposy = 102;
#else
		logoposy = 89;
#endif
		fronttime += FRONT_STEP;
		if (fronttime < 0.3f) {
			float t = fronttime / 0.3f;
			globalscaley = 1.7f;
			globalscalex = 0.0f;
			flarescalarx = FRONT_WAVE(t * FRONT_PI * 0.5 + FRONT_PI * 1.5);
			flarescalary = 0.2f;
			flareintensity[5] = flareintensity[4] = flareintensity[3] = flareintensity[1] = flareintensity[0] = 1.0f;
			flareintensity[2] = FRONT_WAVE(t * FRONT_PI * 0.5 + FRONT_PI * 1.5) + 1.0f;
		} else if (fronttime < 1.3f) {
			float t = fronttime - 0.3f;
#ifdef VERSION_US_1_1
			globalscalex += (1.0f - t) * 0.05f;
#else
			globalscalex += (1.0f - t) * 3.0f * FRONT_STEP;
#endif
			globalscaley = (1.0f - t) + 0.8f;
			flarescalarx = FRONT_WAVE(t * FRONT_PI * 0.5) * 1.2f;
			flarescalary = FRONT_WAVE(t * FRONT_PI * 0.5 + FRONT_PI) * 0.2f + 0.2f;
			flareintensity[2] = FRONT_WAVE(t * FRONT_PI * 0.5 + FRONT_PI * 0.5);
		} else if (fronttime < 3.3f) {
			float t = fronttime - 1.3f;
			float value = 1.0f - t * 0.5f;
			flarescalarx = FRONT_WAVE(t * FRONT_PI * 0.5 + FRONT_PI * 0.5) * 1.2f;
			flarescalary = FRONT_WAVE(t * FRONT_PI * 0.5 + FRONT_PI) * 0.1f;
			flareintensity[5] = flareintensity[4] = flareintensity[3] = flareintensity[1] = flareintensity[0] = value;
		}
	} else {
		register float sx __asm__("$f0") = 0.5f;
		register float sy __asm__("$f1") = 0.2f;
		globalscalex = sx;
		globalscaley = sy;
		fronttime = 100.0f;
		logoposx = 500;
		logoposy = 19;
		flareintensity[0] = 0.0f;
		flareintensity[1] = 0.0f;
		flareintensity[3] = 0.0f;
		flareintensity[4] = 0.0f;
		flareintensity[5] = 0.0f;
	}
}

/**
 * Paints the animated backdrop and logo behind a menu page.
 *
 * @behavior Clips to the window, then draws the wavy background, the logo and, additively, the
 *     lens flares. State 4 adds the goodies sweep. The blend and dither modes are restored.
 * @param state 2 draws no background or logo, 5 draws only the background, 4 adds the goodies
 *     effect, and others draw background and logo.
 */
void frontfxGfx(int state)
{
	int dither, blend, i;
	dlSetClip(window.x1, window.y1, window.x2, window.y2);
	blend = dlSetBlend(FRONT_BLEND);
	dither = dlSetDitherMatrix(FRONT_BLEND);
	if (state != 2) {
		frontfxBgGfx();
		if (state != 5) {
			frontfxLogoGfx(state);
			dlSetBlend(FRONT_BLEND + 1);
			sqrtf(flarescalarx * flarescalarx + flarescalary * flarescalary);
			for (i = 0; i < flares.count; i++) {
				float intensity = flareintensity[i] * 127.0f;
				float g = flares.colour[i][1] * 127.0f;
				float r = flares.colour[i][0] * 127.0f;
				float b = flares.colour[i][2] * 127.0f;
				unsigned int alpha = (unsigned int)intensity;
				unsigned int red = (unsigned int)r << 24;
				unsigned int redAlpha = red | alpha;
				unsigned int blue = (unsigned int)b << 8;
				unsigned int green = (unsigned int)g << 16;
				unsigned int bg = blue | green;
				unsigned int col = redAlpha | bg;
				float x = logoposx + window.hw * flarescalarx * flares.offset[i];
				float y = logoposy + window.hh * -flarescalary * flares.offset[i];
				float w = flares.scale[i] * 256.0f;
				float h = w * 0.5f;
				dlSelectTextureKick(flareTextureNum[flares.tex[i]]);
				dlTextureRectangleFloat(x - w, y - h, x + w, y + h, 0, 0, 1024, 1024, col);
			}
		}
	}
	if (state == 4) {
		dlSetBlend(FRONT_BLEND);
		frontfxGoodiesGfx();
	}
	dlSetBlend(blend);
	dlSetDitherMatrix(dither);
}

void frontfxRenderLayer(int, float, float, float, float, float, float);
#define LOGO_PHASE (gameframe * FRONT_STEP * 0.3f * 2.0f * FRONT_PI)
#define LOGO_MIX(a, b) ((a) + ((b) - (a)) * t)

/**
 * Composes the logo from its moving color layers and its two halves.
 *
 * @behavior Draws each of the 20 keyframed layers active at the logo clock, interpolating
 *     position, color and alpha, then the base layer and the halves. Away from state 1 the
 *     keyframed layers are dimmed. In state 1 two tinted copies pulse with `gameframe`.
 * @param state Effect state, as for `frontfxTick`.
 * @note The blend mode is left changed.
 */
void frontfxLogoGfx(int state)
{
	int i;
	for (i = 0; i < 20; i++) {
		float start = logolayers[i].start, end = logolayers[i].end, t;
		if (end >= 3.0f && frontfxtime < end - 3.0f) {
			end -= 3.0f;
			start -= 3.0f;
		}
		t = (frontfxtime - start) / (end - start);
		if (t >= 0.0f && t < 1.0f) {
			float x = LOGO_MIX(logolayers[i].x, logolayers[i].tx);
			float y = LOGO_MIX(logolayers[i].y, logolayers[i].ty);
			float r = LOGO_MIX(logolayers[i].rgba[0], logolayers[i].target[0]);
			float g = LOGO_MIX(logolayers[i].rgba[1], logolayers[i].target[1]);
			float b = LOGO_MIX(logolayers[i].rgba[2], logolayers[i].target[2]);
			float a = LOGO_MIX(logolayers[i].rgba[3], logolayers[i].target[3]);
			if (state != 1) {
				if (logolayers[i].id == 2)
					a *= 0.3f;
				else
					a *= 0.6f;
			}
			frontfxRenderLayer(logolayers[i].id, x * globalscalex, y * globalscaley, r, g, b, a);
		}
	}
	if (state != 1) {
		/* The original evaluates both phases even when the layer colours are constant. */
		float u = FRONT_WAVE(LOGO_PHASE) * 0.5f + 0.4f;
		float v = FRONT_WAVE(LOGO_PHASE + FRONT_PI) * 0.3f + 0.4f;
		dlSetBlend(FRONT_BLEND + 1);
		frontfxRenderLayer(0, globalscalex, globalscaley, 0.5f, 0.5f, 0.5f, 0.55f);
		dlSetBlend(FRONT_BLEND);
		frontfxRenderLayer(-1, globalscalex, globalscaley, 0, 0, 0, 0.55f);
	} else {
		float u = FRONT_WAVE(LOGO_PHASE) * 0.5f + 0.4f;
		float v = FRONT_WAVE(LOGO_PHASE + FRONT_PI) * 0.3f + 0.4f;
		frontfxRenderLayer(0, globalscalex * 1.01, globalscaley * 1.01, 0.25f, 0.75f, 0.5f, u);
		frontfxRenderLayer(0, globalscalex * 1.01, globalscaley * 1.01, 0, 0.5f, 0.75f, v);
		dlSetBlend(FRONT_BLEND + 1);
		frontfxRenderLayer(0, globalscalex, globalscaley, 0.75f, 0.75f, 0.75f, 0.55f);
		dlSetBlend(FRONT_BLEND);
		frontfxRenderLayer(-1, globalscalex, globalscaley, 0, 0, 0, 1.0f);
	}
}
#undef LOGO_MIX
#undef LOGO_PHASE
#undef FRONT_PI
#undef FRONT_WAVE
#ifdef VERSION_US_1_1
__asm__(".include \"asm/data/front/frontfx.c.0/rodata.0200_0208.s\"");
#endif

/**
 * Places one piece of the logo, scaled about the logo position, with a tint.
 *
 * @behavior Queues one layer texture 640 by 112 pixels at scale 1, or for -1 the left and right
 *     halves, 512 pixels wide together.
 * @param layer Layer texture 0 to 2, or -1 for the two logo halves.
 * @param sx Horizontal scale.
 * @param sy Vertical scale.
 * @param a Red, 0.0 to 1.0.
 * @param b Green, 0.0 to 1.0.
 * @param g Blue, 0.0 to 1.0.
 * @param r Alpha, 0.0 to 1.0.
 * @note The parameter names do not match their channels.
 */
void frontfxRenderLayer(int layer, float sx, float sy, float a, float b, float g, float r)
{
	int cy = logoposy;
	unsigned int c1 = ((unsigned int)(a * 127.0f) << 24) | ((unsigned int)(r * 127.0f) & 0xff);
	unsigned int c2 = (((unsigned int)(g * 127.0f) & 0xff) << 8) | (((unsigned int)(b * 127.0f) & 0xff) << 16);
	unsigned int col = c1 | c2;

	if (layer == -1) {
		int y1 = (int)((float)cy - sy * 56.0f);
		int y2 = (int)((float)cy + sy * 56.0f);
		dlSelectTextureKick(logotop1num);
		dlTextureRectangle((int)((float)logoposx - sx * 256.0f), y1, logoposx, y2, 0, 0,
			(thistexbuf->texinfos[logotop1num].w - 1) << 4,
			(thistexbuf->texinfos[logotop1num].h - 1) << 4, col);
		dlSelectTextureKick(logotop2num);
		dlTextureRectangle(logoposx, y1, (int)((float)logoposx + sx * 256.0f), y2, 0, 0,
			(thistexbuf->texinfos[logotop2num].w - 1) << 4,
			(thistexbuf->texinfos[logotop2num].h - 1) << 4, col);
	} else {
		float dx = sx * 320.0f;
		float dy = sy * 56.0f;
		int x1 = (int)((float)logoposx - dx);
		int y1 = (int)((float)cy - dy);
		int x2 = (int)((float)logoposx + dx);
		int y2 = (int)((float)cy + dy);
		dlSelectTextureKick(logolayerstexnum[layer]);
		dlTextureRectangle(x1, y1, x2, y2, 0, 0,
			(thistexbuf->texinfos[logolayerstexnum[layer]].w - 1) << 4,
			(thistexbuf->texinfos[logolayerstexnum[layer]].h - 1) << 4, col);
	}
}
#ifdef VERSION_US_2_0

/**
 * Serves as the page open hook of the backdrop, which only US 1.1 makes use of.
 *
 * @behavior On US 1.1 it sets `frontbgtranslatex3` to -0.5. In the other versions it does nothing.
 */
void frontfxPageIn(void)
{
}

/**
 * Serves as the page close hook of the backdrop, which only US 1.1 makes use of.
 *
 * @behavior On US 1.1 it sets `frontbgtranslatex3` to -0.5. In the other versions it does nothing.
 */
void frontfxPageOut(void)
{
}

/**
 * Moves the background on by one frame.
 *
 * @behavior Scrolls both wavy layers downward with wrapping, advances `frontbgtime` by one frame
 *     time, sets the first layer's horizontal offset to 0.2 and updates the third offsets, which
 *     fall to -1 except on US 1.1, where they keep rising. On US 1.1, button bit 0x8 of pad 0 also
 *     calls `frontfxPageIn`.
 */
void frontfxBgTick(void)
{
	frontbgtranslatey1 += 0.00080000004f;
	frontbgtime += (1.0f / 60.0f);
	if (frontbgtranslatey1 >= 1.0f) {
		frontbgtranslatey1 -= 1.0f;
	}
	frontbgtranslatey2 += 0.00035000002f;
	if (frontbgtranslatey2 >= 1.0f) {
		frontbgtranslatey2 -= 1.0f;
	}
	frontbgtranslatex1 = 0.2f;
	frontbgtranslatex3 -= (double)(1.0f / 30.0f);
	if (frontbgtranslatex3 <= -1.0f) {
		frontbgtranslatex3 = -1.0f;
	}
}
#else
#ifdef VERSION_US_1_1
/**
 * Serves as the page open hook of the backdrop, which only US 1.1 makes use of.
 *
 * @behavior On US 1.1 it sets `frontbgtranslatex3` to -0.5. In the other versions it does nothing.
 */
void frontfxPageIn(void)
{
	frontbgtranslatex3 = -0.5f;
}

/**
 * Serves as the page close hook of the backdrop, which only US 1.1 makes use of.
 *
 * @behavior On US 1.1 it sets `frontbgtranslatex3` to -0.5. In the other versions it does nothing.
 */
void frontfxPageOut(void)
{
	frontbgtranslatex3 = -0.5f;
}
#else
/**
 * Serves as the page open hook of the backdrop, which only US 1.1 makes use of.
 *
 * @behavior On US 1.1 it sets `frontbgtranslatex3` to -0.5. In the other versions it does nothing.
 */
void frontfxPageIn(void)
{
}

/**
 * Serves as the page close hook of the backdrop, which only US 1.1 makes use of.
 *
 * @behavior On US 1.1 it sets `frontbgtranslatex3` to -0.5. In the other versions it does nothing.
 */
void frontfxPageOut(void)
{
}
#endif
#ifdef VERSION_US_1_1
int joyNewBut(int port);
#endif

/**
 * Moves the background on by one frame.
 *
 * @behavior Scrolls both wavy layers downward with wrapping, advances `frontbgtime` by one frame
 *     time, sets the first layer's horizontal offset to 0.2 and updates the third offsets, which
 *     fall to -1 except on US 1.1, where they keep rising. On US 1.1, button bit 0x8 of pad 0 also
 *     calls `frontfxPageIn`.
 */
void frontfxBgTick(void)
{
#ifdef VERSION_US_1_1
	if (joyNewBut(0) & 8) {
		frontfxPageIn();
	}
	frontbgtranslatey1 += 0.0008f;
	frontbgtime += 1.0f / 60.0f;
#else
	frontbgtranslatey1 += 0.00096f;
	frontbgtime += 1.0f / 50.0f;
#endif
	if (frontbgtranslatey1 >= 1.0f) {
		frontbgtranslatey1 -= 1.0f;
	}
#ifdef VERSION_US_1_1
	frontbgtranslatey2 += 0.00035f;
#else
	frontbgtranslatey2 += 0.00042f;
#endif
	if (frontbgtranslatey2 >= 1.0f) {
		frontbgtranslatey2 -= 1.0f;
	}
#ifdef VERSION_US_1_1
	{
		float step = 0.04f;
		register float y __asm__("$f1") = frontbgtranslatey3;
		register float x __asm__("$f0") = frontbgtranslatex3;
		y += step;
		x += step;
		frontbgtranslatex1 = 0.2f;
		frontbgtranslatey3 = y;
		frontbgtranslatex3 = x;
		if (y >= 1.0f) {
			register float wrapped __asm__("$f0") = y - 1.0f;
			frontbgtranslatey3 = wrapped;
		}
	}
#else
	frontbgtranslatex1 = 0.2f;
	frontbgtranslatex3 -= (double)(1.0f / 25.0f);
	if (frontbgtranslatex3 <= -1.0f) {
		frontbgtranslatex3 = -1.0f;
	}
#endif
}
#endif

#define FRONT_WAVE(x) g_SinTable[(int)((x) * 325.94931f + 0.5f) & 2047]

/**
 * One grid point of the rippling background.
 *
 * @behavior `frontfxWaveyTexture` computes a grid of points each call and emits its cells with
 *     the displacement added to the rest position.
 */
typedef struct {
	/** Packed RGBA color of the vertex, red in the top byte. */
	unsigned int colour;
	/** `x`, `y`: rest position in pixels. `dx`, `dy`: wave displacement in pixels. */
	float x, y, dx, dy;
} WavePoint;
#include "../../include/memdb.h"

/* The packet carries four textured vertices in triangle strip order. */
/**
 * Sends one textured cell of the warped background to the graphics hardware.
 *
 * @behavior Builds a four vertex triangle strip packet and appends it to the display list, adding
 *     the screen origin to each position.
 * @param v Four vertices of five words each: color, x and y in sixteenths of a pixel, then u and
 *     v.
 * @note Outside US 1.1 the texture coordinates are shifted by half a texel.
 */
static inline void drawWaveQuad(int *v)
{
	unsigned int *out;
	WaveTag *dma;
	int k;
	out = memdbAlloc(224);
	gfxtag->id = 48;
	*out = 0x6c0d8000;
	dma = gfxtag;
	dma->next = (unsigned int)out;
	{
		register WaveTag *next __asm__("$3") = dma + 1;
		gfxtag = next;
	}
	out++;
	{
		int count = 0x8004;
		*out++ = count;
	}
	{
		unsigned int format = 0x30ae4000;
		*out++ = format;
	}
	{
		int prim = 1299;
		*(volatile unsigned int *)out++ = prim;
	}
	{
		register int size __asm__("$3") = 14;
		((volatile WaveTag *)dma)->qwc = size;
	}
	*out++ = 0;
	for (k = 0; k < 4; k++) {
		unsigned int c = *v++;
		float sx = *v++;
		float sy = *v++;
#ifdef VERSION_US_1_1
		*out++ = *v++;
		*out++ = *v++;
#else
		*out++ = *v++ + 8;
		*out++ = *v++ + 8;
#endif
		*out++ = 0;
		*out++ = 0;
		*out++ = c >> 24;
		*out++ = (c >> 16) & 255;
		*out++ = (c >> 8) & 255;
		*out++ = c & 255;
		*out++ = (int)sx + 27648;
#ifdef VERSION_EU
		*out++ = (int)sy + 30720;
#else
		*out++ = (int)sy + 30976;
#endif
		*out++ = 0xffffffff;
		*out++ = 0;
	}
	*out++ = 0x140007fc;
	*out++ = 0x11000000;
	*out = 0;
}

/* Keep the lower right index ahead of the spill reload for the upper right. */
__asm__(".macro div1 args:vararg\n.purgem div1\ndiv1 \\args\n"
	".macro lw dst,slot\n.purgem lw\n"
	".macro addu index,col,row\n.purgem addu\n"
	"addu \\index,\\col,\\row\nlw \\dst,\\slot\n"
	".endm\n.endm\n.endm\n");

/**
 * Covers the screen with a tiled texture that ripples like water.
 *
 * @behavior Displaces a 16 by 8 grid with sums of two sine waves driven by `frontbgtime`, then
 *     draws its 15 by 7 cells. It selects the texture and restores the dither mode afterwards.
 * @param tex Texture slot.
 * @param colour RGBA color of every vertex.
 * @param repeatX Grid cells that one texture copy spans across. It MUST NOT be 0.
 * @param repeatY Grid cells that one texture copy spans down. It MUST NOT be 0.
 * @param xx Radians per pixel of x in the horizontal displacement.
 * @param xy Radians per pixel of x in the vertical displacement.
 * @param yx Radians per pixel of y in the horizontal displacement.
 * @param yy Radians per pixel of y in the vertical displacement.
 * @param tx Time speed of the x wave in the horizontal displacement.
 * @param ty Time speed of the x wave in the vertical displacement.
 * @param ux Time speed of the y wave in the horizontal displacement.
 * @param uy Time speed of the y wave in the vertical displacement.
 * @param ampX Horizontal amplitude of each wave in pixels.
 * @param ampY Vertical amplitude of each wave in pixels.
 * @param scrollX Texture offset across, in texture widths.
 * @param scrollY Texture offset down, in texture heights.
 */
void frontfxWaveyTexture(int tex, unsigned int colour, int repeatX, int repeatY,
	float xx, float xy, float yx, float yy, float tx, float ty, float ux, float uy,
	float ampX, float ampY, float scrollX, float scrollY)
{
	WavePoint grid[128];
	int quad[20];
	int i, j, old;
	int col, row;
	register int cols __asm__("$18") = repeatX;
	register int rows __asm__("$17") = repeatY;
	int offset = tex * 40;
	FrontTexBuf *buf = thistexbuf;
	FrontTexInfo *base = buf->texinfos;
	FrontTexInfo *info = (FrontTexInfo *)(offset + (int)base);
	float stepX = (640.0f + ampX * 4.0f) / 15.0f;
#ifdef VERSION_EU
	float stepY = (256.0f + ampY * 4.0f) / 7.0f;
#else
	float stepY = (224.0f + ampY * 4.0f) / 7.0f;
#endif
	float width = info->w << 4;
	float height = info->h << 4;

	for (j = 0; j < 8; j++) {
		for (i = 0; i < 16; i++) {
			WavePoint *p = &grid[j * 16 + i];
			float x = i * stepX - ampX * 2.0f;
			float y = j * stepY - ampY * 2.0f;
			p->colour = colour;
			p->x = x;
			p->y = y;
			p->dx = (FRONT_WAVE(x * xx + frontbgtime * tx) + FRONT_WAVE(y * yx + frontbgtime * ux)) * ampX;
			p->dy = (FRONT_WAVE(x * xy + frontbgtime * ty) + FRONT_WAVE(y * yy + frontbgtime * uy)) * ampY;
		}
	}
	dlSelectTextureKick(tex);
	old = dlSetDitherMatrix(1);

	for (row = 0; row < 7; row++) {
		for (col = 0; col < 15; col++) {
			float x = col % cols;
			float y = row % rows;
			int texU0 = (x / cols + scrollX) * width;
			int rowTop = (y / rows + scrollY) * height;
			int rowBottom = ((y + 1.0f) / rows + scrollY) * height - 1.0f;
			int texU1 = ((x + 1.0f) / cols + scrollX) * width - 1.0f;
			int *v = quad;
			WavePoint *p;
#define WAVE_VERTEX(index, u, t) { \
	p = &grid[index]; \
	*v++ = p->colour; \
	*v++ = (int)((p->x + p->dx) * 16.0f); \
	*v++ = (int)((p->y + p->dy) * 16.0f); \
	*v++ = u; \
	*v++ = t; \
}
			WAVE_VERTEX(col + row * 16, texU0, rowTop)
			WAVE_VERTEX(col + (row + 1) * 16, texU0, rowBottom)
			WAVE_VERTEX(col + 1 + row * 16, texU1, rowTop)
			WAVE_VERTEX(col + 1 + (row + 1) * 16, texU1, rowBottom)
#undef WAVE_VERTEX
			drawWaveQuad(quad);
		}
	}
	dlSetDitherMatrix(old);
}
#undef FRONT_WAVE

/**
 * Draws the two layer rippling backdrop of the front end.
 *
 * @behavior Draws both glow textures with different tiling and wave settings at their scroll
 *     offsets, then sets the blend mode to 2 on US 1.1 and 1 elsewhere.
 */
void frontfxBgGfx(void)
{
	frontfxWaveyTexture(bgtexnum, 0x1515256f, 9, 4, 0.1f, 0.15f, 0.12f, 0.07f,
		1.0f, 0.7f, 1.5f, 0.9f, 7.0f, 5.0f, frontbgtranslatex1, frontbgtranslatey1);
	frontfxWaveyTexture(bgtexnum2, 0x1f1f2f5f, 16, 8, 0.15f, 0.07f, 0.08f, 0.12f,
		1.0f, 0.7f, 1.5f, 0.9f, 4.0f, 2.0f, frontbgtranslatex2, frontbgtranslatey2);
#ifdef VERSION_US_1_1
	dlSetBlend(3);
	dlSetBlend(2);
#else
	dlSetBlend(2);
	dlSetDitherMatrix(2);
	dlSetBlend(1);
#endif
}
/**
 * Restarts the sweep across the logo on the goodies screen.
 *
 * @behavior Zeroes the 512 column alphas and the sweep clock and moves the sweep to column -64.
 */
void frontfxGoodiesReset(void)
{
	int i;
	for (i = 0; i < 512; i++) {
		frontfxalpha[i] = 0;
	}
	frontfxgoodiestime = 0.0f;
	frontfxlpos = -64;
}
/* Keep the repeated distance evaluations in the original clamp. */
#define GOODIES_DISTANCE(i) sqrtf(((i) - frontfxlpos) * ((i) - frontfxlpos))
#define GOODIES_RADIUS(i) (GOODIES_DISTANCE(i) < 0.0f ? 0.0f : GOODIES_DISTANCE(i))

/**
 * Moves the goodies sweep along the logo.
 *
 * @behavior Advances the sweep by 3 columns, wrapping from 596 to -64, and fills `frontfxalpha`
 *     with a squared falloff that peaks at 80 and reaches 35 columns to each side.
 */
void frontfxGoodiesTick(void)
{
	int i;
	frontfxgoodiestime += FRONT_STEP;
	frontfxlpos += 3;
	if (frontfxlpos >= 596)
		frontfxlpos = -64;
	for (i = 0; i < 512; i++) {
		float a = GOODIES_RADIUS(i) > 35.0f ? 0.0f : (35.0f - GOODIES_RADIUS(i)) / 35.0f;
		frontfxalpha[i] = a * a * 80.0f + 0.0f;
	}
}
#undef GOODIES_RADIUS
#undef GOODIES_DISTANCE

/**
 * Draws the sweeping band over the logo on the goodies screen.
 *
 * @behavior Draws both logo halves as 512 one pixel columns, each in black with its alpha taken
 *     from `frontfxalpha`.
 */
void frontfxGoodiesGfx(void)
{
	int i;
	unsigned int alpha;
	register unsigned int rgb __asm__("$20");
	register unsigned int zero __asm__("$21");
	zero = 0;
	rgb = 0;
	alpha = 0;
	dlSelectTextureKick(logotop1num);
	for (i = 0; i < 256; i++) {
		dlTextureRectangle(i + 64, 40, i + 65, 140, i << 4, 0,
			(i + 1) << 4, thistexbuf->texinfos[logotop1num].h << 4, (alpha << 24) | frontfxalpha[i] | rgb);
		alpha = zero;
	}
	zero = 0;
	rgb = 0;
	dlSelectTextureKick(logotop2num);
	for (i = 0; i < 256; i++) {
		dlTextureRectangle(i + 320, 40, i + 321, 140, i << 4, 0,
			(i + 1) << 4, thistexbuf->texinfos[logotop2num].h << 4, (alpha << 24) | frontfxalpha[i + 256] | rgb);
		alpha = zero;
	}
}
#ifdef VERSION_US_2_0
__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.p2align 4\n"
	"\t.globl guiButtonTextureFormat\nguiButtonTextureFormat:\n"
	"\t.asciz \"host0:textures/misc/mm_button0%d.qpm\"\n"
	"\t.p2align 3\n"
	"\t.globl guiCursorTextureFormat\nguiCursorTextureFormat:\n"
	"\t.asciz \"host0:textures/misc/mm_cursor%d.qpm\"\n"
	"\t.p2align 3\n"
	"\t.popsection\n"
);
#endif
