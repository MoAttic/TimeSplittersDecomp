#ifndef WEATHER_H
#define WEATHER_H

void weatherPreload(void);
void weatherRestart(void);
void weatherReset(void);
#ifndef VERSION_US_1_1
void weatherSet(void);
void weatherGetWindAtPosition(float *pos, int unused, float *out);
float weatherCalcWindStrengthInDir(float *pos, int unused, float *dir);
void weatherTick(void);
#endif
void weatherGfx(void);

#endif
