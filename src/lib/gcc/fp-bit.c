#include "../../../include/fp_bit.h"
typedef struct {
	unsigned int category;
	int sign;
	int exponent;
	unsigned int fraction;
} parts;

extern float __pack_f(parts *value);
extern void __unpack_f(const float *value, parts *out);
#if defined(VERSION_US_2_0)
#define _fpadd_parts _fpadd_parts__002e3c08
#elif defined(VERSION_US_1_1)
#define _fpadd_parts _fpadd_parts__002df718
#elif defined(VERSION_EU)
#define _fpadd_parts _fpadd_parts__002e3f88
#endif

extern parts *_fpadd_parts(parts *left, parts *right, parts *result);
extern int __fpcmp_parts_f(parts *left, parts *right);
extern double __make_dp(unsigned int category, int sign, int exponent, unsigned long long fraction);

static parts not_number __attribute__((section(".bss"))) = {0};

typedef union {
	float value;
	struct {
		unsigned int fraction : 23;
		unsigned int exponent : 8;
		unsigned int sign : 1;
	} bits;
} packed_float;

static inline int is_zero(const parts *a)
{
	return a->category == 2;
}

static inline int is_nan(const parts *a)
{
	return a->category < 2;
}

static inline int is_infinite(const parts *a)
{
	return a->category == 4;
}

float __pack_f(parts *a)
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

void __unpack_f(const float *value, parts *out)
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

parts *_fpadd_parts(parts *a, parts *b, parts *result)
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
		/* Keep the signed difference and its magnitude in separate registers. */
		register int difference __asm__("$2");
		if (a->sign) {
			difference = bf - af;
		} else {
			difference = af - bf;
			__asm__("" : "+r"(difference));
		}
		if (difference >= 0) {
			result->exponent = ax;
			result->fraction = difference;
			result->sign = 0;
		} else {
			register unsigned int magnitude __asm__("$3") = -difference;
			__asm__("" : "+r"(magnitude));
			result->exponent = ax;
			result->fraction = magnitude;
			result->sign = 1;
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

float fpadd(float x, float y)
{
	parts a, b, result;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	return __pack_f(_fpadd_parts(&a, &b, &result));
}

float fpsub(float x, float y)
{
	parts a, b, result;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	b.sign ^= 1;
	return __pack_f(_fpadd_parts(&a, &b, &result));
}

static inline parts *multiply(parts *a, parts *b, parts *result)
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

float fpmul(float x, float y)
{
	parts a, b, result;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	return __pack_f(multiply(&a, &b, &result));
}

static inline parts *divide(parts *a, parts *b)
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

float fpdiv(float x, float y)
{
	parts a, b;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	return __pack_f(divide(&a, &b));
}

int __fpcmp_parts_f(parts *a, parts *b)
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

int fpcmp(float x, float y)
{
	parts a, b;

	__unpack_f(&x, &a);
	__unpack_f(&y, &b);
	return __fpcmp_parts_f(&a, &b);
}

float sitofp(int value)
{
	parts a;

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

int fptosi(float value)
{
	parts a;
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

unsigned int fptoui(float value)
{
	parts a;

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

float __negsf2(float x)
{
	parts a;

	__unpack_f(&x, &a);
	a.sign = !a.sign;
	return __pack_f(&a);
}

float __make_fp(unsigned int category, int sign, int exponent, unsigned int fraction)
{
	parts a;

	a.category = category;
	a.sign = sign;
	a.exponent = exponent;
	a.fraction = fraction;
	return __pack_f(&a);
}

double fptodp(float x)
{
	parts a;

	__unpack_f(&x, &a);
	return __make_dp(a.category, a.sign, a.exponent, (unsigned long long)a.fraction << 30);
}
