#include "../../include/view.h"
typedef struct { float x, y, z; } Vec3;
extern void *memset(void *p, int c, int n);
extern int joyBut(int pad);
extern float joyGetAxis(int pad, int axis);
extern void *memdbAlloc(int n);
extern void matrixRotX(float *m, float a);
extern void matrixRotY(float *m, float a);
extern void matrixVecMulAligned(float *m, float *v);
extern void matrixLookAt(void *dst, float *eye, float *at, void *up);
float view_campos[4] = { 0, 0, 0, 0 };
float view_camdir[4] = { 0, 0, 1.0f, 0 };
float view_angx __attribute__((section(".sdata"))) = 0;
float view_angy __attribute__((section(".sdata"))) = 0;
void *viewmatrix __attribute__((section(".sdata"))) = 0;

static const Vec3 upvec = { 0, 1.0f, 0 };

/**
 * Updates the free view camera each frame from the pad buttons, using the world up vector.
 */
void viewTick(void)
{
	float at[3];
	Vec3 up;
	float m[16];
	int but;

	memset(at, 0, 12);
	up = upvec;
	but = joyBut(0);
	viewmatrix = memdbAlloc(64);
	view_angx += joyGetAxis(0, 0) * 4.0f;
	view_angy += joyGetAxis(0, 3) * -4.0f;
	view_camdir[0] = 0;
	view_camdir[1] = 0;
	view_camdir[2] = 1.0f;
	matrixRotX(m, view_angy * 3.1415927f / 180.0f);
	matrixVecMulAligned(m, view_camdir);
	matrixRotY(m, view_angx * 3.1415927f / 180.0f);
	matrixVecMulAligned(m, view_camdir);
	view_campos[0] += view_camdir[0] * joyGetAxis(0, 1);
	view_campos[2] += view_camdir[2] * joyGetAxis(0, 1);
	if (but & 0x40)
		view_campos[1] += 0.2f;
	if (but & 0x10)
		view_campos[1] -= 0.2f;
	at[0] = view_campos[0] + view_camdir[0];
	at[1] = view_campos[1] + view_camdir[1];
	at[2] = view_campos[2] + view_camdir[2];
	matrixLookAt(viewmatrix, view_campos, at, &up);
}

/* The program pads the end of the unit to eight bytes. */
__asm__(".text\n.align 3");
