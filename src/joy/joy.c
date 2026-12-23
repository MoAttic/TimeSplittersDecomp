/* TimeSplitters (USA) v2.00, joy/joy.c. */
typedef struct {
	unsigned char dma[256];
	int port;
	int slot;
	int type;
	int mode;
	int state;
	int padId;
	int previousId;
	unsigned int oldbuts;
	unsigned int buts;
	unsigned int newbuts;
	unsigned int relbuts;
	int axis0;
	int axis1;
	int axis2;
	int axis3;
	float centrezone;
	unsigned char shock_right;
	unsigned char shock_left;
	unsigned char motors[4];
	unsigned char align[6];
	int pad332;
	int pad336;
	unsigned int clearbuts;
	int pad344[10];
} Controller;

typedef struct {
	int buttons[10];
	int len;
	void (*func)(void);
} CheatDef;

extern int lvlevelnum;
void newrndseed(int seed);
int ilinkGetNumLocalPlayers(void);
void soundStart(int sound, int vol);
int sceMtapInit(void);
int sceMtapPortOpen(int port);
int scePadInit(int mode);
int scePadPortClose(int port, int slot);
int sceMtapGetConnection(int port);
int scePadGetSlotMax(int port);
int scePadPortOpen(int port, int slot, void *dma);
void exit(int status);
void controllerOpen(Controller *c);
void controllerTick(Controller *c);
void cheat1(void);
void setcheat1(void);
void setcheat2(void);
void setcheat3(void);
void setcheat4(void);
void setcheat5(void);

#ifdef VERSION_US_2_0
static int joy_pad[10] __attribute__((section(".data"))) = { 0 };
#define JOY_DATA_SEC ".data.p1"
#else
#define JOY_DATA_SEC ".data"
#endif
#define CTRL_INIT(p, s) { { 0 }, (p), (s), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80, 0x80, 0x80, 0x80, 0.25f }
Controller controllers[16] __attribute__((section(JOY_DATA_SEC), aligned(64))) = {
	CTRL_INIT(0, 0), CTRL_INIT(0, 1), CTRL_INIT(0, 2), CTRL_INIT(0, 3),
	CTRL_INIT(1, 0), CTRL_INIT(1, 1), CTRL_INIT(1, 2), CTRL_INIT(1, 3),
	CTRL_INIT(0, 0), CTRL_INIT(0, 1), CTRL_INIT(0, 2), CTRL_INIT(0, 3),
	CTRL_INIT(1, 0), CTRL_INIT(1, 1), CTRL_INIT(1, 2), CTRL_INIT(1, 3),
};
#undef CTRL_INIT
int cycbuf[10] __attribute__((section(JOY_DATA_SEC))) = { 0 };
int playercontrollers[8] __attribute__((section(JOY_DATA_SEC))) = { 0x00000000, 0x00000004, 0x00000004, 0x00000000, 0x00000008, 0x00000009, 0x0000000a, 0x0000000b };
unsigned char pcarray[16] __attribute__((section(JOY_DATA_SEC))) = { 0 };
CheatDef cheats[6] __attribute__((section(JOY_DATA_SEC))) = {
	{{ 0x00180024, 0x20048004, 0x400c1004, 0x00280014, 0x2000200c, 0x4004800c, 0x100c1008, 0x004c001c, 0x00000000, 0x00000000 }, 16, cheat1},
	{{ 0x10041004, 0x20044000, 0x00288008, 0x00140014, 0x00440088, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 }, 10, setcheat1},
	{{ 0x400c800c, 0x002c800c, 0x800c8008, 0x001c400c, 0x00440088, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 }, 10, setcheat2},
	{{ 0x800c0028, 0x400c002c, 0x10042004, 0x004c0014, 0x00440088, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 }, 10, setcheat3},
	{{ 0x800c400c, 0x0028004c, 0x00148008, 0x002c0014, 0x00440088, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 }, 10, setcheat4},
	{{ 0x800c400c, 0x2004001c, 0x00140028, 0x400c002c, 0x00440088, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 }, 10, setcheat5},
};
static int cheats_pad[2] __attribute__((section(JOY_DATA_SEC))) = { 0 };

int cycbufpos __attribute__((section(".sdata"))) = 0;
int mtappollcount __attribute__((section(".sdata"))) = 0;
int max_slots[2] __attribute__((section(".sdata"))) = { 0 };
int joy_justdisconnected __attribute__((section(".sdata"))) = 0;
int replaybuf __attribute__((section(".sdata"))) = 0;
int replaybuflen __attribute__((section(".sdata"))) = 0;
int replaymode __attribute__((section(".sdata"))) = 0;
int replaynumplayers __attribute__((section(".sdata"))) = 0;
int replayend __attribute__((section(".sdata"))) = 0;
int val1 __attribute__((section(".sdata"))) = 0;
extern unsigned char *replayptr;
__asm__(
	".pushsection .sbss,\"aw\",@nobits\n"
	"\t.align 0\n"
	"\t.globl replayptr\n"
"replayptr:\n"
	"\t.space 4\n"
	"\t.popsection\n"
);

void joyMtapTick(void);
void cheatTick(void);
void replayTick(void);
float joyFixVal(int val, float centre);
void joyClearButs(int player, int mask);
void BuffAddu8(unsigned char **buf, unsigned char val);
void BuffAddu16(unsigned char **buf, unsigned short val);
void BuffAddu32(unsigned char **buf, unsigned int val);
void BuffAddfloat(unsigned char **buf, float val);
unsigned char BuffRemoveu8(unsigned char **buf);
unsigned short BuffRemoveu16(unsigned char **buf);
unsigned int BuffRemoveu32(unsigned char **buf);
float BuffRemovefloat(unsigned char **buf);

/**
 * Switches the replay mode and, for playback, points the reader at the recorded data and reseeds
 * the random generator.
 *
 * @param mode Replay mode, 0 for off and 1 for playback.
 * @param len Number of players stored in the recording.
 * @param buf Buffer holding the recording, its first 112 bytes are a header that is skipped.
 * @param numplayers Length of the recording in bytes.
 * @note The parameter names are crossed against the stored fields, len is the player count and
 *   numplayers is the byte length.
 */
void replayReset(int mode, int len, unsigned char *buf, int numplayers)
{
	replaymode = mode;
	if (mode != 0) {
		if (mode == 1) {
			replaybuflen = numplayers;
			replayptr = buf + 112;
			replaynumplayers = len;
			replaybuf = (int)buf;
			replayend = 0;
			newrndseed(1);
		}
	}
}

extern int gameframe, tickframesi, updateframesi;
extern float tickframesf, updateframesf;
extern unsigned long long newrndseedval;
int joyBut(int player);
void playerprintpos(int player);
void demoEnd(void);

/* In the neutral input path the EE stores the last axis before the tick count. */
__asm__(".macro replayStores\n"
	".macro sw reg,slot\n.purgem sw\n"
	".ifc \\reg,$20\n"
	".macro sw next,addr\n.purgem sw\n"
	"sw \\next,\\addr\n"
	".macro sw axis,field\n.purgem sw\n"
	"sw \\axis,\\field\nsw \\reg,\\slot\n"
	".endm\n.endm\n"
	".else\nsw \\reg,\\slot\nreplayStores\n.endif\n"
	".endm\n.endm\nreplayStores");

/**
 * Feeds recorded frame timing, buttons and sticks into the player controllers during playback and
 * ends the replay when data runs out or the game state diverges.
 *
 * @note Ends too when a start or cancel press is held, or the stored random seed no longer
 *   matches. Ending prints player positions and calls demoEnd.
 */
void replayTick(void)
{
	int i, j;
	int end = 0;

	if ((joyBut(0) & 0x950) && !replayend)
		end = 1;
	for (i = 0; i < replaynumplayers; i++) {
		int pad = playercontrollers[i];
		switch (replaymode) {
		case 0:
			break;
		case 1:
			if (!replayend && replayptr < (unsigned char *)replaybuf + replaybuflen) {
				Controller *c;
				int seed, last;
				tickframesi = BuffRemoveu8(&replayptr);
				tickframesf = tickframesi;
				updateframesi = BuffRemoveu8(&replayptr);
				updateframesf = updateframesi;
				gameframe = BuffRemoveu32(&replayptr);
				last = BuffRemoveu16(&replayptr);
				c = &controllers[pad];
				c->oldbuts = last;
				c->buts = BuffRemoveu16(&replayptr);
				c->newbuts = BuffRemoveu16(&replayptr);
				c->relbuts = BuffRemoveu16(&replayptr);
				c->axis0 = BuffRemoveu8(&replayptr);
				c->axis1 = BuffRemoveu8(&replayptr);
				c->axis2 = BuffRemoveu8(&replayptr);
				c->axis3 = BuffRemoveu8(&replayptr);
				seed = BuffRemoveu32(&replayptr);
				BuffRemoveu32(&replayptr);
				if (seed != (int)(newrndseedval & 0xffffffff))
					end = 1;
			} else {
				Controller *c = &controllers[pad];
				end = 1;
				tickframesi = 1;
				tickframesf = tickframesi;
				updateframesf = 0.0f;
				updateframesi = 0;
				c->oldbuts = 0;
				c->buts = 0;
				c->newbuts = 0;
				c->relbuts = 0;
				c->axis0 = 128;
				c->axis1 = 128;
				c->axis2 = 128;
				c->axis3 = 128;
				__asm__("" : : "r"(c));
			}
			__asm__("" : : : "$5");
			if (end && !replayend) {
				replayend = 1;
				for (j = 0; j < replaynumplayers; j++)
					playerprintpos(j);
				demoEnd();
			}
			break;
		}
	}
}

__asm__(".purgem replayStores");

/**
 * Counts the controllers in the connected state.
 *
 * @return Number of connected pads.
 */
int joyNum(void)
{
	int i;
	int count = 0;
	for (i = 0; i < 8; i++) {
		if (controllers[i].state == 99) {
			count++;
		}
	}
	return count;
}

/**
 * Rebuilds the player to controller map from the connected pads, first four only.
 *
 * @return Number of connected pads.
 */
int joyUpdatePorts(void)
{
	int i;
	int count = 0;
	for (i = 0; i < 8; i++) {
		if (controllers[i].state == 99) {
			if (count < 4) {
				playercontrollers[count] = i;
			}
			count++;
		}
	}
	return count;
}

/**
 * Converts a raw 0 to 255 stick value into a float from -1 to 1, with a dead zone removed.
 *
 * @param val Raw axis byte.
 * @param centre Dead zone radius, 0 for none.
 * @return Scaled value in the range of -1 to 1.
 * @note The negative half is scaled by 128 and the positive half by 127, so the range is slightly
 *   asymmetric.
 */
float joyFixVal(int val, float centre)
{
	float f;
	if (val < 128) {
		f = (val - 128) * 0.0078125f;
	} else {
		f = (val - 128) / 127.0f;
	}
	if (centre > 0.0f) {
		if (f < -centre) {
			return (f + centre) / (1.0f - centre);
		}
		if (f > centre) {
			return (f - centre) / (1.0f - centre);
		}
		return 0.0f;
	}
	return f;
}
/**
 * Opens the pad port of a controller and resets its rumble state and dead zone.
 *
 * @param c Controller to open.
 * @note Exits when the open fails.
 */
void controllerOpen(Controller *c) {
    int i;
    unsigned char *p = &c->shock_right + 5;
    for (i = 5; i >= 0; i--, p--) {
        *p = 0;
    }
    c->centrezone = 0.25f;
    if (scePadPortOpen(c->port, c->slot, c) == 0) {
        exit(0);
    }
}
#ifdef VERSION_US_1_1
/**
 * Closes the pad port of a controller.
 *
 * @param c Controller to close.
 */
void controllerClose(Controller *c)
{
	scePadPortClose(c->port, c->slot);
}
#endif
int scePadGetState(int, int);
int scePadInfoMode(int, int, int, int);
int scePadSetMainMode(int, int, int, int);
int scePadGetReqState(int, int);
int scePadInfoAct(int, int, int, int);
int scePadSetActAlign(int, int, unsigned char *);
int scePadRead(int, int, unsigned char *);
int scePadSetActDirect(int, int, unsigned char *);

/**
 * Polls one controller, tracks connect and disconnect, and updates its buttons, sticks and rumble
 * state.
 *
 * @param c Controller to poll.
 */
void controllerTick(Controller *c)
{
	unsigned char data[32];
	int id, ex;

	c->mode = c->type;
	if (c->slot > max_slots[c->port])
		c->type = 0;
	else
		c->type = scePadGetState(c->port, c->slot);
	if (!c->type) {
		if (c->mode)
			joy_justdisconnected = 1;
		c->state = 0;
	}

	switch (c->state) {
	case 0:
		if (c->type == 6 || c->type == 2) {
			id = scePadInfoMode(c->port, c->slot, 1, 0);
			if (!id)
				break;
			ex = scePadInfoMode(c->port, c->slot, 2, 0);
			if (ex > 0)
				id = ex;
			switch (id) {
			case 4:
				c->state = 40;
				break;
			case 7:
				c->state = 70;
				break;
			}
		}
		break;
	case 40:
		if (!scePadInfoMode(c->port, c->slot, 2, 0))
			c->state = 0;
		else
			c->state++;
		break;
	case 41:
		if (scePadSetMainMode(c->port, c->slot, 1, 3) == 1)
			c->state++;
		break;
	case 42:
		if (scePadGetReqState(c->port, c->slot) == 1)
			c->state = 41;
		if (!scePadGetReqState(c->port, c->slot))
			c->state = 0;
		break;
	case 70:
		if (!scePadInfoAct(c->port, c->slot, -1, 0))
			c->state = 99;
		c->align[0] = 0;
		c->align[1] = 1;
		c->align[2] = 255;
		c->align[3] = 255;
		c->align[4] = 255;
		c->align[5] = 255;
		if (scePadSetActAlign(c->port, c->slot, c->align))
			c->state++;
		break;
	case 71:
		if (scePadGetReqState(c->port, c->slot) == 1)
			c->state = 70;
		if (!scePadGetReqState(c->port, c->slot))
			c->state = 99;
		break;
	}

	if (c->state == 99) {
		c->oldbuts = c->buts;
		if (scePadRead(c->port, c->slot, data) > 0) {
			c->buts = ((data[2] << 8) | data[3]) ^ 0xffff;
			c->axis0 = data[6];
			c->axis2 = data[7];
			c->axis1 = data[4];
			c->axis3 = data[5];
			c->padId = data[1];
			if (c->previousId && c->padId != c->previousId) {
				c->previousId = 0;
				c->state = 0;
			}
			c->previousId = c->padId;
			if (c->shock_right)
				c->shock_right += 128;
			if (c->shock_left)
				c->shock_left += 128;
			scePadSetActDirect(c->port, c->slot, &c->shock_right);
		} else {
			c->state = 0;
		}
		c->newbuts = c->buts & ~c->oldbuts;
		c->relbuts = c->oldbuts & ~c->buts;
		if (c->newbuts & 0xf0f0) {
			((unsigned short *)cycbuf)[cycbufpos] = c->buts & 0xf0ff;
			cycbufpos = (cycbufpos + 1) % 20;
		}
	}
	if (c->state != 99) {
		c->newbuts = 0;
		c->relbuts = 0;
		c->buts = 0;
		c->axis0 = 128;
		c->axis2 = 128;
		c->axis1 = 128;
		c->axis3 = 128;
	}
}

/**
 * Polls the multitap slot count of port 0 and port 1 on alternating frames.
 *
 * @note Each port is queried once every 120 frames.
 */
void joyMtapTick(void)
{
	if (mtappollcount == 0) {
		max_slots[0] = scePadGetSlotMax(0);
	} else if (mtappollcount == 60) {
		max_slots[1] = scePadGetSlotMax(1);
	}
	mtappollcount = (mtappollcount + 1) % 120;
}

/**
 * Gets the number of multitap slots of a port.
 *
 * @param port Port number.
 * @return Slot count last read.
 */
int joyMtapGetSlots(int port)
{
	return max_slots[port];
}

/**
 * Toggles a cheat flag and plays a confirmation sound.
 *
 * @param idx Index into the cheat flag array.
 * @note The sound differs between on and off.
 */
void set_cheat(int idx)
{
	int v = 1 - pcarray[idx];
	pcarray[idx] = v;
	soundStart((char)v ? 140 : 142, 0);
}

/**
 * Toggles the first cheat flag and plays a confirmation sound.
 */
void cheat1(void)
{
	int v = 1 - val1;
	val1 = v;
	soundStart(v ? 140 : 142, 0);
}

/**
 * Toggles cheat flag 1.
 */
void setcheat1(void) { set_cheat(1); }
/**
 * Toggles cheat flag 2.
 */
void setcheat2(void) { set_cheat(2); }
/**
 * Toggles cheat flag 3.
 */
void setcheat3(void) { set_cheat(3); }
/**
 * Toggles cheat flag 4.
 */
void setcheat4(void) { set_cheat(4); }
/**
 * Toggles cheat flag 5.
 */
void setcheat5(void) { set_cheat(5); }

typedef struct {
	unsigned short buttons[20];
	int len;
	void (*func)(void);
} CheatDefH;
/**
 * Matches the recent button history against each cheat code and runs the cheat on a match.
 */
void cheatTick(void)
{
	unsigned int i;
	int j, pos, ok;
	int n = 20;
	for (i = 0; i < 6; i++) {
		CheatDef *c = &cheats[i];
		int start = c->len - n;
		ok = 1;
		pos = (cycbufpos - start) % n;
		for (j = 0; j < c->len && ok; j++) {
			if (((unsigned short *)cycbuf)[pos] != ((CheatDefH *)c)->buttons[j]) {
				ok = 0;
			}
			pos = (pos + 1) % n;
		}
		if (ok) {
			c->func();
			for (j = 19; j >= 0; j--) {
				((unsigned short *)cycbuf)[j] = 0;
			}
		}
	}
}
/**
 * Polls all controllers once a frame.
 *
 * @note Cheat code scanning is built in for every version except us-1.1.
 */
void joyTick(void)
{
	Controller *c;
	joyMtapTick();
	joy_justdisconnected = 0;
	c = controllers;
	do {
		c->clearbuts = 0;
		controllerTick(c);
		c++;
	} while ((int)c < (int)&controllers[8]);
#ifndef VERSION_US_1_1
	cheatTick();
#endif
	replayTick();
}

/**
 * Gets the held buttons of a player's controller.
 *
 * @param player Player index.
 * @return Held button mask with cleared buttons removed.
 * @note Players beyond the local count are shifted down, except on level 102.
 */
int joyBut(int player)
{
	Controller *c;
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	c = &controllers[playercontrollers[player]];
	return c->buts & ~c->clearbuts;
}

/**
 * Gets the buttons newly pressed this frame.
 *
 * @param player Player index.
 * @return New press mask.
 * @note Players beyond the local count are shifted down, except on level 102.
 */
int joyNewBut(int player)
{
	Controller *c;
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	c = &controllers[playercontrollers[player]];
	return c->newbuts;
}

/**
 * Gets the buttons released this frame.
 *
 * @param player Player index.
 * @return Release mask.
 * @note Players beyond the local count are shifted down, except on level 102.
 */
int joyReleaseBut(int player)
{
	Controller *c;
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	c = &controllers[playercontrollers[player]];
	return c->relbuts;
}

/**
 * Hides buttons from the player until they are released.
 *
 * @param player Player index.
 * @param mask Button mask to hide.
 */
void joyClearButs(int player, int mask)
{
	Controller *c;
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	c = &controllers[playercontrollers[player]];
	c->clearbuts |= mask;
	c->newbuts &= ~mask;
}

/**
 * Clears all buttons and recentres the sticks of a player's controller.
 *
 * @param player Player index.
 */
void joyClearAll(int player)
{
	int p;
	Controller *c;
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		p = player - n;
	} else {
		p = player;
	}
	joyClearButs(player, 0xffff);
	c = &controllers[playercontrollers[p]];
	c->axis0 = 128;
	c->axis1 = 128;
	c->axis2 = 128;
	c->axis3 = 128;
}

/**
 * Sets the stick dead zone of a player's controller.
 *
 * @param player Player index.
 * @param zone New dead zone radius.
 */
void joySetCentreZone(int player, float zone)
{
	register int idx __asm__("$4");
	register Controller *base __asm__("$2");
	register int offset __asm__("$4");
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	idx = playercontrollers[player];
	base = controllers;
	offset = idx * sizeof(Controller);
	base = (Controller *)(offset + (char *)base);
	base->centrezone = zone;
}

/**
 * Reads a stick axis as a float after dead zone handling.
 *
 * @param player Player index.
 * @param axis Axis number from 0 to 3.
 * @return Value from -1 to 1, or 0 for an unknown axis.
 * @note Axes 1 and 3 are inverted, and 1 and 2 map to the swapped raw fields.
 */
float joyGetAxis(int player, int axis)
{
	Controller *c;
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	c = &controllers[playercontrollers[player]];
	switch (axis) {
	case 0: return joyFixVal(c->axis0, c->centrezone);
	case 2: return joyFixVal(c->axis1, c->centrezone);
	case 1: return -joyFixVal(c->axis2, c->centrezone);
	case 3: return -joyFixVal(c->axis3, c->centrezone);
	}
	return 0.0f;
}

/**
 * Sets the rumble strength of a player's controller.
 *
 * @param player Player index.
 * @param left Left motor strength.
 * @param right Right motor strength.
 * @note Both strengths are capped at 127.
 */
void joySetShock(int player, int left, int right)
{
	Controller *c;
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	c = &controllers[playercontrollers[player]];
	c->shock_right = (right < 128) ? right : 127;
	c->shock_left = (left < 128) ? left : 127;
}
/**
 * Gets the left rumble motor strength of a player.
 *
 * @param player Player index.
 * @return Strength from 0 to 127.
 */
int joyGetShockLeft(int player)
{
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	return controllers[playercontrollers[player]].shock_left;
}

/**
 * Gets the right rumble motor strength of a player.
 *
 * @param player Player index.
 * @return Strength from 0 to 127.
 */
int joyGetShockRight(int player)
{
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	return controllers[playercontrollers[player]].shock_right;
}

/**
 * Gets new button presses for a controller slot without remapping by player count.
 *
 * @param player Player index.
 * @return New press mask.
 */
int joyNewButLOCAL(int player)
{
	Controller *c = &controllers[playercontrollers[player]];
	return c->newbuts;
}

/**
 * Gets held buttons for a controller slot without remapping by player count.
 *
 * @param player Player index.
 * @return Held button mask with cleared buttons removed.
 */
int joyButLOCAL(int player)
{
	Controller *c = &controllers[playercontrollers[player]];
	return c->buts & ~c->clearbuts;
}

/**
 * Reads a stick axis for a controller slot without remapping by player count.
 *
 * @param player Player index.
 * @param axis Axis number from 0 to 3.
 * @return Value from -1 to 1, or 0 for an unknown axis.
 */
float joyGetAxisLOCAL(int player, int axis)
{
	Controller *c = &controllers[playercontrollers[player]];
	switch (axis) {
	case 0: return joyFixVal(c->axis0, c->centrezone);
	case 2: return joyFixVal(c->axis1, c->centrezone);
	case 1: return -joyFixVal(c->axis2, c->centrezone);
	case 3: return -joyFixVal(c->axis3, c->centrezone);
	}
	return 0.0f;
}

/**
 * Initializes the multitap and pad libraries, opens all eight controllers and reads the multitap
 * slot counts.
 *
 * @note A port with no multitap gets one slot.
 */
void joyMake(void)
{
	Controller *c;
	sceMtapInit();
	sceMtapPortOpen(0);
	sceMtapPortOpen(1);
	sceMtapPortOpen(2);
	sceMtapPortOpen(3);
	scePadInit(0);
	c = controllers;
	do {
		controllerOpen(c);
		c++;
	} while ((int)c < (int)&controllers[8]);
	if (sceMtapGetConnection(0)) {
		max_slots[0] = scePadGetSlotMax(0);
	} else {
		max_slots[0] = 1;
	}
	if (sceMtapGetConnection(1)) {
		max_slots[1] = scePadGetSlotMax(1);
	} else {
		max_slots[1] = 1;
	}
}

extern void *memcpy(void *dst, const void *src, unsigned int n);

/**
 * Appends a byte to a write cursor.
 *
 * @param buf Write cursor, advanced by one.
 * @param val Value to store.
 */
void BuffAddu8(unsigned char **buf, unsigned char val)
{
	memcpy(*buf, &val, 1);
	*buf += 1;
}

/**
 * Appends a 16 bit value to a write cursor.
 *
 * @param buf Write cursor, advanced by two.
 * @param val Value to store.
 */
void BuffAddu16(unsigned char **buf, unsigned short val)
{
	memcpy(*buf, &val, 2);
	*buf += 2;
}

/**
 * Appends a 32 bit value to a write cursor.
 *
 * @param buf Write cursor, advanced by four.
 * @param val Value to store.
 */
void BuffAddu32(unsigned char **buf, unsigned int val)
{
	memcpy(*buf, &val, 4);
	*buf += 4;
}

/**
 * Appends a float to a write cursor.
 *
 * @param buf Write cursor, advanced by four.
 * @param val Value to store.
 */
void BuffAddfloat(unsigned char **buf, float val)
{
	memcpy(*buf, &val, 4);
	*buf += 4;
}

/**
 * Reads a byte from a read cursor.
 *
 * @param buf Read cursor, advanced by one.
 * @return Value read.
 */
unsigned char BuffRemoveu8(unsigned char **buf)
{
	unsigned char val;
	memcpy(&val, *buf, 1);
	*buf += 1;
	return val;
}

/**
 * Reads a 16 bit value from a read cursor.
 *
 * @param buf Read cursor, advanced by two.
 * @return Value read.
 */
unsigned short BuffRemoveu16(unsigned char **buf)
{
	unsigned short val;
	memcpy(&val, *buf, 2);
	*buf += 2;
	return val;
}

/**
 * Reads a 32 bit value from a read cursor.
 *
 * @param buf Read cursor, advanced by four.
 * @return Value read.
 */
unsigned int BuffRemoveu32(unsigned char **buf)
{
	unsigned int val;
	memcpy(&val, *buf, 4);
	*buf += 4;
	return val;
}

/**
 * Reads a float from a read cursor.
 *
 * @param buf Read cursor, advanced by four.
 * @return Value read.
 */
float BuffRemovefloat(unsigned char **buf)
{
	float val;
	memcpy(&val, *buf, 4);
	*buf += 4;
	return val;
}

/**
 * Packs the state of a player's controller into a network packet buffer.
 *
 * @param player Player index.
 * @param buf Destination buffer.
 */
void PutControllerInBuff(int player, unsigned char *buf)
{
	Controller *c;
	if (player >= ilinkGetNumLocalPlayers()) {
		int off = ilinkGetNumLocalPlayers() - 4;
		player -= off;
	}
	player = playercontrollers[player];
	c = &controllers[player];
	BuffAddu16(&buf, c->buts);
	BuffAddu16(&buf, c->clearbuts);
	BuffAddu16(&buf, c->newbuts);
	BuffAddu16(&buf, c->relbuts);
	BuffAddu8(&buf, c->axis0);
	BuffAddu8(&buf, c->axis1);
	BuffAddu8(&buf, c->axis2);
	BuffAddu8(&buf, c->axis3);
	BuffAddfloat(&buf, c->centrezone);
}
/**
 * Loads a player's controller state from a network packet buffer.
 *
 * @param player Player index.
 * @param buf Source buffer.
 */
void GetControllerFromBuff(int player, unsigned char *buf)
{
	int buts;
	Controller *c;
	if (player >= ilinkGetNumLocalPlayers()) {
		int off = ilinkGetNumLocalPlayers() - 4;
		player -= off;
	}
	player = playercontrollers[player];
	buts = BuffRemoveu16(&buf);
	c = &controllers[player];
	c->buts = buts;
	c->clearbuts = BuffRemoveu16(&buf);
	c->newbuts = BuffRemoveu16(&buf);
	c->relbuts = BuffRemoveu16(&buf);
	c->axis0 = BuffRemoveu8(&buf);
	c->axis1 = BuffRemoveu8(&buf);
	c->axis2 = BuffRemoveu8(&buf);
	c->axis3 = BuffRemoveu8(&buf);
	c->centrezone = BuffRemovefloat(&buf);
}

/**
 * Maps a player to the index of the controller that drives it.
 *
 * @param player Player index.
 * @return Controller slot index.
 * @note Players beyond the local count are shifted down.
 */
int GetControllerNumber(int player)
{
	if (player >= ilinkGetNumLocalPlayers()) {
		int off = ilinkGetNumLocalPlayers() - 4;
		player -= off;
	}
	return playercontrollers[player];
}
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");

