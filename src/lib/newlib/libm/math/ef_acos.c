#include "../../../../../include/libm_math.h"

/* ef_acos.c -- float version of e_acos.c.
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

typedef union {
	float value;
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
static const float pi RODATA = 3.1415925026e+00;
static const float pio2_hi RODATA = 1.5707962513e+00;
static const float pio2_lo RODATA = 7.5497894159e-08;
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

float __ieee754_acosf(float x)
{
	float z, p, q, r, w, s, c, df;
	int hx, ix;

	GET_FLOAT_WORD(hx, x);
	ix = hx & 0x7fffffff;
	if (ix == 0x3f800000) { /* |x|==1 */
		if (hx > 0)
			return 0.0; /* acos(1) = 0 */
		else
			return pi + (float)2.0 * pio2_lo; /* acos(-1)= pi */
	} else if (ix > 0x3f800000) { /* |x| >= 1 */
		return (x - x) / (x - x); /* acos(|x|>1) is NaN */
	}
	/* A barrier, so the compiler leaves the branch slot above to the assembler. */
	__asm__("");
	if (ix < 0x3f000000) { /* |x| < 0.5 */
		if (ix <= 0x23000000)
			return pio2_hi + pio2_lo; /* if|x|<2**-57*/
		z = x * x;
		p = z * (pS0 + z * (pS1 + z * (pS2 + z * (pS3 + z * (pS4 + z * pS5)))));
		q = one + z * (qS1 + z * (qS2 + z * (qS3 + z * qS4)));
		r = p / q;
		return pio2_hi - (x - (pio2_lo - x * r));
	} else if (hx < 0) { /* x < -0.5 */
		z = (one + x) * (float)0.5;
		p = z * (pS0 + z * (pS1 + z * (pS2 + z * (pS3 + z * (pS4 + z * pS5)))));
		q = one + z * (qS1 + z * (qS2 + z * (qS3 + z * qS4)));
		s = __ieee754_sqrtf(z);
		r = p / q;
		w = r * s - pio2_lo;
		return pi - (float)2.0 * (s + w);
	} else { /* x > 0.5 */
		int idf;
		z = (one - x) * (float)0.5;
		s = __ieee754_sqrtf(z);
		df = s;
		GET_FLOAT_WORD(idf, df);
		SET_FLOAT_WORD(df, idf & 0xfffff000);
		c = (z - df * df) / (s + df);
		p = z * (pS0 + z * (pS1 + z * (pS2 + z * (pS3 + z * (pS4 + z * pS5)))));
		q = one + z * (qS1 + z * (qS2 + z * (qS3 + z * qS4)));
		r = p / q;
		w = r * s + c;
		return (float)2.0 * (df + w);
	}
}
