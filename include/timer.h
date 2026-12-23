#ifndef TIMER_H
#define TIMER_H

void timeMake(void);
void timeTickRetrace(void);
float timeGet(void);
void timeTickStart(void);
void timePause(int p);
int timeGetPause(void);
void timeTickEnd(void);
void gameAssertFail(void);

extern int framenum;
extern float tickframesf;
extern float updateframesf;
extern int updateframesi;

#endif
