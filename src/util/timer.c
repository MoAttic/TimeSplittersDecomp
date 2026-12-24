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
 * Starts the hardware timer the game measures time with.
 *
 * @behavior Sets EE timer 1 to count horizontal blanks and clears its count.
 */
void timeMake(void)
{
	T0_MODE = 131;
	T0_COUNT = 0;
}

/**
 * Counts one vertical retrace.
 *
 * @behavior Adds 1 to framenum. Each time framenum reaches a multiple of 128 it restarts EE timer
 *   1 from 0, so timeGet wraps with that period.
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
 * Reads the time since the last timer restart, in frames.
 *
 * @behavior Writes the timer 1 mode and reads its count of horizontal blanks.
 * @return The count divided by the scan lines of one frame: 262.5, or 312.5 in eu.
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
 * Starts a game tick by working out how many frames have passed.
 *
 * @behavior Saves the last tick's start and end times, then sets tickframesi and tickframesf to
 *   the elapsed frames held to 1 through 5, adds them to tickframenum and sets updateframesi and
 *   updateframesf, which are 0 while paused. The first tick after an unpause counts as 1 frame.
 * @note In an iLink game updateframesi is passed to ilinkSetFramesi and then forced to 1.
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
 * @behavior A nonzero p sets gamepaused to 1 when it is 0. A zero p on a paused clock sets it to
 *   -1, which makes the next timeTickStart count one frame and clear it.
 * @param p Nonzero to pause, 0 to resume.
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
 * @behavior Reads gamepaused. No side effects.
 * @return 1 when paused, including the pending resume tick, else 0.
 */
int timeGetPause(void)
{
	return gamepaused != 0;
}

/**
 * Records when the work of the tick ended.
 *
 * @behavior Stores timeGet() in cpuendtime.
 */
void timeTickEnd(void)
{
	cpuendtime = timeGet();
}

/**
 * Stands as the handler for a failed assertion.
 *
 * @behavior Does nothing.
 */
void gameAssertFail(void)
{
}
