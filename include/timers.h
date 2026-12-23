#ifndef TIMERS_H
#define TIMERS_H

void timerRestart(void);
void timerReset(void);
int timerNew(int type, int arg, void (*func)(int), float time);
void timerTick(void);
void timerEnd(void);
void timerRelease(int idx);

#endif
