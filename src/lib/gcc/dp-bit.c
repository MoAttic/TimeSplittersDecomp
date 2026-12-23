#include "../../../include/dp_bit.h"
typedef struct {
	unsigned int category;
	int sign;
	int exponent;
	unsigned long long fraction;
} parts;

extern double __pack_d(parts *value);
extern void __unpack_d(const double *value, parts *out);
#if defined(VERSION_US_2_0)
#define _fpadd_parts _fpadd_parts__002e2f40
#elif defined(VERSION_US_1_1)
#define _fpadd_parts _fpadd_parts__002dea50
#elif defined(VERSION_EU)
#define _fpadd_parts _fpadd_parts__002e32c0
#endif

extern parts *_fpadd_parts(parts *left, parts *right, parts *result);
extern int __fpcmp_parts_d(parts *left, parts *right);
extern float __make_fp(unsigned int category, int sign, int exponent, unsigned int fraction);

static parts not_number __attribute__((section(".bss"))) = {0};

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

typedef union {
	double value;
	struct {
		unsigned long long fraction : 52;
		unsigned long long exponent : 11;
		unsigned long long sign : 1;
	} bits;
} packed_double;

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

void __unpack_d(const double *value, parts *out)
{
	union { double value; unsigned long long word; } x;
	register unsigned long long raw __asm__("$2");
	register unsigned long long fraction __asm__("$3");
	register unsigned int limit __asm__("$2");
	register unsigned int field __asm__("$4");

	x.value = *value;
	raw = x.word;
	__asm__("" : "+r"(raw));
	fraction = (1ULL << 52) - 1;
	__asm__("" : "+r"(fraction));
	out->sign = raw >> 63;
	fraction = raw & fraction;
	raw >>= 52;
	__asm__("" : "+r"(fraction), "+r"(raw));
	{
		register unsigned int high __asm__("$2");
		__asm__("" : "=r"(high) : "0"(raw));
		field = high & 2047;
	}
	limit = 2047;
	if (!field)
		out->category = 2;
	else {
		__asm__(".align 3" : "+r"(limit));
		if (field == limit) {
			if (!fraction)
				out->category = 4;
			else {
				register unsigned long long quiet __asm__("$2") = fraction & (1ULL << 51);

				__asm__("" : "+r"(quiet));
				if (quiet)
					out->category = 1;
				else
					out->category = 0;
				out->fraction = fraction;
			}
		} else {
			out->exponent = field - 1023;
			out->category = 3;
			out->fraction = (fraction << 8) | (1ULL << 60);
		}
	}
}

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
		/* Keep the signed difference and its magnitude in separate registers. */
		register long long difference __asm__("$2");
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
			register unsigned long long magnitude __asm__("$3") = -difference;
			__asm__("" : "+r"(magnitude));
			result->exponent = ax;
			result->fraction = magnitude;
			result->sign = 1;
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

double dpadd(double x, double y)
{
	parts a, b, result;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	return __pack_d(_fpadd_parts(&a, &b, &result));
}

double dpsub(double x, double y)
{
	parts a, b, result;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	b.sign ^= 1;
	return __pack_d(_fpadd_parts(&a, &b, &result));
}

static inline parts *multiply(parts *a, parts *b, parts *result)
{
	register unsigned long long low __asm__("$4");
	unsigned long long high;
	register unsigned long long limit __asm__("$2");
	register int ax __asm__("$5");
	register int bx __asm__("$7");
	register int as __asm__("$3");
	register int bs __asm__("$6");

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
		register unsigned long long mask __asm__("$22") = 0xffffffffULL;
		/* Form the full product from four 32-bit partial products. */
		unsigned long long al = a->fraction & mask;
		unsigned long long ah = a->fraction >> 32;
		unsigned long long bl = b->fraction & mask;
		unsigned long long bh = b->fraction >> 32;
		register unsigned long long ll __asm__("$20") = bl * al;
		register unsigned long long lh __asm__("$17") = bh * al;
		register unsigned long long hl __asm__("$16") = bl * ah;
		register unsigned long long hh __asm__("$2") = bh * ah;
		register unsigned long long middle __asm__("$16");
		register unsigned long long carry __asm__("$17");

		/* Keep the cross sum after the last multiply and preserve both carries. */
		__asm__("" : "+r"(lh), "+r"(ll));
		__asm__("daddu %0,%1,%2" : "=r"(middle) : "r"(lh), "r"(hl), "r"(hh));
		ax = a->exponent;
		carry = middle < lh;
		low = ll + (middle << 32);
		__asm__("dsrl %0,%0,32\n\tlw %1,%3\n\tand %0,%0,%4\n\tlw %2,%5"
			: "+r"(middle), "=r"(bx), "=r"(as)
			: "m"(b->exponent), "r"(mask), "m"(a->sign), "r"(low));
		__asm__("dsll %0,%0,32\n\tlw %1,%4\n\tsltu %2,%5,%2\n\tdaddu %3,%3,%6"
			: "+r"(carry), "=r"(bs), "+r"(ll), "+r"(middle)
			: "m"(b->sign), "r"(low), "r"(hh));
		__asm__("addu %0,%0,%3\n\txor %1,%1,%4\n\tor %2,%2,%5" : "+r"(ax), "+r"(as), "+r"(carry) : "r"(bx), "r"(bs), "r"(ll));
		__asm__("" : "+r"(carry));
		ax += 4;
		high = carry + middle;
		as = as != 0;
		__asm__("dli %0,0x1fffffffffffffff" : "=r"(limit) : "r"(high), "r"(as), "r"(ax) : "memory");
	}

	result->exponent = ax;
	result->sign = as;
	if (high > limit) do {
		int bit = high & 1;
		result->exponent++;
		if (bit) {
			low >>= 1;
			low |= 1ULL << 63;
		}
		high >>= 1;
	} while (high >= (1ULL << 61));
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
	result->fraction = high;
	__asm__("" : : "m"(result->fraction));
	result->category = 3;
	__asm__("" : : "m"(result->category));
	return result;
}

double dpmul(double x, double y)
{
	parts a, b, result;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	return __pack_d(multiply(&a, &b, &result));
}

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

double dpdiv(double x, double y)
{
	parts a, b;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	return __pack_d(divide(&a, &b));
}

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

int dpcmp(double x, double y)
{
	parts a, b;

	__unpack_d(&x, &a);
	__unpack_d(&y, &b);
	return __fpcmp_parts_d(&a, &b);
}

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

double __negdf2(double x)
{
	parts a;

	__unpack_d(&x, &a);
	a.sign = !a.sign;
	return __pack_d(&a);
}

double __make_dp(unsigned int category, int sign, int exponent, unsigned long long fraction)
{
	parts a;

	a.category = category;
	a.sign = sign;
	a.exponent = exponent;
	a.fraction = fraction;
	return __pack_d(&a);
}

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

__asm__(".text\n.align 3");
