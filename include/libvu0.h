#ifndef LIBVU0_H
#define LIBVU0_H

void sceVu0MulMatrix(float (*out)[4], float (*a)[4], float (*b)[4]);
void sceVu0TransposeMatrix(float (*out)[4], float (*in)[4]);
void sceVu0InversMatrix(float (*out)[4], float (*in)[4]);
void sceVu0CopyMatrix(float (*out)[4], float (*in)[4]);
void sceVu0UnitMatrix(float (*out)[4]);
void _sceVu0ecossin(void);
void sceVpu0Reset(void);

extern const unsigned int vifInit[8] __asm__("init_vif_regs.126");

typedef float Vector[4];

extern Vector S5432;

#endif
