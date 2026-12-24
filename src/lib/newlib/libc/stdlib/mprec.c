#include "../../../../../include/mprec_layout.h"
#include "../../../../../include/game_libc.h"
void *_calloc_r(struct MprecReent *r, unsigned int n, unsigned int size);


/**
 * Takes a big number block of size class k from the free list, or allocates one.
 * @behavior MUST create the 16 entry free list on first use and MUST return the block with sign and wds cleared.
 * @hazard k is not checked against the 16 free list entries.
 * @param r reentrancy state owning the free lists.
 * @param k size class, 0 to 15; the block holds 1 << k words.
 * @return the block, or null when an allocation fails.
 */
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

/**
 * Returns a big number block to the free list of its size class.
 * @behavior MUST NOT release memory to the heap. A null block MUST be ignored.
 * @param r reentrancy state owning the free lists.
 * @param b block from _Balloc with k unchanged, or null.
 */
void _Bfree(struct MprecReent *r, struct MprecBigint *b)
{
	if (b) {
		b->next = r->freelist[b->k];
		r->freelist[b->k] = b;
	}
}


/**
 * Multiplies a big number by m and adds a in place.
 * @behavior MUST move the value to the next size class and free the old block when a carry does not fit.
 * @hazard b MUST NOT be used after the call, and the replacement allocation is not checked for null.
 * @param r reentrancy state owning the free lists.
 * @param b big number with at least one word.
 * @param m multiplier, small enough that a 16 bit half times m plus carry fits 32 bits.
 * @param a value added to the lowest word, same bound as the carry.
 * @return the updated number, which MAY be a different block.
 */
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

/**
 * Converts a string of decimal digits, with an optional point, to a big number.
 * @behavior MUST start from first, the value of the leading digits already read, and MUST skip one character where the
 * decimal point stands.
 * @param r reentrancy state owning the free lists.
 * @param s first significant digit.
 * @param before number of digits ahead of the decimal point.
 * @param digits total number of digits to convert.
 * @param first value of the first nine digits, or of all digits when there are fewer.
 * @return the big number.
 */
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

/**
 * Counts the leading zero bits of a word.
 * @behavior MUST NOT change any state.
 * @param x word to scan.
 * @return 0 to 31, or 32 when x is zero.
 */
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

/**
 * Strips the trailing zero bits of a word.
 * @behavior MUST shift the word right until it is odd and store it back; a zero word stays zero.
 * @param[in,out] value word to scan and shift.
 * @return the number of bits removed, 32 when the word is zero.
 */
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

/**
 * Makes a one word big number.
 * @behavior MUST allocate a block of size class 1.
 * @hazard The allocation is not checked for null.
 * @param r reentrancy state owning the free lists.
 * @param i value of the number, read as unsigned.
 * @return the new number.
 */
struct MprecBigint *_i2b(struct MprecReent *r, int i)
{
	struct MprecBigint *b = _Balloc(r, 1);

	b->x[0] = i;
	b->wds = 1;
	return b;
}

/**
 * Multiplies two big numbers into a new block.
 * @behavior MUST leave both operands unchanged and MUST trim leading zero words from the product.
 * @hazard The allocation is not checked for null.
 * @param r reentrancy state owning the free lists.
 * @param a first factor.
 * @param b second factor.
 * @return the product.
 */
struct MprecBigint *_multiply(struct MprecReent *r, struct MprecBigint *a, struct MprecBigint *b)
{
	struct MprecBigint *c;
	int k, wa, wb, wc;
	unsigned int *x, *xa, *xae, *xb, *xbe, *xc, *xc0;
	unsigned int y;
	unsigned int carry, low, high;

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
	for (x = c->x, xa = x + wc; x < xa; x++)
		*x = 0;
	xa = a->x;
	xae = xa + wa;
	xb = b->x;
	xbe = xb + wb;
	xc0 = c->x;
	for (; xb < xbe; xb++, xc0++) {
		if ((y = *xb & 65535) != 0) {
			x = xa;
			xc = xc0;
			carry = 0;
			do {
				low = (*x & 65535) * y + (*xc & 65535) + carry;
				carry = low >> 16;
				high = (*x++ >> 16) * y + (*xc >> 16) + carry;
				carry = high >> 16;
				((unsigned short *)xc)[1] = high;
				((unsigned short *)xc)[0] = low;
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
				((unsigned short *)xc)[1] = low;
				((unsigned short *)xc)[0] = high;
				xc++;
				high = (*x++ >> 16) * y + (*xc & 65535) + carry;
				carry = high >> 16;
			} while (x < xae);
			*xc = high;
		}
	}
	for (xc0 = c->x, xc = xc0 + wc; wc > 0 && !*--xc; --wc)
		;
	c->wds = wc;
	return c;
}

/**
 * Multiplies a big number by a power of five.
 * @behavior MUST cache 625 raised to powers of two on the reentrancy state, and MUST consume b.
 * @hazard b MUST NOT be used after the call. A negative exponent does not terminate.
 * @param r reentrancy state owning the free lists and the cached powers.
 * @param b number to scale.
 * @param exponent power of five, zero or more.
 * @return the scaled number, which MAY be a different block.
 */
struct MprecBigint *_pow5mult(struct MprecReent *r, struct MprecBigint *b, int exponent)
{
	static const int p05[3] = { 5, 25, 125 };
	struct MprecBigint *power, *next, *product;
	int low = exponent & 3;

	if (low)
		b = _multadd(r, b, p05[low - 1], 0);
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

/**
 * Shifts a big number left into a new block.
 * @behavior MUST free b after copying its words.
 * @hazard b MUST NOT be used after the call, and the allocation is not checked for null.
 * @param r reentrancy state owning the free lists.
 * @param b number with at least one word.
 * @param shift bit count, zero or more.
 * @return the shifted number.
 */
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

/**
 * Compares the magnitudes of two big numbers.
 * @behavior MUST compare word counts first, then words from the most significant down. Signs MUST be ignored.
 * @param a left number, without leading zero words.
 * @param b right number, without leading zero words.
 * @return negative when a is smaller, zero when equal, positive when a is larger.
 */
int __mcmp(struct MprecBigint *a, struct MprecBigint *b)
{
	int n = b->wds;
	int diff = a->wds - n;
	/* The right cursor reuses the byte count register after both end addresses are formed. */
	register unsigned int *x;
	register unsigned int *start;
	register unsigned int *base;
	register unsigned int *y;
	register int bytes;

	if (diff)
		return diff;
	bytes = n * sizeof(unsigned int);
	start = a->x;
	base = b->x;
	x = (unsigned int *)((char *)start + bytes);
	y = (unsigned int *)((char *)base + bytes);
	do {
		if (*--x != *--y)
			return *x < *y ? -1 : 1;
	} while (x > start);
	return 0;
}

/**
 * Computes the magnitude of the difference of two big numbers.
 * @behavior MUST return a new block with sign set to 1 when a is smaller than b, else 0. Equal operands give a single
 * zero word.
 * @hazard The allocation is not checked for null.
 * @param r reentrancy state owning the free lists.
 * @param a minuend.
 * @param b subtrahend.
 * @return the difference.
 */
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

/**
 * A double seen as its value or as its two 32 bit words.
 * @behavior mprec.c MUST use it to read and build the exponent and mantissa fields. value is the IEEE double; word.lo
 * holds mantissa bits 0 to 31; word.hi holds the sign, the 11 exponent bits and mantissa bits 32 to 51.
 */
typedef union {
	double value;
	/**
	 * The two words of the double, low word first.
	 * @behavior lo and hi MUST be read and written only through the enclosing union.
	 */
	struct { unsigned int lo, hi; } word;
} double_words;

/**
 * Gives the weight of the last mantissa bit of a double.
 * @behavior MUST return a denormal when the unit is below the normal range.
 * @note The unused volatile array keeps the 16 byte stack frame of the original code.
 * @param value finite double; only its exponent is used.
 * @return one unit in the last place of value.
 */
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

/**
 * Converts the leading bits of a big number to a double.
 * @behavior MUST return the top 53 bits as a value from 1 up to but not including 2, truncating the rest.
 * @hazard b needs at least one word and a nonzero top word.
 * @note The unused volatile array keeps the stack frame of the original code.
 * @param b number to convert.
 * @param[out] exponent count of significant bits in the top word, 1 to 32.
 * @return the normalised leading bits.
 */
double _b2d(struct MprecBigint *b, int *exponent)
{
	unsigned int *start = b->x, *p = start + b->wds;
	unsigned int high = *--p, low;
	int shift = _hi0bits(high);
	register int right;
	register int left;
	double_words result;
	volatile double frame[1]; /* Preserve the original stack frame. */

	*exponent = 32 - shift;
	if (shift < 11) {
		result.word.hi = 0x3ff00000 | (high >> (11 - shift));
		{
			register unsigned int next = p > start ? *--p : 0;

			right = 11 - shift;
			left = shift + 21;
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

/**
 * Splits a double into an odd big integer and a power of two.
 * @behavior MUST ignore the sign and MUST strip trailing zero bits from the integer.
 * @hazard The allocation is not checked for null.
 * @param r reentrancy state owning the free lists.
 * @param value finite nonzero double.
 * @param[out] exponent power of two such that the result times 2 to it equals the magnitude of value.
 * @param[out] bits number of significant bits in the result.
 * @return the integer mantissa.
 */
struct MprecBigint *_d2b(struct MprecReent *r, double value, int *exponent, int *bits)
{
	double_words x;
	struct MprecBigint *b;
	int e, i, k;
	unsigned int *out, y, z;

	x.value = value;
	b = _Balloc(r, 1);
	out = b->x;
	z = x.word.hi & 0xfffff;
	x.word.hi &= 0x7fffffff;
	if ((e = (int)(x.word.hi >> 20)) != 0)
		z |= 0x100000;
	if ((y = x.word.lo) != 0) {
		if ((k = _lo0bits(&y)) != 0) {
			out[0] = y | z << (32 - k);
			z >>= k;
		} else
			out[0] = y;
		i = b->wds = (out[1] = z) ? 2 : 1;
	} else {
		k = _lo0bits(&z);
		out[0] = z;
		i = b->wds = 1;
		k += 32;
	}
	if (e) {
		*exponent = e - 1023 - 52 + k;
		*bits = 53 - k;
	} else {
		*exponent = e - 1023 - 52 + 1 + k;
		*bits = 32 * i - _hi0bits(out[i - 1]);
	}
	return b;
}

/**
 * Approximates the quotient of two big numbers as a double.
 * @behavior MUST convert both operands with _b2d and MUST move their scale difference into one exponent field.
 * @param a dividend, nonzero.
 * @param b divisor, nonzero.
 * @return the quotient.
 */
double _ratio(struct MprecBigint *a, struct MprecBigint *b)
{
	double_words x, y;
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

/**
 * Raises ten to the power n, despite its name.
 * @behavior MUST read the table of powers of ten below 24 and MUST multiply repeatedly from 24 up.
 * @hazard A negative n indexes ahead of the table.
 * @param n power of ten, zero or more.
 * @return ten to the n.
 */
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

const double __mprec_tens[] = {
	1e0, 1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8, 1e9,
	1e10, 1e11, 1e12, 1e13, 1e14, 1e15, 1e16, 1e17, 1e18, 1e19,
	1e20, 1e21, 1e22, 1e23, 1e24
};

const double __mprec_bigtens[] = { 1e16, 1e32, 1e64, 1e128, 1e256 };

const double __mprec_tinytens[] = { 1e-16, 1e-32, 1e-64, 1e-128, 1e-256 };
