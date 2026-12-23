/* TimeSplitters (USA) v2.00, menu/debugmenu.c. */
typedef struct MenuItem {
	char *text;
	int unk04;
	void *unk08;
	int unk0c;
	void *unk10;
	int flags;
	void *func;
	void *arg;
} MenuItem;

typedef struct Menu {
	char *title;
	int numitems;
	void *unk08;
	void *unk0c;
} Menu;

typedef struct {
	int pad[16];
	int mode;
	int pad2[11];
} DeferedResetArg;

typedef struct {
	int pad[96];
	int unk180;
	int pad2[129];
	int viewprop;
} Player;

extern void camSetMode(int mode);
extern int camGetMode(void);
extern void debugmenuSetJoyMode(int mode);
extern void cyclepropview(void);
extern char *getpropview(void);
extern void soundStart(int sound, int unk);
extern void gameDeferedReset(DeferedResetArg *arg);
extern void menuStart(Menu *m);
extern void menuTextBoxGfx(void);
extern void memPrintFree(void);
extern void memdbPrintFree(void);
extern void emPrintStats(void);

extern int in_message;
extern void (*in_message_ticker)(void);
extern Player *currentplayer;
extern int lvgamenum;
extern int debugmode;

extern const char sdata_off[];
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

extern const char sdata_cheats[];
extern const char sdata_tests[];
__asm__(
	".pushsection .sdata,\"aw\",@progbits\n"
	"\t.word 0x00000000\n"
	"\t.popsection\n"
);

extern Menu debugmenu;
extern MenuItem dm1a, dm1b, dm1c, dm1d, dm1e, dm1f, dm1g, dm1h, dm1i, dm1j, dm1k;
extern MenuItem dm1a2, dm1b2, dm1c2, dm1d2, dm1f2;
extern Menu debugmenu2;
extern MenuItem dm2a, dm2b, dm2c, dm2d, dm2e, dm2f;
extern MenuItem dm2a2, dm2b2, dm2c2;
extern Menu debugmenu3;
extern MenuItem dm3a, dm3b, dm3c, dm3d, dm3e, dm3f, dm3g;
extern MenuItem dm3a2, dm3b2, dm3c2;
extern Menu debugmenu4;
extern MenuItem dm4a, dm4b, dm4c, dm4d, dm4e, dm4f, dm4g;
extern MenuItem dm4a2, dm4b2, dm4c2, dm4d2, dm4e2, dm4f2, dm4g2;
extern Menu debugmenu5;
extern MenuItem dm5a, dm5b;
extern MenuItem dm5a2, dm5b2;
extern Menu debugmenu6;
extern MenuItem dm6a, dm6b;
extern MenuItem dm6a2, dm6b2;

/**
 * Debug menu action that switches the camera to free move view.
 */
void startmoveview(void) {
	camSetMode(3);
}

/**
 * Debug menu label for the free move view item.
 *
 * @return On text when the camera is in move view, else off text.
 */
char *getmoveview(void) {
	return camGetMode() == 3 ? ontext : offtext;
}

/**
 * Debug menu action that switches the camera back to the normal game view.
 */
void startgameview(void) {
	camSetMode(0);
}

/**
 * Debug menu label for the game view item.
 *
 * @return On text when the camera is in game view, else off text.
 */
char *getgameview(void) {
	return camGetMode() == 0 ? ontext : offtext;
}

/**
 * Debug menu action that switches the camera to third person view.
 */
void startthirdpersonview(void) {
	camSetMode(1);
}

/**
 * Debug menu label for the third person view item.
 *
 * @return On text when the camera is in third person mode, else off text.
 * @note The action selects camera mode 1 while this label tests mode 2, so the label can stay off
 *   after the action.
 */
char *getthirdpersonview(void) {
	return camGetMode() == 2 ? ontext : offtext;
}

/**
 * Debug menu action that steps the camera through viewing the selected prop, then its matrix, then
 * the normal view.
 */
void cyclepropview(void) {
	int mode = camGetMode();
	if (mode >= 4) {
		if (mode < 6) {
			currentplayer->viewprop = currentplayer->unk180;
			camSetMode(9);
			return;
		}
	}
	currentplayer->viewprop = currentplayer->unk180;
	camSetMode(4);
}

extern const char viewPropText[9] __attribute__((aligned(8)));
extern const char matrixText[] __attribute__((aligned(8)));
extern const char unknownText[] __attribute__((aligned(8)));

/**
 * Debug menu label for the prop view item.
 *
 * @return Text naming the current prop view mode, or off text when no prop is viewed.
 */
char *getpropview(void) {
	static char text[32] __attribute__((aligned(16)));
	int mode = camGetMode();
	if (!currentplayer->viewprop) return offtext;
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
 * Debug menu action that toggles the on screen position readout.
 */
void toggledisplaypos(void) {
	displaypos = 1 - displaypos;
}

/**
 * Debug menu label for the position readout.
 *
 * @return On text or off text.
 */
char *getdisplaypos(void) {
	return displaypos ? ontext : offtext;
}

/**
 * Debug menu action that leaves the level through a deferred reset.
 *
 * @note Targets mode 101 in game 1 and mode 102 otherwise.
 */
void exitlevel(void) {
	DeferedResetArg arg;
	arg.mode = (lvgamenum == 1) ? 101 : 102;
	gameDeferedReset(&arg);
}

Menu debugmenu = { "Debug Menu\n", 16, 0, 0 };
MenuItem dm1a = { "Move View\n", 0x00320000, 0, 0x001e0000, 0, 5, startmoveview, 0 };
MenuItem dm1b = { "Game View\n", 1, &dm1a, 0x00010003, &dm1a, 5, startgameview, 0 };
MenuItem dm1c = { "3rd Person View\n", 1, &dm1b, 0x00010003, &dm1b, 5, startthirdpersonview, 0 };
MenuItem dm1d = { "Prop View\n", 1, &dm1c, 0x00010003, &dm1c, 5, cyclepropview, 0 };
MenuItem dm1e = { "Editors\n", 1, &dm1d, 0x00010003, &dm1d, 0x41, &debugmenu5, 0 };
MenuItem dm1f = { "Display Pos\n", 1, &dm1e, 0x00010003, &dm1e, 5, toggledisplaypos, 0 };
MenuItem dm1g = { "View Items\n", 1, &dm1f, 0x00010003, &dm1f, 0x41, &debugmenu4, 0 };
MenuItem dm1h = { "Statistics\n", 1, &dm1g, 0x00010003, &dm1g, 0x41, &debugmenu3, 0 };
MenuItem dm1i = { (char *)sdata_cheats, 1, &dm1h, 0x00010003, &dm1h, 0x41, &debugmenu2, 0 };
MenuItem dm1j = { (char *)sdata_tests, 1, &dm1i, 0x00010003, &dm1i, 0x41, &debugmenu6, 0 };
MenuItem dm1k = { "Exit Level\n", 1, &dm1j, 0x00010003, &dm1j, 5, exitlevel, 0 };
MenuItem dm1a2 = { (char *)getmoveview, 0x00460003, &dm1a, 1, &dm1a, 2, &dm1a, 0 };
MenuItem dm1b2 = { (char *)getgameview, 1, &dm1a2, 0x00020003, &dm1a2, 2, &dm1b, 0 };
MenuItem dm1c2 = { (char *)getthirdpersonview, 1, &dm1b2, 0x00020003, &dm1b2, 2, &dm1c, 0 };
MenuItem dm1d2 = { (char *)getpropview, 1, &dm1c2, 0x00020003, &dm1c2, 2, &dm1d, 0 };
MenuItem dm1f2 = { (char *)getdisplaypos, 1, &dm1d2, 0x00100003, &dm1d2, 2, &dm1f, 0 };

int invincible = 0;
int invisible = 0;
int collisions = 1;

extern const char sdata_q[];
extern const char sdata_exit[];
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
 * Debug menu action that toggles invincibility and plays a confirmation sound.
 */
void toggleinvincible(void) {
	invincible = 1 - invincible;
	soundStart(invincible ? 150 : 151, 0);
}

/**
 * Debug menu label for invincibility.
 *
 * @return On text or off text.
 */
char *getinvincible(void) {
	return invincible ? ontext : offtext;
}

/**
 * Debug menu action that toggles invisibility to enemies.
 */
void toggleinvisible(void) {
	invisible = 1 - invisible;
}

/**
 * Debug menu label for invisibility.
 *
 * @return On text or off text.
 */
char *getinvisible(void) {
	return invisible ? ontext : offtext;
}

/**
 * Debug menu action that toggles collision checks.
 */
void togglecollisions(void) {
	collisions = 1 - collisions;
}

/**
 * Debug menu label for collisions.
 *
 * @return On text or off text.
 */
char *getcollisions(void) {
	return collisions ? ontext : offtext;
}

/**
 * Placeholder action of debug menu items that were never written.
 */
void notdone(void) {
}

Menu debugmenu2 = { "Cheat Menu\n", 9, 0, 0 };
MenuItem dm2a = { "Invincible\n", 0x003c0000, 0, 0x005a0000, 0, 5, toggleinvincible, 0 };
MenuItem dm2b = { "Invisible\n", 1, &dm2a, 0x00020003, &dm2a, 5, toggleinvisible, 0 };
MenuItem dm2c = { "Collisions\n", 1, &dm2b, 0x00020003, &dm2b, 5, togglecollisions, 0 };
MenuItem dm2d = { (char *)sdata_q, 1, &dm2c, 0x00020003, &dm2c, 5, notdone, 0 };
MenuItem dm2e = { (char *)sdata_q, 1, &dm2d, 0x00020003, &dm2d, 5, notdone, 0 };
MenuItem dm2f = { (char *)sdata_exit, 1, &dm2e, 0x00020003, &dm2e, 0x81, 0, 0 };
MenuItem dm2a2 = { (char *)getinvincible, 0x000a0003, &dm2a, 1, &dm2a, 2, &dm2a, 0 };
MenuItem dm2b2 = { (char *)getinvisible, 1, &dm2a2, 0x00020003, &dm2a2, 2, &dm2b, 0 };
MenuItem dm2c2 = { (char *)getcollisions, 1, &dm2b2, 0x00020003, &dm2b2, 2, &dm2c, 0 };

int displayspeed = 0;
int displayperfstats = 0;
int displayrooms = 0;

/**
 * Debug menu action that toggles the speed readout.
 */
void toggledisplayspeed(void) {
	displayspeed = 1 - displayspeed;
}

/**
 * Debug menu action that toggles the performance statistics readout.
 */
void toggledisplayperfstats(void) {
	displayperfstats = 1 - displayperfstats;
}

/**
 * Debug menu action that toggles the room readout.
 */
void toggledisplayrooms(void) {
	displayrooms = 1 - displayrooms;
}

/**
 * Debug menu label for the speed readout.
 *
 * @return On text or off text.
 */
char *getdisplayspeed(void) {
	return displayspeed ? ontext : offtext;
}

/**
 * Debug menu label for the performance statistics readout.
 *
 * @return On text or off text.
 */
char *getdisplayperfstats(void) {
	return displayperfstats ? ontext : offtext;
}

/**
 * Debug menu label for the room readout.
 *
 * @return On text or off text.
 */
char *getdisplayrooms(void) {
	return displayrooms ? ontext : offtext;
}

Menu debugmenu3 = { "Statistics Menu\n", 10, 0, 0 };
MenuItem dm3a = { "Display Speed\n", 0x005a0000, 0, 0x005a0000, 0, 5, toggledisplayspeed, 0 };
MenuItem dm3b = { "Display Perf Stats\n", 1, &dm3a, 0x00020003, &dm3a, 5, toggledisplayperfstats, 0 };
MenuItem dm3c = { "Display Rooms Drawn\n", 1, &dm3b, 0x00020003, &dm3b, 5, toggledisplayrooms, 0 };
MenuItem dm3d = { "Memory Use\n", 1, &dm3c, 0x00020003, &dm3c, 5, memPrintFree, 0 };
MenuItem dm3e = { "dbuff Memory Use\n", 1, &dm3d, 0x00020003, &dm3d, 5, memdbPrintFree, 0 };
MenuItem dm3f = { "Stack Use\n", 1, &dm3e, 0x00020003, &dm3e, 5, notdone, 0 };
MenuItem dm3g = { "GS Memory Use\n", 1, &dm3f, 0x00020003, &dm3f, 5, emPrintStats, 0 };
MenuItem dm3a2 = { (char *)getdisplayspeed, 0x005a0003, &dm3a, 1, &dm3a, 2, &dm3a, 0 };
MenuItem dm3b2 = { (char *)getdisplayperfstats, 1, &dm3a2, 1, &dm3b, 2, &dm3b, 0 };
MenuItem dm3c2 = { (char *)getdisplayrooms, 1, &dm3b2, 1, &dm3c, 2, &dm3c, 0 };

/**
 * Debug menu action that toggles drawing of portals.
 */
void toggleviewportals(void) {
	viewportals = 1 - viewportals;
}

/**
 * Debug menu label for portal drawing.
 *
 * @return On text or off text.
 */
char *getviewportals(void) {
	return viewportals ? ontext : offtext;
}

/**
 * Debug menu action that toggles drawing of portal rectangles.
 */
void toggleviewportalrects(void) {
	viewportalrects = 1 - viewportalrects;
}

/**
 * Debug menu label for portal rectangle drawing.
 *
 * @return On text or off text.
 */
char *getviewportalrects(void) {
	return viewportalrects ? ontext : offtext;
}

/**
 * Debug menu action that toggles drawing of floors.
 */
void toggleviewfloors(void) {
	viewfloors = 1 - viewfloors;
}

/**
 * Debug menu label for floor drawing.
 *
 * @return On text or off text.
 */
char *getviewfloors(void) {
	return viewfloors ? ontext : offtext;
}

/**
 * Debug menu action that toggles drawing of walls.
 */
void toggleviewwalls(void) {
	viewwalls = 1 - viewwalls;
}

/**
 * Debug menu label for wall drawing.
 *
 * @return On text or off text.
 */
char *getviewwalls(void) {
	return viewwalls ? ontext : offtext;
}

/**
 * Debug menu action that toggles drawing of volumes.
 */
void toggleviewvolumes(void) {
	viewvolumes = 1 - viewvolumes;
}

/**
 * Debug menu label for volume drawing.
 *
 * @return On text or off text.
 */
char *getviewvolumes(void) {
	return viewvolumes ? ontext : offtext;
}

/**
 * Debug menu action that toggles drawing of the player gun.
 */
void toggleviewguns(void) {
	viewguns = 1 - viewguns;
}

/**
 * Debug menu label for gun drawing.
 *
 * @return On text or off text.
 */
char *getviewguns(void) {
	return viewguns ? ontext : offtext;
}

/**
 * Debug menu action that toggles drawing of the background.
 */
void toggleviewbg(void) {
	viewbg = 1 - viewbg;
}

/**
 * Debug menu label for background drawing.
 *
 * @return On text or off text.
 */
char *getviewbg(void) {
	return viewbg ? ontext : offtext;
}

Menu debugmenu4 = { "View Items Menu\n", 14, 0, 0 };
MenuItem dm4a = { "View Portals\n", 0x005a0000, 0, 0x003c0000, 0, 5, toggleviewportals, 0 };
MenuItem dm4b = { "View Portal Rects\n", 1, &dm4a, 0x00010003, &dm4a, 5, toggleviewportalrects, 0 };
MenuItem dm4c = { "View Floors\n", 1, &dm4b, 0x00010003, &dm4b, 5, toggleviewfloors, 0 };
MenuItem dm4d = { "View Walls\n", 1, &dm4c, 0x00010003, &dm4c, 5, toggleviewwalls, 0 };
MenuItem dm4e = { "View Volumes\n", 1, &dm4d, 0x00010003, &dm4d, 5, toggleviewvolumes, 0 };
MenuItem dm4f = { "View Guns\n", 1, &dm4e, 0x00010003, &dm4e, 5, toggleviewguns, 0 };
MenuItem dm4g = { "View Background\n", 1, &dm4f, 0x00010003, &dm4f, 5, toggleviewbg, 0 };
MenuItem dm4a2 = { (char *)getviewportals, 0x00460003, &dm4a, 1, &dm4a, 2, &dm4a, 0 };
MenuItem dm4b2 = { (char *)getviewportalrects, 1, &dm4a2, 0x00020003, &dm4a2, 2, &dm4b, 0 };
MenuItem dm4c2 = { (char *)getviewfloors, 1, &dm4b2, 0x00020003, &dm4b2, 2, &dm4c, 0 };
MenuItem dm4d2 = { (char *)getviewwalls, 1, &dm4c2, 0x00020003, &dm4c2, 2, &dm4d, 0 };
MenuItem dm4e2 = { (char *)getviewvolumes, 1, &dm4d2, 0x00020003, &dm4d2, 2, &dm4e, 0 };
MenuItem dm4f2 = { (char *)getviewguns, 1, &dm4e2, 0x00020003, &dm4e2, 2, &dm4f, 0 };
MenuItem dm4g2 = { (char *)getviewbg, 1, &dm4f2, 0x00020003, &dm4f2, 2, &dm4g, 0 };

/**
 * Debug menu action that toggles the pad and link editor and turns the prop editor off.
 */
void togglepadlinkedit(void) {
	propedit = 0;
	padlinkedit = 1 - padlinkedit;
}

/**
 * Debug menu label for the pad and link editor.
 *
 * @return On text or off text.
 */
char *getpadlinkedit(void) {
	return padlinkedit ? ontext : offtext;
}

/**
 * Debug menu action that toggles the prop editor and turns the pad and link editor off.
 */
void togglepropedit(void) {
	padlinkedit = 0;
	propedit = 1 - propedit;
}

/**
 * Debug menu label for the prop editor.
 *
 * @return On text or off text.
 */
char *getpropedit(void) {
	return propedit ? ontext : offtext;
}

Menu debugmenu5 = { "Editors Menu\n", 4, 0, 0 };
MenuItem dm5a = { "Pad/Link Edit\n", 0x005a0000, 0, 0x003c0000, 0, 5, togglepadlinkedit, 0 };
MenuItem dm5b = { "Prop Edit\n", 1, &dm5a, 0x00010003, &dm5a, 5, togglepropedit, 0 };
MenuItem dm5a2 = { (char *)getpadlinkedit, 0x00960001, &dm5a, 1, &dm5a, 2, &dm5a, 0 };
MenuItem dm5b2 = { (char *)getpropedit, 0x00960001, &dm5b, 1, &dm5b, 2, &dm5b, 0 };

/**
 * Debug menu label for the CPU profiling hook.
 *
 * @return On text or off text.
 */
char *getturtlecpu(void) {
	return turtlecpu ? ontext : offtext;
}

/**
 * Debug menu label for the GS profiling hook.
 *
 * @return On text or off text.
 */
char *getturtlegs(void) {
	return turtlegs ? ontext : offtext;
}

/**
 * Debug menu action that toggles the CPU profiling hook.
 */
void toggleturtlecpu(void) {
	turtlecpu = 1 - turtlecpu;
}

/**
 * Debug menu action that toggles the GS profiling hook.
 */
void toggleturtlegs(void) {
	turtlegs = 1 - turtlegs;
}

Menu debugmenu6 = { "Misc Menu\n", 4, 0, 0 };
MenuItem dm6a = { "Turtle CPU\n", 0x005a0000, 0, 0x003c0000, 0, 5, toggleturtlecpu, 0 };
MenuItem dm6b = { "Turtle GS\n", 1, &dm6a, 0x00010003, &dm6a, 5, toggleturtlegs, 0 };
MenuItem dm6a2 = { (char *)getturtlecpu, 0x00960001, &dm6a, 1, &dm6a, 2, &dm6a, 0 };
MenuItem dm6b2 = { (char *)getturtlegs, 0x00960001, &dm6b, 1, &dm6b, 2, &dm6b, 0 };

int debugmenujoymode = 0;
int lastgfxstarttime = 0;
int lastgfxendtime = 0;

/**
 * Sets who owns the controller while the debug menu is open.
 *
 * @param mode Joy mode, 1 for the menu and 2 for free move control.
 */
void debugmenuSetJoyMode(int mode) {
	debugmenujoymode = mode;
}

/**
 * Gets who owns the controller while the debug menu is open.
 *
 * @return Current joy mode.
 */
int debugmenuGetJoyMode(void) {
	return debugmenujoymode;
}

/**
 * Empty stub of the speed readout drawing.
 */
void displayspeedGfx(void) {
}

/**
 * Empty stub of the performance statistics drawing.
 */
void displayperfstatsGfx(void) {
}

/**
 * Empty stub of the position readout drawing.
 */
void displayposGfx(void) {
}

/**
 * Opens the debug menu and gives it the controller.
 */
void debugmenuStart(void) {
	debugmenujoymode = 1;
	menuStart(&debugmenu);
}

/**
 * Runs the ticker of the pending debug message box, if any.
 */
void debugmenuTick(void) {
	if (in_message && in_message_ticker) {
		in_message_ticker();
	}
}

/**
 * Draws the enabled debug readouts and the message box.
 */
void debugmenuGfx(void) {
	if (displayspeed) displayspeedGfx();
	if (displayperfstats) displayperfstatsGfx();
	if (displaypos) displayposGfx();
	if (in_message) menuTextBoxGfx();
}

/**
 * Leaves the debug menu and picks the joy mode to match the current camera view.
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
