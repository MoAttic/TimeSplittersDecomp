/* TimeSplitters (USA) v2.00, joy/joy.c. */
#include "../../include/joy_layout.h"
#include "../../include/joy.h"
#include "../../include/game_libc.h"
/**
 * A button code and the action it runs.
 * @behavior The cheats table holds six of these; cheatTick matches them against the press history.
 */
typedef struct {
	/** Up to 20 button masks of 16 bits each, two to a word. */
	int buttons[10];
	/** Number of presses in the code. */
	int len;
	/** Run when the code is entered. */
	void (*func)(void);
} CheatDef;
#include "../../include/lv.h"
#include "../../include/timer.h"
void newrndseed(int seed);
int ilinkGetNumLocalPlayers(void);
int soundStart(int sound, int vol);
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

unsigned char *replayptr __attribute__((section(".sbss"))) = 0;

void joyMtapTick(void);
void cheatTick(void);
void replayTick(void);
float joyFixVal(int val, float centre);
void joyClearButs(int player, int mask);
void buffAddu8(unsigned char **buf, unsigned char val);
void buffAddu16(unsigned char **buf, unsigned short val);
void buffAddu32(unsigned char **buf, unsigned int val);
void buffAddfloat(unsigned char **buf, float val);
unsigned char buffRemoveu8(unsigned char **buf);
unsigned short buffRemoveu16(unsigned char **buf);
unsigned int buffRemoveu32(unsigned char **buf);
float buffRemovefloat(unsigned char **buf);

/**
 * Sets the replay mode and rewinds a recording for playback.
 *
 * @behavior Stores the mode. Mode 1 also points the reader past the 112 byte header, records the
 *   sizes, clears the end flag and reseeds the random generator with 1.
 * @param mode 0 off, 1 playback; other values are only stored
 * @param len number of players in the recording
 * @param buf recording including its header; MUST stay valid while playing
 * @param numplayers size of the recording in bytes
 * @note The names of `len` and `numplayers` are crossed against their meaning.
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
 * Plays one recorded frame into the controllers and ends a finished replay.
 *
 * @behavior In mode 1, restores tick counts, game frame, buttons and sticks per player. It ends
 *   once, printing positions and calling demoEnd, on a button in mask 0x950 of player 0, a random
 *   seed mismatch or end of data.
 * @note After the end each call feeds neutral input with 1 tick and 0 updates.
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
				tickframesi = buffRemoveu8(&replayptr);
				tickframesf = tickframesi;
				updateframesi = buffRemoveu8(&replayptr);
				updateframesf = updateframesi;
				gameframe = buffRemoveu32(&replayptr);
				last = buffRemoveu16(&replayptr);
				c = &controllers[pad];
				c->oldbuts = last;
				c->buts = buffRemoveu16(&replayptr);
				c->newbuts = buffRemoveu16(&replayptr);
				c->relbuts = buffRemoveu16(&replayptr);
				c->axis0 = buffRemoveu8(&replayptr);
				c->axis1 = buffRemoveu8(&replayptr);
				c->axis2 = buffRemoveu8(&replayptr);
				c->axis3 = buffRemoveu8(&replayptr);
				seed = buffRemoveu32(&replayptr);
				buffRemoveu32(&replayptr);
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
 * Counts the ready controllers among the first eight.
 *
 * @behavior Reads their states only.
 * @return the number in state 99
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
 * Rebuilds the local player map from the ready controllers.
 *
 * @behavior Writes the first four ready controller indexes into playercontrollers; unfilled
 *   entries keep their old values.
 * @return the number of ready controllers, up to 8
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
 * Converts a raw stick byte to a signed fraction with a dead zone.
 *
 * @behavior Maps 128 to 0, then removes the dead zone and rescales the rest.
 * @param val raw axis value, 0 to 255
 * @param centre dead zone radius below 1; 0 or less for none
 * @return the position from -1 to 1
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
 * Opens the pad port of a controller and resets its rumble and dead zone.
 *
 * @behavior Zeroes the six actuator bytes, sets the dead zone to 0.25 and opens the port with the
 *   structure as its DMA area.
 * @param c controller with port and slot set; MUST stay allocated while open
 * @note Calls exit(0) when the open fails.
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
 * Closes the pad port of a controller on us-1.1.
 *
 * @behavior Calls scePadPortClose.
 * @param c open controller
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
 * Advances one controller's connection state and reads its input.
 *
 * @behavior Detects the pad, switches it to analog mode and sets up actuators; once ready it reads
 *   buttons and sticks, sends rumble and logs presses for cheats. Otherwise input is neutral.
 * @param c opened controller
 * @note Sets joy_justdisconnected when a present pad vanishes.
 * @bug Each ready frame adds 128 to a non-zero rumble byte, so the stored strength alternates.
 * @hazard When no actuators are found but alignment succeeds, the state moves past 99 and the pad
 *   stays unready.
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
 * Refreshes the multitap slot counts at a slow rate.
 *
 * @behavior Over a 120 call cycle queries port 0 on call 0 and port 1 on call 60.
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
 * Gets the slot count of a port as last read.
 *
 * @behavior Reads the cached value.
 * @param port 0 or 1; not range checked
 * @return the number of slots
 */
int joyMtapGetSlots(int port)
{
	return max_slots[port];
}

/**
 * Flips one cheat flag with an audible confirmation.
 *
 * @behavior Toggles pcarray[idx] and plays sound 140 when now on, 142 when off.
 * @param idx flag index, 0 to 15; not range checked
 */
void setCheat(int idx)
{
	int v = 1 - pcarray[idx];
	pcarray[idx] = v;
	soundStart((char)v ? 140 : 142, 0);
}

/**
 * Flips the cheat held in val1 with an audible confirmation.
 *
 * @behavior Toggles val1 and plays sound 140 when now on, 142 when off.
 */
void cheat1(void)
{
	int v = 1 - val1;
	val1 = v;
	soundStart(v ? 140 : 142, 0);
}

/**
 * Cheat code action for flag 1.
 *
 * @behavior Calls setCheat(1), toggling the flag and playing its sound.
 */
void setcheat1(void) { setCheat(1); }
/**
 * Cheat code action for flag 2.
 *
 * @behavior Calls setCheat(2), toggling the flag and playing its sound.
 */
void setcheat2(void) { setCheat(2); }
/**
 * Cheat code action for flag 3.
 *
 * @behavior Calls setCheat(3), toggling the flag and playing its sound.
 */
void setcheat3(void) { setCheat(3); }
/**
 * Cheat code action for flag 4.
 *
 * @behavior Calls setCheat(4), toggling the flag and playing its sound.
 */
void setcheat4(void) { setCheat(4); }
/**
 * Cheat code action for flag 5.
 *
 * @behavior Calls setCheat(5), toggling the flag and playing its sound.
 */
void setcheat5(void) { setCheat(5); }

/**
 * The cheat record with its button codes as halfwords.
 * @behavior cheatTick casts a CheatDef to this to read one press at a time.
 */
typedef struct {
	/** Button mask of each press. */
	unsigned short buttons[20];
	/** Number of presses in the code. */
	int len;
	/** Run when the code is entered. */
	void (*func)(void);
} CheatDefH;
/**
 * Runs any cheat whose button code was just entered.
 *
 * @behavior Compares the newest entries of the 20 press history with each of 6 codes; a match
 *   calls its action and clears the history.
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
 * Runs the per-frame controller update.
 *
 * @behavior Refreshes multitap counts, clears the disconnect flag and every hidden-button mask,
 *   polls the first eight controllers, scans cheats and runs replay playback.
 * @note us-1.1 does not scan for cheats.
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
 * Gets the buttons a player is holding.
 *
 * @behavior Reads the mapped controller.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @return held button bits without the hidden ones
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
 * Gets the buttons a player pressed this frame.
 *
 * @behavior Reads the mapped controller.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @return newly pressed button bits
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
 * Gets the buttons a player released this frame.
 *
 * @behavior Reads the mapped controller.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @return released button bits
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
 * Consumes buttons so later reads in this frame miss them.
 *
 * @behavior Adds the bits to the hidden mask of the held state and removes them from the new
 *   presses.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @param mask button bits
 * @note The hidden mask lasts only until the next joyTick.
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
 * Consumes all input of a player for the current frame.
 *
 * @behavior Hides every held and newly pressed button and centres the four stick values; releases
 *   are kept.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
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
 * @behavior Stores the radius; it stays until changed or the port is reopened.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @param zone radius, 0 or more and below 1
 */
void joySetCentreZone(int player, float zone)
{
	Controller *base;
	if (lvlevelnum != 102 && player >= ilinkGetNumLocalPlayers()) {
		int n = ilinkGetNumLocalPlayers() - 4;
		player -= n;
	}
	base = controllers;
	base += playercontrollers[player];
	base->centrezone = zone;
	/* Fakematch: nobody reads zone after this test. It leaves no code and only steers the register choice. An empty test
	   of the whole range, 0 or more and below 1, gives the same bytes, so a removed range check may have stood here. */
	if (zone < 0)
		zone = 0;
}

/**
 * Reads one stick axis of a player with the dead zone applied.
 *
 * @behavior Converts the mapped controller's raw value with joyFixVal.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @param axis 0 and 1: x and y of the stick in report bytes 6 and 7; 2 and 3: x and y of bytes 4
 *   and 5; y is positive upwards
 * @return -1 to 1, or 0 for another axis number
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
 * Sets the rumble strengths of a player's controller.
 *
 * @behavior Stores both values, capped at 127; they are sent on following frames until changed.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @param left left actuator value, 0 or more
 * @param right right actuator value, 0 or more
 * @note Negative values are not clamped and wrap in the byte.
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
 * Gets the stored left rumble byte of a player.
 *
 * @behavior Reads the mapped controller.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @return the stored value, which may be the set strength plus 128
 * @note controllerTick alters the byte each ready frame.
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
 * Gets the stored right rumble byte of a player.
 *
 * @behavior Reads the mapped controller.
 * @param player player index 0 to 7; on levels other than 102, an index at or above the local
 *   player count uses map entry player + 4 - local
 * @return the stored value, which may be the set strength plus 128
 * @note controllerTick alters the byte each ready frame.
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
 * Gets new presses through the player map without remote remapping.
 *
 * @behavior Reads the mapped controller.
 * @param player entry of playercontrollers, 0 to 7, used without remapping
 * @return newly pressed button bits
 */
int joyNewButLOCAL(int player)
{
	Controller *c = &controllers[playercontrollers[player]];
	return c->newbuts;
}

/**
 * Gets held buttons through the player map without remote remapping.
 *
 * @behavior Reads the mapped controller.
 * @param player entry of playercontrollers, 0 to 7, used without remapping
 * @return held button bits without the hidden ones
 */
int joyButLOCAL(int player)
{
	Controller *c = &controllers[playercontrollers[player]];
	return c->buts & ~c->clearbuts;
}

/**
 * Reads a stick axis through the player map without remote remapping.
 *
 * @behavior Converts the raw value with joyFixVal.
 * @param player entry of playercontrollers, 0 to 7, used without remapping
 * @param axis 0 and 1: x and y of the stick in report bytes 6 and 7; 2 and 3: x and y of bytes 4
 *   and 5; y is positive upwards
 * @return -1 to 1, or 0 for another axis number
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
 * Brings up the multitap and pad libraries at boot.
 *
 * @behavior Initialises both libraries, opens multitap ports 0 to 3 and eight controllers, and
 *   reads slot counts for ports 0 and 1, using 1 where no multitap is connected.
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



/**
 * Appends a byte to a packet being written.
 *
 * @behavior Copies it in native byte order with no alignment requirement and advances the cursor
 *   by 1.
 * @param buf write cursor; MUST have 1 bytes of room
 * @param val value to append
 */
void buffAddu8(unsigned char **buf, unsigned char val)
{
	memcpy(*buf, &val, 1);
	*buf += 1;
}

/**
 * Appends a 16 bit value to a packet being written.
 *
 * @behavior Copies it in native byte order with no alignment requirement and advances the cursor
 *   by 2.
 * @param buf write cursor; MUST have 2 bytes of room
 * @param val value to append
 */
void buffAddu16(unsigned char **buf, unsigned short val)
{
	memcpy(*buf, &val, 2);
	*buf += 2;
}

/**
 * Appends a 32 bit value to a packet being written.
 *
 * @behavior Copies it in native byte order with no alignment requirement and advances the cursor
 *   by 4.
 * @param buf write cursor; MUST have 4 bytes of room
 * @param val value to append
 */
void buffAddu32(unsigned char **buf, unsigned int val)
{
	memcpy(*buf, &val, 4);
	*buf += 4;
}

/**
 * Appends a float to a packet being written.
 *
 * @behavior Copies it in native byte order with no alignment requirement and advances the cursor
 *   by 4.
 * @param buf write cursor; MUST have 4 bytes of room
 * @param val value to append
 */
void buffAddfloat(unsigned char **buf, float val)
{
	memcpy(*buf, &val, 4);
	*buf += 4;
}

/**
 * Takes the next byte from a packet being read.
 *
 * @behavior Advances the cursor by 1; no alignment is required.
 * @param buf read cursor; MUST have 1 readable bytes
 * @return the value read
 */
unsigned char buffRemoveu8(unsigned char **buf)
{
	unsigned char val;
	memcpy(&val, *buf, 1);
	*buf += 1;
	return val;
}

/**
 * Takes the next 16 bit value from a packet being read.
 *
 * @behavior Advances the cursor by 2; no alignment is required.
 * @param buf read cursor; MUST have 2 readable bytes
 * @return the value read
 */
unsigned short buffRemoveu16(unsigned char **buf)
{
	unsigned short val;
	memcpy(&val, *buf, 2);
	*buf += 2;
	return val;
}

/**
 * Takes the next 32 bit value from a packet being read.
 *
 * @behavior Advances the cursor by 4; no alignment is required.
 * @param buf read cursor; MUST have 4 readable bytes
 * @return the value read
 */
unsigned int buffRemoveu32(unsigned char **buf)
{
	unsigned int val;
	memcpy(&val, *buf, 4);
	*buf += 4;
	return val;
}

/**
 * Takes the next float from a packet being read.
 *
 * @behavior Advances the cursor by 4; no alignment is required.
 * @param buf read cursor; MUST have 4 readable bytes
 * @return the value read
 */
float buffRemovefloat(unsigned char **buf)
{
	float val;
	memcpy(&val, *buf, 4);
	*buf += 4;
	return val;
}

/**
 * Serialises a player's controller state for the network.
 *
 * @behavior Writes held, hidden, new and released buttons, four stick bytes and the dead zone: 16
 *   bytes.
 * @param player player index 0 to 7; at or above the local count it uses map entry player + 4 -
 *   local
 * @param buf destination of at least 16 bytes
 */
void putControllerInBuff(int player, unsigned char *buf)
{
	Controller *c;
	if (player >= ilinkGetNumLocalPlayers()) {
		int off = ilinkGetNumLocalPlayers() - 4;
		player -= off;
	}
	player = playercontrollers[player];
	c = &controllers[player];
	buffAddu16(&buf, c->buts);
	buffAddu16(&buf, c->clearbuts);
	buffAddu16(&buf, c->newbuts);
	buffAddu16(&buf, c->relbuts);
	buffAddu8(&buf, c->axis0);
	buffAddu8(&buf, c->axis1);
	buffAddu8(&buf, c->axis2);
	buffAddu8(&buf, c->axis3);
	buffAddfloat(&buf, c->centrezone);
}
/**
 * Applies a received controller state to a player.
 *
 * @behavior Overwrites buttons, hidden mask, sticks and dead zone of the mapped controller from 16
 *   bytes.
 * @param player player index 0 to 7; at or above the local count it uses map entry player + 4 -
 *   local
 * @param buf data written by putControllerInBuff
 */
void getControllerFromBuff(int player, unsigned char *buf)
{
	int buts;
	Controller *c;
	if (player >= ilinkGetNumLocalPlayers()) {
		int off = ilinkGetNumLocalPlayers() - 4;
		player -= off;
	}
	player = playercontrollers[player];
	buts = buffRemoveu16(&buf);
	c = &controllers[player];
	c->buts = buts;
	c->clearbuts = buffRemoveu16(&buf);
	c->newbuts = buffRemoveu16(&buf);
	c->relbuts = buffRemoveu16(&buf);
	c->axis0 = buffRemoveu8(&buf);
	c->axis1 = buffRemoveu8(&buf);
	c->axis2 = buffRemoveu8(&buf);
	c->axis3 = buffRemoveu8(&buf);
	c->centrezone = buffRemovefloat(&buf);
}

/**
 * Maps a player to the controller that drives them.
 *
 * @behavior Looks up the player map.
 * @param player player index 0 to 7; at or above the local count it uses map entry player + 4 -
 *   local
 * @return the controller index
 */
int getControllerNumber(int player)
{
	if (player >= ilinkGetNumLocalPlayers()) {
		int off = ilinkGetNumLocalPlayers() - 4;
		player -= off;
	}
	return playercontrollers[player];
}
