#include "../../include/imageproc_layout.h"
typedef struct {
	int x1;
	int x2;
	int unk08;
	int unk0c;
	int cx;
	int y1;
	int y2;
	int unk1c;
	int w;
	int cy;
} Window;

extern float sinf(float x);
extern float acosf(float x);
extern float sqrtf(float x);
extern double fabs(double x);

extern int memdbAlloc(int size);
extern void dlSetBlend(int mode);
extern void dlSetDitherMatrix(int mode);
extern void dlTextureRectangle(int x1, int y1, int x2, int y2, int texU1, int texV1, int texU2, int texV2, unsigned int col);
extern void dlFillRectangle(int x1, int y1, int x2, int y2, int col);

extern DmaTag *gfxtag;
extern int lastfrbuf;
extern Window window;
extern int *currentplayer;
extern int lvnumplayers;
extern int gameframe;

int ipdefocus[4] __attribute__((section(".data"))) = {0};
int ipinvert[4] __attribute__((section(".data"))) = {0};
int ipblur[4] __attribute__((section(".data"))) = {0};
int ipfisheye[4] __attribute__((section(".data"))) = {0};
int ipviewzb[4] __attribute__((section(".data"))) = {0};

extern void ipFishEye(float p1, float p2);

/**
 * Points texture state at a screen buffer page so it can be sampled.
 *
 * @param page Screen page index.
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
 */
void ipSetCurScreenAsTexture(void)
{
	ipSetScreenAsTexture((lastfrbuf & 1) ? 0 : 40);
}

/**
 * Uses the previous frame screen buffer as the texture.
 */
void ipSetLastScreenAsTexture(void)
{
	ipSetScreenAsTexture((lastfrbuf & 1) ? 40 : 0);
}

/**
 * Uses the depth buffer as the texture.
 */
void ipSetZBAsTexture(void)
{
	ipSetScreenAsTexture(80);
}

/**
 * Applies a defocus blur by drawing the screen over itself.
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
		dlTextureRectangle(window.x1 + 1, window.y1, window.x2 + 1, window.y2,
			window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, col);
		dlTextureRectangle(window.x1, window.y1 + 1, window.x2, window.y2 + 1,
			window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, col);
		dlTextureRectangle(window.x1 + 1, window.y1, window.x2 + 1, window.y2,
			window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, col);
	} while (i >= 0);
}

/**
 * Applies a motion blur by blending the previous frame over the screen.
 *
 * @param alpha Blend alpha of the old frame.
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
	dlTextureRectangle(window.x1, window.y1, window.x2, window.y2,
		window.x1 << 4, window.y1 << 4, window.x2 << 4, window.y2 << 4, 0x7f7f7f00 | a);
}

void ipSetZBAsTexture(void);

/**
 * Draws the depth buffer to the screen for debugging.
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
	dlFillRectangle(window.x1, window.y1, window.x2, window.y2, (int)0xffffff7fU);
}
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
    for (y = window.y1; y < window.y2 + 1; y++) {
        int offset = sqrtf(sinf(y * 180.0f / window.w * 3.14159274f / 180.0f)) * scale;
        dlTextureRectangle(window.x1, window.y2, window.x2 + 1, window.y2 + 1,
            window.x1 << 4, y << 4, (window.x2 + 1) << 4, (y + 1) << 4, 0x7f7f7f7f);
        dlTextureRectangle(window.x1, y, window.x2 + 1, y + 1,
            offset + (window.x1 << 4), window.y2 << 4, ((window.x2 + 1) << 4) - offset, (window.y2 + 1) << 4, 0x7f7f7f7f);
    }
    for (x = window.x1; x < window.x2 + 1; x++) {
        float angle = fabs((float)(window.x1 + window.cx - x)) / (float)window.cx * p2;
        int height = window.cy * sinf(acosf(angle));
        dlTextureRectangle(window.x2, window.y1, window.x2 + 1, window.y2 + 1,
            x << 4, window.y1 << 4, (x + 1) << 4, (window.y2 + 1) << 4, 0x7f7f7f7f);
        dlTextureRectangle(x, window.cy - height, x + 1, window.cy + height,
            window.x2 << 4, window.y1 << 4, (window.x2 + 1) << 4, (window.y2 + 1) << 4, 0x7f7f7f7f);
    }
}

int ipIsFisheyeOn(void)
{
	return ipfisheye[*currentplayer];
}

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
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
