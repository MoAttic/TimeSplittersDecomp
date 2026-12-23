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

#endif
