#include "../../../../../include/libm_math.h" /* The constant pool keeps both the declaration and the inexact test operand. */
static const double huge_data __attribute__((section(".rodata"))) = 1.0e300;
static double large __attribute__((section(".rodata"))) = 1.0e300;

double floor(double x)
{
	register double arg __asm__("$5") = x;
	register double copy __asm__("$2");
	register int high __asm__("$16"), exponent __asm__("$17");
	register unsigned long long upper __asm__("$20");
	union { double value; unsigned long long raw; } result;
	double scratch;
	register int shift __asm__("$4");
	register unsigned int low __asm__("$18");
	unsigned int mask;
	register unsigned int rounded __asm__("$3");
	register int biased __asm__("$3");

	__asm__("" : "+r"(arg) : : "$31");
	__asm__ volatile("" : "=m"(scratch) : : "$2", "$3", "$16", "$17", "$18", "$19", "$20", "memory");
	copy = arg;
	__asm__("" : "+r"(copy));
	__asm__("dsll %0,%1,32" : "=r"(low) : "r"(copy));
	__asm__("dsra %0,%1,32" : "+r"(low));
	__asm__("dsra %0,%1,32" : "=r"(high) : "r"(copy), "r"(low));
	biased = (high >> 20) & 2047;
	__asm__("" : "+r"(biased));
	exponent = biased - 1023;
	if (exponent < 20) {
		if (exponent < 0) {
			if (x + large > 0.0) {
				if (high >= 0)
					high = low = 0;
				else {
					register unsigned int magnitude __asm__("$2");
					magnitude = 0x7fff0000;
					__asm__(".align 3" : "+r"(magnitude));
					magnitude = (high & (magnitude | 0xffff)) | low;
					__asm__("" : "+r"(magnitude));
					if (magnitude) {
						high = 0xbff00000;
						low = 0;
					}
				}
			}
		} else {
			mask = 0x000fffff >> exponent;
			if (!((high & mask) | low))
				return arg;
			__asm__("" : "+r"(arg) : "m"(large));
			if (arg + large > 0.0) {
				if (high < 0)
					high += 0x00100000 >> exponent;
				high &= ~mask;
				low = 0;
			}
		}
	} else if (exponent > 51) {
		if (exponent == 1024)
			return arg + arg;
		return arg;
	} else {
		/* The fractional bits are confined to the low word. */
		shift = biased - 1043;
		mask = 0xffffffffU >> shift;
		if (!(low & mask))
			return arg;
		__asm__("" : "+r"(arg) : "m"(large));
		if (arg + large > 0.0) {
			if (high < 0) {
				if (exponent == 20)
					high++;
				else {
					rounded = low + (1U << (52 - exponent));
					__asm__("" : "+r"(rounded));
					if (rounded < low)
						high++;
					__asm__("" : "+r"(rounded) : "r"(low));
					low = rounded;
				}
			}
			low &= ~mask;
		}
	}
	{
		register unsigned long long lower __asm__("$2") = (unsigned long long)low << 32;
		__asm__(".align 3" : "+r"(lower));
		lower >>= 32;
		__asm__("" : "+r"(lower), "+r"(high));
		upper = (unsigned long long)high << 32;
		__asm__("" : "+r"(upper));
		result.raw = upper | lower;
	}
	arg = result.value;
	__asm__("" : "+r"(arg));
	return arg;
}

__asm__(".text\n.align 3");
