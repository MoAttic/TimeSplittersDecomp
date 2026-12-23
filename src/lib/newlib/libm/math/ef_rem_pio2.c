#include "../../../../../include/libm_math.h"
extern float absolute(float) __asm__("fabsf");
extern int __kernel_rem_pio2f(float *, float *, int, int, int, const int *);
extern const int npio2_hw[], two_over_pi[];

int __ieee754_rem_pio2f(float x, float *out)
{
	const float inv = 6.3661980629e-1f;
	const float first = 1.5707855225f, first_tail = 1.0804334124e-5f;
	const float second = 1.0804273188e-5f, second_tail = 6.0770999344e-11f;
	const float third = 6.0770943833e-11f, third_tail = 6.1232342629e-17f;
	union { float value; int word; } bits;
	float chunks[3], z, t, r, w, fn;
	register int raw __asm__("$2");
	register int mask __asm__("$3");
	register float *ptr __asm__("$4") = out;
	register float *y __asm__("$17");
	register int word __asm__("$18");
	int magnitude, n, exponent, count;

	__asm__("" : "+r"(ptr) : : "$17");
	__asm__ volatile("" ::: "$16", "$18", "$31", "$2", "$3", "memory");
	__asm__("mfc1 %0,%1" : "=r"(raw) : "f"(x) : "$3");
	word = raw;
	__asm__("" : "+r"(word) : : "$3");
	mask = 0x7fffffff;
	__asm__("" : "+r"(mask) : : "$2");
	raw = 0x3f490000;
	__asm__("" : "+r"(raw), "+r"(mask));
	magnitude = word & mask;
	__asm__("" : "+r"(ptr) : "r"(magnitude));
	y = ptr;
	raw |= 0xfd8;
	if (magnitude <= raw) {
		y[0] = x;
		y[1] = 0.0f;
		return 0;
	}
	__asm__(".align 3");
	if (magnitude < 0x4016cbe4) {
		float w;
		if (word > 0) {
			z = x - first;
			if ((magnitude & 0xfffffff0) != 0x3fc90fd0)
				w = first_tail;
			else {
				z -= second;
				w = second_tail;
			}
			y[0] = z - w;
			y[1] = (z - y[0]) - w;
			__asm__ volatile("" ::: "memory");
			return 1;
		}
		z = x + first;
		if ((magnitude & 0xfffffff0) != 0x3fc90fd0)
			w = first_tail;
		else {
			z += second;
			w = second_tail;
		}
		y[0] = z + w;
		y[1] = (z - y[0]) + w;
		__asm__ volatile("" ::: "memory");
		return -1;
	}
	if (magnitude <= 0x43490f80) {
		t = absolute(x);
		n = (int)(t * inv + 0.5f);
		fn = (float)n;
		r = t - fn * first;
		w = fn * first_tail;
		if (n < 32 && (magnitude & 0xffffff00) != npio2_hw[n - 1])
			y[0] = r - w;
		else {
			register int exponent __asm__("$4");
			register int diff __asm__("$3");
			__asm__("sra %0,%1,23" : "=r"(exponent) : "r"(magnitude));
			bits.value = r - w;
			raw = bits.word;
			__asm__("" : "+r"(raw));
			*(unsigned int *)y = raw;
			__asm__ volatile("" ::: "memory");
			diff = (unsigned)raw >> 23;
			__asm__("" : "+r"(diff));
			diff = exponent - (diff & 255);
			__asm__("" : "+r"(diff));
			raw = diff < 9;
			__asm__("" : "+r"(raw));
			if (!raw) {
				t = r;
				w = fn * second;
				r = t - w;
				w = fn * second_tail - ((t - r) - w);
				bits.value = r - w;
				raw = bits.word;
				__asm__("" : "+r"(raw));
				*(unsigned int *)y = raw;
				__asm__ volatile("" ::: "memory");
				diff = (unsigned)raw >> 23;
				__asm__("" : "+r"(diff));
				diff = exponent - (diff & 255);
				__asm__("" : "+r"(diff));
				raw = diff < 26;
				__asm__("" : "+r"(raw));
				if (!raw) {
					t = r;
					w = fn * third;
					r = t - w;
					w = fn * third_tail - ((t - r) - w);
					y[0] = r - w;
				}
			}
		}
		y[1] = (r - y[0]) - w;
		if (word < 0) {
			y[0] = -y[0];
			y[1] = -y[1];
			return -n;
		}
		return n;
	} else {
		if (magnitude >= 0x7f800000) {
			y[0] = y[1] = x - x;
			return 0;
		}
		{
			register int power __asm__("$3") = magnitude >> 23;
			__asm__("" : "+r"(power));
			exponent = power - 134;
		}
		magnitude -= exponent << 23;
		bits.word = magnitude;
		z = bits.value;
		__asm__ volatile("" : "+f"(z) : : "$4", "$f2", "$3");
		{
			register float radix __asm__("$f2") = 256.0f;
			register int remaining __asm__("$3") = 1;
			register float *next __asm__("$4") = chunks;
			__asm__("" : "+f"(radix), "+r"(remaining), "+r"(next));
			do {
				*next = (float)(int)z;
				z = (z - *next++) * radix;
			} while (--remaining >= 0);
		}
		chunks[2] = z;
		count = 3;
		while (chunks[count - 1] == 0.0f)
			count--;
		n = __kernel_rem_pio2f(chunks, y, exponent, count, 2, two_over_pi);
	}
	if (word < 0) {
		y[0] = -y[0];
		y[1] = -y[1];
		return -n;
	}
	return n;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/ef_rem_pio2.c.0/rodata.s\"");
