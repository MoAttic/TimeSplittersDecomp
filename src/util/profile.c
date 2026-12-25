#include "../../include/profile.h" /* TimeSplitters (USA) v2.00, util/profile.c. */
/**
 * One slot of the frame time profiler.
 *
 * @behavior profdata holds 20 slots. profileStart sets one up, profileTimeStart and profileTimeEnd
 *   add up the time of a span and profileTick clears the totals.
 * @invariant `active` is nonzero while the slot is in use.
 * @invariant `timing` is 1 between profileTimeStart and profileTimeEnd, else 0.
 * @invariant `time` is the accumulated time in frames. While timing it holds the total minus the
 *   start time.
 * @invariant `startTime` is the word at byte 12. This unit does not access it, and its name is
 *   inferred from its place before `endTime`.
 * @invariant `endTime` is the word at byte 16. This unit does not access it.
 * @invariant `name` is the label of the slot. The pointer is kept, so the string MUST outlive the
 *   slot.
 * @invariant `col` is the bar color given to profileStart.
 */
typedef struct {
	/** Nonzero when the slot is in use. */
	int active;
	/** 1 between profileTimeStart and profileTimeEnd. */
	int timing;
	/** Accumulated time in frames. */
	float time;
	/** Not accessed in this unit; presumably the start of the timed span. */
	int startTime;
	/** Not accessed in this unit. */
	int endTime;
	/** Label of the slot, borrowed. */
	const char *name;
	/** Bar colour. */
	unsigned int col;
} Profile;
#include "../../include/dl.h"
#include "../../include/timer.h"


Profile profdata[20] __attribute__((section(".data"))) = {{0}};
int profilenumtiming __attribute__((section(".sdata"))) = 0;

/**
 * Holds the place of profiler setup.
 *
 * @behavior Does nothing.
 */
void profileMake(void)
{
}

/**
 * Clears all profile slots.
 *
 * @behavior Marks the 20 slots inactive and drops their names.
 */
void profileRestart(void)
{
	int i;
	for (i = 0; i < 20; i++) {
		profdata[i].active = 0;
		profdata[i].name = 0;
	}
}

/**
 * Resets the profiler.
 *
 * @behavior Calls profileRestart.
 */
void profileReset(void)
{
	profileRestart();
}

/**
 * Zeroes the accumulated time of each active slot for a new tick.
 *
 * @behavior Writes 0 to the time of every active slot among the 20.
 */
void profileTick(void)
{
	Profile *entry = profdata;
	do {
		if (entry->active) {
			entry->time = 0.0f;
		}
		entry++;
	} while ((int)entry < (int)(profdata + 20));
}

/**
 * Draws one time bar on a two frame scale with a marker.
 *
 * @behavior Draws tick marks every 0.1 units and posts at 0, 1 and 2, then a bar from 0 to a, and
 *   a marker at b when a is less than b. One unit is 240 pixels.
 * @param x Left edge of the scale in pixels.
 * @param y Top edge in pixels.
 * @param col Bar color.
 * @param a Length of the bar in frames, capped at 2.
 * @param b Marker time in frames. It is not capped.
 */
void profileSimpleTimeBar(int x, int y, unsigned int col, float a, float b)
{
	float f, c;
	int i, px;
	for (f = 0.0f; f <= 2.0f; f += 0.1f) {
		px = x + (int)(f * 240.0f);
		dlFillRectangle(px, y, px, y + 8, 0x7f7f7fff);
	}
	for (i = 0; i < 3; i++) {
		dlFillRectangle(x + i * 240 - 1, y - 1, x + i * 240 + 1, y + 9, 0x7f);
		dlFillRectangle(x + i * 240, y, x + i * 240, y + 8, -129);
	}
	c = (a <= 2.0f) ? a : 2.0f;
	dlFillRectangle(x, y + 2, x + (int)(c * 240.0f), y + 6, col);
	if (a < b) {
		dlFillRectangle(x + (int)(b * 240.0f), y, x + 1 + (int)(b * 240.0f), y + 8, 0x7f7f7fff);
	}
}

/**
 * Holds the place of the profiler display.
 *
 * @behavior Does nothing.
 */
void profileGfx(void)
{
}

/**
 * Holds the place of profiler shutdown.
 *
 * @behavior Does nothing.
 */
void profileEnd(void)
{
}

/**
 * Holds the place of starting the timing hardware.
 *
 * @behavior Does nothing.
 */
void profileStartTiming(void)
{
}

/**
 * Holds the place of stopping the timing hardware.
 *
 * @behavior Does nothing.
 */
void profileStopTiming(void)
{
}

/**
 * Reads the profiler clock.
 *
 * @behavior Calls timeGet.
 * @return The current time in frames.
 */
float profileTimeGet(void)
{
	return timeGet();
}

/**
 * Sets up a profile slot with a label and color.
 *
 * @behavior Marks the slot active and not timing, zeroes its time and stores the name and color.
 * @param n Slot index, 0 through 19. It is not checked.
 * @param name Label. The pointer is kept, not copied.
 * @param col Bar color.
 */
void profileStart(int n, const char *name, unsigned int col)
{
	profdata[n].active = 1;
	profdata[n].timing = 0;
	profdata[n].time = 0.0f;
	profdata[n].name = name;
	profdata[n].col = col;
}

/**
 * Retires a profile slot.
 *
 * @behavior Marks the slot inactive.
 * @param n Slot index, 0 through 19.
 */
void profileFinish(int n)
{
	profdata[n].active = 0;
}

/**
 * Starts timing into a profile slot.
 *
 * @behavior Raises the count of timing slots, activates an inactive slot as "untitled", and
 *   subtracts the current time from its total.
 * @param n Slot index, 0 through 19. Each call MUST be matched by profileTimeEnd on the same
 *   slot.
 */
void profileTimeStart(int n)
{
	if (!profilenumtiming) {
		profileStartTiming();
	}
	profilenumtiming++;
	if (!profdata[n].active) {
		profileStart(n, "untitled", 0xff00007f);
	}
	profdata[n].timing = 1;
	profdata[n].time -= profileTimeGet();
}

/**
 * Stops timing into a profile slot.
 *
 * @behavior Lowers the count of timing slots and adds the current time to the total, adding 128
 *   frames when the timer wrapped and left it negative.
 * @param n Slot index, 0 through 19, started with profileTimeStart.
 */
void profileTimeEnd(int n)
{
	/* Unused, but its address keeps profdata itself in a for the field addresses below. */
	Profile *p = &profdata[n];
	int *t = &profdata[n].timing;
	profilenumtiming--;
	if (!profilenumtiming) {
		profileStopTiming();
	}
	*t = 0;
	profdata[n].time += profileTimeGet();
	if (profdata[n].time < 0.0f) {
		profdata[n].time += 128.0f;
	}
}

/**
 * Draws a bar for one timed span on a two frame scale.
 *
 * @behavior Draws tick marks every 0.1 units and posts at 0, 1 and 2, then a bar from a to b. One
 *   unit is 240 pixels.
 * @param x Left edge of the scale in pixels.
 * @param y Top edge in pixels.
 * @param col Bar color.
 * @param a Start time in frames, capped at 2.
 * @param b End time in frames, capped at 2.
 */
void profileTimeBar(int x, int y, unsigned int col, float a, float b)
{
	float f;
	int i, px;
	for (f = 0.0f; f <= 2.0f; f += 0.1f) {
		px = x + (int)(f * 240.0f);
		dlFillRectangle(px, y, px, y + 8, 0x7f7f7fff);
	}
	for (i = 0; i < 3; i++) {
		dlFillRectangle(x + i * 240 - 1, y - 1, x + i * 240 + 1, y + 9, 0x7f);
		dlFillRectangle(x + i * 240, y, x + i * 240, y + 8, -129);
	}
	a = (a <= 2.0f) ? a : 2.0f;
	b = (b <= 2.0f) ? b : 2.0f;
	dlFillRectangle(x + (int)(a * 240.0f), y + 2, x + (int)(b * 240.0f), y + 6, col);
}

