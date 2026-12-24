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

#define SET_FLOAT_WORD(d,i) \
	do { \
		ieee_float_shape_type sf_u; \
		sf_u.word = (i); \
		(d) = sf_u.value; \
	} while (0)

/**
 * Combines the magnitude of one float with the sign of another.
 *
 * @behavior Replaces bit 31 of `x` with bit 31 of `y` and keeps every other bit of `x`.
 * Zeros, infinities and NaNs are handled by their bits alone. No side effects.
 * @param x source of the magnitude, any float
 * @param y source of the sign bit, any float
 * @return `x` with the sign of `y`
 */
float copysignf(float x, float y)
{
	unsigned int ix, iy;

	GET_FLOAT_WORD(ix, x);
	GET_FLOAT_WORD(iy, y);
	SET_FLOAT_WORD(x, (ix & 0x7fffffff) | (iy & 0x80000000));
	return x;
}
