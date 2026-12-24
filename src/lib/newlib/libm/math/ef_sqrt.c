#include "../../../../../include/libm_math.h"

/* ef_sqrt.c -- float version of e_sqrt.c.
 * Conversion to float by Ian Lance Taylor, Cygnus Support, ian@cygnus.com.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

/**
 * Overlays a single-precision value with its raw bit pattern, for integer tests and edits.
 *
 * @behavior Both members share the same 4 bytes. Writing one and reading the other
 * reinterprets the IEEE 754 binary32 encoding and converts no value.
 */
typedef union {
	/** The number as a float. */
	float value;
	/** The same bits as an integer: sign in bit 31, exponent in 30..23, mantissa in 22..0. */
	int word;
} FloatBits;
#define GET_FLOAT_WORD(i, x)   \
	do {                   \
		FloatBits b;   \
		b.value = (x); \
		(i) = b.word;  \
	} while (0)
#define SET_FLOAT_WORD(x, i)   \
	do {                   \
		FloatBits b;   \
		b.word = (i);  \
		(x) = b.value; \
	} while (0)

#define RODATA __attribute__((section(".rodata")))
static const float one RODATA = 1.0;
static const float tiny RODATA = 1.0e-30;

/**
 * Computes a square root bit by bit with integer arithmetic.
 *
 * @behavior Infinity or NaN returns x*x + x, so under IEEE 754 +infinity stays and
 * -infinity gives NaN. +0 and -0 return unchanged. Any other negative x evaluates 0/0,
 * a NaN under IEEE 754. A positive x, subnormals included, has its exponent halved and
 * its mantissa root built one bit per step; adding and subtracting a tiny value from 1
 * then probes the FPU rounding mode to round the last bit. Writes no global state and
 * does not set errno.
 *
 * @param x the radicand; SHOULD be zero or positive
 * @return the square root of x
 * @note The EE FPU has no NaN or infinity, so on the console the IEEE results named here
 * differ: a division by zero yields a signed maximum float and raises a status flag.
 */
float __ieee754_sqrtf(float x)
{
	float z;
	unsigned int r;
	int ix, s, q, m, t, i;

	GET_FLOAT_WORD(ix, x);

	/* take care of Inf and NaN */
	if ((ix & 0x7f800000) == 0x7f800000)
		return x * x + x;

	/* take care of zero */
	if (ix <= 0) {
		/* The zero and NaN cases share a return of their own. The pinned register and
		 * the barrier keep the compiler from merging it with the final return. */
		register float result __asm__("$f0") = x;

		if ((ix & 0x7fffffff) != 0) {
			if (ix >= 0)
				goto positive;
			result = (x - x) / (x - x);
		}
		__asm__("" : "+f"(result));
		return result;
	}
positive:

	/* normalize x */
	m = ix >> 23;
	if (m == 0) { /* subnormal x */
		for (i = 0; (ix & 0x00800000) == 0; i++)
			ix <<= 1;
		m -= i - 1;
	}
	m -= 127; /* unbias exponent */
	ix = (ix & 0x007fffff) | 0x00800000;
	if (m & 1) /* odd m, double x to make it even */
		ix += ix;
	m >>= 1;

	/* generate sqrt(x) bit by bit */
	ix += ix;
	q = s = 0;
	r = 0x01000000;

	while (r != 0) {
		t = s + r;
		if (t <= ix) {
			s = t + r;
			ix -= t;
			q += r;
		}
		ix += ix;
		r >>= 1;
	}

	/* use floating add to find out rounding direction */
	if (ix != 0) {
		z = one - tiny;
		if (z >= one) {
			z = one + tiny;
			if (z > one)
				q += 2;
			else
				q += (q & 1);
		}
	}
	ix = (q >> 1) + 0x3f000000;
	ix += (m << 23);
	SET_FLOAT_WORD(z, ix);
	return z;
}
