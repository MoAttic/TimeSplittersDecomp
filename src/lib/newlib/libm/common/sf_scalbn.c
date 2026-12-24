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

static const float two25
	__attribute__((section(".rodata"))) = 3.355443200e+07;
static const float twom25
	__attribute__((section(".rodata"))) = 2.9802322388e-08;
static const float huge
	__attribute__((section(".rodata"))) = 1.0e+30;
static const float tiny
	__attribute__((section(".rodata"))) = 1.0e-30;

/**
 * Multiplies a float by a power of two by editing its exponent field.
 *
 * @behavior Computes `x * 2^n`. Zeros return unchanged; infinities and NaNs return
 * `x + x`. Subnormal inputs are first scaled by 2^25. Overflow returns an
 * infinity and underflow a zero, both with the sign of `x`, produced by
 * products of 1e30 or of 1e-30. Subnormal results are built 2^25 high and
 * scaled down. A subnormal `x` with `n` below -50000 returns a tiny product
 * at once.
 * @param x any float
 * @param n power of two to apply; |n| above 50000 is treated as out of range
 * @return `x * 2^n`
 */
float scalbnf(float x, int n)
{
	int k, ix;

	GET_FLOAT_WORD(ix, x);
	k = (ix & 0x7f800000) >> 23;
	if (k == 0) {
		if ((ix & 0x7fffffff) == 0)
			return x;
		/* Normalize a subnormal input before adjusting its exponent. */
		x *= two25;
		GET_FLOAT_WORD(ix, x);
		k = ((ix & 0x7f800000) >> 23) - 25;
		if (n < -50000)
			return tiny * x;
	}
	if (k == 0xff)
		return x + x;
	k = k + n;
	if (k > 0xfe)
		return huge * copysignf(huge, x);
	if (k > 0) {
		SET_FLOAT_WORD(x, (ix & 0x807fffff) | (k << 23));
		return x;
	}
	if (k <= -25) {
		if (n > 50000)
			return huge * copysignf(huge, x);
		else
			return tiny * copysignf(tiny, x);
	}
	/* Build a normal value, then scale it into the subnormal range. */
	k += 25;
	SET_FLOAT_WORD(x, (ix & 0x807fffff) | (k << 23));
	return x * twom25;
}
