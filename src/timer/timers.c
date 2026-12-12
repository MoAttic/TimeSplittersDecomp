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

void timerRestart(void)
{
	numtimers = 0;
}

void timerReset(void)
{
	timerRestart();
}

__asm__(".include \"asm/fn/timerNew.s\"");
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
