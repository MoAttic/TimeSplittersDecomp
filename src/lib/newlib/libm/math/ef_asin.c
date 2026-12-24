#include "../../../../../include/libm_math.h"

/* ef_asin.c -- float version of e_asin.c.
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
static const float one RODATA = 1.0000000000e+00;
static const float huge RODATA = 1.000e+30;
static const float pio2_hi RODATA = 1.5707962513e+00;
static const float pio2_lo RODATA = 7.5497894159e-08;
static const float pio4_hi RODATA = 7.8539818525e-01;
static const float pS0 RODATA = 1.6666667163e-01;
static const float pS1 RODATA = -3.2556581497e-01;
static const float pS2 RODATA = 2.0121252537e-01;
static const float pS3 RODATA = -4.0055535734e-02;
static const float pS4 RODATA = 7.9153501429e-04;
static const float pS5 RODATA = 3.4793309169e-05;
static const float qS1 RODATA = -2.4033949375e+00;
static const float qS2 RODATA = 2.0209457874e+00;
static const float qS3 RODATA = -6.8828397989e-01;
static const float qS4 RODATA = 7.7038154006e-02;

/**
 * Computes the arc sine in radians, in the range -pi/2 to pi/2.
 *
 * @behavior Returns x unchanged for |x| < 2^-27, including signed zero. For |x| < 0.5
 * returns x + x*R(x*x), with R a rational approximation. For |x| in [0.5, 1) derives the
 * angle from sqrt((1 - |x|) / 2), with a split-precision path up to 0.975, and restores
 * the sign of x. Returns about +-pi/2 for x = +-1. A domain error (|x| > 1, infinity or
 * NaN) evaluates 0/0, which is NaN under IEEE 754. Calls __ieee754_sqrtf, writes no
 * global state and does not set errno.
 *
 * @param x sine of the angle; SHOULD lie in [-1, 1]
 * @return the angle in radians
 * @note The EE FPU has no NaN or infinity, so on the console the IEEE results named here
 * differ: a division by zero yields a signed maximum float and raises a status flag.
 */
float __ieee754_asinf(float x)
{
	float t, w, p, q, c, r, s;
	int hx, ix;

	GET_FLOAT_WORD(hx, x);
	ix = hx & 0x7fffffff;
	if (ix == 0x3f800000) {
		/* asin(1)=+-pi/2 with inexact */
		return x * pio2_hi + x * pio2_lo;
	} else if (ix > 0x3f800000) { /* |x|>= 1 */
		return (x - x) / (x - x); /* asin(|x|>1) is NaN */
	}
	/* A barrier, so the compiler leaves the branch slot above to the assembler. */
	__asm__("");
	if (ix < 0x3f000000) { /* |x|<0.5 */
		if (ix < 0x32000000) { /* if |x| < 2**-27 */
			if (huge + x > one)
				return x; /* return x with inexact if x!=0*/
		} else
			t = x * x;
		p = t * (pS0 + t * (pS1 + t * (pS2 + t * (pS3 + t * (pS4 + t * pS5)))));
		q = one + t * (qS1 + t * (qS2 + t * (qS3 + t * qS4)));
		w = p / q;
		return x + x * w;
	}
	/* 1> |x|>= 0.5 */
	w = one - fabsf(x);
	t = w * (float)0.5;
	p = t * (pS0 + t * (pS1 + t * (pS2 + t * (pS3 + t * (pS4 + t * pS5)))));
	q = one + t * (qS1 + t * (qS2 + t * (qS3 + t * qS4)));
	s = __ieee754_sqrtf(t);
	if (ix >= 0x3F79999A) { /* if |x| > 0.975 */
		w = p / q;
		t = pio2_hi - ((float)2.0 * (s + s * w) - pio2_lo);
	} else {
		int iw;
		w = s;
		GET_FLOAT_WORD(iw, w);
		SET_FLOAT_WORD(w, iw & 0xfffff000);
		c = (t - w * w) / (s + w);
		r = p / q;
		p = (float)2.0 * s * r - (pio2_lo - (float)2.0 * c);
		q = pio4_hi - (float)2.0 * w;
		t = pio4_hi - (p - q);
	}
	if (hx > 0)
		return t;
	else
		return -t;
}
