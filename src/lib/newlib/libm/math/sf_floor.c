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

static const float huge __attribute__((section(".rodata"))) = 1.0e30f;

/**
 * Largest integral float that is not greater than x.
 * @behavior Rounds toward negative infinity by editing the bit pattern. A value in (0, 1) gives +0, a value in
 *     (-1, 0) gives -1, and zeros keep their sign. An integral value and an infinity come back unchanged and a NaN
 *     stays NaN. It writes no memory.
 * @param x any float
 * @return x rounded down
 */
float floorf(float x)
{
	int i0, j0;
	unsigned int i;

	GET_FLOAT_WORD(i0, x);
	j0 = ((i0 >> 23) & 0xff) - 0x7f;
	if (j0 < 23) {
		if (j0 < 0) {
			if (huge + x > 0.0f) {
				if (i0 >= 0)
					i0 = 0;
				else if (i0 & 0x7fffffff)
					i0 = 0xbf800000;
			}
		} else {
			i = 0x007fffff >> j0;
			if ((i0 & i) == 0)
				return x;
			if (huge + x > 0.0f) {
				if (i0 < 0)
					i0 += 0x00800000 >> j0;
				i0 &= ~i;
			}
		}
	} else {
		if (j0 == 0x80)
			return x + x;
		else
			return x;
	}
	SET_FLOAT_WORD(x, i0);
	return x;
}
