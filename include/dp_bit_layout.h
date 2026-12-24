#ifndef DP_BIT_LAYOUT_H
#define DP_BIT_LAYOUT_H

/**
 * Unpacked double-precision number used by the software floating point routines.
 * @behavior __unpack_d fills one from a double, the arithmetic helpers combine them, and __pack_d converts back.
 * Instances are stack locals apart from the static not_number result.
 * @note exponent and fraction are not written when unpacking zero or infinity. A zero exponent field is unpacked as
 * zero, so denormal inputs are flushed.
 */
typedef struct {
	/** 0 signalling NaN, 1 quiet NaN, 2 zero, 3 finite number, 4 infinity. */
	unsigned int category;
	/** 1 for negative, 0 for positive. */
	int sign;
	/** Unbiased binary exponent. */
	int exponent;
	/** For numbers, the mantissa with the implicit one at bit 60 (8 low guard bits); for NaN, the raw 52-bit payload. */
	unsigned long long fraction;
} parts;

#endif
