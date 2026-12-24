#include "../../include/timers.h" /* TimeSplitters (USA) v2.00, timer/timers.c. */
/**
 * One scheduled callback.
 * @behavior timerNew fills a record and timerTick advances it.
 */
typedef struct {
	/** 0 fires once, 1 repeats, 2 has fired and waits for release. */
	int type;
	/** Frames left for a one shot timer; frames elapsed for a repeating one. */
	int count;
	/** gameframe at the last tick. */
	int frame;
	/** Period of a repeating timer in frames. */
	float time;
	/** Argument passed to the callback. */
	int arg;
	/** Callback. */
	void (*func)(int);
} Timer;
#include "../../include/game.h"
Timer timers[75] __attribute__((section(".data"))) = {{0}};
static int numtimers __attribute__((section(".sdata"))) = 0;


void timerRelease(int idx);

#ifdef VERSION_EU
#define TIMER_FPS 50.0f
#else
#define TIMER_FPS 60.0f
#endif

#include "../../include/timers.h" /* TimeSplitters (USA) v2.00, timer/timers.c. */
/**
 * Removes every timer.
 * @behavior Sets numtimers to 0. No callbacks run.
 */
void timerRestart(void)
{
	numtimers = 0;
}

/**
 * Resets the timer module for a new level.
 * @behavior Calls timerRestart.
 */
void timerReset(void)
{
	timerRestart();
}

/* Schedule the callback pointer copy ahead of the argument and frame stores. */
__asm__(".macro sw reg,slot\n"
	".purgem sw\n"
	"sw \\reg,\\slot\n"
	".macro sw arg,where\n"
	".purgem sw\n"
	".macro sw frame,field\n"
	".purgem sw\n"
	".macro daddu dest,src,zero\n"
	".purgem daddu\n"
	"daddu \\dest,\\src,\\zero\n"
	"sw \\arg,\\where\n"
	"sw \\frame,\\field\n"
	".endm\n.endm\n.endm\n.endm");

/**
 * Starts a one shot or repeating timer.
 * @behavior Appends to timers, stamps it with gameframe and converts the time to frames at 60 per
 *   second (50 in EU).
 * @param type 0 fires once, 1 repeats.
 * @param arg Argument passed to the callback.
 * @param func Callback run when the timer fires. MUST NOT be null.
 * @param time Delay or period in seconds.
 * @return The timer index, or -1 when all 75 slots are used. The index changes when another timer
 *   is released.
 * @note The empty asm statement pins register use for the original codegen.
 */
int timerNew(int type, int arg, void (*func)(int), float time)
{
	if (numtimers >= 75)
		return -1;

	timers[numtimers].type = type;
	timers[numtimers].arg = arg;
	timers[numtimers].frame = gameframe;
	__asm__("" : : : "$4");
	timers[numtimers].func = func;
	switch (type) {
	case 0:
		timers[numtimers].count = time * TIMER_FPS;
		break;
	case 1:
		timers[numtimers].count = 0;
		timers[numtimers].time = time * TIMER_FPS;
		break;
	}
	return numtimers++;
}

/**
 * Advances the timers and fires the ones that are due.
 * @behavior Adds the gameframe change since the last tick to each timer and calls the callbacks
 *   that are due. A repeating timer keeps its overshoot and fires at most once per tick. Then
 *   releases finished one shot timers.
 */
void timerTick(void)
{
	int i;
	int delta;
	for (i = 0; i < numtimers; i++) {
		int last = timers[i].frame;
		timers[i].frame = gameframe;
		delta = gameframe - last;
		switch (timers[i].type) {
		case 0:
			timers[i].count -= delta;
			if ((float)timers[i].count <= 0.0f) {
				timers[i].func(timers[i].arg);
				timers[i].type = 2;
			}
			break;
		case 1:
			timers[i].count += delta;
			if (timers[i].time <= (float)timers[i].count) {
				timers[i].func(timers[i].arg);
				timers[i].count = (float)timers[i].count - timers[i].time;
			}
			break;
		}
	}
	for (i = numtimers - 1; i >= 0; i--) {
		if (timers[i].type == 2) {
			timerRelease(i);
		}
	}
}

/**
 * Ends the timer module.
 * @behavior Does nothing.
 */
void timerEnd(void)
{
}

#include "../../include/timers_layout.h"

/**
 * Frees a timer slot.
 * @behavior Copies the last timer into the slot and decrements numtimers.
 * @param idx Timer index, 0 to numtimers minus 1.
 * @hazard idx is not range checked.
 */
void timerRelease(int idx) {
    if (idx != numtimers - 1) {
        ((TimerBytes *)timers)[idx] = ((TimerBytes *)timers)[numtimers - 1];
    }
    numtimers--;
}
