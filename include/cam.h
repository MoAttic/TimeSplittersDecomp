#ifndef CAM_H
#define CAM_H

#include "cam_layout.h"

void camRestart(void);
void camReset(void);
void camEnd(void);
void camSetMode(int mode);
int camGetMode(void);
void camTick(void);

extern const CamVec camUp;
extern int cammode;
extern float flexcam[];
extern int mnum;
extern float viewprop_dirx;
extern float viewprop_diry;
extern float viewprop_dist;
extern float viewprop_height;
extern int viewprop_mode;
extern float viewprop_side;

extern float near;
extern float far;
extern CamVec lastcampos;
extern CamVec lastproppos;

extern CamPlayer *camCurrentplayer __asm__("currentplayer");

#endif
