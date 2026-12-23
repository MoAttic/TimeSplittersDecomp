#ifndef MPREC_H
#define MPREC_H

/* The multiple precision integers David M. Gay's strtod works on, and the routines of mprec.c that build them. */

struct bigint {
	struct bigint *next;
	int k;
	int maxwds;
	int sign;
	int wds;
	unsigned int x[1];
};

struct _reent {
	int errno;
};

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
