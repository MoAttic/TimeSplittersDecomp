#ifndef IMPURE_LAYOUT_H
#define IMPURE_LAYOUT_H

struct ImpureGlue {
	struct ImpureGlue *next;
	int niobs;
	char *iobs;
};

struct reent {
	int err;
	char *in;
	char *out;
	char *errp;
	int inc;
	char emergency[25];
	int category;
	const char *locale;
	char pad1[32];
	int rand_lo;
	int rand_hi;
	char pad2[376];
	struct ImpureGlue sglue;
	char sf[3][88];
};

#endif
