#include "../../include/loading.h" /* TimeSplitters (USA) v2.00, front/loading.c. */
#include "../../include/loading_layout.h"
#include "../../include/boss.h"
#include "../../include/sprintf.h"
#include "../../include/fx.h"
#include "../../include/preload.h"
#include "../../include/game.h"
#include "../../include/dl.h"
#include "../../include/text.h"
#include "../../include/gui.h"
#include "../../include/joy.h"
#include "../../include/libscf.h"
#include "../../include/window.h"


static int state;
static int count;
#ifdef VERSION_EU
int curitem __attribute__((section(".sbss")));
const char *items[6] = { "English", "Francais", "Deutsch", "Italiano", "Spanish", 0 };
#endif
static char loadingtexfilenames[3][100];

/**
 * Resets the loading screen state.
 */
void loadingReset(void)
{
#ifdef VERSION_EU
	count = 0;
	state = 0;
	curitem = 0;
#else
	state = 2;
	count = 0;
#endif
}

/**
 * Queues the loading screen textures.
 */
void loadingPreload(void)
{
	int i;

	for (i = 0; i < 3; i++) {
		sprintf(loadingtexfilenames[i], "host0:textures/misc/loading%db.qpm", i + 1);
		preloadAddTexName(loadingtexfilenames[i], 0);
	}
}

#ifdef VERSION_EU


/**
 * Per frame update of the loading screen, which picks the language art and starts the attract
 * demo.
 */
void loadingTick(void)
{
	LoadingDemoStart start;

	if (state == 0) {
		switch (sceScfGetLanguage()) {
		case 1:
			cur_language = 0;
			state = 2;
			break;
		case 2:
			cur_language = 1;
			state = 2;
			break;
		case 5:
			cur_language = 2;
			state = 2;
			break;
		case 4:
			cur_language = 3;
			state = 2;
			break;
		case 3:
			cur_language = 4;
			state = 2;
			break;
		case 0:
		case 7:
		default:
			state = 1;
			break;
		}
	}
	if (state == 1) {
		if (joyNewBut(0) & 0x1000) {
			curitem = (curitem < 1) ? 4 : curitem - 1;
		} else if (joyNewBut(0) & 0x4000) {
			curitem = (curitem > 3) ? 0 : curitem + 1;
		} else if (joyNewBut(0) & 0x8f0) {
			switch (curitem) {
			case 0:
				cur_language = 0;
				break;
			case 1:
				cur_language = 1;
				break;
			case 3:
				cur_language = 2;
				break;
			case 2:
				cur_language = 3;
				break;
			case 4:
				cur_language = 4;
				break;
			}
			state = 2;
		}
	} else {
		count++;
		if (count == 10) {
			memset(&start, 0, 112);
			start.level = 102;
			gameDeferedReset(&start);
		}
	}
}
#else
/**
 * Per frame update of the loading screen, which picks the language art and starts the attract
 * demo.
 */
void loadingTick(void)
{
	LoadingDemoStart start;

	count++;
	if (count == 10) {
		memset(&start, 0, 112);
		start.level = 102;
		gameDeferedReset(&start);
	}
}
#endif

#ifdef VERSION_EU
#define LOADING_TOP 27
#else
#define LOADING_TOP 10
#endif

/**
 * Draws the loading screen.
 */
void loadingGfx(void)
{
	char buf[2000];
	int tex[3];
#ifdef VERSION_EU
	int px, py;
#endif
	int w, h;
	int x, y;
	int j;

	windowSet(loadingCurrentplayer->x, loadingCurrentplayer->y, loadingCurrentplayer->w, loadingCurrentplayer->h);
	windowGfx();
#ifdef VERSION_EU
	if (state == 1) {
		int i;
		int old = textSelect(2);
		int step = ((fontflags & 1) ? (loadingCurfont->h >> 1) : loadingCurfont->h) + 2;
		int row = loadingWindow.centrey;
		unsigned int fg, bg;
		row -= step * 5 / 2;
		dlSetBlend(1);
		guiFlashAlpha();
		fg = ((unsigned)flashalpha << 24) | 0x787880;
		bg = ((flashalpha + 40) << 7) | 0x80;
		for (i = 0; i < 5; i++) {
			px = loadingWindow.centrex - textWidth(items[i]) / 2;
			py = row;
			if (i == curitem) {
				guiTriGradient(loadingWindow.centrex, py + 8, loadingWindow.centrex - 128, py, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(loadingWindow.centrex, py + 8, loadingWindow.centrex - 128, py + 16, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(loadingWindow.centrex, py + 8, loadingWindow.centrex + 128, py, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(loadingWindow.centrex, py + 8, loadingWindow.centrex + 128, py + 16, (flashalpha << 15) | 0x8080, 128, 0);
				textOutline(px, py, items[i], fg, bg);
			} else {
				textPrint(&px, &py, (char *)items[i], 0x50505080);
			}
			row += step;
		}
		textSelect(old);
		return;
	}
#endif
	for (j = 0; j < 3; j++) {
		tex[j] = ((TexName *)preloadGetTexName(loadingtexfilenames[j]))->tex;
	}
	dlSetClipTag(1);
	dlSelectTextureKick(tex[0]);
	dlTextureRectangle(64, LOADING_TOP, 576, LOADING_TOP + 64, 0, 0, 8192, 2048, 0x7f7f7f7f);
	dlSelectTextureKick(tex[1]);
	dlTextureRectangle(64, LOADING_TOP + 64, 576, LOADING_TOP + 128, 0, 0, 8192, 2048, 0x7f7f7f7f);
	dlSelectTextureKick(tex[2]);
	dlTextureRectangle(64, LOADING_TOP + 128, 576, LOADING_TOP + 160, 0, 0, 8192, 1024, 0x7f7f7f7f);
	sprintf(buf, languages[cur_language][854]);
	textSelect(1);
	fontflags |= 1;
	textSize(&w, &h, buf);
#ifdef VERSION_EU
	x = loadingWindow.centrex - w / 2;
#else
	x = w / 2;
	x = loadingWindow.centrex - x;
#endif
	y = loadingWindow.bottom - h - 10;
	dlSetBlend(1);
	textPrint(&x, &y, buf, 0x7f7f7f7f);
	fontflags &= ~1;
}
