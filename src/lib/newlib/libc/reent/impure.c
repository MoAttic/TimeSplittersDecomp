#include "../../../../../include/impure_layout.h"


#ifdef VERSION_US_1_1
static const char localec[8] __attribute__((section(".rodata"))) = "C";
#else
static const char localec[16] __attribute__((section(".rodata"))) = "C";
#endif

struct reent impure_data __attribute__((section(".data"))) = {
	0, &impure_data.sf[0][0], &impure_data.sf[1][0], &impure_data.sf[2][0], 0, { 0 }, 0, localec, { 0 }, 1
};

struct reent *_impure_ptr __attribute__((section(".data"))) = &impure_data;
