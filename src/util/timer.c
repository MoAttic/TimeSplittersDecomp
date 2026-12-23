#include "../../include/timer.h"
#include "../../include/ps2regs.h"
#include "../../include/ilink.h"
#include "../../include/libm_math.h"


int framenum __attribute__((section(".sdata"))) = 0;
int tickframesi __attribute__((section(".sdata"))) = -1;
int tickframenum __attribute__((section(".sdata"))) = 0;
int updateframesi __attribute__((section(".sdata"))) = -1;
float tickframesf __attribute__((section(".sdata"))) = -1.0f;
float updateframesf __attribute__((section(".sdata"))) = -1.0f;
float lastcpustarttime __attribute__((section(".sdata"))) = 0.0f;
float lastcpuendtime __attribute__((section(".sdata"))) = 0.0f;
float cpustarttime __attribute__((section(".sdata"))) = 0.0f;
float cpuendtime __attribute__((section(".sdata"))) = 0.0f;
int gamepaused __attribute__((section(".sdata"))) = 0;

#define T0_COUNT (*(volatile int *)EE_TIMER1_COUNT)
#define T0_MODE (*(volatile int *)EE_TIMER1_MODE)

/**
 * Starts the hardware timer 0 and clears its count.
 */
void timeMake(void)
{
	T0_MODE = 131;
	T0_COUNT = 0;
}

/**
 * Counts one vertical retrace and updates the frame number.
 */
void timeTickRetrace(void)
{
	framenum++;
	if ((framenum & 0x7f) == 0) {
		T0_MODE = 131;
		T0_COUNT = 0;
	}
}

/**
 * Reads the elapsed time from the hardware timer.
 *
 * @return The time.
 */
float timeGet(void)
{
	unsigned int c;

	T0_MODE = 131;
	c = T0_COUNT;
#ifdef VERSION_EU
	return (float)c / 312.5f;
#else
	return (float)c / 262.5f;
#endif
}

/**
 * Starts the timing of a game tick and computes how many frames passed.
 */
void timeTickStart(void)
{
	float t;

	lastcpustarttime = cpustarttime;
	lastcpuendtime = cpuendtime;
	t = timeGet();
	cpustarttime = t;
	tickframesi = (int)floorf((t - lastcpustarttime) + 0.5f);
	while (tickframesi < 0)
		tickframesi += 128;
	if (tickframesi >= 6)
		tickframesi = 5;
	if (tickframesi == 0)
		tickframesi = 1;
	switch (gamepaused) {
	case -1:
		tickframesi = 1;
		updateframesi = 1;
		gamepaused = 0;
		break;
	case 0:
		updateframesi = tickframesi;
		break;
	default:
		updateframesi = 0;
		break;
	}
	tickframenum += tickframesi;
	updateframesf = (float)updateframesi;
	tickframesf = (float)tickframesi;
	if (ilinkIsILinkGame()) {
		ilinkSetFramesi(updateframesi);
		updateframesi = 1;
		updateframesf = 1.0f;
	}
}

/**
 * Pauses or resumes the game clock.
 *
 * @param p Nonzero to pause.
 */
void timePause(int p)
{
	if (gamepaused == 0) {
		if (p)
			gamepaused = 1;
	}
	if (gamepaused != 0 && !p)
		gamepaused = -1;
}

/**
 * Tells whether the game clock is paused.
 *
 * @return Nonzero when paused.
 */
int timeGetPause(void)
{
	return gamepaused != 0;
}

/**
 * Records the time the tick ended.
 */
void timeTickEnd(void)
{
	cpuendtime = timeGet();
}

/**
 * Handler for a failed assertion. Does nothing in this build.
 */
void gameAssertFail(void)
{
}
