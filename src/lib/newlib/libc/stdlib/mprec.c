#include "../../../../../include/mprec_layout.h"


extern void *_calloc_r(struct MprecReent *r, unsigned int n, unsigned int size);
extern const double __mprec_tens[];

struct MprecBigint *_Balloc(struct MprecReent *r, int k)
{
	int size;
	struct MprecBigint *b;

	if (!r->freelist && !(r->freelist = _calloc_r(r, sizeof(b), 16)))
		return 0;
	if ((b = r->freelist[k]) != 0)
		r->freelist[k] = b->next;
	else {
		size = 1 << k;
		b = _calloc_r(r, 1, sizeof(*b) + (size - 1) * sizeof(unsigned int));
		if (!b)
			return 0;
		b->k = k;
		b->maxwds = size;
	}
	b->sign = b->wds = 0;
	return b;
}

void _Bfree(struct MprecReent *r, struct MprecBigint *b)
{
	if (b) {
		b->next = r->freelist[b->k];
		r->freelist[b->k] = b;
	}
}

extern void *memcpy(void *dest, const void *src, unsigned int size);

struct MprecBigint *_multadd(struct MprecReent *r, struct MprecBigint *b, int m, int a)
{
	int i = 0, n = b->wds;
	unsigned int *p = b->x;
	unsigned int carry = a;

	do {
		unsigned int lo = (*p & 65535) * m + carry;
		unsigned int hi = (*p >> 16) * m + (lo >> 16);
		carry = hi >> 16;
		*p++ = (hi << 16) + (lo & 65535);
	} while (++i < n);
	if (carry) {
		if (n >= b->maxwds) {
			struct MprecBigint *next = _Balloc(r, b->k + 1);

			memcpy(&next->sign, &b->sign, b->wds * 4 + 8);
			_Bfree(r, b);
			b = next;
		}
		b->x[n++] = carry;
		b->wds = n;
	}
	return b;
}

struct MprecBigint *_s2b(struct MprecReent *r, const char *s, int before, int digits, unsigned int first)
{
	int k, i, j, words = (digits + 8) / 9;
	struct MprecBigint *b;

	for (k = 0, j = 1; j < words; j <<= 1)
		k++;
	b = _Balloc(r, k);
	b->x[0] = first;
	b->wds = 1;
	i = 9;
	if (before > 9) {
		s += 9;
		do {
			b = _multadd(r, b, 10, *s++ - '0');
		} while (++i < before);
		s++;
	} else
		s += 10;
	for (; i < digits; i++)
		b = _multadd(r, b, 10, *s++ - '0');
	return b;
}

int _hi0bits(unsigned int x)
{
	int n = 0;

	if (!(x & 0xffff0000)) {
		n = 16;
		x <<= 16;
	}
	if (!(x & 0xff000000)) {
		n += 8;
		x <<= 8;
	}
	if (!(x & 0xf0000000)) {
		n += 4;
		x <<= 4;
	}
	if (!(x & 0xc0000000)) {
		n += 2;
		x <<= 2;
	}
	if (!(x & 0x80000000)) {
		n++;
		if (!(x & 0x40000000))
			return 32;
	}
	return n;
}

int _lo0bits(unsigned int *value)
{
	unsigned int x = *value;
	int n;

	if (x & 7) {
		if (x & 1)
			return 0;
		if (x & 2) {
			*value = x >> 1;
			return 1;
		}
		*value = x >> 2;
		return 2;
	}
	n = 0;
	if (!(x & 0xffff)) {
		n = 16;
		x >>= 16;
	}
	if (!(x & 0xff)) {
		n += 8;
		x >>= 8;
	}
	if (!(x & 15)) {
		n += 4;
		x >>= 4;
	}
	if (!(x & 3)) {
		n += 2;
		x >>= 2;
	}
	if (!(x & 1)) {
		n++;
		x >>= 1;
		if (!x)
			return 32;
	}
	*value = x;
	return n;
}

struct MprecBigint *_i2b(struct MprecReent *r, int i)
{
	struct MprecBigint *b = _Balloc(r, 1);

	b->x[0] = i;
	b->wds = 1;
	return b;
}

struct MprecBigint *_multiply(struct MprecReent *r, struct MprecBigint *a, struct MprecBigint *b)
{
	struct MprecBigint *c;
	int k, wa, wb, wc;
	unsigned int *x, *xa, *xae, *xb, *xbe, *xc0;
	unsigned int *xc;
	/* Keep the allocation span across both partial-product loops. */
	register int bytes __asm__("$21");
	unsigned int *base, *end;
	unsigned int carry, y, low, high;

	if (a->wds < b->wds) {
		c = a;
		a = b;
		b = c;
	}
	k = a->k;
	wa = a->wds;
	wb = b->wds;
	wc = wa + wb;
	if (wc > a->maxwds)
		k++;
	c = _Balloc(r, k);
	__asm__("" : "+r"(wc) : : "memory");
	bytes = wc * sizeof(unsigned int);
	__asm__("" : "+r"(bytes));
	base = c->x;
	end = (unsigned int *)((char *)base + bytes);
	for (x = base; x < end; x++)
		*x = 0;
	xa = a->x;
	xae = xa + wa;
	xb = b->x;
	xbe = xb + wb;
	for (xc0 = base; xb < xbe; xb++, xc0++) {
		if ((y = *xb & 65535) != 0) {
			x = xa;
			xc = xc0;
			carry = 0;
			do {
				low = (*x & 65535) * y + (*xc & 65535) + carry;
				carry = low >> 16;
				high = (*x++ >> 16) * y + (*xc >> 16) + carry;
				carry = high >> 16;
				((unsigned short *)xc)[0] = low;
				((unsigned short *)xc)[1] = high;
				xc++;
			} while (x < xae);
			*xc = carry;
		}
		if ((y = *xb >> 16) != 0) {
			x = xa;
			xc = xc0;
			carry = 0;
			high = *xc;
			do {
				low = (*x & 65535) * y + (*xc >> 16) + carry;
				carry = low >> 16;
				((unsigned short *)xc)[0] = high;
				((unsigned short *)xc)[1] = low;
				xc++;
				high = (*x++ >> 16) * y + (*xc & 65535) + carry;
				carry = high >> 16;
			} while (x < xae);
			*xc = high;
		}
	}
	__asm__("" : "+r"(bytes));
	xc = (unsigned int *)((char *)base + bytes);
	while (wc > 0 && !*--xc)
		wc--;
	c->wds = wc;
	return c;
}
extern const int powers[] __asm__("p05.27");

struct MprecBigint *_pow5mult(struct MprecReent *r, struct MprecBigint *b, int exponent)
{
	struct MprecBigint *power, *next, *product;
	int low = exponent & 3;

	if (low)
		b = _multadd(r, b, powers[low - 1], 0);
	if (!(exponent >>= 2))
		return b;
	if (!(power = r->powers)) {
		power = r->powers = _i2b(r, 625);
		power->next = 0;
	}
	for (;;) {
		if (exponent & 1) {
			product = _multiply(r, b, power);
			_Bfree(r, b);
			b = product;
		}
		if (!(exponent >>= 1))
			break;
		if (!(next = power->next)) {
			next = power->next = _multiply(r, power, power);
			next->next = 0;
		}
		power = next;
	}
	return b;
}

struct MprecBigint *_lshift(struct MprecReent *r, struct MprecBigint *b, int shift)
{
	int words = shift >> 5;
	int n = words + b->wds + 1;
	int k = b->k, capacity = b->maxwds;
	unsigned int *in, *out, *end, carry;
	struct MprecBigint *result;

	for (; capacity < n; capacity <<= 1)
		k++;
	result = _Balloc(r, k);
	out = result->x;
	for (capacity = 0; capacity < words; capacity++)
		*out++ = 0;
	in = b->x;
	end = in + b->wds;
	if ((shift &= 31) != 0) {
		k = 32 - shift;
		carry = 0;
		do {
			*out++ = (*in << shift) | carry;
			carry = *in++ >> k;
		} while (in < end);
		if ((*out = carry) != 0)
			n++;
	} else {
		do {
			*out++ = *in++;
		} while (in < end);
	}
	result->wds = n - 1;
	_Bfree(r, b);
	return result;
}

int __mcmp(struct MprecBigint *a, struct MprecBigint *b)
{
	int n = b->wds;
	int diff = a->wds - n;
	/* The right cursor reuses the byte count register after both end addresses are formed. */
	register unsigned int *x __asm__("$6");
	register unsigned int *start __asm__("$7");
	register unsigned int *base __asm__("$2");
	register unsigned int *y __asm__("$3");
	register int bytes __asm__("$3");

	if (diff)
		return diff;
	bytes = n * sizeof(unsigned int);
	__asm__("" : "+r"(a), "+r"(b) : "r"(bytes));
	start = a->x;
	base = b->x;
	__asm__("" : "+r"(base), "+r"(start));
	x = (unsigned int *)((char *)start + bytes);
	y = (unsigned int *)((char *)base + bytes);
	do {
		if (*--x != *--y)
			return *x < *y ? -1 : 1;
	} while (x > start);
	return 0;
}

struct MprecBigint *__mdiff(struct MprecReent *r, struct MprecBigint *a, struct MprecBigint *b)
{
	struct MprecBigint *c;
	int sign, n, m, borrow;
	unsigned int *xa, *xae, *xb, *xbe, *xc;
	int low, high;

	sign = __mcmp(a, b);
	if (!sign) {
		c = _Balloc(r, 0);
		c->wds = 1;
		c->x[0] = 0;
		return c;
	}
	if (sign < 0) {
		c = a;
		a = b;
		b = c;
		sign = 1;
	} else
		sign = 0;
	c = _Balloc(r, a->k);
	c->sign = sign;
	n = a->wds;
	m = b->wds;
	xa = a->x;
	xae = xa + n;
	xb = b->x;
	xbe = xb + m;
	xc = c->x;
	borrow = 0;
	do {
		low = (*xa & 65535) - (*xb & 65535) + borrow;
		borrow = low >> 16;
		high = (*xa++ >> 16) - (*xb++ >> 16) + borrow;
		borrow = high >> 16;
		((unsigned short *)xc)[0] = low;
		((unsigned short *)xc)[1] = high;
		xc++;
	} while (xb < xbe);
	while (xa < xae) {
		low = (*xa & 65535) + borrow;
		borrow = low >> 16;
		high = (*xa++ >> 16) + borrow;
		borrow = high >> 16;
		((unsigned short *)xc)[0] = low;
		((unsigned short *)xc)[1] = high;
		xc++;
	}
	while (!*--xc)
		n--;
	c->wds = n;
	return c;
}

typedef union {
	double value;
	struct { unsigned int lo, hi; } word;
} double_words;

double _ulp(double value)
{
	int exponent;
	double_words x, result;
	volatile double frame[1]; /* Preserve the original stack frame. */

	x.value = value;
	exponent = (x.word.hi & 0x7ff00000) - (52 << 20);
	if (exponent > 0) {
		result.word.lo = 0;
		result.word.hi = exponent;
	} else {
		exponent = -exponent >> 20;
		if (exponent < 20) {
			result.word.lo = 0;
			result.word.hi = 0x80000 >> exponent;
		} else {
			result.word.hi = 0;
			exponent -= 20;
			result.word.lo = exponent >= 31 ? 1 : 1 << (31 - exponent);
		}
	}
	return result.value;
}

double _b2d(struct MprecBigint *b, int *exponent)
{
	unsigned int *start = b->x, *p = start + b->wds;
	unsigned int high = *--p, low;
	int shift = _hi0bits(high);
	register int right __asm__("$2");
	register int left __asm__("$3");
	double_words result;
	volatile double frame[1]; /* Preserve the original stack frame. */

	*exponent = 32 - shift;
	if (shift < 11) {
		result.word.hi = 0x3ff00000 | (high >> (11 - shift));
		{
			register unsigned int next __asm__("$4") = p > start ? *--p : 0;

			right = 11 - shift;
			__asm__("" : "+r"(right));
			left = shift + 21;
			__asm__("" : "+r"(left));
			result.word.lo = (high << left) | (next >> right);
		}
	} else {
		low = p > start ? *--p : 0;
		shift -= 11;
		if (shift) {
			result.word.hi = 0x3ff00000 | (high << shift) | (low >> (32 - shift));
			high = p > start ? *--p : 0;
			result.word.lo = (low << shift) | (high >> (32 - shift));
		} else {
			result.word.hi = 0x3ff00000 | high;
			result.word.lo = low;
		}
	}
	return result.value;
}

struct MprecBigint *_d2b(struct MprecReent *r, double value, int *exponent, int *bits)
{
	double_words x;
	unsigned int low, high, *out;
	register unsigned int mask __asm__("$3");
	register unsigned int top __asm__("$5");
	int e, shift, words;
	struct MprecBigint *b = _Balloc(r, 1);

	x.value = value;
	out = b->x;
	mask = 0xfffff;
	__asm__("" : "+r"(mask));
	top = x.word.hi;
	x.word.hi &= 0x7fffffff;
	__asm__("" : "+r"(x.value));
	high = top & mask;
	e = x.word.hi >> 20;
	if (e)
		high |= 0x100000;
	if ((low = x.word.lo) != 0) {
		shift = _lo0bits(&low);
		if (shift) {
			out[0] = low | (high << (32 - shift));
			high >>= shift;
		} else
			out[0] = low;
		out[1] = high;
		words = b->wds = high ? 2 : 1;
	} else {
		shift = _lo0bits(&high) + 32;
		out[0] = high;
		words = b->wds = 1;
	}
	if (e) {
		*exponent = (e - 1075) + shift;
		*bits = 53 - shift;
	} else {
		*exponent = shift - 1074;
		*bits = 32 * words - _hi0bits(out[words - 1]);
	}
	return b;
}

double _ratio(struct MprecBigint *a, struct MprecBigint *b)
{
	union {
		double value;
		struct { unsigned int lo, hi; } word;
	} x, y;
	int ax, bx, shift;

	x.value = _b2d(a, &ax);
	y.value = _b2d(b, &bx);
	shift = ax - bx + 32 * (a->wds - b->wds);
	if (shift > 0)
		x.word.hi += (unsigned int)shift << 20;
	else
		y.word.hi -= (unsigned int)shift << 20;
	return x.value / y.value;
}

double _mprec_log10(int n)
{
	double result = 1.0;

	if (n < 24)
		return __mprec_tens[n];
	while (n > 0) {
		result *= 10.0;
		n--;
	}
	return result;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libc/stdlib/mprec.c.0/rodata.s\"");
