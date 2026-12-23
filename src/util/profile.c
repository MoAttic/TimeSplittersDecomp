#include "../../include/profile.h" /* TimeSplitters (USA) v2.00, util/profile.c. */
typedef struct {
	int active;
	int timing;
	float time;
	int unk0c;
	int unk10;
	const char *name;
	unsigned int col;
} Profile;

extern float timeGet(void);
extern void dlFillRectangle(int x0, int y0, int x1, int y1, int col);

Profile profdata[20] __attribute__((section(".data"))) = {{0}};
int profilenumtiming __attribute__((section(".sdata"))) = 0;

/**
 * Creates the profiler. Does nothing.
 */
void profileMake(void)
{
}

/**
 * Clears the 20 profile slots.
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
 * Resets the profiler, the same as a restart.
 */
void profileReset(void)
{
	profileRestart();
}

/**
 * Updates every active profile slot once per tick.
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
 * Draws a time bar with a flat color.
 *
 * @param x Left edge.
 * @param y Top edge.
 * @param col Bar color.
 * @param a Time of the bar start.
 * @param b Time of the bar end.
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
 * Draws the profiler display. Does nothing.
 */
void profileGfx(void)
{
}

/**
 * Ends the profiler. Does nothing.
 */
void profileEnd(void)
{
}

/**
 * Starts the timing hardware. Does nothing.
 */
void profileStartTiming(void)
{
}

/**
 * Stops the timing hardware. Does nothing.
 */
void profileStopTiming(void)
{
}

/**
 * Reads the current time.
 *
 * @return The time from timeGet.
 */
float profileTimeGet(void)
{
	return timeGet();
}

/**
 * Activates a profile slot with a name and color.
 *
 * @param n Slot index.
 * @param name Label of the slot.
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
 * Deactivates a profile slot.
 *
 * @param n Slot index.
 */
void profileFinish(int n)
{
	profdata[n].active = 0;
}

/**
 * Starts timing a profile slot, and starts the timer when no slot is timing.
 *
 * @param n Slot index.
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
 * Stops timing a profile slot.
 *
 * @param n Slot index.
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
 * Draws a time bar for a profile slot.
 *
 * @param x Left edge.
 * @param y Top edge.
 * @param col Bar color.
 * @param a Time of the bar start.
 * @param b Time of the bar end.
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

__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
__asm__(".pushsection .rodata,\"a\",@progbits\n\t.p2align 3\n\t.popsection");
