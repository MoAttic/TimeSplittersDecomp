#include "../../../../../include/libm_common.h"

/**
 * Word-level access to the bit pattern of a binary32 value.
 *
 * @behavior Aliases a float with one 32-bit word: 1 sign bit, 8 exponent bits and
 * 23 mantissa bits.
 */
typedef union {
	/** The value seen as a float. */
	float value;
	/** The raw bits of `value`. */
	unsigned int word;
} ieee_float_shape_type;

#define GET_FLOAT_WORD(i,d) \
	do { \
		ieee_float_shape_type gf_u; \
		gf_u.value = (d); \
		(i) = gf_u.word; \
	} while (0)

/**
 * Tests whether a float is neither infinite nor NaN.
 *
 * @behavior Clears the sign bit, subtracts 0x7f800000 and returns the top bit of the
 * difference. Zeros and subnormals count as finite. No side effects.
 * @param x any float
 * @return 1 if `x` is finite, 0 for an infinity or a NaN
 */
int finitef(float x)
{
	int ix;

	GET_FLOAT_WORD(ix, x);
	ix &= 0x7fffffff;
	return (unsigned int)(ix - 0x7f800000) >> 31;
}
