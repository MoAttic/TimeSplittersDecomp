#include "../../include/frontred.h" /* TimeSplitters (USA) v2.00, front/frontred.c. */
typedef struct {
	const char *name;
	int lvl;
} LevelEntry;

typedef struct {
	int x0, x1, xc, w, hw;
	int y0, y1, yc, h, hh;
} Window;

extern Window window;
extern int joyNewBut(int pad);
extern void dlSetBlend(int mode);
extern void textPrint(int *x, int *y, const char *str, unsigned int col);

extern int curselect;
extern int numlevels;
extern int lvend;
extern const char textbox_dash[];
extern const char frontred_title[];
extern LevelEntry levels[6];

#ifdef VERSION_EU
extern const char frontred_dash[];
#endif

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
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.align 0\n"
#ifdef VERSION_EU
	"\t.globl frontred_dash\n"
	"frontred_dash:\n"
	"\t.word 0x00000a2d\n"
#endif
	"\t.globl curselect\n"
	"curselect:\n"
	"\t.word 0x00000000\n"
	"frontred_title:\n"
	"\t.word 0x000a0a2d, 0x00000000\n"
	"\t.popsection\n"
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl numlevels\n"
	"numlevels:\n"
#ifdef VERSION_EU
	"\t.space 8\n"
#else
	"\t.space 4\n"
#endif
	"\t.popsection\n"
);
#endif

/**
 * Counts the entries of the level list.
 */
void frontredReset(void) {
	for (numlevels = 0; levels[numlevels].name; numlevels++) {
	}
}

/**
 * Empty hook called when the level list ends.
 */
void frontredEnd(void) {
}

/**
 * Moves the selection of the level list with the d pad.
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
 * Draws the level list.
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

#ifdef VERSION_US_2_0
LevelEntry levels[6] = {
	{ textbox_dash, 1 },
	{ textbox_dash, 2 },
	{ textbox_dash, 3 },
	{ textbox_dash, 4 },
	{ textbox_dash, 7 },
	{ 0, 0 }
};
#elif defined(VERSION_EU)
LevelEntry levels[6] = {
	{ frontred_dash, 1 },
	{ frontred_dash, 2 },
	{ frontred_dash, 3 },
	{ frontred_dash, 4 },
	{ frontred_dash, 7 },
	{ 0, 0 }
};
#endif
