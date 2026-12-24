#include "../../../../../include/libm_math.h"

/**
 * Overlay that reads or writes the IEEE 754 binary32 bit pattern of a float.
 * @behavior Both members share the same 32 bits of storage. A store to one member and a load of the other
 *     reinterprets the bits with no numeric conversion.
 */
typedef union {
	float value; /**< The number as a float. */
	int word;    /**< The same bits: sign in bit 31, biased exponent in bits 30 to 23, fraction below. */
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

/**
 * Sine kernel for an angle already reduced to about [-pi/4, pi/4].
 * @behavior Evaluates an odd minimax polynomial with coefficients S1 to S6. When |x| < 2^-27 it returns x
 *     unchanged, which keeps the sign of zero. When iy is 0 the tail y is not read. Otherwise y enters the
 *     correction term. It writes no memory.
 * @param x the reduced angle in radians. Callers MUST pass a magnitude of at most about pi/4
 * @param y the tail of x, so the angle is x + y. Callers MUST pass 0 when there is no tail
 * @param iy 0 when y is zero and MUST be ignored, nonzero to apply y
 * @return sin(x + y)
 */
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
