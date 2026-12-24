#include "../../../include/fp_bit.h"

#if defined(VERSION_US_2_0)
#define _fpadd_parts _fpadd_parts__002e3c08
#elif defined(VERSION_US_1_1)
#define _fpadd_parts _fpadd_parts__002df718
#elif defined(VERSION_EU)
#define _fpadd_parts _fpadd_parts__002e3f88
#endif

static fpBitParts not_number __attribute__((section(".bss"))) = {0};

/**
 * Overlay of one IEEE 754 binary32 and its bit fields.
 * @behavior Lets the soft-float routines read and write the encoding without arithmetic on it. The
 * layout is little endian: fraction lowest, sign highest.
 */
typedef union {
	/** The number as the FPU type. */
	float value;
	/** The same storage split into encoding fields. */
	struct {
		/** Stored significand, 23 bits, without the implicit leading one. */
		unsigned int fraction : 23;
		/** Biased exponent, 8 bits; 0 is zero or denormal, all ones is infinity or NaN. */
		unsigned int exponent : 8;
		/** Sign bit; 1 is negative. */
		unsigned int sign : 1;
	} bits;
} packed_float;

/**
 * Test for the zero class.
 * @behavior True when the category is zero (2). The sign is not examined.
 * @param a Unpacked number; MUST NOT be NULL.
 * @return 1 for a zero of either sign, otherwise 0.
 */
static inline int is_zero(const fpBitParts *a)
{
	return a->category == 2;
}

/**
 * Test for either NaN class.
 * @behavior True for signaling (category 0) and quiet (category 1) NaN.
 * @param a Unpacked number; MUST NOT be NULL.
 * @return 1 for a NaN, otherwise 0.
 */
static inline int is_nan(const fpBitParts *a)
{
	return a->category < 2;
}

/**
 * Test for the infinity class.
 * @behavior True when the category is infinity (4). The sign is not examined.
 * @param a Unpacked number; MUST NOT be NULL.
 * @return 1 for an infinity of either sign, otherwise 0.
 */
static inline int is_infinite(const fpBitParts *a)
{
	return a->category == 4;
}

/**
 * Encode an unpacked number.
 * @behavior Builds the IEEE encoding from category, sign, exponent and fraction. Finite values
 * round to nearest even. Exponents above 127 give infinity. Exponents below -126 give a truncated
 * denormal. NaN gets the quiet marker bit set.
 * @param a Unpacked number; MUST NOT be NULL. A finite fraction SHOULD be normalized to [2^30,
 * 2^31). It is not modified.
 * @return The encoded float.
 * @note The quiet marker is bit 20 of the stored fraction, as in the unpacker, not the top
 * fraction bit 22.
 */
float __pack_f(fpBitParts *a)
{
	packed_float result;
	unsigned int fraction = a->fraction;
	int sign = a->sign, exponent = 0;

	if (is_nan(a)) {
		exponent = 255;
		fraction |= 0x100000;
	} else if (is_infinite(a)) {
		exponent = 255;
		fraction = 0;
	} else if (is_zero(a))
		fraction = 0;
	else if (fraction) {
		if (a->exponent < -126) {
			int shift = -126 - a->exponent;
			if (shift > 25)
				fraction = 0;
			else
				fraction >>= shift;
			fraction >>= 7;
		} else if (a->exponent > 127) {
			exponent = 255;
			fraction = 0;
		} else {
			exponent = a->exponent + 127;
			if ((fraction & 127) == 64) {
				if (fraction & 128)
					fraction += 64;
			} else
				fraction += 63;
			if (fraction >= 0x80000000U) {
				fraction >>= 1;
				exponent++;
			}
			fraction >>= 7;
		}
	}
	result.bits.fraction = fraction;
	result.bits.exponent = exponent;
	result.bits.sign = sign;
	return result.value;
}

/**
 * Decode an encoded number into its parts.
 * @behavior Writes category and sign. A finite value also gets an unbiased exponent and a fraction
 * with the implicit one at 2^30. A NaN keeps its stored fraction. Members that the category does
 * not use keep their old content.
 * @param value Number to read; MUST NOT be NULL.
 * @param out Destination; MUST NOT be NULL.
 * @note A zero exponent field always gives the zero class, so denormal inputs read as zero.
 */
void __unpack_f(const float *value, fpBitParts *out)
{
	packed_float x;
	unsigned int fraction, exponent;

	x.value = *value;
	fraction = x.bits.fraction;
	exponent = x.bits.exponent;
	out->sign = x.bits.sign;
	if (!exponent)
		out->category = 2;
	else if (exponent == 255) {
		if (!fraction)
			out->category = 4;
		else {
			if (fraction & 0x100000)
				out->category = 1;
			else
				out->category = 0;
			out->fraction = fraction;
		}
	} else {
		out->exponent = exponent - 127;
		out->category = 3;
		out->fraction = (fraction << 7) | 0x40000000;
	}
}

/**
 * Add two unpacked numbers.
 * @behavior NaN inputs win, a before b. Infinities of opposite sign give the shared NaN. Otherwise
 * the exponents are aligned with a sticky bit, the signed fractions are summed and the sum is
 * normalized without final rounding.
 * @param a Left operand in unpacked form; MUST NOT be NULL.
 * @param b Right operand in unpacked form; MUST NOT be NULL.
 * @param result Storage for a computed sum; MUST NOT be NULL.
 * @return A pointer to a, b, result or the static NaN, whichever holds the sum. The caller MUST
 * read through this pointer.
 */
fpBitParts *_fpadd_parts(fpBitParts *a, fpBitParts *b, fpBitParts *result)
{
	int ax, bx, gap;
	unsigned int af, bf;

	if (is_nan(a))
		return a;
	if (is_nan(b))
		return b;
	if (is_infinite(a)) {
		if (is_infinite(b) && a->sign != b->sign)
			return &not_number;
		return a;
	}
	if (is_infinite(b))
		return b;
	if (is_zero(b)) {
		if (is_zero(a)) {
			*result = *a;
			result->sign = a->sign & b->sign;
			return result;
		}
		return a;
	}
	if (is_zero(a))
		return b;

	ax = a->exponent;
	bx = b->exponent;
	af = a->fraction;
	bf = b->fraction;
	gap = ax - bx;
	if (gap < 0)
		gap = -gap;
	if (gap < 32) {
		while (ax > bx) {
			bx++;
			bf = (bf & 1) | (bf >> 1);
		}
		while (bx > ax) {
			af = (af & 1) | (af >> 1);
			ax++;
		}
	} else if (ax > bx)
		bf = 0;
	else {
		ax = bx;
		af = 0;
	}

	if (a->sign != b->sign) {
		int difference;
		if (a->sign) {
			difference = -af + bf;
		} else {
			difference = af - bf;
		}
		if (difference >= 0) {
			result->exponent = ax;
			result->fraction = difference;
			result->sign = 0;
		} else {
			result->sign = 1;
			result->exponent = ax;
			result->fraction = -difference;
		}
		while (result->fraction && result->fraction < 0x40000000) {
			result->fraction <<= 1;
			result->exponent--;
		}
	} else {
		result->sign = a->sign;
		result->exponent = ax;
		result->fraction = af + bf;
	}
	result->category = 3;
	if (result->fraction >= 0x80000000U) {
		result->fraction = (result->fraction & 1) | (result->fraction >> 1);
		result->exponent++;
	}
	return result;
}

/**
 * Add two numbers in software.
 * @behavior Unpacks both operands, adds them and encodes the sum.
 * @param x Left operand; any float bit pattern.
 * @param y Right operand; any float bit pattern.
 * @return x + y.
 */
float fpadd(float x, float y)
{
	fpBitParts a, b, result;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	return __pack_f(_fpadd_parts(&a, &b, &result));
}

/**
 * Subtract two numbers in software.
 * @behavior Flips the sign of the unpacked y, adds and encodes the result.
 * @param x Left operand; any float bit pattern.
 * @param y Right operand; any float bit pattern.
 * @return x - y.
 */
float fpsub(float x, float y)
{
	fpBitParts a, b, result;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	b.sign ^= 1;
	return __pack_f(_fpadd_parts(&a, &b, &result));
}

/**
 * Multiply two unpacked numbers.
 * @behavior Handles NaN, infinity and zero first; infinity times zero gives the shared NaN.
 * Otherwise forms the 64 bit product, normalizes it and rounds to nearest even.
 * @param a Left operand in unpacked form; MUST NOT be NULL.
 * @param b Right operand in unpacked form; MUST NOT be NULL.
 * @param result Storage for a computed product; MUST NOT be NULL.
 * @return A pointer to a, b, result or the static NaN, whichever holds the product.
 * @note A returned operand has its sign overwritten, so the inputs MAY be modified.
 */
static inline fpBitParts *multiply(fpBitParts *a, fpBitParts *b, fpBitParts *result)
{
	unsigned int low, high;

	if (is_nan(a)) {
		a->sign = a->sign != b->sign;
		return a;
	}
	if (is_nan(b)) {
		b->sign = a->sign != b->sign;
		return b;
	}
	if (is_infinite(a)) {
		if (is_zero(b))
			return &not_number;
		a->sign = a->sign != b->sign;
		return a;
	}
	if (is_infinite(b)) {
		if (is_zero(a))
			return &not_number;
		b->sign = a->sign != b->sign;
		return b;
	}
	if (is_zero(a)) {
		a->sign = a->sign != b->sign;
		return a;
	}
	if (is_zero(b)) {
		b->sign = a->sign != b->sign;
		return b;
	}

	{
		long long product = (unsigned long long)a->fraction * b->fraction;
		high = product >> 32;
		low = product;
	}

	result->exponent = a->exponent + b->exponent + 2;
	result->sign = a->sign != b->sign;
	while (high >= 0x80000000U) {
		int bit = high & 1;
		result->exponent++;
		if (bit) {
			low >>= 1;
			low |= 0x80000000U;
		}
		high >>= 1;
	}
	while (high < 0x40000000) {
		result->exponent--;
		high <<= 1;
		if (low & 0x80000000U)
			high |= 1;
		low <<= 1;
	}
	if ((high & 127) == 64) {
		if (high & 128)
			high += 64;
		else if (low)
			high += 64;
	}
	result->fraction = high;
	result->category = 3;
	return result;
}

/**
 * Multiply two numbers in software.
 * @behavior Unpacks both operands, multiplies them and encodes the product.
 * @param x Left operand; any float bit pattern.
 * @param y Right operand; any float bit pattern.
 * @return x * y.
 */
float fpmul(float x, float y)
{
	fpBitParts a, b, result;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	return __pack_f(multiply(&a, &b, &result));
}

/**
 * Divide one unpacked number by another.
 * @behavior Infinity over infinity and zero over zero give the shared NaN. A finite value over
 * infinity gives zero fraction and exponent; over zero gives infinity. Otherwise runs a restoring
 * division of one quotient bit per step and rounds to nearest even.
 * @param a Dividend, overwritten with the quotient; MUST NOT be NULL.
 * @param b Divisor; MUST NOT be NULL.
 * @return A pointer to a, b or the static NaN, whichever holds the quotient.
 * @note A finite value over infinity keeps the number category with a zero fraction, which encodes
 * as zero.
 */
static inline fpBitParts *divide(fpBitParts *a, fpBitParts *b)
{
	unsigned int bit, quotient, numerator, denominator;

	if (is_nan(a))
		return a;
	if (is_nan(b))
		return b;
	a->sign ^= b->sign;
	if (is_infinite(a) || is_zero(a))
		return a->category == b->category ? &not_number : a;
	if (is_infinite(b)) {
		a->fraction = 0;
		a->exponent = 0;
		return a;
	}
	if (is_zero(b)) {
		a->category = 4;
		return a;
	}
	a->exponent -= b->exponent;
	numerator = a->fraction;
	denominator = b->fraction;
	if (numerator < denominator) {
		numerator <<= 1;
		a->exponent--;
	}
	bit = 0x40000000;
	for (quotient = 0; bit; bit >>= 1) {
		if (numerator >= denominator) {
			quotient |= bit;
			numerator -= denominator;
		}
		numerator <<= 1;
	}
	if ((quotient & 127) == 64) {
		if (quotient & 128)
			quotient += 64;
		else if (numerator)
			quotient += 64;
	}
	a->fraction = quotient;
	return a;
}

/**
 * Divide two numbers in software.
 * @behavior Unpacks both operands, divides them and encodes the quotient.
 * @param x Left operand; any float bit pattern.
 * @param y Right operand; any float bit pattern.
 * @return x / y.
 */
float fpdiv(float x, float y)
{
	fpBitParts a, b;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	return __pack_f(divide(&a, &b));
}

/**
 * Order two unpacked numbers.
 * @behavior Compares class, then sign, exponent and fraction. Zeros compare equal regardless of
 * sign.
 * @param a Left operand in unpacked form; MUST NOT be NULL.
 * @param b Right operand in unpacked form; MUST NOT be NULL.
 * @return -1 when a is less, 0 when equal, 1 when greater. An unordered pair (either is NaN) also
 * gives 1.
 */
int __fpcmp_parts_f(fpBitParts *a, fpBitParts *b)
{
	if (is_nan(a) || is_nan(b))
		return 1;
	if (is_infinite(a)) {
		if (is_infinite(b))
			return b->sign - a->sign;
		return a->sign ? -1 : 1;
	}
	if (is_infinite(b))
		return b->sign ? 1 : -1;
	if (is_zero(a)) {
		if (is_zero(b))
			return 0;
		return b->sign == 0 ? -1 : 1;
	}
	if (is_zero(b))
		return a->sign ? -1 : 1;
	if (a->sign != b->sign)
		return a->sign ? -1 : 1;
	if (a->exponent > b->exponent)
		return a->sign ? -1 : 1;
	if (a->exponent < b->exponent)
		return a->sign ? 1 : -1;
	if (a->fraction > b->fraction)
		return a->sign ? -1 : 1;
	if (a->fraction < b->fraction)
		return a->sign ? 1 : -1;
	return 0;
}

/**
 * Order two numbers in software.
 * @behavior Unpacks both operands and compares them.
 * @param x Left operand; any float bit pattern.
 * @param y Right operand; any float bit pattern.
 * @return -1, 0 or 1 as x is less than, equal to or greater than y; 1 when unordered.
 */
int fpcmp(float x, float y)
{
	fpBitParts a, b;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	return __fpcmp_parts_f(&a, &b);
}

/**
 * Convert a signed 32 bit integer to float.
 * @behavior Normalizes the magnitude and encodes it. The most negative integer is returned as a
 * constant because its magnitude does not fit in int.
 * @param value Any 32 bit signed integer.
 * @return value as a float, rounded to nearest even.
 */
float sitofp(int value)
{
	fpBitParts a;

	a.category = 3;
	a.sign = value < 0;
	if (!value)
		a.category = 2;
	else {
		a.exponent = 30;
		if (a.sign) {
			if (value == (-2147483647 - 1))
				return -2147483648.0f;
			a.fraction = -value;
		} else
			a.fraction = value;
		while (a.fraction < 0x40000000) {
			a.fraction <<= 1;
			a.exponent--;
		}
	}
	return __pack_f(&a);
}

/**
 * Convert to a signed 32 bit integer.
 * @behavior Truncates toward zero. Zero, NaN and magnitudes below 1 give 0. Infinity and exponents
 * above 30 saturate by sign.
 * @param value Operand; any float bit pattern.
 * @return The truncated value in [INT_MIN, INT_MAX].
 */
int fptosi(float value)
{
	fpBitParts a;
	int magnitude;

	__unpack_f(&value, &a);
	if (is_zero(&a))
		return 0;
	if (is_nan(&a))
		return 0;
	if (is_infinite(&a))
		return a.sign ? (-2147483647 - 1) : 2147483647;
	if (a.exponent < 0)
		return 0;
	if (a.exponent > 30)
		return a.sign ? (-2147483647 - 1) : 2147483647;
	magnitude = a.fraction >> (30 - a.exponent);
	return a.sign ? -magnitude : magnitude;
}

/**
 * Convert to an unsigned 32 bit integer.
 * @behavior Truncates toward zero. Zero, NaN, negative values and magnitudes below 1 give 0.
 * Infinity and exponents above 31 saturate to UINT_MAX.
 * @param value Operand; any float bit pattern.
 * @return The truncated value in [0, UINT_MAX].
 */
unsigned int fptoui(float value)
{
	fpBitParts a;

	__unpack_f(&value, &a);
	if (is_zero(&a))
		return 0;
	if (is_nan(&a))
		return 0;
	if (a.sign)
		return 0;
	if (is_infinite(&a))
		return ~0U;
	if (a.exponent < 0)
		return 0;
	if (a.exponent > 31)
		return ~0U;
	if (a.exponent > 30)
		return a.fraction << (a.exponent - 30);
	return a.fraction >> (30 - a.exponent);
}

/**
 * Negate a number in software.
 * @behavior Unpacks, inverts the sign and encodes again, so denormals become zero.
 * @param x Operand; any float bit pattern.
 * @return -x.
 */
float __negsf2(float x)
{
	fpBitParts a;

	__unpack_f(&x, &a);
	a.sign = !a.sign;
	return __pack_f(&a);
}

/**
 * Encode a number from loose parts.
 * @behavior Gathers the values into an unpacked number and packs it. The other precision uses it
 * for width conversion.
 * @param category Class: 0 signaling NaN, 1 quiet NaN, 2 zero, 3 number, 4 infinity.
 * @param sign 0 positive, 1 negative.
 * @param exponent Unbiased power of two; used for numbers.
 * @param fraction Significand with the leading one at 2^30 for numbers.
 * @return The encoded float.
 */
float __make_fp(unsigned int category, int sign, int exponent, unsigned int fraction)
{
	fpBitParts a;

	a.category = category;
	a.sign = sign;
	a.exponent = exponent;
	a.fraction = fraction;
	return __pack_f(&a);
}

/**
 * Widen a float to double.
 * @behavior Moves the fraction up by 30 bits and encodes it as double; denormal inputs become
 * zero.
 * @param x Operand; any float bit pattern.
 * @return x as a double.
 */
double fptodp(float x)
{
	fpBitParts a;

	__unpack_f(&x, &a);
	return __make_dp(a.category, a.sign, a.exponent, (unsigned long long)a.fraction << 30);
}
