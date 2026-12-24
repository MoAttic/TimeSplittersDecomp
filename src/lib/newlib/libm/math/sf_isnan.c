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

/**
 * Tests a float for NaN with integer operations only.
 * @behavior Takes the sign of the infinity pattern minus the bits of x without the sign. It raises no floating
 *     point exception and writes no memory.
 * @param x any float
 * @return 1 when x is a NaN, else 0
 */
int isnanf(float x)
{
	int ix;

	GET_FLOAT_WORD(ix, x);
	ix &= 0x7fffffff;
	ix = 0x7f800000 - ix;
	return (int)((unsigned int)ix >> 31);
}
