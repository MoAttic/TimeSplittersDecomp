#include "../../../../../include/libm_common.h"
int finitef(float x)
{
	union {
		float value;
		int word;
	} a;
	register unsigned int magnitude __asm__("$2");
	register unsigned int mask __asm__("$4");
	register unsigned int bias __asm__("$3");

	a.value = x;
	magnitude = a.word;
	__asm__ volatile("" : "+r"(magnitude));
	mask = 0x7fffffff;
	__asm__ volatile("" : "+r"(mask));
	bias = 0x80800000U;
	__asm__ volatile("" : "+r"(bias));
	magnitude &= mask;
	magnitude = magnitude + bias;
	__asm__("" : "+r"(magnitude));
	return magnitude >> 31;
}

__asm__(".text\n.align 3");
