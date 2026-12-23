#include "../../../../../include/dtoa.h"
/****************************************************************
 *
 * The author of this software is David M. Gay.
 *
 * Copyright (c) 1991 by AT&T.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose without fee is hereby granted, provided that this entire notice
 * is included in all copies of any software which is or includes a copy
 * or modification of this software and in all copies of the supporting
 * documentation for such software.
 *
 * THIS SOFTWARE IS BEING PROVIDED "AS IS", WITHOUT ANY EXPRESS OR IMPLIED
 * WARRANTY.  IN PARTICULAR, NEITHER THE AUTHOR NOR AT&T MAKES ANY
 * REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
 * OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
 *
 ***************************************************************/

#include "../../../../../include/dtoa_layout.h"

extern int __mcmp(struct DtoaBigint *a, struct DtoaBigint *b);

int quorem(struct DtoaBigint *b, struct DtoaBigint *s)
{
	int n, borrow, low, high;
	unsigned int factor;
	unsigned int *dst, *digits, *end, *src, *last, *divisor;
	unsigned int q, carry, product, upper;

	n = s->wds;
	if (b->wds < n)
		return 0;
	n--;
	divisor = src = s->x;
	last = src + n;
	digits = dst = b->x;
	end = dst + n;
	q = *end / (*last + 1);
	if (q) {
		borrow = 0;
		carry = 0;
		do {
			factor = *src++;
			product = (factor & 65535) * q + carry;
			upper = (factor >> 16) * q + (product >> 16);
			carry = upper >> 16;
			low = (*dst & 65535) - (product & 65535) + borrow;
			borrow = low >> 16;
			high = (*dst >> 16) - (upper & 65535) + borrow;
			borrow = high >> 16;
			((unsigned short *)dst)[0] = low;
			((unsigned short *)dst)[1] = high;
			dst++;
		} while (src <= last);
		if (!*end) {
			while (--end > digits && !*end)
				n--;
			b->wds = n;
		}
	}
	if (__mcmp(b, s) >= 0) {
		q++;
		borrow = 0;
		carry = 0;
		dst = digits;
		src = divisor;
		do {
			factor = *src++;
			product = (factor & 65535) + carry;
			upper = (factor >> 16) + (product >> 16);
			carry = upper >> 16;
			low = (*dst & 65535) - (product & 65535) + borrow;
			borrow = low >> 16;
			high = (*dst >> 16) - (upper & 65535) + borrow;
			borrow = high >> 16;
			((unsigned short *)dst)[0] = low;
			((unsigned short *)dst)[1] = high;
			dst++;
		} while (src <= last);
		end = digits + n;
		if (!*end) {
			while (--end > digits && !*end)
				n--;
			b->wds = n;
		}
	}
	return q;
}

union double_union {
	double d;
	unsigned int i[2];
};
extern struct DtoaBigint *_Balloc(struct DtoaReent *r, int k);
extern void _Bfree(struct DtoaReent *r, struct DtoaBigint *b);
extern struct DtoaBigint *_multadd(struct DtoaReent *r, struct DtoaBigint *b, int m, int a);
extern int _hi0bits(unsigned int x);
extern struct DtoaBigint *_i2b(struct DtoaReent *r, int i);
extern struct DtoaBigint *_multiply(struct DtoaReent *r, struct DtoaBigint *a, struct DtoaBigint *b);
extern struct DtoaBigint *_pow5mult(struct DtoaReent *r, struct DtoaBigint *b, int exponent);
extern struct DtoaBigint *_lshift(struct DtoaReent *r, struct DtoaBigint *b, int shift);
extern struct DtoaBigint *__mdiff(struct DtoaReent *r, struct DtoaBigint *a, struct DtoaBigint *b);
extern struct DtoaBigint *_d2b(struct DtoaReent *r, double value, int *exponent, int *bits);
extern void *memcpy(void *, const void *, unsigned int);
extern const double __mprec_tens[];
extern const double __mprec_bigtens[];

#define Exp_shift1 20
#define Exp_msk1 ((unsigned int)0x100000L)
#define Exp_mask ((unsigned int)0x7ff00000L)
#define P 53
#define Bias 1023
#define Exp_11 ((unsigned int)0x3ff00000L)
#define Frac_mask1 ((unsigned int)0xfffffL)
#define Ten_pmax 22
#define Bletch 0x10
#define Bndry_mask ((unsigned int)0xfffffL)
#define Sign_bit ((unsigned int)0x80000000L)
#define Log2P 1
#define Quick_max 14
#define Int_max 14
#define DBL_MAX_EXP 1024
#define n_bigtens 5
#define Bcopy(x, y) memcpy(&(x)->sign, &(y)->sign, (y)->wds * sizeof(int) + 2 * sizeof(int))

static const char infinity[] __attribute__((section(".rodata"), aligned(8))) = "Infinity";
static const char nan_string[] __attribute__((section(".rodata"), aligned(8))) = "NaN";
static const char zero_digit[] __attribute__((section(".rodata"), aligned(8))) = "0";
char *_dtoa_r(struct DtoaReent *ptr, double _d, int mode, int ndigits, int *decpt, int *sign,
	      char **rve)
{
	/*	Arguments ndigits, decpt, sign are similar to those
	of ecvt and fcvt; trailing zeros are suppressed from
	the returned string.  If not null, *rve is set to point
	to the end of the return value.  If d is +-Infinity or NaN,
	then *decpt is set to 9999.

	mode:
		0 ==> shortest string that yields d when read in
			and rounded to nearest.
		1 ==> like 0, but with Steele & White stopping rule;
			e.g. with IEEE P754 arithmetic , mode 0 gives
			1e23 whereas mode 1 gives 9.999999999999999e22.
		2 ==> max(1,ndigits) significant digits.  This gives a
			return value similar to that of ecvt, except
			that trailing zeros are suppressed.
		3 ==> through ndigits past the decimal point.  This
			gives a return value similar to that from fcvt,
			except that trailing zeros are suppressed, and
			ndigits can be negative.
		4-9 should give the same return values as 2-3, i.e.,
			4 <= mode <= 9 ==> same return as mode
			2 + (mode & 1).  These modes are mainly for
			debugging; often they run slower but sometimes
			faster than modes 2-3.
		4,5,8,9 ==> left-to-right digit generation.
		6-9 ==> don't try fast floating-point estimate
			(if applicable).

		Values of mode other than 0-9 are treated as mode 0.

		Sufficient space is allocated to the return value
		to hold the suppressed trailing zeros.
	*/

	int bbits, b2, b5, be, dig, i, ieps, ilim, ilim0, ilim1, j, j1, k, k0, k_check, leftright,
	    m2, m5, s2, s5, spec_case, try_quick;
	union double_union d, d2, eps;
	int L;
	int denorm;
	unsigned int x;
	struct DtoaBigint *b, *b1, *delta, *mlo, *mhi, *S;
	double ds;
	char *s, *s0;

	d.d = _d;

	if (ptr->result) {
		ptr->result->k = ptr->result_k;
		ptr->result->maxwds = 1 << ptr->result_k;
		_Bfree(ptr, ptr->result);
		ptr->result = 0;
	}

	if (d.i[1] & Sign_bit) {
		/* set sign for everything, including 0's and NaNs */
		*sign = 1;
		d.i[1] &= ~Sign_bit; /* clear sign bit */
	} else
		*sign = 0;

	if ((d.i[1] & Exp_mask) == Exp_mask) {
		/* Infinity or NaN */
		*decpt = 9999;
		s = !d.i[0] && !(d.i[1] & 0xfffff) ? (char *)infinity : (char *)nan_string;
		if (rve)
			*rve = s[3] ? s + 8 : s + 3;
		return s;
	}
	if (!d.d) {
		*decpt = 1;
		s = (char *)zero_digit;
		if (rve)
			*rve = s + 1;
		return s;
	}

	b = _d2b(ptr, d.d, &be, &bbits);
	if (i = (int)(d.i[1] >> Exp_shift1 & (Exp_mask >> Exp_shift1))) {
		d2.d = d.d;
		d2.i[1] &= Frac_mask1;
		d2.i[1] |= Exp_11;

		/* log(x)	~=~ log(1.5) + (x-1.5)/1.5
		 * log10(x)	 =  log(x) / log(10)
		 *		~=~ log(1.5)/log(10) + (x-1.5)/(1.5*log(10))
		 * log10(d) = (i-Bias)*log(2)/log(10) + log10(d2)
		 *
		 * This suggests computing an approximation k to log10(d) by
		 *
		 * k = (i - Bias)*0.301029995663981
		 *	+ ( (d2-1.5)*0.289529654602168 + 0.176091259055681 );
		 *
		 * We want k to be too large rather than too small.
		 * The error in the first-order Taylor series approximation
		 * is in our favor, so we just round up the constant enough
		 * to compensate for any error in the multiplication of
		 * (i - Bias) by 0.301029995663981; since |i - Bias| <= 1077,
		 * and 1077 * 0.30103 * 2^-52 ~=~ 7.2e-14,
		 * adding 1e-13 to the constant term more than suffices.
		 * Hence we adjust the constant term to 0.1760912590558.
		 * (We could get a more accurate k by invoking log10,
		 *  but this is probably not worthwhile.)
		 */

		i -= Bias;
		denorm = 0;
	} else {
		/* d is denormalized */

		i = bbits + be + (Bias + (P - 1) - 1);
		x = i > 32 ? d.i[1] << 64 - i | d.i[0] >> i - 32 : d.i[0] << 32 - i;
		d2.d = x;
		d2.i[1] -= 31 * Exp_msk1; /* adjust exponent */
		i -= (Bias + (P - 1) - 1) + 1;
		denorm = 1;
	}
	ds = (d2.d - 1.5) * 0.289529654602168 + 0.1760912590558 + i * 0.301029995663981;
	k = (int)ds;
	if (ds < 0. && ds != k)
		k--; /* want k = floor(ds) */
	k_check = 1;
	if (k >= 0 && k <= Ten_pmax) {
		if (d.d < __mprec_tens[k])
			k--;
		k_check = 0;
	}
	j = bbits - i - 1;
	if (j >= 0) {
		b2 = 0;
		s2 = j;
	} else {
		b2 = -j;
		s2 = 0;
	}
	if (k >= 0) {
		b5 = 0;
		s5 = k;
		s2 += k;
	} else {
		b2 -= k;
		b5 = -k;
		s5 = 0;
	}
	if (mode < 0 || mode > 9)
		mode = 0;
	try_quick = 1;
	if (mode > 5) {
		mode -= 4;
		try_quick = 0;
	}
	leftright = 1;
	switch (mode) {
	case 0:
	case 1:
		ilim = ilim1 = -1;
		i = 18;
		ndigits = 0;
		break;
	case 2:
		leftright = 0;
		/* no break */
	case 4:
		if (ndigits <= 0)
			ndigits = 1;
		ilim = ilim1 = i = ndigits;
		break;
	case 3:
		leftright = 0;
		/* no break */
	case 5:
		i = ndigits + k + 1;
		ilim = i;
		ilim1 = i - 1;
		if (i <= 0)
			i = 1;
	}
	j = sizeof(unsigned int);
	for (ptr->result_k = 0; sizeof(struct DtoaBigint) - sizeof(unsigned int) + j <= i; j <<= 1)
		ptr->result_k++;
	ptr->result = _Balloc(ptr, ptr->result_k);
	s = s0 = (char *)ptr->result;

	if (ilim >= 0 && ilim <= Quick_max && try_quick) {
		/* Try to get by with floating-point arithmetic. */

		i = 0;
		d2.d = d.d;
		k0 = k;
		ilim0 = ilim;
		ieps = 2; /* conservative */
		if (k > 0) {
			ds = __mprec_tens[k & 0xf];
			j = k >> 4;
			if (j & Bletch) {
				/* prevent overflows */
				j &= Bletch - 1;
				d.d /= __mprec_bigtens[n_bigtens - 1];
				ieps++;
			}
			for (; j; j >>= 1, i++)
				if (j & 1) {
					ieps++;
					ds *= __mprec_bigtens[i];
				}
			d.d /= ds;
		} else if (j1 = -k) {
			d.d *= __mprec_tens[j1 & 0xf];
			for (j = j1 >> 4; j; j >>= 1, i++)
				if (j & 1) {
					ieps++;
					d.d *= __mprec_bigtens[i];
				}
		}
		if (k_check && d.d < 1. && ilim > 0) {
			if (ilim1 <= 0)
				goto fast_failed;
			ilim = ilim1;
			k--;
			d.d *= 10.;
			ieps++;
		}
		eps.d = ieps * d.d + 7.;
		eps.i[1] -= (P - 1) * Exp_msk1;
		if (ilim == 0) {
			S = mhi = 0;
			d.d -= 5.;
			if (d.d > eps.d)
				goto one_digit;
			if (d.d < -eps.d)
				goto no_digits;
			goto fast_failed;
		}
		if (leftright) {
			/* Use Steele & White method of only
	   * generating digits needed.
	   */
			eps.d = 0.5 / __mprec_tens[ilim - 1] - eps.d;
			for (i = 0;;) {
				L = d.d;
				d.d -= L;
				*s++ = '0' + (int)L;
				if (d.d < eps.d)
					goto ret1;
				if (1. - d.d < eps.d)
					goto bump_up;
				if (++i >= ilim)
					break;
				eps.d *= 10.;
				d.d *= 10.;
			}
		} else {
			/* Generate ilim digits, then fix them up. */
			eps.d *= __mprec_tens[ilim - 1];
			for (i = 1;; i++, d.d *= 10.) {
				L = d.d;
				d.d -= L;
				*s++ = '0' + (int)L;
				if (i == ilim) {
					if (d.d > 0.5 + eps.d)
						goto bump_up;
					else if (d.d < 0.5 - eps.d) {
						while (*--s == '0')
							;
						s++;
						goto ret1;
					}
					break;
				}
			}
		}
	fast_failed:
		s = s0;
		d.d = d2.d;
		k = k0;
		ilim = ilim0;
	}

	/* Do we have a "small" integer? */

	if (be >= 0 && k <= Int_max) {
		/* Yes. */
		ds = __mprec_tens[k];
		if (ndigits < 0 && ilim <= 0) {
			S = mhi = 0;
			if (ilim < 0 || d.d <= 5 * ds)
				goto no_digits;
			goto one_digit;
		}
		for (i = 1;; i++) {
			L = d.d / ds;
			d.d -= L * ds;
			*s++ = '0' + (int)L;
			if (i == ilim) {
				d.d += d.d;
				if (d.d > ds || d.d == ds && L & 1) {
				bump_up:
					while (*--s == '9')
						if (s == s0) {
							k++;
							*s = '0';
							break;
						}
					++*s++;
				}
				break;
			}
			if (!(d.d *= 10.))
				break;
		}
		goto ret1;
	}

	m2 = b2;
	m5 = b5;
	mhi = mlo = 0;
	if (leftright) {
		if (mode < 2) {
			i = denorm ? be + (Bias + (P - 1) - 1 + 1) : 1 + P - bbits;
		} else {
			j = ilim - 1;
			if (m5 >= j)
				m5 -= j;
			else {
				s5 += j -= m5;
				b5 += j;
				m5 = 0;
			}
			if ((i = ilim) < 0) {
				m2 -= i;
				i = 0;
			}
		}
		b2 += i;
		s2 += i;
		mhi = _i2b(ptr, 1);
	}
	if (m2 > 0 && s2 > 0) {
		i = m2 < s2 ? m2 : s2;
		b2 -= i;
		m2 -= i;
		s2 -= i;
	}
	if (b5 > 0) {
		if (leftright) {
			if (m5 > 0) {
				mhi = _pow5mult(ptr, mhi, m5);
				b1 = _multiply(ptr, mhi, b);
				_Bfree(ptr, b);
				b = b1;
			}
			if (j = b5 - m5)
				b = _pow5mult(ptr, b, j);
		} else
			b = _pow5mult(ptr, b, b5);
	}
	S = _i2b(ptr, 1);
	if (s5 > 0)
		S = _pow5mult(ptr, S, s5);

	/* Check for special case that d is a normalized power of 2. */

	if (mode < 2) {
		if (!d.i[0] && !(d.i[1] & Bndry_mask) && d.i[1] & Exp_mask) {
			/* The special case */
			b2 += Log2P;
			s2 += Log2P;
			spec_case = 1;
		} else
			spec_case = 0;
	}

	/* Arrange for convenient computation of quotients:
   * shift left if necessary so divisor has 4 leading 0 bits.
   *
   * Perhaps we should just compute leading 28 bits of S once
   * and for all and pass them and a shift to quorem, so it
   * can do shifts and ors to compute the numerator for q.
   */

	if (i = ((s5 ? 32 - _hi0bits(S->x[S->wds - 1]) : 1) + s2) & 0x1f)
		i = 32 - i;
	if (i > 4) {
		i -= 4;
		b2 += i;
		m2 += i;
		s2 += i;
	} else if (i < 4) {
		i += 28;
		b2 += i;
		m2 += i;
		s2 += i;
	}
	if (b2 > 0)
		b = _lshift(ptr, b, b2);
	if (s2 > 0)
		S = _lshift(ptr, S, s2);
	if (k_check) {
		if (__mcmp(b, S) < 0) {
			k--;
			b = _multadd(ptr, b, 10, 0); /* we botched the k estimate */
			if (leftright)
				mhi = _multadd(ptr, mhi, 10, 0);
			ilim = ilim1;
		}
	}
	if (ilim <= 0 && mode > 2) {
		if (ilim < 0 || __mcmp(b, S = _multadd(ptr, S, 5, 0)) <= 0) {
			/* no digits, fcvt style */
		no_digits:
			k = -1 - ndigits;
			goto ret;
		}
	one_digit:
		*s++ = '1';
		k++;
		goto ret;
	}
	if (leftright) {
		if (m2 > 0)
			mhi = _lshift(ptr, mhi, m2);

		/* Compute mlo -- check for special case
       * that d is a normalized power of 2.
       */

		mlo = mhi;
		if (spec_case) {
			mhi = _Balloc(ptr, mhi->k);
			Bcopy(mhi, mlo);
			mhi = _lshift(ptr, mhi, Log2P);
		}

		for (i = 1;; i++) {
			dig = quorem(b, S) + '0';
			/* Do we yet have the shortest decimal string
	   * that will round to d?
	   */
			j = __mcmp(b, mlo);
			delta = __mdiff(ptr, S, mhi);
			j1 = delta->sign ? 1 : __mcmp(b, delta);
			_Bfree(ptr, delta);
			if (j1 == 0 && !mode && !(d.i[0] & 1)) {
				if (dig == '9')
					goto round_9_up;
				if (j > 0)
					dig++;
				*s++ = dig;
				goto ret;
			}
			if (j < 0 || j == 0 && !mode && !(d.i[0] & 1)) {
				if (j1 > 0) {
					b = _lshift(ptr, b, 1);
					j1 = __mcmp(b, S);
					if ((j1 > 0 || j1 == 0 && dig & 1) && dig++ == '9')
						goto round_9_up;
				}
				*s++ = dig;
				goto ret;
			}
			if (j1 > 0) {
				if (dig == '9') { /* possible if i == 1 */
				round_9_up:
					*s++ = '9';
					goto roundoff;
				}
				*s++ = dig + 1;
				goto ret;
			}
			*s++ = dig;
			if (i == ilim)
				break;
			b = _multadd(ptr, b, 10, 0);
			if (mlo == mhi)
				mlo = mhi = _multadd(ptr, mhi, 10, 0);
			else {
				mlo = _multadd(ptr, mlo, 10, 0);
				mhi = _multadd(ptr, mhi, 10, 0);
			}
		}
	} else
		for (i = 1;; i++) {
			*s++ = dig = quorem(b, S) + '0';
			if (i >= ilim)
				break;
			b = _multadd(ptr, b, 10, 0);
		}

	/* Round off last digit */

	b = _lshift(ptr, b, 1);
	j = __mcmp(b, S);
	if (j > 0 || j == 0 && dig & 1) {
	roundoff:
		while (*--s == '9')
			if (s == s0) {
				k++;
				*s++ = '1';
				goto ret;
			}
		++*s++;
	} else {
		while (*--s == '0')
			;
		s++;
	}
ret:
	_Bfree(ptr, S);
	if (mhi) {
		if (mlo && mlo != mhi)
			_Bfree(ptr, mlo);
		_Bfree(ptr, mhi);
	}
ret1:
	_Bfree(ptr, b);
	*s = 0;
	*decpt = k + 1;
	if (rve)
		*rve = s;
	return s0;
}

__asm__(".text\n.align 3");