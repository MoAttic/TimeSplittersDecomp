#include "../../../../../include/libm_math.h"
static const float huge __attribute__((section(".rodata"))) = 1.0e30f;

float floorf(float x)
{
	union { float value; int word; } bits;
	int word;
	int exponent;
	int mask;
	register float result __asm__("$f12");

	bits.value = x;
	word = bits.word;
	exponent = ((word >> 23) & 255) - 127;
	if (exponent < 23) {
		if (exponent < 0) {
			if (huge + x > 0.0f) {
				if (word >= 0)
					word = 0;
				else {
					unsigned int nonzero = word & 0x7fffffff;
					int minus_one = 0xbf800000;

					if (nonzero)
						word = minus_one;
				}
			}
		} else {
			mask = 0x007fffff >> exponent;
			if (!(word & mask)) {
integral:
				return x;
			}
			if (huge + x > 0.0f) {
				if (word < 0)
					word += 0x00800000 >> exponent;
				word &= ~mask;
			}
		}
	} else if (exponent == 128)
		return x + x;
	else
		goto integral;
	__asm__("mtc1 %1,%0" : "=f"(result) : "r"(word));
	return result;
}
