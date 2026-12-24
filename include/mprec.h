#ifndef MPREC_H
#define MPREC_H

/* The multiple precision integers David M. Gay's strtod works on, and the routines of mprec.c that build them. */

/**
 * An unsigned multiple precision integer with a separate sign, used for exact decimal and binary floating point
 * conversion.
 * @behavior Declared for dtoa.c and strtod.c; same layout as MprecBigint, which mprec.c implements. _Balloc creates it
 * with room for 1 << k words and _Bfree returns it to the per thread free list; the holder of the pointer owns it until
 * then.
 * @hazard _Balloc may return null, and growing a number can replace its block, so callers MUST use the pointer returned
 * by the mprec routine.
 */
struct bigint {
	/** Link used by the free list and by the chain of cached powers of five. */
	struct bigint *next;
	/** Size class; capacity is 1 << k words. */
	int k;
	/** Capacity of x in words. */
	int maxwds;
	/** Set by __mdiff when the difference is negative; callers read it and clear it. */
	int sign;
	/** Number of words of x in use. */
	int wds;
	/** Magnitude in 32 bit words, least significant first; declared with one element but allocated with maxwds. */
	unsigned int x[1];
};

#include "newlib_reent.h"

struct MprecBigint;
struct MprecReent;
extern struct MprecBigint *_multadd(struct MprecReent *r, struct MprecBigint *b, int m, int a);
extern int _hi0bits(unsigned int x);

extern const double __infinity __attribute__((section(".rodata")));

extern struct bigint *_Balloc(struct _reent *r, int k);
extern void _Bfree(struct _reent *r, struct bigint *b);
extern struct bigint *_s2b(struct _reent *r, const char *s, int before, int digits,
			   unsigned int first);
extern struct bigint *_i2b(struct _reent *r, int i);
extern struct bigint *_multiply(struct _reent *r, struct bigint *a, struct bigint *b);
extern struct bigint *_pow5mult(struct _reent *r, struct bigint *b, int exponent);
extern struct bigint *_lshift(struct _reent *r, struct bigint *b, int shift);
extern int __mcmp(struct bigint *a, struct bigint *b);
extern struct bigint *__mdiff(struct _reent *r, struct bigint *a, struct bigint *b);
extern double _ulp(double value);
extern struct bigint *_d2b(struct _reent *r, double value, int *exponent, int *bits);
extern double _ratio(struct bigint *a, struct bigint *b);
extern const double __mprec_tens[];
extern const double __mprec_bigtens[];
extern const double __mprec_tinytens[];

#endif
