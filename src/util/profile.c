/* TimeSplitters (USA) v2.00, util/profile.c. */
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

void profileMake(void)
{
}

void profileRestart(void)
{
	int i;
	for (i = 0; i < 20; i++) {
		profdata[i].active = 0;
		profdata[i].name = 0;
	}
}

void profileReset(void)
{
	profileRestart();
}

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

void profileGfx(void)
{
}

void profileEnd(void)
{
}

void profileStartTiming(void)
{
}

void profileStopTiming(void)
{
}

float profileTimeGet(void)
{
	return timeGet();
}

void profileStart(int n, const char *name, unsigned int col)
{
	profdata[n].active = 1;
	profdata[n].timing = 0;
	profdata[n].time = 0.0f;
	profdata[n].name = name;
	profdata[n].col = col;
}

void profileFinish(int n)
{
	profdata[n].active = 0;
}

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

void profileTimeEnd(int n)
{
	/* Unused, but its address keeps profdata itself in a register for the field addresses below. */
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
