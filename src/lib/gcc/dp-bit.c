#include "../../../include/dp_bit.h"
#include "../../../include/fp_bit.h"

#if defined(VERSION_US_2_0)
#define _fpadd_parts _fpadd_parts__002e2f40
#elif defined(VERSION_US_1_1)
#define _fpadd_parts _fpadd_parts__002dea50
#elif defined(VERSION_EU)
#define _fpadd_parts _fpadd_parts__002e32c0
#endif


static parts not_number __attribute__((section(".bss"))) = {0};

/**
 * Test for the zero class.
 * @behavior True when the category is zero (2). The sign is not examined.
 * @param a Unpacked number; MUST NOT be NULL.
 * @return 1 for a zero of either sign, otherwise 0.
 */
static inline int is_zero(const parts *a)
{
	return a->category == 2;
}

/**
 * Test for either NaN class.
 * @behavior True for signaling (category 0) and quiet (category 1) NaN.
 * @param a Unpacked number; MUST NOT be NULL.
 * @return 1 for a NaN, otherwise 0.
 */
static inline int is_nan(const parts *a)
{
	return a->category < 2;
}

/**
 * Test for the infinity class.
 * @behavior True when the category is infinity (4). The sign is not examined.
 * @param a Unpacked number; MUST NOT be NULL.
 * @return 1 for an infinity of either sign, otherwise 0.
 */
static inline int is_infinite(const parts *a)
{
	return a->category == 4;
}

/**
 * Overlay of one IEEE 754 binary64 and its bit fields.
 * @behavior Lets the soft-float routines read and write the encoding without arithmetic on it. The
 * layout is little endian: fraction lowest, sign highest.
 */
typedef union {
	/** The number as the FPU type. */
	double value;
	/** The same storage split into encoding fields. */
	struct {
		/** Stored significand, 52 bits, without the implicit leading one. */
		unsigned long long fraction : 52;
		/** Biased exponent, 11 bits; 0 is zero or denormal, all ones is infinity or NaN. */
		unsigned long long exponent : 11;
		/** Sign bit; 1 is negative. */
		unsigned long long sign : 1;
	} bits;
} packed_double;

/**
 * Encode an unpacked number.
 * @behavior Builds the IEEE encoding from category, sign, exponent and fraction. Finite values
 * round to nearest even. Exponents above 1023 give infinity. Exponents below -1022 give a
 * truncated denormal. NaN gets the quiet marker bit set.
 * @param a Unpacked number; MUST NOT be NULL. A finite fraction SHOULD be normalized to [2^60,
 * 2^61). It is not modified.
 * @return The encoded double.
 */
double __pack_d(parts *a)
{
	packed_double result;
	unsigned long long fraction = a->fraction;
	int sign = a->sign, exponent = 0;

	if (is_nan(a)) {
		exponent = 2047;
		fraction |= (1ULL << 51);
	} else if (is_infinite(a)) {
		exponent = 2047;
		fraction = 0;
	} else if (is_zero(a))
		fraction = 0;
	else if (fraction) {
		if (a->exponent < -1022) {
			int shift = -1022 - a->exponent;
			if (shift > 56)
				fraction = 0;
			else
				fraction >>= shift;
			fraction >>= 8;
		} else if (a->exponent > 1023) {
			exponent = 2047;
			fraction = 0;
		} else {
			exponent = a->exponent + 1023;
			if ((fraction & 255) == 128) {
				if (fraction & 256)
					fraction += 128;
			} else
				fraction += 127;
			if (fraction >= (1ULL << 61)) {
				fraction >>= 1;
				exponent++;
			}
			fraction >>= 8;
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
 * with the implicit one at 2^60. A NaN keeps its stored fraction. Members that the category does
 * not use keep their old content.
 * @param value Number to read; MUST NOT be NULL.
 * @param out Destination; MUST NOT be NULL.
 * @note A zero exponent field always gives the zero class, so denormal inputs read as zero.
 */
void __unpack_d(const double *value, parts *out)
{
union { double value; unsigned long long word; } x; unsigned long long fraction; unsigned int exponent; x.value = *value; fraction = x.word & ((1ULL << 52) - 1); exponent = ((int)(x.word >> 52)) & 2047; out->sign = x.word >> 63;
	if (!exponent) {
		if (!fraction || 1)
			out->category = 2;
		else {
			out->exponent = exponent - 1022;
			fraction <<= 8;
			while (fraction < (1ULL << 60)) {
				fraction <<= 1;
				out->exponent--;
			}
			out->category = 3;
			out->fraction = fraction;
		}
	} else if (exponent == 2047) {
		if (!fraction)
			out->category = 4;
		else {
			if (fraction & (1ULL << 51))
				out->category = 1;
			else
				out->category = 0;
			out->fraction = fraction;
		}
	} else {
		out->exponent = exponent - 1023;
		out->category = 3;
		out->fraction = (fraction << 8) | (1ULL << 60);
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
parts *_fpadd_parts(parts *a, parts *b, parts *result)
{
	int ax, bx, gap;
	unsigned long long af, bf;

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
	if (gap < 64) {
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
		long long difference;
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
		while (result->fraction && result->fraction < (1ULL << 60)) {
			result->fraction <<= 1;
			result->exponent--;
		}
	} else {
		result->sign = a->sign;
		result->exponent = ax;
		result->fraction = af + bf;
	}
	result->category = 3;
	if (result->fraction >= (1ULL << 61)) {
		result->fraction = (result->fraction & 1) | (result->fraction >> 1);
		result->exponent++;
	}
	return result;
}

/**
 * Add two numbers in software.
 * @behavior Unpacks both operands, adds them and encodes the sum.
 * @param x Left operand; any double bit pattern.
 * @param y Right operand; any double bit pattern.
 * @return x + y.
 */
double dpadd(double x, double y)
{
	parts a, b, result;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	return __pack_d(_fpadd_parts(&a, &b, &result));
}

/**
 * Subtract two numbers in software.
 * @behavior Flips the sign of the unpacked y, adds and encodes the result.
 * @param x Left operand; any double bit pattern.
 * @param y Right operand; any double bit pattern.
 * @return x - y.
 */
double dpsub(double x, double y)
{
	parts a, b, result;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	b.sign ^= 1;
	return __pack_d(_fpadd_parts(&a, &b, &result));
}

/**
 * Multiply two unpacked numbers.
 * @behavior Handles NaN, infinity and zero first; infinity times zero gives the shared NaN.
 * Otherwise forms the 128 bit product, normalizes it and rounds to nearest even.
 * @param a Left operand in unpacked form; MUST NOT be NULL.
 * @param b Right operand in unpacked form; MUST NOT be NULL.
 * @param result Storage for a computed product; MUST NOT be NULL.
 * @return A pointer to a, b, result or the static NaN, whichever holds the product.
 * @note A returned operand has its sign overwritten, so the inputs MAY be modified.
 */
static inline parts *multiply(parts *a, parts *b, parts *result)
{
	unsigned long long low;
	unsigned long long high;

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
		unsigned long long nl = a->fraction & 0xffffffff;
		unsigned long long nh = a->fraction >> 32;
		unsigned long long ml = b->fraction & 0xffffffff;
		unsigned long long mh = b->fraction >> 32;
		unsigned long long pp_ll = ml * nl;
		unsigned long long pp_hl = mh * nl;
		unsigned long long pp_lh = ml * nh;
		unsigned long long pp_hh = mh * nh;
		unsigned long long res2 = 0;
		unsigned long long res0 = 0;
		unsigned long long ps_hh = pp_hl + pp_lh;

		if (ps_hh < pp_hl)
			res2 += 1ULL << 32;
		pp_hl = (ps_hh << 32) & 0xffffffff00000000ULL;
		res0 = pp_ll + pp_hl;
		if (res0 < pp_ll)
			res2++;
		res2 += ((ps_hh >> 32) & 0xffffffffL) + pp_hh;
		high = res2;
		low = res0;
	}

	result->exponent = a->exponent + b->exponent + 4;
	result->sign = a->sign != b->sign;
	while (high >= (1ULL << 61)) {
		result->exponent++;
		if (high & 1) {
			low >>= 1;
			low |= 1ULL << 63;
		}
		high >>= 1;
	}
	while (high < (1ULL << 60)) {
		result->exponent--;
		high <<= 1;
		if (low & (1ULL << 63))
			high |= 1;
		low <<= 1;
	}
	if ((high & 255) == 128) {
		if (high & 256)
			high += 128;
		else if (low)
			high += 128;
	}
	/* The loop boundary keeps the scheduler from sinking this store below the category load. */
	do {
		result->fraction = high;
	} while (0);
	result->category = 3;
	return result;
}

/**
 * Multiply two numbers in software.
 * @behavior Unpacks both operands, multiplies them and encodes the product.
 * @param x Left operand; any double bit pattern.
 * @param y Right operand; any double bit pattern.
 * @return x * y.
 */
double dpmul(double x, double y)
{
	parts a, b, result;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	return __pack_d(multiply(&a, &b, &result));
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
static inline parts *divide(parts *a, parts *b)
{
	unsigned long long bit, quotient, numerator, denominator;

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
	bit = (1ULL << 60);
	for (quotient = 0; bit; bit >>= 1) {
		if (numerator >= denominator) {
			quotient |= bit;
			numerator -= denominator;
		}
		numerator <<= 1;
	}
	if ((quotient & 255) == 128) {
		if (quotient & 256)
			quotient += 128;
		else if (numerator)
			quotient += 128;
	}
	a->fraction = quotient;
	return a;
}

/**
 * Divide two numbers in software.
 * @behavior Unpacks both operands, divides them and encodes the quotient.
 * @param x Left operand; any double bit pattern.
 * @param y Right operand; any double bit pattern.
 * @return x / y.
 */
double dpdiv(double x, double y)
{
	parts a, b;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	return __pack_d(divide(&a, &b));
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
int __fpcmp_parts_d(parts *a, parts *b)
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
 * @param x Left operand; any double bit pattern.
 * @param y Right operand; any double bit pattern.
 * @return -1, 0 or 1 as x is less than, equal to or greater than y; 1 when unordered.
 */
int dpcmp(double x, double y)
{
	parts a, b;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	return __fpcmp_parts_d(&a, &b);
}

/**
 * Convert a signed 32 bit integer to double.
 * @behavior Normalizes the magnitude and encodes it. The most negative integer is returned as a
 * constant because its magnitude does not fit in int.
 * @param value Any 32 bit signed integer.
 * @return value as a double.
 */
double litodp(int value)
{
	parts a;

	a.category = 3;
	a.sign = value < 0;
	if (!value)
		a.category = 2;
	else {
		a.exponent = 60;
		if (a.sign) {
			if (value == (-2147483647 - 1))
				return -2147483648.0;
			a.fraction = -value;
		} else
			a.fraction = value;
		while (a.fraction < (1ULL << 60)) {
			a.fraction <<= 1;
			a.exponent--;
		}
	}
	return __pack_d(&a);
}

/**
 * Convert to a signed 32 bit integer.
 * @behavior Truncates toward zero. Zero, NaN and magnitudes below 1 give 0. Infinity and exponents
 * above 30 saturate by sign.
 * @param value Operand; any double bit pattern.
 * @return The truncated value in [INT_MIN, INT_MAX].
 */
int dptoli(double value)
{
	parts a;
	int magnitude;

	__unpack_d(&value, &a);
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
	magnitude = a.fraction >> (60 - a.exponent);
	return a.sign ? -magnitude : magnitude;
}

/**
 * Convert to an unsigned 32 bit integer.
 * @behavior Truncates toward zero. Zero, NaN, negative values and magnitudes below 1 give 0.
 * Infinity and exponents above 31 saturate to UINT_MAX.
 * @param value Operand; any double bit pattern.
 * @return The truncated value in [0, UINT_MAX].
 */
unsigned int dptoul(double value)
{
	parts a;

	__unpack_d(&value, &a);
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
	if (a.exponent > 60)
		return a.fraction << (a.exponent - 60);
	return a.fraction >> (60 - a.exponent);
}

/**
 * Negate a number in software.
 * @behavior Unpacks, inverts the sign and encodes again, so denormals become zero.
 * @param x Operand; any double bit pattern.
 * @return -x.
 */
double __negdf2(double x)
{
	parts a;

	__unpack_d(&x, &a);
	a.sign = !a.sign;
	return __pack_d(&a);
}

/**
 * Encode a number from loose parts.
 * @behavior Gathers the values into an unpacked number and packs it. The other precision uses it
 * for width conversion.
 * @param category Class: 0 signaling NaN, 1 quiet NaN, 2 zero, 3 number, 4 infinity.
 * @param sign 0 positive, 1 negative.
 * @param exponent Unbiased power of two; used for numbers.
 * @param fraction Significand with the leading one at 2^60 for numbers.
 * @return The encoded double.
 */
double __make_dp(unsigned int category, int sign, int exponent, unsigned long long fraction)
{
	parts a;

	a.category = category;
	a.sign = sign;
	a.exponent = exponent;
	a.fraction = fraction;
	return __pack_d(&a);
}

/**
 * Narrow a double to float.
 * @behavior Keeps the upper fraction bits and folds the dropped 30 bits into a sticky bit so
 * packing rounds correctly.
 * @param x Operand; any double bit pattern.
 * @return x rounded to float.
 */
float dptofp(double x)
{
	parts a;
	unsigned int fraction;

	__unpack_d(&x, &a);
	fraction = a.fraction >> 30;
	if (a.fraction & 0x3fffffff)
		fraction |= 1;
	return __make_fp(a.category, a.sign, a.exponent, fraction);
}
