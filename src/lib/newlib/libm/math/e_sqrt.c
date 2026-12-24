#include "../../../../../include/libm_math.h"

/* e_sqrt.c -- Square root, taken one bit per step in integer words.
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
#define INSERT_WORDS(x, h, l)        \
	do {                         \
		DoubleBits b;        \
		b.words.high = (h);  \
		b.words.low = (l);   \
		(x) = b.value;       \
	} while (0)

#define RODATA __attribute__((section(".rodata")))
static const double one RODATA = 1.0;
static const double tiny RODATA = 1.0e-300;

/**
 * Square root of a double, taken one bit per step in integer words.
 *
 * @behavior Returns input * input + input for infinity and NaN, which keeps +infinity and yields
 * NaN for -infinity. Returns input for +-0 and NaN for any other negative value. Otherwise scales
 * subnormal input, halves the exponent, extracts the root and rounds the last bit up to even.
 * Writes no memory and does not set errno.
 *
 * @param input any double
 * @return the square root of input
 * @note Three empty assembly statements remain. No C form found reproduces the 16 spare bytes of
 * the retail stack frame, or its order of the exponent shift against the load of the bias.
 */
double __ieee754_sqrt(double input)
{
	double z;
	/* Never read or written; its stack slot gives the frame its retail size. */
	double frame_slot;
	int sign = (int)0x80000000;
	unsigned int r, t1, s1, ix1, q1;
	int ix0, s0, q, m, t, i;
	int half_root, bias;

	__asm__("" : "=m"(frame_slot));
	EXTRACT_WORDS(ix0, ix1, input);

	if ((ix0 & 0x7ff00000) == 0x7ff00000)
		return input * input + input;
	if (ix0 <= 0) {
		if (((ix0 & (~sign)) | ix1) == 0)
			return input;
		else if (ix0 < 0)
			return (input - input) / (input - input);
	}
	/* Normalize a subnormal significand. */
	m = ix0 >> 20;
	if (m == 0) {
		while (ix0 == 0) {
			m -= 21;
			ix0 |= ix1 >> 11;
			ix1 <<= 21;
		}
		for (i = 0; (ix0 & 0x00100000) == 0; i++)
			ix0 <<= 1;
		m -= i - 1;
		ix0 |= ix1 >> (32 - i);
		ix1 <<= i;
	}
	m -= 1023;
	ix0 = (ix0 & 0x000fffff) | 0x00100000;
	if (m & 1) {
		ix0 += ix0 + ((ix1 & sign) >> 31);
		ix1 += ix1;
	}
	m >>= 1;

	/* Extract one root bit per step, carrying the remainder into the low word. */
	ix0 += ix0 + ((ix1 & sign) >> 31);
	ix1 += ix1;
	q = q1 = s0 = s1 = 0;
	r = 0x00200000;
	while (r != 0) {
		t = s0 + r;
		if (t <= ix0) {
			s0 = t + r;
			ix0 -= t;
			q += r;
		}
		ix0 += ix0 + ((ix1 & sign) >> 31);
		ix1 += ix1;
		r >>= 1;
	}
	r = sign;
	while (r != 0) {
		t1 = s1 + r;
		t = s0;
		if ((t < ix0) || ((t == ix0) && (t1 <= ix1))) {
			s1 = t1 + r;
			if (((t1 & sign) == sign) && (s1 & sign) == 0)
				s0 += 1;
			ix0 -= t;
			if (ix1 < t1)
				ix0 -= 1;
			ix1 -= t1;
			q1 += r;
		}
		ix0 += ix0 + ((ix1 & sign) >> 31);
		ix1 += ix1;
		r >>= 1;
	}

	/* A nonzero remainder requires rounding before the exponent is restored. */
	if ((ix0 | ix1) != 0) {
		z = one - tiny;
		if (z >= one) {
			z = one + tiny;
			if (q1 == 0xffffffffU) {
				q1 = 0;
				q += 1;
			} else if (z > one) {
				if (q1 == 0xfffffffeU)
					q += 1;
				q1 += 2;
			} else
				q1 += q1 & 1;
		}
	}
	ix1 = q1 >> 1;
	half_root = q >> 1;
	/* Orders the shift after the low word, then the bias load after the shift. */
	__asm__("" : "+r"(half_root) : "r"(ix1));
	__asm__("" : "=r"(bias) : "0"(0x3fe00000), "r"(half_root));
	ix0 = half_root + bias;
	if ((q & 1) == 1)
		ix1 |= sign;
	ix0 += m << 20;
	INSERT_WORDS(z, ix0, ix1);
	return z;
}
