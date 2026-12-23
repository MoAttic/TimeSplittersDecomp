#ifndef DTOA_LAYOUT_H
#define DTOA_LAYOUT_H

struct DtoaBigint {
	struct DtoaBigint *next;
	int k;
	int maxwds;
	int sign;
	int wds;
	unsigned int x[1];
};

struct DtoaReent {
	char pad[64];
	struct DtoaBigint *result;
	int result_k;
};

#endif
