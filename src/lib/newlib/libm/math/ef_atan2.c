#include "../../../../../include/libm_math.h"

/* ef_atan2.c -- float version of e_atan2.c.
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
static const float tiny RODATA = 1.0e-30;
static const float zero RODATA = 0.0;
static const float pi_o_4 RODATA = 7.8539818525e-01;
static const float pi_o_2 RODATA = 1.5707963705e+00;
static const float pi RODATA = 3.1415925026e+00;
static const float pi_lo RODATA = 1.5099578832e-07;
/* Not const, so that the compiler loads it from .rodata instead of pooling -zero in .sdata. */
static float negative_zero RODATA = -0.0f;

/**
 * Computes the angle of the point (x, y) from the positive x axis, using both signs.
 *
 * @behavior Cases are tested in this order. A NaN operand returns x + y. x = 1 returns
 * atanf(y). y = +-0 returns y for positive x and +-pi (sign of y) for negative x, zero
 * included by its sign bit. x = +-0 returns +-pi/2 (sign of y). With x infinite, an
 * infinite y gives +-pi/4 or +-3pi/4, and a finite y gives +-0 or +-pi. An infinite y
 * alone gives +-pi/2. Otherwise takes atanf(|y/x|), replaced by about pi/2 when the
 * exponent gap k of y over x exceeds 60, or by 0 when x < 0 and k < -60, then places it
 * in the quadrant. Writes no global state and does not set errno.
 *
 * @param y ordinate of the point, any value
 * @param x abscissa of the point, any value
 * @return the angle in radians, in the range -pi to pi
 * @note The EE FPU has no NaN or infinity, so on the console the IEEE results named here
 * differ: a division by zero yields a signed maximum float and raises a status flag.
 */
float __ieee754_atan2f(float y, float x)
{
	float z;
	int k, m, hx, hy, ix, iy;

	GET_FLOAT_WORD(hx, x);
	ix = hx & 0x7fffffff;
	GET_FLOAT_WORD(hy, y);
	iy = hy & 0x7fffffff;
	if (ix > 0x7f800000 || iy > 0x7f800000) /* x or y is NaN */
		return x + y;
	if (hx == 0x3f800000)
		return atanf(y); /* x=1.0 */
	m = ((hy >> 31) & 1) | ((hx >> 30) & 2); /* 2*sign(x)+sign(y) */

	/* when y = 0 */
	if (iy == 0) {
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
	if (ix == 0)
		return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

	/* when x is INF */
	if (ix == 0x7f800000) {
		if (iy == 0x7f800000) {
			switch (m) {
			case 0:
				return pi_o_4 + tiny; /* atan(+INF,+INF) */
			case 1:
				return -pi_o_4 - tiny; /* atan(-INF,+INF) */
			case 2:
				return (float)3.0 * pi_o_4 + tiny; /*atan(+INF,-INF)*/
			case 3:
				return (float)-3.0 * pi_o_4 - tiny; /*atan(-INF,-INF)*/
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
	if (iy == 0x7f800000)
		return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

	/* compute y/x */
	k = (iy - ix) >> 23;
	if (k > 60)
		/* z = pi_o_2 + 0.5 * pi_lo. z lives in a general register here, and
		 * tools/cc.py expands li.s into an FP register whatever the target is. */
		__asm__("lui %0,0x3fc9\n\tori %0,%0,0x0fdc" : "=r"(z));
	else if (hx < 0 && k < -60)
		z = 0.0; /* |y|/x < -2**60 */
	else
		z = atanf(fabsf(y / x)); /* safe to do y/x */
	switch (m) {
	case 0:
		return z; /* atan(+,+) */
	case 1: {
		unsigned int zh;
		GET_FLOAT_WORD(zh, z);
		SET_FLOAT_WORD(z, zh ^ 0x80000000);
	}
		return z; /* atan(-,+) */
	case 2:
		return pi - (z - pi_lo); /* atan(+,-) */
	default: /* case 3 */
		return (z - pi_lo) - pi; /* atan(-,-) */
	}
}
