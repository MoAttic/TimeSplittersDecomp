#include "../../../../../include/libm_math.h"

/* ef_rem_pio2.c -- float version of e_rem_pio2.c.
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

/**
 * Reduces an angle by a multiple of pi/2 so that trigonometric kernels can evaluate it.
 *
 * @behavior Finds n and a remainder r = x - n*pi/2 with |r| about pi/4 or less, stored as
 * the unevaluated sum y[0] + y[1]. |x| <= pi/4 returns 0 and copies x. |x| < 3pi/4 uses
 * n = +-1. |x| up to about 2^7*pi/2 subtracts a split pi/2 in up to three rounds, using
 * the npio2_hw table to skip the extra rounds. Larger values go to __kernel_rem_pio2f
 * with the two_over_pi table, which yields n modulo 8. The returned n is negated for
 * negative x on the reducing paths. Infinity or NaN stores x - x in both elements and
 * returns 0. Writes only y.
 *
 * @hazard y is written without a check and MUST point to two writable floats.
 * @param x the angle in radians
 * @param[out] y receives the head y[0] and the tail y[1] of the remainder
 * @return the multiple of pi/2 removed; callers SHOULD use only its low bits
 * @note The EE FPU has no NaN or infinity, so on the console the IEEE results named here
 * differ: a division by zero yields a signed maximum float and raises a status flag.
 */
int __ieee754_rem_pio2f(float x, float *y)
{
	const float zero = 0.0000000000e+00;
	const float half = 5.0000000000e-01;
	const float two8 = 2.5600000000e+02;
	const float invpio2 = 6.3661980629e-01;
	const float pio2_1 = 1.5707855225e+00;
	const float pio2_1t = 1.0804334124e-05;
	const float pio2_2 = 1.0804273188e-05;
	const float pio2_2t = 6.0770999344e-11;
	const float pio2_3 = 6.0770943833e-11;
	const float pio2_3t = 6.1232342629e-17;
	float z, w, t, r, fn;
	float tx[3];
	int i, j, n, ix, hx;
	int e0, nx;

	GET_FLOAT_WORD(hx, x);
	ix = hx & 0x7fffffff;
	if (ix <= 0x3f490fd8) /* |x| ~<= pi/4, no need for reduction */
	{
		y[0] = x;
		y[1] = 0;
		return 0;
	}
	if (ix < 0x4016cbe4) /* |x| < 3pi/4, special case with n=+-1 */
	{
		if (hx > 0) {
			z = x - pio2_1;
			if ((ix & 0xfffffff0) != 0x3fc90fd0) /* 24+24 bit pi OK */
			{
				y[0] = z - pio2_1t;
				y[1] = (z - y[0]) - pio2_1t;
			} else /* near pi/2, use 24+24+24 bit pi */
			{
				z -= pio2_2;
				y[0] = z - pio2_2t;
				y[1] = (z - y[0]) - pio2_2t;
			}
			return 1;
		} else /* negative x */
		{
			z = x + pio2_1;
			if ((ix & 0xfffffff0) != 0x3fc90fd0) /* 24+24 bit pi OK */
			{
				y[0] = z + pio2_1t;
				y[1] = (z - y[0]) + pio2_1t;
			} else /* near pi/2, use 24+24+24 bit pi */
			{
				z += pio2_2;
				y[0] = z + pio2_2t;
				y[1] = (z - y[0]) + pio2_2t;
			}
			return -1;
		}
	}
	if (ix <= 0x43490f80) /* |x| ~<= 2^7*(pi/2), medium size */
	{
		t = fabsf(x);
		n = (int)(t * invpio2 + half);
		fn = (float)n;
		r = t - fn * pio2_1;
		w = fn * pio2_1t; /* 1st round good to 40 bit */
		if (n < 32 && (ix & 0xffffff00) != npio2_hw[n - 1]) {
			y[0] = r - w; /* quick check no cancellation */
		} else {
			unsigned int high;
			j = ix >> 23;
			y[0] = r - w;
			GET_FLOAT_WORD(high, y[0]);
			i = j - ((high >> 23) & 0xff);
			if (i > 8) /* 2nd iteration needed, good to 57 */
			{
				t = r;
				w = fn * pio2_2;
				r = t - w;
				w = fn * pio2_2t - ((t - r) - w);
				y[0] = r - w;
				GET_FLOAT_WORD(high, y[0]);
				i = j - ((high >> 23) & 0xff);
				if (i > 25) /* 3rd iteration need, 74 bits acc */
				{
					t = r; /* will cover all possible cases */
					w = fn * pio2_3;
					r = t - w;
					w = fn * pio2_3t - ((t - r) - w);
					y[0] = r - w;
				}
			}
		}
		y[1] = (r - y[0]) - w;
		if (hx < 0) {
			y[0] = -y[0];
			y[1] = -y[1];
			return -n;
		} else
			return n;
	}
	/* all other (large) arguments */
	if (ix >= 0x7f800000) /* x is inf or NaN */
	{
		y[0] = y[1] = x - x;
		return 0;
	}
	/* set z = scalbn(|x|,ilogb(|x|)-7) */
	e0 = (int)((ix >> 23) - 134); /* e0 = ilogb(z)-7; */
	SET_FLOAT_WORD(z, ix - ((int)e0 << 23));
	for (i = 0; i < 2; i++) {
		tx[i] = (float)((int)(z));
		z = (z - tx[i]) * two8;
	}
	tx[2] = z;
	nx = 3;
	while (tx[nx - 1] == zero)
		nx--; /* skip zero term */
	n = __kernel_rem_pio2f(tx, y, e0, nx, 2, two_over_pi);
	if (hx < 0) {
		y[0] = -y[0];
		y[1] = -y[1];
		return -n;
	}
	return n;
}

/* The constants and the two_over_pi and npio2_hw tables of this unit. */
__asm__(".include \"asm/data/lib/newlib/libm/math/ef_rem_pio2.c.0/rodata.s\"");
