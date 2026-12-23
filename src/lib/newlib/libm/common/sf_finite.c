#include "../../../../../include/libm_common.h"
int finitef(float x)
{
	union {
		float value;
		int word;
	} a;
	register unsigned int magnitude __asm__("$2");
	unsigned int mask;
	unsigned int bias;

	a.value = x;
	magnitude = a.word;
	__asm__ volatile("" : "+r"(magnitude));
	mask = 0x7fffffff;
	__asm__ volatile("" : "+r"(mask));
	bias = 0x80800000U;
	__asm__ volatile("" : "+r"(bias));
	magnitude &= mask;
	magnitude = magnitude + bias;
	return magnitude >> 31;
}
