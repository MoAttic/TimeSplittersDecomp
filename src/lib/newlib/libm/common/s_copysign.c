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

#define SET_HIGH_WORD(d,v) \
	do { \
		ieee_double_shape_type sh_u; \
		sh_u.value = (d); \
		sh_u.parts.msw = (v); \
		(d) = sh_u.value; \
	} while (0)

/**
 * Combines the magnitude of one double with the sign of another.
 *
 * @behavior Replaces bit 63 of `x` with bit 63 of `y` and keeps every other bit of `x`.
 * Zeros, infinities and NaNs are handled by their bits alone. No side effects.
 * @param x source of the magnitude, any double
 * @param y source of the sign bit, any double
 * @return `x` with the sign of `y`
 */
double copysign(double x, double y)
{
	unsigned int hx, hy;

	GET_HIGH_WORD(hx, x);
	GET_HIGH_WORD(hy, y);
	SET_HIGH_WORD(x, (hx & 0x7fffffff) | (hy & 0x80000000));
	return x;
}
