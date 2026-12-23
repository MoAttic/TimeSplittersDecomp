#include "../../../../../include/libm_math.h"
int isnanf(float x)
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
	bias = 0x7f800000U;
	__asm__ volatile("" : "+r"(bias));
	magnitude &= mask;
	magnitude = bias - magnitude;
	return magnitude >> 31;
}
