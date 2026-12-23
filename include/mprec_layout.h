#ifndef MPREC_LAYOUT_H
#define MPREC_LAYOUT_H

struct MprecBigint {
	struct MprecBigint *next;
	int k;
	int maxwds;
	int sign;
	int wds;
	unsigned int x[1];
};

struct MprecReent {
	char pad[72];
	struct MprecBigint *powers;
	struct MprecBigint **freelist;
};

struct MprecReent;
extern void *mprec_calloc_r(struct MprecReent *r, unsigned int n, unsigned int size) __asm__("_calloc_r");
extern const double mprec__mprec_tens[] __asm__("__mprec_tens");
extern const int powers[] __asm__("p05.27");

#endif
