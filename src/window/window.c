#include "../../include/window.h" /* TimeSplitters (USA) v2.00, window/window.c. */
typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
	int sx0, sx1, sxc, sw, shw;
	int sy0, sy1, syc, sh, shh;
	float xscale, yscale;
	int xwide, ywide;
} Window;
#include "../../include/ilink.h"
Window window __attribute__((section(".data"))) = {0};
Window windowsave __attribute__((section(".bss")));

/**
 * Records the full screen rectangle.
 * @behavior Writes the screen bounds, center, size and half size fields of window for 640 by 224,
 *   or 640 by 256 in the EU build.
 */
void windowMake(void)
{
	window.sx0 = 0;
	window.sx1 = 639;
	window.sxc = 320;
	window.sw = 640;
	window.shw = 320;
	window.sy0 = 0;
#ifdef VERSION_EU
	window.sy1 = 255;
	window.syc = 128;
	window.sh = 256;
	window.shh = 128;
#else
	window.sy1 = 223;
	window.syc = 112;
	window.sh = 224;
	window.shh = 112;
#endif
}

/**
 * Makes the active window cover the full screen.
 * @behavior Copies the screen fields of window into the active fields, sets both scales to 1 and
 *   clears xwide and ywide. windowMake MUST have run.
 */
void windowRestart(void)
{
	window.x0 = window.sx0;
	window.x1 = window.sx1;
	window.xc = window.sxc;
	window.w = window.sw;
	window.hw = window.shw;
	window.xscale = (float)window.sw / (float)window.sw;
	window.xwide = 0;
	window.y0 = window.sy0;
	window.y1 = window.sy1;
	window.yc = window.syc;
	window.h = window.sh;
	window.hh = window.shh;
	window.yscale = (float)window.sh / (float)window.sh;
	window.ywide = 0;
}

/**
 * Resets the window module for a new level.
 * @behavior Calls windowRestart.
 */
void windowReset(void)
{
	windowRestart();
}

/**
 * Ends the window module.
 * @behavior Does nothing.
 */
void windowEnd(void)
{
}



/**
 * Sets the active window from inclusive screen corners.
 * @behavior Writes the active bounds, center, size, half size and scale against the screen size,
 *   and sets xwide and ywide when there are two or more local players.
 * @param x0 Left edge in pixels.
 * @param y0 Top edge in pixels.
 * @param x1 Right edge in pixels, inclusive.
 * @param y1 Bottom edge in pixels, inclusive.
 */
void windowSet(int x0, int y0, int x1, int y1)
{
	int w = x1 - x0 + 1;
	int h;

	window.x0 = x0;
	window.x1 = x1;
	window.xc = (x0 + x1 + 1) >> 1;
	window.w = w;
	window.hw = w >> 1;
	window.xscale = (float)w / (float)window.sw;
	window.xwide = ilinkGetNumLocalPlayers() >= 2;

	h = y1 - y0 + 1;
	window.y0 = y0;
	window.y1 = y1;
	window.yc = (y0 + y1 + 1) >> 1;
	window.h = h;
	window.hh = h >> 1;
	window.yscale = (float)h / (float)window.sh;
	window.ywide = ilinkGetNumLocalPlayers() >= 2;
}

/**
 * Saves the window state.
 * @behavior Copies window to windowsave.
 */
void windowSave(void)
{
	windowsave = window;
}

/**
 * Swaps the window state with the saved one.
 * @behavior Exchanges window and windowsave.
 */
void windowSwitch(void)
{
	Window tmp = window;
	window = windowsave;
	windowsave = tmp;
}

/**
 * Ticks the window module.
 * @behavior Does nothing.
 */
void windowTick(void)
{
}

#include "../../include/blastring.h"
#include "../../include/memdb.h"

/**
 * Queues the VU1 viewport setup for the active window.
 * @behavior Allocates an 80 byte packet with memdbAlloc and appends a gfxtag for it. The packet
 *   uploads the half size and screen center offset of the window with fixed constants and starts a
 *   microprogram.
 */
void windowGfx(void)
{
	float *p = memdbAlloc(80);
	gfxtag->id = 48;
	*(unsigned int *)p = 0x6c048010;
	gfxtag->next = p;
	p++;
	*p++ = window.hw;
	gfxtag->qwc = 5;
	*p++ = -window.hh;
	gfxtag++;
	*p++ = -32767.0f;
	*p++ = 1.0f;
	*p++ = 1728.0f + window.x0 + window.hw;
#ifdef VERSION_EU
	*p++ = 1920.0f + window.y0 + window.hh;
#else
	*p++ = 1936.0f + window.y0 + window.hh;
#endif
	*p++ = 32768.0f;
	*p++ = 0.0f;
	*p++ = 1.0f;
	*p++ = 1.0f;
	*p++ = 1.0f;
	*p++ = 1.0f;
	*p++ = 1.0f;
	*p++ = 1.0f;
	*p++ = 1.0f;
	*p++ = 1.0f;
	*(unsigned int *)p++ = 0x1400078b;
	*p++ = 0.0f;
	*p++ = 0.0f;
}
