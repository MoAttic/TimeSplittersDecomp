#include "../../include/debugmenu.h" /* TimeSplitters (USA) v2.00, menu/debugmenu.c. */
#include "../../include/debugmenu_globals.h"
#include "../../include/sound.h"
#include "../../include/game.h"
#include "../../include/cam.h"
#include "../../include/em.h"
#include "../../include/debugmenu_layout.h"
#include "../../include/game_layout.h"
#include "../../include/lv.h"
#include "../../include/mem.h"
#include "../../include/memdb.h"
void menuTextBoxGfx(void);
void menuStart(DebugmenuMenu *m);











char *ontext = "On\n";
char *offtext = "Off\n";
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
			currentplayer->target = currentplayer->prop;
			camSetMode(9);
			return;
		}
	}
	currentplayer->target = currentplayer->prop;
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
	if (!currentplayer->target) return offtext;
	switch (mode) {
	case 4: case 5:
		__builtin_memcpy(text, viewPropText, 9);
		break;
	case 9:
		__builtin_memcpy(text, "Matrix", 7);
		break;
	default:
		__builtin_memcpy(text, "???", 4);
		break;
	}
	return text;
}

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
	GameGameParms arg;
	arg.levelnum = (lvgamenum == 1) ? 101 : 102;
	gameDeferedReset(&arg);
}

DebugmenuMenu debugmenu = { .title = "Debug Menu\n", .numitems = 16 };
DebugmenuMenuItem dm1a = { .text = "Move View\n", .x = 50, .y = 30, .flags = 5, .func = startmoveview };
DebugmenuMenuItem dm1b = { .text = "Game View\n", .xalign = 1, .xref = &dm1a, .yalign = 3, .y = 1, .yref = &dm1a, .flags = 5, .func = startgameview };
DebugmenuMenuItem dm1c = { .text = "3rd Person View\n", .xalign = 1, .xref = &dm1b, .yalign = 3, .y = 1, .yref = &dm1b, .flags = 5, .func = startthirdpersonview };
DebugmenuMenuItem dm1d = { .text = "Prop View\n", .xalign = 1, .xref = &dm1c, .yalign = 3, .y = 1, .yref = &dm1c, .flags = 5, .func = cyclepropview };
DebugmenuMenuItem dm1e = { .text = "Editors\n", .xalign = 1, .xref = &dm1d, .yalign = 3, .y = 1, .yref = &dm1d, .flags = 0x41, .func = &debugmenu5 };
DebugmenuMenuItem dm1f = { .text = "Display Pos\n", .xalign = 1, .xref = &dm1e, .yalign = 3, .y = 1, .yref = &dm1e, .flags = 5, .func = toggledisplaypos };
DebugmenuMenuItem dm1g = { .text = "View Items\n", .xalign = 1, .xref = &dm1f, .yalign = 3, .y = 1, .yref = &dm1f, .flags = 0x41, .func = &debugmenu4 };
DebugmenuMenuItem dm1h = { .text = "Statistics\n", .xalign = 1, .xref = &dm1g, .yalign = 3, .y = 1, .yref = &dm1g, .flags = 0x41, .func = &debugmenu3 };
DebugmenuMenuItem dm1i = { .text = "Cheats\n", .xalign = 1, .xref = &dm1h, .yalign = 3, .y = 1, .yref = &dm1h, .flags = 0x41, .func = &debugmenu2 };
DebugmenuMenuItem dm1j = { .text = "Tests\n", .xalign = 1, .xref = &dm1i, .yalign = 3, .y = 1, .yref = &dm1i, .flags = 0x41, .func = &debugmenu6 };
DebugmenuMenuItem dm1k = { .text = "Exit Level\n", .xalign = 1, .xref = &dm1j, .yalign = 3, .y = 1, .yref = &dm1j, .flags = 5, .func = exitlevel };
DebugmenuMenuItem dm1a2 = { .text = (char *)getmoveview, .xalign = 3, .x = 70, .xref = &dm1a, .yalign = 1, .yref = &dm1a, .flags = 2, .func = &dm1a };
DebugmenuMenuItem dm1b2 = { .text = (char *)getgameview, .xalign = 1, .xref = &dm1a2, .yalign = 3, .y = 2, .yref = &dm1a2, .flags = 2, .func = &dm1b };
DebugmenuMenuItem dm1c2 = { .text = (char *)getthirdpersonview, .xalign = 1, .xref = &dm1b2, .yalign = 3, .y = 2, .yref = &dm1b2, .flags = 2, .func = &dm1c };
DebugmenuMenuItem dm1d2 = { .text = (char *)getpropview, .xalign = 1, .xref = &dm1c2, .yalign = 3, .y = 2, .yref = &dm1c2, .flags = 2, .func = &dm1d };
DebugmenuMenuItem dm1f2 = { .text = (char *)getdisplaypos, .xalign = 1, .xref = &dm1d2, .yalign = 3, .y = 16, .yref = &dm1d2, .flags = 2, .func = &dm1f };

int invincible = 0;
int invisible = 0;
int collisions = 1;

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

DebugmenuMenu debugmenu2 = { .title = "Cheat Menu\n", .numitems = 9 };
DebugmenuMenuItem dm2a = { .text = "Invincible\n", .x = 60, .y = 90, .flags = 5, .func = toggleinvincible };
DebugmenuMenuItem dm2b = { .text = "Invisible\n", .xalign = 1, .xref = &dm2a, .yalign = 3, .y = 2, .yref = &dm2a, .flags = 5, .func = toggleinvisible };
DebugmenuMenuItem dm2c = { .text = "Collisions\n", .xalign = 1, .xref = &dm2b, .yalign = 3, .y = 2, .yref = &dm2b, .flags = 5, .func = togglecollisions };
DebugmenuMenuItem dm2d = { .text = "?\n", .xalign = 1, .xref = &dm2c, .yalign = 3, .y = 2, .yref = &dm2c, .flags = 5, .func = notdone };
DebugmenuMenuItem dm2e = { .text = "?\n", .xalign = 1, .xref = &dm2d, .yalign = 3, .y = 2, .yref = &dm2d, .flags = 5, .func = notdone };
DebugmenuMenuItem dm2f = { .text = "Exit\n", .xalign = 1, .xref = &dm2e, .yalign = 3, .y = 2, .yref = &dm2e, .flags = 0x81 };
DebugmenuMenuItem dm2a2 = { .text = (char *)getinvincible, .xalign = 3, .x = 10, .xref = &dm2a, .yalign = 1, .yref = &dm2a, .flags = 2, .func = &dm2a };
DebugmenuMenuItem dm2b2 = { .text = (char *)getinvisible, .xalign = 1, .xref = &dm2a2, .yalign = 3, .y = 2, .yref = &dm2a2, .flags = 2, .func = &dm2b };
DebugmenuMenuItem dm2c2 = { .text = (char *)getcollisions, .xalign = 1, .xref = &dm2b2, .yalign = 3, .y = 2, .yref = &dm2b2, .flags = 2, .func = &dm2c };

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

DebugmenuMenu debugmenu3 = { .title = "Statistics Menu\n", .numitems = 10 };
DebugmenuMenuItem dm3a = { .text = "Display Speed\n", .x = 90, .y = 90, .flags = 5, .func = toggledisplayspeed };
DebugmenuMenuItem dm3b = { .text = "Display Perf Stats\n", .xalign = 1, .xref = &dm3a, .yalign = 3, .y = 2, .yref = &dm3a, .flags = 5, .func = toggledisplayperfstats };
DebugmenuMenuItem dm3c = { .text = "Display Rooms Drawn\n", .xalign = 1, .xref = &dm3b, .yalign = 3, .y = 2, .yref = &dm3b, .flags = 5, .func = toggledisplayrooms };
DebugmenuMenuItem dm3d = { .text = "Memory Use\n", .xalign = 1, .xref = &dm3c, .yalign = 3, .y = 2, .yref = &dm3c, .flags = 5, .func = memPrintFree };
DebugmenuMenuItem dm3e = { .text = "dbuff Memory Use\n", .xalign = 1, .xref = &dm3d, .yalign = 3, .y = 2, .yref = &dm3d, .flags = 5, .func = memdbPrintFree };
DebugmenuMenuItem dm3f = { .text = "Stack Use\n", .xalign = 1, .xref = &dm3e, .yalign = 3, .y = 2, .yref = &dm3e, .flags = 5, .func = notdone };
DebugmenuMenuItem dm3g = { .text = "GS Memory Use\n", .xalign = 1, .xref = &dm3f, .yalign = 3, .y = 2, .yref = &dm3f, .flags = 5, .func = emPrintStats };
DebugmenuMenuItem dm3a2 = { .text = (char *)getdisplayspeed, .xalign = 3, .x = 90, .xref = &dm3a, .yalign = 1, .yref = &dm3a, .flags = 2, .func = &dm3a };
DebugmenuMenuItem dm3b2 = { .text = (char *)getdisplayperfstats, .xalign = 1, .xref = &dm3a2, .yalign = 1, .yref = &dm3b, .flags = 2, .func = &dm3b };
DebugmenuMenuItem dm3c2 = { .text = (char *)getdisplayrooms, .xalign = 1, .xref = &dm3b2, .yalign = 1, .yref = &dm3c, .flags = 2, .func = &dm3c };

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

DebugmenuMenu debugmenu4 = { .title = "View Items Menu\n", .numitems = 14 };
DebugmenuMenuItem dm4a = { .text = "View Portals\n", .x = 90, .y = 60, .flags = 5, .func = toggleviewportals };
DebugmenuMenuItem dm4b = { .text = "View Portal Rects\n", .xalign = 1, .xref = &dm4a, .yalign = 3, .y = 1, .yref = &dm4a, .flags = 5, .func = toggleviewportalrects };
DebugmenuMenuItem dm4c = { .text = "View Floors\n", .xalign = 1, .xref = &dm4b, .yalign = 3, .y = 1, .yref = &dm4b, .flags = 5, .func = toggleviewfloors };
DebugmenuMenuItem dm4d = { .text = "View Walls\n", .xalign = 1, .xref = &dm4c, .yalign = 3, .y = 1, .yref = &dm4c, .flags = 5, .func = toggleviewwalls };
DebugmenuMenuItem dm4e = { .text = "View Volumes\n", .xalign = 1, .xref = &dm4d, .yalign = 3, .y = 1, .yref = &dm4d, .flags = 5, .func = toggleviewvolumes };
DebugmenuMenuItem dm4f = { .text = "View Guns\n", .xalign = 1, .xref = &dm4e, .yalign = 3, .y = 1, .yref = &dm4e, .flags = 5, .func = toggleviewguns };
DebugmenuMenuItem dm4g = { .text = "View Background\n", .xalign = 1, .xref = &dm4f, .yalign = 3, .y = 1, .yref = &dm4f, .flags = 5, .func = toggleviewbg };
DebugmenuMenuItem dm4a2 = { .text = (char *)getviewportals, .xalign = 3, .x = 70, .xref = &dm4a, .yalign = 1, .yref = &dm4a, .flags = 2, .func = &dm4a };
DebugmenuMenuItem dm4b2 = { .text = (char *)getviewportalrects, .xalign = 1, .xref = &dm4a2, .yalign = 3, .y = 2, .yref = &dm4a2, .flags = 2, .func = &dm4b };
DebugmenuMenuItem dm4c2 = { .text = (char *)getviewfloors, .xalign = 1, .xref = &dm4b2, .yalign = 3, .y = 2, .yref = &dm4b2, .flags = 2, .func = &dm4c };
DebugmenuMenuItem dm4d2 = { .text = (char *)getviewwalls, .xalign = 1, .xref = &dm4c2, .yalign = 3, .y = 2, .yref = &dm4c2, .flags = 2, .func = &dm4d };
DebugmenuMenuItem dm4e2 = { .text = (char *)getviewvolumes, .xalign = 1, .xref = &dm4d2, .yalign = 3, .y = 2, .yref = &dm4d2, .flags = 2, .func = &dm4e };
DebugmenuMenuItem dm4f2 = { .text = (char *)getviewguns, .xalign = 1, .xref = &dm4e2, .yalign = 3, .y = 2, .yref = &dm4e2, .flags = 2, .func = &dm4f };
DebugmenuMenuItem dm4g2 = { .text = (char *)getviewbg, .xalign = 1, .xref = &dm4f2, .yalign = 3, .y = 2, .yref = &dm4f2, .flags = 2, .func = &dm4g };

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

DebugmenuMenu debugmenu5 = { .title = "Editors Menu\n", .numitems = 4 };
DebugmenuMenuItem dm5a = { .text = "Pad/Link Edit\n", .x = 90, .y = 60, .flags = 5, .func = togglepadlinkedit };
DebugmenuMenuItem dm5b = { .text = "Prop Edit\n", .xalign = 1, .xref = &dm5a, .yalign = 3, .y = 1, .yref = &dm5a, .flags = 5, .func = togglepropedit };
DebugmenuMenuItem dm5a2 = { .text = (char *)getpadlinkedit, .xalign = 1, .x = 150, .xref = &dm5a, .yalign = 1, .yref = &dm5a, .flags = 2, .func = &dm5a };
DebugmenuMenuItem dm5b2 = { .text = (char *)getpropedit, .xalign = 1, .x = 150, .xref = &dm5b, .yalign = 1, .yref = &dm5b, .flags = 2, .func = &dm5b };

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

DebugmenuMenu debugmenu6 = { .title = "Misc Menu\n", .numitems = 4 };
DebugmenuMenuItem dm6a = { .text = "Turtle CPU\n", .x = 90, .y = 60, .flags = 5, .func = toggleturtlecpu };
DebugmenuMenuItem dm6b = { .text = "Turtle GS\n", .xalign = 1, .xref = &dm6a, .yalign = 3, .y = 1, .yref = &dm6a, .flags = 5, .func = toggleturtlegs };
DebugmenuMenuItem dm6a2 = { .text = (char *)getturtlecpu, .xalign = 1, .x = 150, .xref = &dm6a, .yalign = 1, .yref = &dm6a, .flags = 2, .func = &dm6a };
DebugmenuMenuItem dm6b2 = { .text = (char *)getturtlegs, .xalign = 1, .x = 150, .xref = &dm6b, .yalign = 1, .yref = &dm6b, .flags = 2, .func = &dm6b };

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
