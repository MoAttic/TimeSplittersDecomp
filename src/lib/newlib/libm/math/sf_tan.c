#include "../../../../../include/libm_math.h"

typedef union {
	float value;
	int word;
} FloatShape;

#define GET_FLOAT_WORD(i, d) \
	do { \
		FloatShape shape; \
		shape.value = (d); \
		(i) = shape.word; \
	} while (0)

float tanf(float x)
{
	float y[2], z = 0.0f;
	int n, ix;

	GET_FLOAT_WORD(ix, x);
	ix &= 0x7fffffff;
	if (ix <= 0x3f490fda)
		return __kernel_tanf(x, z, 1);
	else if (ix >= 0x7f800000)
		return x - x;
	else {
		n = __ieee754_rem_pio2f(x, y);
		return __kernel_tanf(y[0], y[1], 1 - ((n & 1) << 1));
	}
}
