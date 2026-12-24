#include "../../../../../include/libm_common.h"

/**
 * Word-level access to the bit pattern of a binary64 value.
 *
 * @behavior Aliases a double with two 32-bit words, low word first. `msw` holds the
 * sign, the 11 exponent bits and the top 20 mantissa bits.
 */
typedef union {
	/** The value seen as a double. */
	double value;
	/**
	 * The same storage seen as two words: `lsw` is the low 32 mantissa bits,
	 * `msw` is the sign, exponent and high 20 mantissa bits.
	 */
	struct {
		unsigned int lsw, msw;
	} parts;
} ieee_double_shape_type;

#define GET_HIGH_WORD(i,d) \
	do { \
		ieee_double_shape_type gh_u; \
		gh_u.value = (d); \
		(i) = gh_u.parts.msw; \
	} while (0)

/**
 * Tests whether a double is neither infinite nor NaN.
 *
 * @behavior Clears the sign of the high word, subtracts 0x7ff00000 and returns the top bit
 * of the difference. Zeros and subnormals count as finite. No side effects.
 * @param x any double
 * @return 1 if `x` is finite, 0 for an infinity or a NaN
 */
int finite(double x)
{
	int hx;

	GET_HIGH_WORD(hx, x);
	return (int)((unsigned int)((hx & 0x7fffffff) - 0x7ff00000) >> 31);
}
