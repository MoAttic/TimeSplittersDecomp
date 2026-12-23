#ifndef CAM_H
#define CAM_H

void camRestart(void);
void camReset(void);
void camEnd(void);
void camSetMode(int mode);
int camGetMode(void);
void camTick(void);

#endif
