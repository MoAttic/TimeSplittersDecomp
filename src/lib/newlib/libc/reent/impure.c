struct glue {
	struct glue *next;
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
	struct glue sglue;
	char sf[3][88];
};

#ifdef VERSION_US_1_1
static const char localec[8] __attribute__((section(".rodata"))) = "C";
#else
static const char localec[16] __attribute__((section(".rodata"))) = "C";
#endif

struct reent impure_data __attribute__((section(".data"))) = {
	0, &impure_data.sf[0][0], &impure_data.sf[1][0], &impure_data.sf[2][0], 0, { 0 }, 0, localec, { 0 }, 1
};

struct reent *_impure_ptr __attribute__((section(".data"))) = &impure_data;
