#include "../../../../../include/libm_math.h"

/* e_atan2.c -- Arc tangent of y/x.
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
 * Overlay that reads or writes the IEEE 754 binary64 bit pattern of a double as two words.
 *
 * @behavior Both members share the same 64 bits of storage, low word first (little endian). A store
 * to one member and a load of the other reinterprets the bits with no numeric conversion.
 */
typedef union {
	/** The number as a double. */
	double value;
	/** The same bits as two 32 bit words. */
	struct {
		/** Fraction bits 31 to 0. */
		unsigned int low;
		/** Sign, exponent and fraction bits 51 to 32. */
		int high;
	} words;
} DoubleBits;
#define EXTRACT_WORDS(h, l, x)       \
	do {                         \
		DoubleBits b;        \
		b.value = (x);       \
		(h) = b.words.high;  \
		(l) = b.words.low;   \
	} while (0)
#define GET_HIGH_WORD(h, x)         \
	do {                        \
		DoubleBits b;       \
		b.value = (x);      \
		(h) = b.words.high; \
	} while (0)
#define SET_HIGH_WORD(x, h)         \
	do {                        \
		DoubleBits b;       \
		b.value = (x);      \
		b.words.high = (h); \
		(x) = b.value;      \
	} while (0)

#define RODATA __attribute__((section(".rodata")))
static const double tiny RODATA = 1.0e-300;
static const double zero RODATA = 0.0;
static const double pi_o_4 RODATA = 7.8539816339744827900e-01; /* 0x3FE921FB, 0x54442D18 */
static const double pi_o_2 RODATA = 1.5707963267948965580e+00; /* 0x3FF921FB, 0x54442D18 */
static const double pi RODATA = 3.1415926535897931160e+00;     /* 0x400921FB, 0x54442D18 */
static const double pi_lo RODATA = 1.2246467991473531772e-16;  /* 0x3CA1A626, 0x33145C07 */
/* Writable, so that the compiler loads it from .rodata instead of pooling -zero in .sdata. */
static double negative_zero RODATA = -0.0;

/**
 * Computes the angle of the point (x, y) from the positive x axis, using both signs.
 *
 * @behavior Cases are tested in this order. A NaN operand returns x + y. x = 1 returns
 * atan(y). y = +-0 returns y for positive x and +-pi (sign of y) for negative x.
 * x = +-0 returns +-pi/2. With x infinite, an infinite y gives +-pi/4 or +-3pi/4, and a finite
 * y gives +-0 or +-pi. An infinite y alone gives +-pi/2. Otherwise takes
 * atan(|y / x|), replaced by about pi/2 when the exponent gap k of y over x exceeds 60, or
 * by 0 when x < 0 and k < -60, then places it in the quadrant. Writes no global state and does
 * not set errno.
 *
 * @param y ordinate of the point, any double
 * @param x abscissa of the point, any double
 * @return the angle in radians, in the range -pi to pi
 */
double __ieee754_atan2(double y, double x)
{
	double z;
	int k, m, hx, hy, ix, iy;
	unsigned int lx, ly;

	EXTRACT_WORDS(hx, lx, x);
	ix = hx & 0x7fffffff;
	EXTRACT_WORDS(hy, ly, y);
	iy = hy & 0x7fffffff;
	if (((ix | ((lx | -lx) >> 31)) > 0x7ff00000) || ((iy | ((ly | -ly) >> 31)) > 0x7ff00000)) /* x or y is NaN */
		return x + y;
	if (((hx - 0x3ff00000) | lx) == 0)
		return atan(y); /* x=1.0 */
	m = ((hy >> 31) & 1) | ((hx >> 30) & 2); /* 2*sign(x)+sign(y) */

	/* when y = 0 */
	if ((iy | ly) == 0) {
		switch (m) {
		case 0:
		case 1:
			return y; /* atan(+-0,+anything)=+-0 */
		case 2:
			return pi + tiny; /* atan(+0,-anything) = pi */
		case 3:
			return -pi - tiny; /* atan(-0,-anything) =-pi */
		}
	}
	/* when x = 0 */
	if ((ix | lx) == 0)
		return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

	/* when x is INF */
	if (ix == 0x7ff00000) {
		if (iy == 0x7ff00000) {
			switch (m) {
			case 0:
				return pi_o_4 + tiny; /* atan(+INF,+INF) */
			case 1:
				return -pi_o_4 - tiny; /* atan(-INF,+INF) */
			case 2:
				return 3.0 * pi_o_4 + tiny; /*atan(+INF,-INF)*/
			case 3:
				return -3.0 * pi_o_4 - tiny; /*atan(-INF,-INF)*/
			}
		} else {
			switch (m) {
			case 0:
				return zero; /* atan(+...,+INF) */
			case 1:
				return negative_zero; /* atan(-...,+INF) */
			case 2:
				return pi + tiny; /* atan(+...,-INF) */
			case 3:
				return -pi - tiny; /* atan(-...,-INF) */
			}
		}
	}
	/* when y is INF */
	if (iy == 0x7ff00000)
		return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

	/* compute y/x */
	k = (iy - ix) >> 20;
	if (k > 60)
		z = pi_o_2 + 0.5 * pi_lo; /* |y/x| >  2**60 */
	else if (hx < 0 && k < -60)
		z = 0.0; /* |y|/x < -2**60 */
	else
		z = atan(fabs(y / x)); /* safe to do y/x */
	switch (m) {
	case 0:
		return z; /* atan(+,+) */
	case 1: {
		unsigned int zh;
		GET_HIGH_WORD(zh, z);
		SET_HIGH_WORD(z, zh ^ 0x80000000);
	}
		return z; /* atan(-,+) */
	case 2:
		return pi - (z - pi_lo); /* atan(+,-) */
	default: /* case 3 */
		return (z - pi_lo) - pi; /* atan(-,-) */
	}
}
