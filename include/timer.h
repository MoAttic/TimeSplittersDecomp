#ifndef TIMER_H
#define TIMER_H

void timeMake(void);
void timeTickRetrace(void);
float timeGet(void);
void timeTickStart(void);
void timePause(int p);
int timeGetPause(void);
void timeTickEnd(void);

#endif
