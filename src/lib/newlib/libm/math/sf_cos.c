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

static const float one __attribute__((section(".rodata"))) = 1.0f;

/**
 * Cosine of a float angle in radians.
 * @behavior When |x| is at most about pi/4 it calls __kernel_cosf directly. Otherwise __ieee754_rem_pio2f
 *     reduces the angle and the quadrant selects the sine or cosine kernel and the sign. An infinity or a NaN
 *     gives NaN through x - x. It writes no memory.
 * @param x the angle in radians
 * @return cos(x)
 */
float cosf(float x)
{
	float y[2], z = 0.0f;
	int n, ix;

	GET_FLOAT_WORD(ix, x);
	ix &= 0x7fffffff;
	if (ix <= 0x3f490fd8)
		return __kernel_cosf(x, z);
	else if (ix >= 0x7f800000)
		return x - x;
	else {
		n = __ieee754_rem_pio2f(x, y);
		switch (n & 3) {
		case 0:
			return __kernel_cosf(y[0], y[1]);
		case 1:
			return -__kernel_sinf(y[0], y[1], 1);
		case 2:
			return -__kernel_cosf(y[0], y[1]);
		default:
			return __kernel_sinf(y[0], y[1], 1);
		}
	}
}
