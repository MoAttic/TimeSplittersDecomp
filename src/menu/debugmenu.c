#include "../../include/debugmenu.h" /* TimeSplitters (USA) v2.00, menu/debugmenu.c. */
#include "../../include/debugmenu_globals.h"
#include "../../include/sound.h"
#include "../../include/game.h"
#include "../../include/cam.h"
#include "../../include/em.h"
#include "../../include/debugmenu_layout.h"
#include "../../include/lv.h"
#include "../../include/mem.h"
#include "../../include/memdb.h"
void menuTextBoxGfx(void);
void menuStart(DebugmenuMenu *m);











char *ontext = (char *)(&in_message_ticker) + 8;
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"sdata_off:\n"
	"\t.word 0x0a66664f, 0x00000000\n"
	"\t.popsection\n"
);
char *offtext = (char *)sdata_off;
int padlinkedit = 0;
int propedit = 0;
int viewportals = 0;
int viewportalrects = 0;
int viewfloors = 0;
int viewwalls = 0;
int viewvolumes = 0;
int viewguns = 1;
int viewbg = 1;
int displaypos = 0;
int turtlecpu = 0;
int turtlegs = 0;



__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.word 0x00000000\n"
	"\t.popsection\n"
);


/**
 * Debug menu action that selects the free move camera.
 *
 * @behavior Calls camSetMode(3).
 */
void startmoveview(void) {
	camSetMode(3);
}

/**
 * Gets the debug menu value text of the free move view item.
 *
 * @behavior Tests whether the camera mode is 3. No side effects.
 * @return ontext when it is, else offtext.
 */
char *getmoveview(void) {
	return camGetMode() == 3 ? ontext : offtext;
}

/**
 * Debug menu action that selects the normal game camera.
 *
 * @behavior Calls camSetMode(0).
 */
void startgameview(void) {
	camSetMode(0);
}

/**
 * Gets the debug menu value text of the normal game view item.
 *
 * @behavior Tests whether the camera mode is 0. No side effects.
 * @return ontext when it is, else offtext.
 */
char *getgameview(void) {
	return camGetMode() == 0 ? ontext : offtext;
}

/**
 * Debug menu action that selects the third person camera.
 *
 * @behavior Calls camSetMode(1).
 */
void startthirdpersonview(void) {
	camSetMode(1);
}

/**
 * Gets the debug menu value text of the third person view item.
 *
 * @behavior Tests whether the camera mode is 2. No side effects.
 * @return ontext when it is, else offtext.
 * @bug The action selects camera mode 1 but this tests mode 2, so the item can read off after it
 *   is chosen.
 */
char *getthirdpersonview(void) {
	return camGetMode() == 2 ? ontext : offtext;
}

/**
 * Debug menu action that switches between viewing the target prop and its matrix.
 *
 * @behavior Copies the view target to the viewed prop, then selects camera mode 9 from mode 4 or
 *   5, and mode 4 from any other.
 */
void cyclepropview(void) {
	int mode = camGetMode();
	if (mode >= 4) {
		if (mode < 6) {
			((Player *)currentplayer)->viewprop = ((Player *)currentplayer)->viewTarget;
			camSetMode(9);
			return;
		}
	}
	((Player *)currentplayer)->viewprop = ((Player *)currentplayer)->viewTarget;
	camSetMode(4);
}





/**
 * Gets the debug menu value text of the prop view item.
 *
 * @behavior Copies the name of the camera mode into a static buffer.
 * @return offtext with no viewed prop, else "ViewProp" for modes 4 and 5, "Matrix" for mode 9 or
 *   "???".
 */
char *getpropview(void) {
	static char text[32] __attribute__((aligned(16)));
	int mode = camGetMode();
	if (!((Player *)currentplayer)->viewprop) return offtext;
	switch (mode) {
	case 4: case 5:
		__builtin_memcpy(text, viewPropText, 9);
		break;
	case 9:
		__builtin_memcpy(text, matrixText, 7);
		break;
	default:
		__builtin_memcpy(text, unknownText, 4);
		break;
	}
	return text;
}

__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"matrixText:\n"
	"\t.asciz \"Matrix\"\n"
	"\t.byte 0\n"
	"unknownText:\n"
	"\t.asciz \"???\"\n"
	"\t.word 0x00000000\n"
	"sdata_cheats:\n"
	"\t.word 0x61656843, 0x000a7374\n"
	"sdata_tests:\n"
	"\t.word 0x74736554, 0x00000a73\n"
	"\t.popsection\n"
);

/**
 * Debug menu action that toggles the position readout.
 *
 * @behavior Flips the displaypos flag between 0 and 1.
 */
void toggledisplaypos(void) {
	displaypos = 1 - displaypos;
}

/**
 * Gets the debug menu value text for the position readout.
 *
 * @behavior Reads the displaypos flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getdisplaypos(void) {
	return displaypos ? ontext : offtext;
}

/**
 * Debug menu action that leaves the current level.
 *
 * @behavior Calls gameDeferedReset for level 101 when lvgamenum is 1, else 102.
 * @bug Only the level of the parameter block is set, so every other field is stale stack data.
 */
void exitlevel(void) {
	DeferedResetArg arg;
	arg.mode = (lvgamenum == 1) ? 101 : 102;
	gameDeferedReset(&arg);
}

DebugmenuMenu debugmenu = { "Debug Menu\n", 16, 0, 0 };
DebugmenuMenuItem dm1a = { "Move View\n", 0x00320000, 0, 0x001e0000, 0, 5, startmoveview, 0 };
DebugmenuMenuItem dm1b = { "Game View\n", 1, &dm1a, 0x00010003, &dm1a, 5, startgameview, 0 };
DebugmenuMenuItem dm1c = { "3rd Person View\n", 1, &dm1b, 0x00010003, &dm1b, 5, startthirdpersonview, 0 };
DebugmenuMenuItem dm1d = { "Prop View\n", 1, &dm1c, 0x00010003, &dm1c, 5, cyclepropview, 0 };
DebugmenuMenuItem dm1e = { "Editors\n", 1, &dm1d, 0x00010003, &dm1d, 0x41, &debugmenu5, 0 };
DebugmenuMenuItem dm1f = { "Display Pos\n", 1, &dm1e, 0x00010003, &dm1e, 5, toggledisplaypos, 0 };
DebugmenuMenuItem dm1g = { "View Items\n", 1, &dm1f, 0x00010003, &dm1f, 0x41, &debugmenu4, 0 };
DebugmenuMenuItem dm1h = { "Statistics\n", 1, &dm1g, 0x00010003, &dm1g, 0x41, &debugmenu3, 0 };
DebugmenuMenuItem dm1i = { (char *)sdata_cheats, 1, &dm1h, 0x00010003, &dm1h, 0x41, &debugmenu2, 0 };
DebugmenuMenuItem dm1j = { (char *)sdata_tests, 1, &dm1i, 0x00010003, &dm1i, 0x41, &debugmenu6, 0 };
DebugmenuMenuItem dm1k = { "Exit Level\n", 1, &dm1j, 0x00010003, &dm1j, 5, exitlevel, 0 };
DebugmenuMenuItem dm1a2 = { (char *)getmoveview, 0x00460003, &dm1a, 1, &dm1a, 2, &dm1a, 0 };
DebugmenuMenuItem dm1b2 = { (char *)getgameview, 1, &dm1a2, 0x00020003, &dm1a2, 2, &dm1b, 0 };
DebugmenuMenuItem dm1c2 = { (char *)getthirdpersonview, 1, &dm1b2, 0x00020003, &dm1b2, 2, &dm1c, 0 };
DebugmenuMenuItem dm1d2 = { (char *)getpropview, 1, &dm1c2, 0x00020003, &dm1c2, 2, &dm1d, 0 };
DebugmenuMenuItem dm1f2 = { (char *)getdisplaypos, 1, &dm1d2, 0x00100003, &dm1d2, 2, &dm1f, 0 };

int invincible = 0;
int invisible = 0;
int collisions = 1;



__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.word 0x00000000\n"
	"sdata_q:\n"
	"\t.word 0x00000a3f, 0x00000000\n"
	"sdata_exit:\n"
	"\t.word 0x74697845, 0x0000000a\n"
	"\t.popsection\n"
);

/**
 * Debug menu action that toggles invincibility.
 *
 * @behavior Flips invincible and plays sound 150 when it turns on, 151 when off.
 */
void toggleinvincible(void) {
	invincible = 1 - invincible;
	soundStart(invincible ? 150 : 151, 0);
}

/**
 * Gets the debug menu value text for invincibility.
 *
 * @behavior Reads the invincible flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getinvincible(void) {
	return invincible ? ontext : offtext;
}

/**
 * Debug menu action that toggles invisibility.
 *
 * @behavior Flips the invisible flag between 0 and 1.
 */
void toggleinvisible(void) {
	invisible = 1 - invisible;
}

/**
 * Gets the debug menu value text for invisibility.
 *
 * @behavior Reads the invisible flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getinvisible(void) {
	return invisible ? ontext : offtext;
}

/**
 * Debug menu action that toggles collisions.
 *
 * @behavior Flips the collisions flag between 0 and 1.
 */
void togglecollisions(void) {
	collisions = 1 - collisions;
}

/**
 * Gets the debug menu value text for collisions.
 *
 * @behavior Reads the collisions flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getcollisions(void) {
	return collisions ? ontext : offtext;
}

/**
 * Serves as the action of debug menu items that have none.
 *
 * @behavior Does nothing.
 */
void notdone(void) {
}

DebugmenuMenu debugmenu2 = { "Cheat Menu\n", 9, 0, 0 };
DebugmenuMenuItem dm2a = { "Invincible\n", 0x003c0000, 0, 0x005a0000, 0, 5, toggleinvincible, 0 };
DebugmenuMenuItem dm2b = { "Invisible\n", 1, &dm2a, 0x00020003, &dm2a, 5, toggleinvisible, 0 };
DebugmenuMenuItem dm2c = { "Collisions\n", 1, &dm2b, 0x00020003, &dm2b, 5, togglecollisions, 0 };
DebugmenuMenuItem dm2d = { (char *)sdata_q, 1, &dm2c, 0x00020003, &dm2c, 5, notdone, 0 };
DebugmenuMenuItem dm2e = { (char *)sdata_q, 1, &dm2d, 0x00020003, &dm2d, 5, notdone, 0 };
DebugmenuMenuItem dm2f = { (char *)sdata_exit, 1, &dm2e, 0x00020003, &dm2e, 0x81, 0, 0 };
DebugmenuMenuItem dm2a2 = { (char *)getinvincible, 0x000a0003, &dm2a, 1, &dm2a, 2, &dm2a, 0 };
DebugmenuMenuItem dm2b2 = { (char *)getinvisible, 1, &dm2a2, 0x00020003, &dm2a2, 2, &dm2b, 0 };
DebugmenuMenuItem dm2c2 = { (char *)getcollisions, 1, &dm2b2, 0x00020003, &dm2b2, 2, &dm2c, 0 };

int displayspeed = 0;
int displayperfstats = 0;
int displayrooms = 0;

/**
 * Debug menu action that toggles the speed readout.
 *
 * @behavior Flips the displayspeed flag between 0 and 1.
 */
void toggledisplayspeed(void) {
	displayspeed = 1 - displayspeed;
}

/**
 * Debug menu action that toggles the performance readout.
 *
 * @behavior Flips the displayperfstats flag between 0 and 1.
 */
void toggledisplayperfstats(void) {
	displayperfstats = 1 - displayperfstats;
}

/**
 * Debug menu action that toggles the drawn room readout.
 *
 * @behavior Flips the displayrooms flag between 0 and 1.
 */
void toggledisplayrooms(void) {
	displayrooms = 1 - displayrooms;
}

/**
 * Gets the debug menu value text for the speed readout.
 *
 * @behavior Reads the displayspeed flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getdisplayspeed(void) {
	return displayspeed ? ontext : offtext;
}

/**
 * Gets the debug menu value text for the performance readout.
 *
 * @behavior Reads the displayperfstats flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getdisplayperfstats(void) {
	return displayperfstats ? ontext : offtext;
}

/**
 * Gets the debug menu value text for the drawn room readout.
 *
 * @behavior Reads the displayrooms flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getdisplayrooms(void) {
	return displayrooms ? ontext : offtext;
}

DebugmenuMenu debugmenu3 = { "Statistics Menu\n", 10, 0, 0 };
DebugmenuMenuItem dm3a = { "Display Speed\n", 0x005a0000, 0, 0x005a0000, 0, 5, toggledisplayspeed, 0 };
DebugmenuMenuItem dm3b = { "Display Perf Stats\n", 1, &dm3a, 0x00020003, &dm3a, 5, toggledisplayperfstats, 0 };
DebugmenuMenuItem dm3c = { "Display Rooms Drawn\n", 1, &dm3b, 0x00020003, &dm3b, 5, toggledisplayrooms, 0 };
DebugmenuMenuItem dm3d = { "Memory Use\n", 1, &dm3c, 0x00020003, &dm3c, 5, memPrintFree, 0 };
DebugmenuMenuItem dm3e = { "dbuff Memory Use\n", 1, &dm3d, 0x00020003, &dm3d, 5, memdbPrintFree, 0 };
DebugmenuMenuItem dm3f = { "Stack Use\n", 1, &dm3e, 0x00020003, &dm3e, 5, notdone, 0 };
DebugmenuMenuItem dm3g = { "GS Memory Use\n", 1, &dm3f, 0x00020003, &dm3f, 5, emPrintStats, 0 };
DebugmenuMenuItem dm3a2 = { (char *)getdisplayspeed, 0x005a0003, &dm3a, 1, &dm3a, 2, &dm3a, 0 };
DebugmenuMenuItem dm3b2 = { (char *)getdisplayperfstats, 1, &dm3a2, 1, &dm3b, 2, &dm3b, 0 };
DebugmenuMenuItem dm3c2 = { (char *)getdisplayrooms, 1, &dm3b2, 1, &dm3c, 2, &dm3c, 0 };

/**
 * Debug menu action that toggles portal viewing.
 *
 * @behavior Flips the viewportals flag between 0 and 1.
 */
void toggleviewportals(void) {
	viewportals = 1 - viewportals;
}

/**
 * Gets the debug menu value text for portal viewing.
 *
 * @behavior Reads the viewportals flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getviewportals(void) {
	return viewportals ? ontext : offtext;
}

/**
 * Debug menu action that toggles portal rectangle viewing.
 *
 * @behavior Flips the viewportalrects flag between 0 and 1.
 */
void toggleviewportalrects(void) {
	viewportalrects = 1 - viewportalrects;
}

/**
 * Gets the debug menu value text for portal rectangle viewing.
 *
 * @behavior Reads the viewportalrects flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getviewportalrects(void) {
	return viewportalrects ? ontext : offtext;
}

/**
 * Debug menu action that toggles floor viewing.
 *
 * @behavior Flips the viewfloors flag between 0 and 1.
 */
void toggleviewfloors(void) {
	viewfloors = 1 - viewfloors;
}

/**
 * Gets the debug menu value text for floor viewing.
 *
 * @behavior Reads the viewfloors flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getviewfloors(void) {
	return viewfloors ? ontext : offtext;
}

/**
 * Debug menu action that toggles wall viewing.
 *
 * @behavior Flips the viewwalls flag between 0 and 1.
 */
void toggleviewwalls(void) {
	viewwalls = 1 - viewwalls;
}

/**
 * Gets the debug menu value text for wall viewing.
 *
 * @behavior Reads the viewwalls flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getviewwalls(void) {
	return viewwalls ? ontext : offtext;
}

/**
 * Debug menu action that toggles volume viewing.
 *
 * @behavior Flips the viewvolumes flag between 0 and 1.
 */
void toggleviewvolumes(void) {
	viewvolumes = 1 - viewvolumes;
}

/**
 * Gets the debug menu value text for volume viewing.
 *
 * @behavior Reads the viewvolumes flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getviewvolumes(void) {
	return viewvolumes ? ontext : offtext;
}

/**
 * Debug menu action that toggles gun viewing.
 *
 * @behavior Flips the viewguns flag between 0 and 1.
 */
void toggleviewguns(void) {
	viewguns = 1 - viewguns;
}

/**
 * Gets the debug menu value text for gun viewing.
 *
 * @behavior Reads the viewguns flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getviewguns(void) {
	return viewguns ? ontext : offtext;
}

/**
 * Debug menu action that toggles background viewing.
 *
 * @behavior Flips the viewbg flag between 0 and 1.
 */
void toggleviewbg(void) {
	viewbg = 1 - viewbg;
}

/**
 * Gets the debug menu value text for background viewing.
 *
 * @behavior Reads the viewbg flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getviewbg(void) {
	return viewbg ? ontext : offtext;
}

DebugmenuMenu debugmenu4 = { "View Items Menu\n", 14, 0, 0 };
DebugmenuMenuItem dm4a = { "View Portals\n", 0x005a0000, 0, 0x003c0000, 0, 5, toggleviewportals, 0 };
DebugmenuMenuItem dm4b = { "View Portal Rects\n", 1, &dm4a, 0x00010003, &dm4a, 5, toggleviewportalrects, 0 };
DebugmenuMenuItem dm4c = { "View Floors\n", 1, &dm4b, 0x00010003, &dm4b, 5, toggleviewfloors, 0 };
DebugmenuMenuItem dm4d = { "View Walls\n", 1, &dm4c, 0x00010003, &dm4c, 5, toggleviewwalls, 0 };
DebugmenuMenuItem dm4e = { "View Volumes\n", 1, &dm4d, 0x00010003, &dm4d, 5, toggleviewvolumes, 0 };
DebugmenuMenuItem dm4f = { "View Guns\n", 1, &dm4e, 0x00010003, &dm4e, 5, toggleviewguns, 0 };
DebugmenuMenuItem dm4g = { "View Background\n", 1, &dm4f, 0x00010003, &dm4f, 5, toggleviewbg, 0 };
DebugmenuMenuItem dm4a2 = { (char *)getviewportals, 0x00460003, &dm4a, 1, &dm4a, 2, &dm4a, 0 };
DebugmenuMenuItem dm4b2 = { (char *)getviewportalrects, 1, &dm4a2, 0x00020003, &dm4a2, 2, &dm4b, 0 };
DebugmenuMenuItem dm4c2 = { (char *)getviewfloors, 1, &dm4b2, 0x00020003, &dm4b2, 2, &dm4c, 0 };
DebugmenuMenuItem dm4d2 = { (char *)getviewwalls, 1, &dm4c2, 0x00020003, &dm4c2, 2, &dm4d, 0 };
DebugmenuMenuItem dm4e2 = { (char *)getviewvolumes, 1, &dm4d2, 0x00020003, &dm4d2, 2, &dm4e, 0 };
DebugmenuMenuItem dm4f2 = { (char *)getviewguns, 1, &dm4e2, 0x00020003, &dm4e2, 2, &dm4f, 0 };
DebugmenuMenuItem dm4g2 = { (char *)getviewbg, 1, &dm4f2, 0x00020003, &dm4f2, 2, &dm4g, 0 };

/**
 * Debug menu action that toggles the pad and link editor.
 *
 * @behavior Turns propedit off and flips padlinkedit.
 */
void togglepadlinkedit(void) {
	propedit = 0;
	padlinkedit = 1 - padlinkedit;
}

/**
 * Gets the debug menu value text for the pad and link editor.
 *
 * @behavior Reads the padlinkedit flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getpadlinkedit(void) {
	return padlinkedit ? ontext : offtext;
}

/**
 * Debug menu action that toggles the prop editor.
 *
 * @behavior Turns padlinkedit off and flips propedit.
 */
void togglepropedit(void) {
	padlinkedit = 0;
	propedit = 1 - propedit;
}

/**
 * Gets the debug menu value text for the prop editor.
 *
 * @behavior Reads the propedit flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getpropedit(void) {
	return propedit ? ontext : offtext;
}

DebugmenuMenu debugmenu5 = { "Editors Menu\n", 4, 0, 0 };
DebugmenuMenuItem dm5a = { "Pad/Link Edit\n", 0x005a0000, 0, 0x003c0000, 0, 5, togglepadlinkedit, 0 };
DebugmenuMenuItem dm5b = { "Prop Edit\n", 1, &dm5a, 0x00010003, &dm5a, 5, togglepropedit, 0 };
DebugmenuMenuItem dm5a2 = { (char *)getpadlinkedit, 0x00960001, &dm5a, 1, &dm5a, 2, &dm5a, 0 };
DebugmenuMenuItem dm5b2 = { (char *)getpropedit, 0x00960001, &dm5b, 1, &dm5b, 2, &dm5b, 0 };

/**
 * Gets the debug menu value text for the Turtle CPU option.
 *
 * @behavior Reads the turtlecpu flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getturtlecpu(void) {
	return turtlecpu ? ontext : offtext;
}

/**
 * Gets the debug menu value text for the Turtle GS option.
 *
 * @behavior Reads the turtlegs flag. No side effects.
 * @return ontext when it is set, else offtext.
 */
char *getturtlegs(void) {
	return turtlegs ? ontext : offtext;
}

/**
 * Debug menu action that toggles the Turtle CPU option.
 *
 * @behavior Flips the turtlecpu flag between 0 and 1.
 */
void toggleturtlecpu(void) {
	turtlecpu = 1 - turtlecpu;
}

/**
 * Debug menu action that toggles the Turtle GS option.
 *
 * @behavior Flips the turtlegs flag between 0 and 1.
 */
void toggleturtlegs(void) {
	turtlegs = 1 - turtlegs;
}

DebugmenuMenu debugmenu6 = { "Misc Menu\n", 4, 0, 0 };
DebugmenuMenuItem dm6a = { "Turtle CPU\n", 0x005a0000, 0, 0x003c0000, 0, 5, toggleturtlecpu, 0 };
DebugmenuMenuItem dm6b = { "Turtle GS\n", 1, &dm6a, 0x00010003, &dm6a, 5, toggleturtlegs, 0 };
DebugmenuMenuItem dm6a2 = { (char *)getturtlecpu, 0x00960001, &dm6a, 1, &dm6a, 2, &dm6a, 0 };
DebugmenuMenuItem dm6b2 = { (char *)getturtlegs, 0x00960001, &dm6b, 1, &dm6b, 2, &dm6b, 0 };

int debugmenujoymode = 0;
int lastgfxstarttime = 0;
int lastgfxendtime = 0;

/**
 * Sets who the controller serves while debugging.
 *
 * @behavior Stores debugmenujoymode.
 * @param mode 0 for the game, 1 for the debug menu, 2 for free move view.
 */
void debugmenuSetJoyMode(int mode) {
	debugmenujoymode = mode;
}

/**
 * Gets who the controller serves while debugging.
 *
 * @behavior Reads debugmenujoymode. No side effects.
 * @return The joy mode set last.
 */
int debugmenuGetJoyMode(void) {
	return debugmenujoymode;
}

/**
 * Holds the place of drawing the speed readout.
 *
 * @behavior Does nothing.
 */
void displayspeedGfx(void) {
}

/**
 * Holds the place of drawing the performance readout.
 *
 * @behavior Does nothing.
 */
void displayperfstatsGfx(void) {
}

/**
 * Holds the place of drawing the position readout.
 *
 * @behavior Does nothing.
 */
void displayposGfx(void) {
}

/**
 * Opens the debug menu.
 *
 * @behavior Sets the joy mode to 1 and calls menuStart on the root debug menu.
 */
void debugmenuStart(void) {
	debugmenujoymode = 1;
	menuStart(&debugmenu);
}

/**
 * Runs the ticker of the message box.
 *
 * @behavior Calls in_message_ticker when a message is shown and it has one.
 */
void debugmenuTick(void) {
	if (in_message && in_message_ticker) {
		in_message_ticker();
	}
}

/**
 * Draws the debug overlays.
 *
 * @behavior Calls the draw of each enabled readout and draws the message box when one is shown.
 */
void debugmenuGfx(void) {
	if (displayspeed) displayspeedGfx();
	if (displayperfstats) displayperfstatsGfx();
	if (displaypos) displayposGfx();
	if (in_message) menuTextBoxGfx();
}

/**
 * Hands the controller back when the debug menu closes.
 *
 * @behavior Sets joy mode 2 in camera mode 3, else 0.
 */
void debugmenuEnd(void) {
	switch (camGetMode()) {
	case 3:
		debugmenuSetJoyMode(2);
		break;
	case 0:
	case 2:
	default:
		debugmenuSetJoyMode(0);
		break;
	}
}

__asm__(
	".pushsection .rodata,\"a\",@progbits\n"
	"\t.quad 0\n"
	"\t.popsection\n"
);
