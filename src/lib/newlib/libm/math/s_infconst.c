/* TimeSplitters (USA) v2.00, lib/newlib/libm/math/s_infconst.c. */
#include "../../../../../include/libm_math.h"

/** Positive infinity, which the newlib math functions return on overflow. */
const double __infinity __attribute__((section(".rodata"))) =
	1.0 / 0.0;
