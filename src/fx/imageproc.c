#include "../../include/boss.h"
#include "../../include/imageproc.h"
#include "../../include/game.h"
#include "../../include/libm_math.h"
#include "../../include/lv.h"

#include "../../include/dl.h"
#include "../../include/memdb.h"

int ipdefocus[4] __attribute__((section(".data"))) = {0};
int ipinvert[4] __attribute__((section(".data"))) = {0};
int ipblur[4] __attribute__((section(".data"))) = {0};
int ipfisheye[4] __attribute__((section(".data"))) = {0};
int ipviewzb[4] __attribute__((section(".data"))) = {0};

/**
 * Points texture state at a screen buffer page so it can be sampled.
 *
 * @behavior Queues one 112 byte VIF packet from memdbAlloc that selects a 16 bit texture, 640 pixels wide, at the page
 * and kicks it through the gfxtag cursor.
 * @param page GS page of the buffer: 0 and 40 are the frame buffers, 80 is the depth buffer.
 */
void ipSetScreenAsTexture(int page)
{
	unsigned int *p = (unsigned int *)memdbAlloc(112);
	unsigned long val;
	gfxtag->id = 48;
	*p = 0x6c068000;
	gfxtag->next = (unsigned int)p;
	p++;
	*p++ = 0x8005;
	*p++ = 0x108f4000;
	*p++ = 14;
	*p++ = 0;
	*p++ = 0;
	*p++ = 0;
	*p++ = 63;
	*p++ = 0;
	*p++ = 127;
	*p++ = 127;
	*p++ = 59;
	*p++ = 0;
	*p++ = 0;
	*p++ = 0;
	val = (unsigned long)(unsigned int)(0x28228000 | (page << 5)) | ((unsigned long)0x8000 << 18);
	*p++ = 20;
	gfxtag->qwc = 7;
	*p++ = 0;
	gfxtag++;
	*p++ = (int)(val & 0xffffffffULL);
	*p++ = (int)((val >> 32) & 0xffffffffULL);
	*p++ = 6;
	*p++ = 0;
	*p++ = 0x009fc00a;
#ifdef VERSION_EU
	*p++ = 1020;
#else
	*p++ = 892;
#endif
	*p++ = 8;
	*p++ = 0;
	*p++ = 0x140007fc;
	*p++ = 0x11000000;
	*p = 0;
}

/**
 * Uses the current screen buffer as the texture.
 *
 * @behavior Selects page 0 when lastfrbuf is odd, else page 40.
 */
void ipSetCurScreenAsTexture(void)
{
	ipSetScreenAsTexture((lastfrbuf & 1) ? 0 : 40);
}

/**
 * Uses the previous frame screen buffer as the texture.
 *
 * @behavior Selects page 40 when lastfrbuf is odd, else page 0.
 */
void ipSetLastScreenAsTexture(void)
{
	ipSetScreenAsTexture((lastfrbuf & 1) ? 40 : 0);
}

/**
 * Uses the depth buffer as the texture.
 *
 * @behavior Selects page 80.
 */
void ipSetZBAsTexture(void)
{
	ipSetScreenAsTexture(80);
}

/**
 * Blurs the screen window by drawing it over itself with a one pixel offset.
 *
 * @behavior Draws three blended copies of the current screen inside window: shifted right, shifted down, then shifted
 * right again.
 */
void ipDefocus(void)
{
	int i = 0;
	unsigned int col = 0x7f7f7f3f;
	ipSetCurScreenAsTexture();
#ifdef VERSION_US_1_1
	dlSetBlend(2);
#else
	dlSetBlend(1);
#endif
	do {
		i--;
		dlTextureRectangle(window.x0 + 1, window.y0, window.x1 + 1, window.y1,
			window.x0 << 4, window.y0 << 4, window.x1 << 4, window.y1 << 4, col);
		dlTextureRectangle(window.x0, window.y0 + 1, window.x1, window.y1 + 1,
			window.x0 << 4, window.y0 << 4, window.x1 << 4, window.y1 << 4, col);
		dlTextureRectangle(window.x0 + 1, window.y0, window.x1 + 1, window.y1,
			window.x0 << 4, window.y0 << 4, window.x1 << 4, window.y1 << 4, col);
	} while (i >= 0);
}

/**
 * Applies a motion blur by blending the previous frame over the window.
 *
 * @behavior Draws the previous screen buffer over window with a grey vertex colour.
 * @param alpha Blend alpha of the old frame; only the low 8 bits are used.
 */
void ipMotionBlur(int alpha)
{
	unsigned int a = alpha & 0xff;
	ipSetLastScreenAsTexture();
#ifdef VERSION_US_1_1
	dlSetBlend(2);
#else
	dlSetBlend(1);
#endif
	dlTextureRectangle(window.x0, window.y0, window.x1, window.y1,
		window.x0 << 4, window.y0 << 4, window.x1 << 4, window.y1 << 4, 0x7f7f7f00 | a);
}

void ipSetZBAsTexture(void);

/**
 * Draws the depth buffer to the screen for debugging.
 *
 * @behavior Copies the depth page in 32 pixel tiles, 20 wide and 7 high (8 on EU), swapping each pair of neighbouring
 * tiles on both axes.
 */
void ipViewZB(void)
{
	int y;
	int x;
	ipSetZBAsTexture();
#ifdef VERSION_US_1_1
	dlSetBlend(2);
#else
	dlSetBlend(1);
#endif
#ifdef VERSION_EU
	for (y = 0; y < 8; y++) {
#else
	for (y = 0; y < 7; y++) {
#endif
		for (x = 0; x < 20; x++) {
			dlTextureRectangle(x * 32, y * 32, (x + 1) * 32, (y + 1) * 32,
				((x ^ 1) * 32) << 4, ((y ^ 1) * 32) << 4,
				(((x ^ 1) * 32) | 0x1f) << 4, (((y ^ 1) * 32) | 0x1f) << 4, 0x7f7f7f4f);
		}
	}
}

/**
 * Inverts the colours of the window.
 *
 * @behavior Queues a packet that sets the blend equation to the source minus the frame colour, then fills window with
 * white.
 */
void ipInvertScreen(void)
{
	unsigned int *p = (unsigned int *)memdbAlloc(48);
	gfxtag->id = 48;
	*p = 0x6c028000U;
	gfxtag->next = (unsigned int)p;
	p++;
	*p++ = 0x8001U;
	*p++ = 0x108f4000U;
	*p++ = 14;
	*p++ = 0;
	gfxtag->qwc = 3;
	*p++ = 132;
	gfxtag++;
	*p++ = 0;
	*p++ = 66;
	*p++ = 0;
	*p++ = 0x140007fcU;
	*p++ = 0x11000000U;
	*p = 0;
	dlFillRectangle(window.x0, window.y0, window.x1, window.y1, (int)0xffffff7fU);
}

/**
 * Warps the screen window into a fish eye lens.
 *
 * @behavior Redraws every row squeezed by a sine profile, then every column shortened towards the sides, using the last
 * row and column of the window as scratch. The squeeze is halved with three or more players.
 * @bug The vertical warp is centred on window.hh, half the height, and ignores window.y0, so the effect is misplaced in
 * a window whose top edge is not 0.
 * @param p1 Row warp phase; the squeeze scale is (1 - p1) * 650 + 1300.
 * @param p2 Column warp strength, scaling the normalised distance from the horizontal centre.
 */
void ipFishEye(float p1, float p2)
{
    float scale = (1.0f - p1) * 650.0f + 1300.0f;
    int y, x;
    if (lvnumplayers >= 3)
        scale *= 0.5f;
    ipSetCurScreenAsTexture();
#ifdef VERSION_US_1_1
    dlSetBlend(1);
#else
    dlSetBlend(0);
#endif
    dlSetDitherMatrix(0);
    for (y = window.y0; y < window.y1 + 1; y++) {
        int offset = sqrtf(sinf(y * 180.0f / window.h * 3.14159274f / 180.0f)) * scale;
        dlTextureRectangle(window.x0, window.y1, window.x1 + 1, window.y1 + 1,
            window.x0 << 4, y << 4, (window.x1 + 1) << 4, (y + 1) << 4, 0x7f7f7f7f);
        dlTextureRectangle(window.x0, y, window.x1 + 1, y + 1,
            offset + (window.x0 << 4), window.y1 << 4, ((window.x1 + 1) << 4) - offset, (window.y1 + 1) << 4, 0x7f7f7f7f);
    }
    for (x = window.x0; x < window.x1 + 1; x++) {
        float angle = fabs((float)(window.x0 + window.hw - x)) / (float)window.hw * p2;
        int height = window.hh * sinf(acosf(angle));
        dlTextureRectangle(window.x1, window.y0, window.x1 + 1, window.y1 + 1,
            x << 4, window.y0 << 4, (x + 1) << 4, (window.y1 + 1) << 4, 0x7f7f7f7f);
        dlTextureRectangle(x, window.hh - height, x + 1, window.hh + height,
            window.x1 << 4, window.y0 << 4, (window.x1 + 1) << 4, (window.y1 + 1) << 4, 0x7f7f7f7f);
    }
}

/**
 * Tells whether the fish eye effect is on for the current player.
 *
 * @behavior Reads the ipfisheye slot of the current player.
 * @return The flag value; nonzero means on.
 */
int ipIsFisheyeOn(void)
{
	return ipfisheye[*currentplayer];
}

/**
 * Turns every screen effect off for all four players.
 *
 * @behavior Clears the defocus, invert, blur, fish eye and depth view flags. lv.c calls it from its tick.
 */
void ipTick(void)
{
	int i;
	for (i = 0; i < 4; i++) {
		ipdefocus[i] = 0;
		ipinvert[i] = 0;
		ipblur[i] = 0;
		ipfisheye[i] = 0;
		ipviewzb[i] = 0;
	}
}

/**
 * Draws the screen effects enabled for the current player.
 *
 * @behavior Runs defocus, invert, motion blur, fish eye and depth view in that order for each nonzero flag. The fish
 * eye parameters follow sine waves of gameframe.
 */
void ipGfx(void)
{
    if (ipdefocus[*currentplayer])
        ipDefocus();
    if (ipinvert[*currentplayer])
        ipInvertScreen();
    if (ipblur[*currentplayer])
        ipMotionBlur((unsigned char)ipblur[*currentplayer]);
    if (ipfisheye[*currentplayer]) {
        float a, b;
        __asm__("" : : : "$16");
        a = sinf(gameframe * 3.14159265f / 180.0f);
        b = sinf(gameframe * 0.5f * 3.14159265f / 180.0f);
        ipFishEye(a, fabs(b));
    }
    if (ipviewzb[*currentplayer])
        ipViewZB();
}
