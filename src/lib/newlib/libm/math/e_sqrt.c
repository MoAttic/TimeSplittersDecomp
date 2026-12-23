#include "../../../../../include/libm_math.h"
double __ieee754_sqrt(double input)
{
	union { double value; unsigned long long raw; } bits;
	register unsigned int sign __asm__("$19") = 0x80000000;
	register double copy __asm__("$2");
	register unsigned long long upper __asm__("$20");
	const double one = 1.0, tiny = 1.0e-300;
	register int high __asm__("$6"), exponent __asm__("$5");
	register int test __asm__("$3");
	register int shift __asm__("$4");
	register int sum __asm__("$10"), trial __asm__("$4"), root __asm__("$18");
	register int power __asm__("$21");
	register unsigned int low __asm__("$7");
	register unsigned int bit __asm__("$9"), sum_low __asm__("$11");
	register unsigned int trial_low __asm__("$5"), root_low __asm__("$17");
	double scratch, rounded;
	register int temp __asm__("$2"), adjusted __asm__("$3");
	register unsigned long long bottom __asm__("$2");
	register double x __asm__("$16") = input;

	__asm__("" : "+r"(sign) : : "$2", "$3");
	__asm__("" : "=m"(scratch) : : "$31", "$21", "$2");
	__asm__("" : "+r"(x) : : "$20");
	/* Split the soft-float argument into signed high and unsigned low words. */
	__asm__("daddu %2,%3,$0\n\tdsra %0,%2,32\n\tdsll %1,%2,32\n\tdsra %1,%1,32"
	        : "=r"(high), "=r"(low), "=r"(copy) : "r"(x) : "$3");
	test = 0x7ff00000;
	if ((high & test) == test)
		return input * x + x;
	if (high <= 0) {
		temp = 0x7fffffff;
		__asm__("" : "+r"(temp));
		temp = (high & temp) | low;
		__asm__("" : "+r"(temp));
		if (!temp)
			return x;
		{
			register double value __asm__("$4") = x;
			if (high < 0) {
				__asm__("" : "+r"(value));
				value = value - value;
				return value / value;
			}
		}
	}
	/* Normalize the significand before extracting the root. */
	exponent = high >> 20;
	if (!exponent) {
		while (!high) {
			__asm__(".align 3");
			exponent -= 21;
			high |= low >> 11;
			low <<= 21;
		}
		temp = high & 0x00100000;
		__asm__ volatile("" : "+r"(temp) : : "$4");
		shift = 0;
		if (!temp) {
			adjusted = exponent + 1;
			__asm__("" : "+r"(adjusted), "+r"(shift));
			do {
				high <<= 1;
				__asm__("lui %0,0x10" : "=r"(temp) : "r"(high));
				temp = high & temp;
				__asm__("" : "+r"(temp), "+r"(shift));
				shift++;
			} while (!temp);
		} else {
			__asm__("addiu %0,%2,1" : "=r"(adjusted), "+r"(shift) : "r"(exponent));
		}
		temp = -shift;
		__asm__("" : "+r"(temp), "+r"(adjusted));
		exponent = adjusted - shift;
		__asm__("srlv %0,%1,%0" : "+r"(temp) : "r"(low), "r"(exponent));
		__asm__("" : "+r"(temp) : "r"(exponent));
		high |= temp;
		__asm__("" : "+r"(high), "+r"(low));
		low <<= shift;
	}
	exponent -= 1023;
	temp = high & 0xfffff;
	__asm__("" : "+r"(temp));
	high = temp | 0x00100000;
	if (exponent & 1) {
		temp = high + ((low & sign) >> 31);
		__asm__("" : "+r"(temp));
		high += temp;
		low += low;
	}
	exponent >>= 1;
	power = (unsigned int)exponent << 20;
	__asm__("" : "+r"(power));
	temp = high + ((low & sign) >> 31);
	__asm__("" : "+r"(temp));
	high += temp;
	low += low;

	/* Extract one bit per iteration, carrying the remainder into the low word. */
	root = root_low = sum = sum_low = 0;
	for (bit = 0x00200000; bit; bit >>= 1) {
		trial = sum + bit;
		if (trial <= high) {
			sum = trial + bit;
			high -= trial;
			root += bit;
		}
		temp = high + ((low & sign) >> 31);
		__asm__("" : "+r"(temp));
		high += temp;
		low += low;
	}
	for (bit = 0x80000000; bit; bit >>= 1) {
		trial_low = sum_low + bit;
		trial = sum;
		if (trial < high || (trial == high && trial_low <= low)) {
			sum_low = trial_low + bit;
			if ((trial_low & sign) == sign && !(sum_low & sign))
				sum++;
			high -= trial;
			__asm__("" : "+r"(high));
			if (low < trial_low)
				high--;
			low -= trial_low;
			__asm__("" : "+r"(root_low) : "r"(high), "r"(low));
			root_low += bit;
		}
		temp = high + ((low & sign) >> 31);
		__asm__("" : "+r"(temp));
		high += temp;
		low += low;
	}

	/* A nonzero remainder requires rounding before the exponent is restored. */
	temp = high | low;
	__asm__("" : "+r"(temp));
	if (temp) {
		rounded = one - tiny;
		if (rounded >= one) {
			rounded = one + tiny;
			if (root_low == 0xffffffffU) {
				root_low = 0;
				root++;
			} else if (rounded > one) {
				adjusted = root + 1;
				temp = root_low ^ 0xfffffffeU;
				__asm__("" : "+r"(adjusted), "+r"(temp));
				if (!temp)
					root = adjusted;
				__asm__("" : "+r"(root_low) : "r"(root));
				root_low += 2;
			} else
				root_low += root_low & 1;
		}
	}
	low = root_low >> 1;
	__asm__("" : "+r"(low), "+r"(root));
	adjusted = root >> 1;
	__asm__("" : "+r"(adjusted), "+r"(low));
	__asm__("lui %0,0x3fe0" : "=r"(temp), "+r"(root), "+r"(low) : "r"(adjusted));
	exponent = root & 1;
	__asm__("" : "+r"(temp), "+r"(exponent), "+r"(low));
	high = adjusted + temp;
	trial = low | sign;
	__asm__("" : "+r"(trial), "+r"(high));
	high += power;
	__asm__("" : "+r"(trial) : "r"(high));
	low = exponent ? trial : low;
	bottom = low;
	__asm__("" : "+r"(bottom), "+r"(high));
	upper = (unsigned long long)high << 32;
	__asm__("" : "+r"(upper));
	bits.raw = upper | bottom;
	x = bits.value;
	__asm__("" : "+r"(x));
	copy = x;
	__asm__(".align 3" : "+r"(copy));
	return copy;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/e_sqrt.c.0/rodata.s\"");
