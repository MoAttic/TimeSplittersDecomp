#include "../../include/view.h"
typedef struct { float x, y, z; } Vec3;
#include "../../include/fx.h"
#include "../../include/joy.h"

#include "../../include/memdb.h"
#include "../../include/matrix.h"
float view_campos[4] = { 0, 0, 0, 0 };
float view_camdir[4] = { 0, 0, 1.0f, 0 };
float view_angx __attribute__((section(".sdata"))) = 0;
float view_angy __attribute__((section(".sdata"))) = 0;
void *viewmatrix __attribute__((section(".sdata"))) = 0;

static const Vec3 upvec = { 0, 1.0f, 0 };

/**
 * Updates the free fly debug view from local pad 0.
 * @behavior Turns view_angx and view_angy with the pad axes, rebuilds view_camdir, moves
 *   view_campos forward on x and z and, with buttons 0x40 and 0x10, up and down on y. Allocates
 *   viewmatrix with memdbAlloc and fills it with a look at matrix using the world up vector.
 * @note Pitch is not clamped. The viewmatrix pointer is only valid while its scratch buffer lasts.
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
