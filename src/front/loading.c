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
 * Puts the boot loading screen back at its first frame.
 *
 * @behavior Clears the frame counter. On NTSC it marks language selection as done. On PAL it
 *     restarts language detection and moves the language cursor to the first entry.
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
 * Makes the three strips of the loading picture part of the level preload.
 *
 * @behavior Builds the file names `loading1b.qpm` to `loading3b.qpm` and queues each with the
 *     preload system.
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
 * Holds the boot screen until the language is settled, then hands over to the front end.
 *
 * @behavior On PAL the first frame maps an English, French, Italian, German or Spanish console
 *     language to `cur_language`. Any other opens a manual menu, moved with up and down and
 *     confirmed by a face button or Start. NTSC skips this. After ten counted frames it calls
 *     `gameDeferedReset` for level 102.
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
 * Holds the boot screen until the language is settled, then hands over to the front end.
 *
 * @behavior On PAL the first frame maps an English, French, Italian, German or Spanish console
 *     language to `cur_language`. Any other opens a manual menu, moved with up and down and
 *     confirmed by a face button or Start. NTSC skips this. After ten counted frames it calls
 *     `gameDeferedReset` for level 102.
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
 * Draws what the player sees while the game boots.
 *
 * @behavior Sets the window to the current player view. On PAL, while the language is being
 *     chosen, it draws only the five language names with the selected one outlined over a flashing
 *     highlight, and calls `guiFlashAlpha`. Otherwise it draws the three loading picture strips
 *     and the localized text 854 centered at the bottom.
 * @hazard Text 854 is used as a `sprintf` format into a 2000 byte stack buffer with no length
 *     check.
 * @invariant The textures queued by `loadingPreload` MUST be loaded before the picture is drawn.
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

	windowSet(currentplayer->x, currentplayer->y, currentplayer->w, currentplayer->h);
	windowGfx();
#ifdef VERSION_EU
	if (state == 1) {
		int i;
		int old = textSelect(2);
		int step = ((fontflags & 1) ? (curfont->h >> 1) : curfont->h) + 2;
		int row = window.centrey;
		unsigned int fg, bg;
		row -= step * 5 / 2;
		dlSetBlend(1);
		guiFlashAlpha();
		fg = ((unsigned)flashalpha << 24) | 0x787880;
		bg = ((flashalpha + 40) << 7) | 0x80;
		for (i = 0; i < 5; i++) {
			px = window.centrex - textWidth(items[i]) / 2;
			py = row;
			if (i == curitem) {
				guiTriGradient(window.centrex, py + 8, window.centrex - 128, py, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(window.centrex, py + 8, window.centrex - 128, py + 16, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(window.centrex, py + 8, window.centrex + 128, py, (flashalpha << 15) | 0x8080, 128, 0);
				guiTriGradient(window.centrex, py + 8, window.centrex + 128, py + 16, (flashalpha << 15) | 0x8080, 128, 0);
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
	x = window.centrex - w / 2;
#else
	x = w / 2;
	x = window.centrex - x;
#endif
	y = window.bottom - h - 10;
	dlSetBlend(1);
	textPrint(&x, &y, buf, 0x7f7f7f7f);
	fontflags &= ~1;
}
