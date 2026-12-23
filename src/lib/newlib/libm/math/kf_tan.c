#include "../../../../../include/libm_math.h"
extern float absolute(float x) __asm__("fabsf");
extern const float T[];

float __kernel_tanf(float x, float tail, int mode)
{
	union { float value; int word; } bits;
	register int raw __asm__("$2");
	register int mask __asm__("$3");
	register int word __asm__("$6");
	register int magnitude __asm__("$5");
	register float z __asm__("$f14");
	float w, r, v, s;

	__asm__("mfc1 %0,%1" : "=r"(raw) : "f"(x) : "$3");
	word = raw;
	mask = 0x7fffffff;
	magnitude = word & mask;
	raw = 0x317fffff;
	if (magnitude <= raw && (int)x == 0) {
		raw = magnitude | (mode + 1);
		__asm__("" : "+r"(raw));
		if (!raw)
			return 1.0f / absolute(x);
		raw = 1;
		__asm__(".align 3" : "+r"(raw));
		if (mode != raw)
			return -1.0f / x;
		__asm__ volatile("");
		return x;
	}
	if (magnitude >= 0x3f2ca140) {
		register float first __asm__("$f0");
		if (word < 0) {
			x = -x;
			tail = -tail;
		}
		first = 7.8539812565e-1f;
		__asm__("" : "+f"(first));
		z = first - x;
		w = 3.7748947079e-8f - tail;
		x = z + w;
		tail = 0.0f;
	}
	z = x * x;
	w = z * z;
	r = T[1] + w * (T[3] + w * (T[5] + w * (T[7] + w * (T[9] + w * T[11]))));
	v = z * (T[2] + w * (T[4] + w * (T[6] + w * (T[8] + w * (T[10] + w * T[12])))));
	s = z * x;
	{
		register float sum __asm__("$f0") = z * (s * (r + v) + tail);
		__asm__("" : "+f"(sum));
		r = tail + sum;
	}
	r += T[0] * s;
	w = x + r;
	if (magnitude >= 0x3f2ca140) {
		v = (float)mode;
		mask = word >> 30;
		__asm__("" : "+r"(mask));
		return (1 - (mask & 2)) * (v - 2.0f * (x - (w * w / (w + v) - r)));
	}
	if (mode == 1)
		return w;

	/* Split the reciprocal and its argument before recovering the residual. */
	{
		register float v __asm__("$f4");
		register float delta __asm__("$f1");
		register float reciprocal __asm__("$f0");
		register float full __asm__("$4");
		register float high __asm__("$3");
		register float factor __asm__("$f1");
		register float product __asm__("$f0");

		__asm__("mfc1 %0,%1" : "=r"(raw) : "f"(w) : "$3");
		mask = raw;
		__asm__("" : "+r"(mask) : : "$2");
		raw = 0xffff0000;
		__asm__("" : "+r"(raw));
		raw |= 0xf000;
		mask &= raw;
		bits.word = mask;
		z = bits.value;
		delta = z - x;
		__asm__ volatile("" : "+f"(delta) : : "$f0");
		reciprocal = -1.0f / w;
		__asm__("" : "+f"(reciprocal), "+f"(delta));
		v = r - delta;
		__asm__("" : "+f"(v), "+f"(reciprocal));
		full = reciprocal;
		__asm__("" : "+r"(full));
		__asm__("" : "=r"(mask) : "0"(full));
		mask &= raw;
		__asm__("" : "=r"(high) : "0"(mask));
		reciprocal = high;
		__asm__("" : "+f"(reciprocal));
		factor = reciprocal * z;
		__asm__("" : "+f"(factor) : : "$f0");
		reciprocal = 1.0f;
		__asm__("" : "+f"(reciprocal));
		s = factor + reciprocal;
		__asm__("" : "+f"(s), "+r"(high));
		factor = high;
		__asm__("" : "+f"(factor));
		product = factor * v;
		__asm__("" : "+f"(product), "+r"(full));
		factor = full;
		__asm__("" : "+f"(factor), "+f"(product));
		product = factor * (s + product);
		__asm__("" : "+f"(product), "+r"(high));
		factor = high;
		__asm__("" : "+f"(factor));
		product = factor + product;
		__asm__(".align 3" : "+f"(product));
		return product;
	}
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/kf_tan.c.0/rodata.s\"");
