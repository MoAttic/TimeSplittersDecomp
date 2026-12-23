#ifndef VIEW_H
#define VIEW_H

extern float view_campos[4];
extern float view_camdir[4];
extern float view_angx;
extern float view_angy;
extern void *viewmatrix;

void viewTick(void);

#endif
