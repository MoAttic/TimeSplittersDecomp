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

/* The unit keeps its constants and tables in .rodata, where -G8 would otherwise put 4 byte ones in .sdata. */
#define RODATA __attribute__((section(".rodata")))

/** Bits of 2/pi, 8 per entry, most significant first; __kernel_rem_pio2f reads them to reduce large angles. */
static const int two_over_pi[] = {
	0xA2, 0xF9, 0x83, 0x6E, 0x4E, 0x44, 0x15, 0x29,
	0xFC, 0x27, 0x57, 0xD1, 0xF5, 0x34, 0xDD, 0xC0,
	0xDB, 0x62, 0x95, 0x99, 0x3C, 0x43, 0x90, 0x41,
	0xFE, 0x51, 0x63, 0xAB, 0xDE, 0xBB, 0xC5, 0x61,
	0xB7, 0x24, 0x6E, 0x3A, 0x42, 0x4D, 0xD2, 0xE0,
	0x06, 0x49, 0x2E, 0xEA, 0x09, 0xD1, 0x92, 0x1C,
	0xFE, 0x1D, 0xEB, 0x1C, 0xB1, 0x29, 0xA7, 0x3E,
	0xE8, 0x82, 0x35, 0xF5, 0x2E, 0xBB, 0x44, 0x84,
	0xE9, 0x9C, 0x70, 0x26, 0xB4, 0x5F, 0x7E, 0x41,
	0x39, 0x91, 0xD6, 0x39, 0x83, 0x53, 0x39, 0xF4,
	0x9C, 0x84, 0x5F, 0x8B, 0xBD, 0xF9, 0x28, 0x3B,
	0x1F, 0xF8, 0x97, 0xFF, 0xDE, 0x05, 0x98, 0x0F,
	0xEF, 0x2F, 0x11, 0x8B, 0x5A, 0x0A, 0x6D, 0x1F,
	0x6D, 0x36, 0x7E, 0xCF, 0x27, 0xCB, 0x09, 0xB7,
	0x4F, 0x46, 0x3F, 0x66, 0x9E, 0x5F, 0xEA, 0x2D,
	0x75, 0x27, 0xBA, 0xC7, 0xEB, 0xE5, 0xF1, 0x7B,
	0x3D, 0x07, 0x39, 0xF7, 0x8A, 0x52, 0x92, 0xEA,
	0x6B, 0xFB, 0x5F, 0xB1, 0x1F, 0x8D, 0x5D, 0x08,
	0x56, 0x03, 0x30, 0x46, 0xFC, 0x7B, 0x6B, 0xAB,
	0xF0, 0xCF, 0xBC, 0x20, 0x9A, 0xF4, 0x36, 0x1D,
	0xA9, 0xE3, 0x91, 0x61, 0x5E, 0xE6, 0x1B, 0x08,
	0x65, 0x99, 0x85, 0x5F, 0x14, 0xA0, 0x68, 0x40,
	0x8D, 0xFF, 0xD8, 0x80, 0x4D, 0x73, 0x27, 0x31,
	0x06, 0x06, 0x15, 0x56, 0xCA, 0x73, 0xA8, 0xC9,
	0x60, 0xE2, 0x7B, 0xC0, 0x8C, 0x6B,
};

/**
 * n*pi/2 for n from 1 to 32 with the low byte of each significand cleared. An argument whose high
 * 24 bits match entry n-1 lies near n*pi/2 and needs extra rounds. Entries are compared as words.
 */
static const FloatBits npio2_hw_bits[] = {
	{1.57077026e+00f}, {3.14154053e+00f}, {4.71228027e+00f}, {6.28308105e+00f},
	{7.85388184e+00f}, {9.42456055e+00f}, {1.09953613e+01f}, {1.25661621e+01f},
	{1.41369629e+01f}, {1.57077637e+01f}, {1.72783203e+01f}, {1.88491211e+01f},
	{2.04199219e+01f}, {2.19907227e+01f}, {2.35615234e+01f}, {2.51323242e+01f},
	{2.67031250e+01f}, {2.82739258e+01f}, {2.98447266e+01f}, {3.14155273e+01f},
	{3.29863281e+01f}, {3.45566406e+01f}, {3.61279297e+01f}, {3.76982422e+01f},
	{3.92695312e+01f}, {4.08398438e+01f}, {4.24111328e+01f}, {4.39814453e+01f},
	{4.55527344e+01f}, {4.71230469e+01f}, {4.86943359e+01f}, {5.02646484e+01f},
};

/** Value that ends the skipping of zero terms of the split argument. */
static const float zero RODATA = 0.0000000000e+00;
/** Rounding bias added before x*2/pi is truncated to n. */
static const float half RODATA = 5.0000000000e-01;
/** 2^8, the scale between successive 8 bit pieces of a large argument. */
static const float two8 RODATA = 2.5600000000e+02;
/** 2/pi, rounded to a float. */
static const float invpio2 RODATA = 6.3661980629e-01;
/** First 17 bits of pi/2. */
static const float pio2_1 RODATA = 1.5707855225e+00;
/** pi/2 - pio2_1. */
static const float pio2_1t RODATA = 1.0804334124e-05;
/** Second 17 bits of pi/2. */
static const float pio2_2 RODATA = 1.0804273188e-05;
/** pi/2 - (pio2_1 + pio2_2). */
static const float pio2_2t RODATA = 6.0770999344e-11;
/** Third 17 bits of pi/2. */
static const float pio2_3 RODATA = 6.0770943833e-11;
/** pi/2 - (pio2_1 + pio2_2 + pio2_3). */
static const float pio2_3t RODATA = 6.1232342629e-17;

/**
 * Reduces an angle by a multiple of pi/2 so that trigonometric kernels can evaluate it.
 *
 * @behavior Finds n and a remainder r = x - n*pi/2 with |r| about pi/4 or less, stored as
 * the unevaluated sum y[0] + y[1]. |x| <= pi/4 returns 0 and copies x. |x| < 3pi/4 uses
 * n = +-1. |x| up to about 2^7*pi/2 subtracts a split pi/2 in up to three rounds, using
 * the npio2_hw_bits table to skip the extra rounds. Larger values go to __kernel_rem_pio2f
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
		if (n < 32 && (ix & 0xffffff00) != npio2_hw_bits[n - 1].word) {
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
