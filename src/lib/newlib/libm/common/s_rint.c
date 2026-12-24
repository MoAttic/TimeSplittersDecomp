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

#define EXTRACT_WORDS(ix0,ix1,d) \
	do { \
		ieee_double_shape_type ew_u; \
		ew_u.value = (d); \
		(ix0) = ew_u.parts.msw; \
		(ix1) = ew_u.parts.lsw; \
	} while (0)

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

#define INSERT_WORDS(d,ix0,ix1) \
	do { \
		ieee_double_shape_type iw_u; \
		iw_u.parts.msw = (ix0); \
		iw_u.parts.lsw = (ix1); \
		(d) = iw_u.value; \
	} while (0)

static const double TWO52[2] __attribute__((section(".rodata"))) = {
	4.50359962737049600000e+15, -4.50359962737049600000e+15
};

/**
 * Rounds a double to an integral value, keeping its floating-point type.
 *
 * @behavior Folds the discarded bits into a sticky bit, then adds and subtracts 2^52 with
 * the sign of `x`, so the addition's rounding mode applies (ties to even under
 * round-to-nearest). Below magnitude 1 the sign of `x` is restored on the
 * result. Zeros and integral values return unchanged; infinities and NaNs
 * return `x + x`.
 * @note A volatile local is never accessed. It only reserves the stack slot of
 * the original frame.
 * @param x any double
 * @return `x` rounded to an integral value
 */
double rint(double x)
{
	int i0, j0, sx;
	unsigned int i, i1;
	double t;
	double w;
	/* Never accessed: the original frame reserves this stack slot. */
	volatile double unused;

	EXTRACT_WORDS(i0, i1, x);
	sx = (i0 >> 31) & 1;
	j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
	if (j0 < 20) {
		if (j0 < 0) {
			if (((i0 & 0x7fffffff) | i1) == 0)
				return x;
			/* Keep a sticky bit for fractions below one and restore the sign after rounding. */
			i1 |= (i0 & 0x0fffff);
			i0 &= 0xfffe0000;
			i0 |= ((i1 | -i1) >> 12) & 0x80000;
			SET_HIGH_WORD(x, i0);
			w = TWO52[sx] + x;
			t = w - TWO52[sx];
			GET_HIGH_WORD(i0, t);
			SET_HIGH_WORD(t, (i0 & 0x7fffffff) | (sx << 31));
			return t;
		} else {
			i = 0x000fffff >> j0;
			if (((i0 & i) | i1) == 0)
				return x;
			i >>= 1;
			if (((i0 & i) | i1) != 0) {
				if (j0 == 19)
					i1 = 0x40000000;
				else
					i0 = (i0 & ~i) | (0x20000 >> j0);
			}
		}
	} else if (j0 > 51) {
		if (j0 == 0x400)
			return x + x;
		else
			return x;
	} else {
		i = (unsigned int)0xffffffff >> (j0 - 20);
		if ((i1 & i) == 0)
			return x;
		i >>= 1;
		if ((i1 & i) != 0)
			i1 = (i1 & ~i) | (0x40000000 >> (j0 - 20));
	}
	/* Adding and subtracting signed 2^52 rounds the adjusted mantissa. */
	INSERT_WORDS(x, i0, i1);
	w = TWO52[sx] + x;
	return w - TWO52[sx];
}
