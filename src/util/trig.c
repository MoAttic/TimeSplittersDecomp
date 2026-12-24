#include "../../include/trig.h"
#include "../../include/libm_math.h"
float g_SinTable[2048] __attribute__((section(".data"))) = {0};

/**
 * Fills the sine lookup table.
 *
 * @behavior Writes sin of 2048 evenly spaced angles over one full turn to g_SinTable.
 */
void trigMake(void)
{
	int i;

	for (i = 0; i < 2048; i++)
		g_SinTable[i] = sinf((float)i * (1.0f / 2048.0f) * 6.2831855f);
}
