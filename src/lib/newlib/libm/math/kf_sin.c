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

static const float half __attribute__((section(".rodata"))) = 5.0000000000e-01f;
static const float S1 __attribute__((section(".rodata"))) = -1.6666667163e-01f;
static const float S2 __attribute__((section(".rodata"))) = 8.3333337680e-03f;
static const float S3 __attribute__((section(".rodata"))) = -1.9841270114e-04f;
static const float S4 __attribute__((section(".rodata"))) = 2.7557314297e-06f;
static const float S5 __attribute__((section(".rodata"))) = -2.5050759689e-08f;
static const float S6 __attribute__((section(".rodata"))) = 1.5896910177e-10f;

float __kernel_sinf(float x, float y, int iy)
{
	float z, r, v;
	int ix;

	GET_FLOAT_WORD(ix, x);
	ix &= 0x7fffffff;
	if (ix < 0x32000000) {
		if ((int)x == 0)
			return x;
	}
	z = x * x;
	v = z * x;
	r = S2 + z * (S3 + z * (S4 + z * (S5 + z * S6)));
	if (iy == 0)
		return x + v * (S1 + z * r);
	else
		return x - ((z * (half * y - v * r) - y) - v * S1);
}
