#include "../../include/trig.h"
#include "../../include/libm_math.h"
float g_SinTable[2048] __attribute__((section(".data"))) = {0};

/**
 * Fills the 2048 entry sine table over one full turn.
 */
void trigMake(void)
{
	int i;

	for (i = 0; i < 2048; i++)
		g_SinTable[i] = sinf((float)i * (1.0f / 2048.0f) * 6.2831855f);
}
