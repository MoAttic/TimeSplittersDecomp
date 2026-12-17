/* TimeSplitters (USA) v2.00, timer/timers.c. */
typedef struct {
	int type;
	int count;
	int frame;
	float time;
	int arg;
	void (*func)(int);
} Timer;

Timer timers[75] __attribute__((section(".data"))) = {{0}};
static int numtimers __attribute__((section(".sdata"))) = 0;

extern int gameframe;
void timerRelease(int idx);

#ifdef VERSION_EU
#define TIMER_FPS 50.0f
#else
#define TIMER_FPS 60.0f
#endif

void timerRestart(void)
{
	numtimers = 0;
}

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

void timerEnd(void)
{
}

typedef struct {
    unsigned char pad[24];
} TimerBytes;

void timerRelease(int idx) {
    if (idx != numtimers - 1) {
        ((TimerBytes *)timers)[idx] = ((TimerBytes *)timers)[numtimers - 1];
    }
    numtimers--;
}
