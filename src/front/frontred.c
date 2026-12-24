#include "../../include/frontred.h" /* TimeSplitters (USA) v2.00, front/frontred.c. */
#include "../../include/boss.h"
#include "../../include/joy.h"
void dlSetBlend(int mode);

#ifdef VERSION_US_1_1
LevelEntry levels[6] = {
	{ "Prison\n", 1 },
	{ "Village\n", 2 },
	{ "NSA1\n", 3 },
	{ "Outskirts\n", 4 },
	{ "Asylum\n", 7 },
	{ 0, 0 }
};

int curselect = 0;
static int numlevels __attribute__((section(".sbss")));
static const char frontred_title[] __attribute__((section(".rodata"))) = "Redemption Temporary Menu\n\n";
#else
const char frontred_dash[] = "-\n";

int curselect = 0;
static int numlevels __attribute__((section(".sbss")));
static const char frontred_title[] = "-\n\n";

LevelEntry levels[6] = {
	{ frontred_dash, 1 },
	{ frontred_dash, 2 },
	{ frontred_dash, 3 },
	{ frontred_dash, 4 },
	{ frontred_dash, 7 },
	{ 0, 0 }
};
#endif

/**
 * Sizes the temporary level menu so that later selection and drawing know where the list ends.
 *
 * @behavior Counts the entries of `levels` up to the first null name and stores the count in
 *     `numlevels`. It does not reset `curselect`.
 * @note Runs when level 101 is reset.
 */
void frontredReset(void) {
	for (numlevels = 0; levels[numlevels].name; numlevels++) {
	}
}

/**
 * Provides the teardown hook of the temporary level menu, which holds nothing to release.
 *
 * @behavior Does nothing and has no side effects. It is called when level 101 ends.
 */
void frontredEnd(void) {
}

/**
 * Lets the first controller pick a level from the temporary menu and leave for it.
 *
 * @behavior Reads the new presses of player 0. Down and up move `curselect` within the list
 *     without wrapping. Cross or Start writes the level number of the selected entry to `lvend`,
 *     which ends the current level.
 * @invariant `frontredReset` MUST have run so that `numlevels` matches `levels`.
 */
void frontredTick(void) {
	if (joyNewBut(0) & 0x4000) {
		if (curselect < numlevels - 1) {
			curselect++;
		}
	}
	if (joyNewBut(0) & 0x1000) {
		if (curselect > 0) {
			curselect--;
		}
	}
	if (joyNewBut(0) & 0x840) {
		lvend = levels[curselect].lvl;
	}
}

/**
 * Shows the temporary level menu with the current choice highlighted.
 *
 * @behavior Sets the blend mode (2 on US 1.1, 1 elsewhere) without restoring it, then prints the
 *     title and every entry name from `levels` near the top left of `window`. The entry at
 *     `curselect` is drawn bright and the others dim.
 * @note Outside US 1.1 every entry name is a dash placeholder, so the list shows no level names.
 */
void frontredGfx(void) {
	int x;
	int y;
	int i;
#ifdef VERSION_US_1_1
	dlSetBlend(2);
#else
	dlSetBlend(1);
#endif
	x = window.x0 + 50;
	y = window.y0 + 50;
	textPrint(&x, &y, frontred_title, 0x407f7f7fU);
	for (i = 0; i < numlevels; i++) {
		textPrint(&x, &y, levels[i].name, (i == curselect) ? 0x7f7f7f7fU : 0x4040407fU);
	}
}
