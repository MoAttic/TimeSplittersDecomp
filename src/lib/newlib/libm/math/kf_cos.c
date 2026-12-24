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

#define SET_FLOAT_WORD(d, i) \
	do { \
		FloatShape shape; \
		shape.word = (i); \
		(d) = shape.value; \
	} while (0)

static const float one __attribute__((section(".rodata"))) = 1.0000000000e+00f;
static const float C1 __attribute__((section(".rodata"))) = 4.1666667908e-02f;
static const float C2 __attribute__((section(".rodata"))) = -1.3888889225e-03f;
static const float C3 __attribute__((section(".rodata"))) = 2.4801587642e-05f;
static const float C4 __attribute__((section(".rodata"))) = -2.7557314297e-07f;
static const float C5 __attribute__((section(".rodata"))) = 2.0875723372e-09f;
static const float C6 __attribute__((section(".rodata"))) = -1.1359647598e-11f;

/**
 * Cosine kernel for an angle already reduced to about [-pi/4, pi/4].
 * @behavior Evaluates a minimax polynomial in x*x with coefficients C1 to C6 and corrects for the tail y. When
 *     |x| < 2^-27 it returns 1. When |x| < 0.3 it returns 1 - (x*x/2 - (z*r - x*y)). Above that it first subtracts
 *     a term qx (|x|/4, or 0.28125 when |x| > 0.78125) from both 1 and x*x/2 to limit rounding error. It writes no
 *     memory.
 * @param x the reduced angle in radians. Callers MUST pass a magnitude of at most about pi/4
 * @param y the tail of x, so the angle is x + y. Callers MUST pass 0 when there is no tail
 * @return cos(x + y)
 */
float __kernel_cosf(float x, float y)
{
	float a, hz, z, r, qx;
	int ix;

	GET_FLOAT_WORD(ix, x);
	ix &= 0x7fffffff;
	if (ix < 0x32000000) {
		if ((int)x == 0)
			return one;
	}
	z = x * x;
	r = z * (C1 + z * (C2 + z * (C3 + z * (C4 + z * (C5 + z * C6)))));
	if (ix < 0x3e99999a)
		return one - (0.5f * z - (z * r - x * y));
	else {
		if (ix > 0x3f480000) {
			qx = 0.28125f;
		} else {
			SET_FLOAT_WORD(qx, ix - 0x01000000);
		}
		hz = 0.5f * z - qx;
		a = one - qx;
		return a - (hz - (z * r - x * y));
	}
}
