#ifndef PROFILE_H
#define PROFILE_H

void profileMake(void);
void profileRestart(void);
void profileReset(void);
void profileTick(void);
void profileSimpleTimeBar(int x, int y, unsigned int col, float a, float b);
void profileGfx(void);
void profileEnd(void);
void profileStartTiming(void);
void profileStopTiming(void);
float profileTimeGet(void);
void profileStart(int n, const char *name, unsigned int col);
void profileFinish(int n);
void profileTimeStart(int n);
void profileTimeEnd(int n);
void profileTimeBar(int x, int y, unsigned int col, float a, float b);

#endif
