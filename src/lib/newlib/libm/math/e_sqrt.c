#include "../../../../../include/libm_math.h"
/**
 * Square root of a double, taken one bit per step in integer words.
 *
 * @behavior Returns input * input + input for infinity and NaN, which keeps +infinity and yields
 * NaN for -infinity. Returns input for +-0 and NaN for any other negative value. Otherwise scales
 * subnormal input, halves the exponent, extracts the root and rounds the last bit up to even.
 * Writes no memory and does not set errno.
 *
 * @param input any double
 * @return the square root of input
 */
double __ieee754_sqrt(double input)
{
	/** Views the result as a double or as raw bits. */
	union {
		/** The number as a double. */
		double value;
		/** The same 64 bits as an integer, sign in bit 63. */
		unsigned long long raw;
	} bits;
	unsigned int sign = 0x80000000;
	double copy;
	register unsigned long long upper __asm__("$20");
	const double one = 1.0, tiny = 1.0e-300;
	register int high __asm__("$6"), exponent __asm__("$5");
	register int test __asm__("$3");
	int shift;
	register int sum, trial, root __asm__("$18");
	register int power __asm__("$21");
	unsigned int low;
	unsigned int bit, sum_low;
	register unsigned int trial_low, root_low __asm__("$17");
	double scratch, rounded;
	register int temp __asm__("$2"), adjusted;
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
		temp = (high & temp) | low;
		if (!temp)
			return x;
		{
			double value = x;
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
			exponent -= 21;
			high |= low >> 11;
			low <<= 21;
		}
		temp = high & 0x00100000;
		shift = 0;
		if (!temp) {
			adjusted = exponent + 1;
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
		high |= temp;
		low <<= shift;
	}
	exponent -= 1023;
	temp = high & 0xfffff;
	high = temp | 0x00100000;
	if (exponent & 1) {
		temp = high + ((low & sign) >> 31);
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
			if (low < trial_low)
				high--;
			low -= trial_low;
			root_low += bit;
		}
		temp = high + ((low & sign) >> 31);
		high += temp;
		low += low;
	}

	/* A nonzero remainder requires rounding before the exponent is restored. */
	temp = high | low;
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
	__asm__("lui %0,0x3fe0" : "=r"(temp), "+r"(root), "+r"(low) : "r"(adjusted));
	exponent = root & 1;
	__asm__("" : "+r"(temp), "+r"(exponent), "+r"(low));
	high = adjusted + temp;
	trial = low | sign;
	high += power;
	__asm__("" : "+r"(trial) : "r"(high));
	low = exponent ? trial : low;
	bottom = low;
	__asm__("" : "+r"(bottom), "+r"(high));
	upper = (unsigned long long)high << 32;
	bits.raw = upper | bottom;
	x = bits.value;
	copy = x;
	__asm__(".align 3" : "+r"(copy));
	return copy;
}

__asm__(".include \"asm/data/lib/newlib/libm/math/e_sqrt.c.0/rodata.s\"");
