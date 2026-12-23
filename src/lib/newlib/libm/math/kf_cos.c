#include "../../../../../include/libm_math.h"
float __kernel_cosf(float x, float tail)
{
	register int raw __asm__("$2");
	register int magnitude __asm__("$4");
	register int mask __asm__("$3");
	union { float value; int word; } bits;
	register float quarter __asm__("$2");
	float z;
	float half;
	float r;
	register float q __asm__("$f4");
	const float c1 = 4.1666667908e-02f, c2 = -1.3888889225e-03f;
	const float c3 = 2.4801587642e-05f, c4 = -2.7557314297e-07f;
	const float c5 = 2.0875723372e-09f, c6 = -1.1359647598e-11f;

	__asm__("mfc1 %0,%1" : "=r"(raw) : "f"(x));
	magnitude = raw;
	__asm__("" : "+r"(magnitude));
	__asm__("li %0,0x7fffffff" : "=r"(mask) : "r"(magnitude));
	__asm__("lui %0,0x31ff" : "=r"(raw) : "r"(mask));
	__asm__("" : "+r"(raw), "+r"(mask));
	magnitude &= mask;
	__asm__("" : "+r"(magnitude), "+r"(raw));
	raw |= 0xffff;
	if (magnitude <= raw && (int)x == 0)
		return 1.0f;
	z = x * x;
	__asm__(".align 3");
	{
		register float p __asm__("$f0") = c6;
		register float fifth __asm__("$f2");
		register float fourth __asm__("$f3");
		register float third __asm__("$f1");
		register float second __asm__("$f4");
		register float first __asm__("$f5");
		__asm__ volatile("" : "+f"(p) : : "$f2");
		fifth = c5;
		__asm__ volatile("" : "+f"(p), "+f"(fifth) : : "$2", "$f3");
		raw = 0x3e990000;
		__asm__ volatile("" : "+r"(raw) : : "$f3");
		fourth = c4;
		__asm__("" : "+r"(raw), "+f"(fourth), "+f"(p));
		raw |= 0x9999;
		__asm__("" : "+r"(raw), "+f"(p));
		p = z * p;
		__asm__ volatile("" : "+r"(raw), "+f"(p) : : "$f1", "$f4");
		third = c3;
		__asm__ volatile("" : "+f"(third) : : "$f4");
		second = c2;
		__asm__("" : "+f"(third), "+f"(second), "+r"(raw));
		raw = raw < magnitude;
		__asm__ volatile("" : "+r"(raw) : : "$f5");
		first = c1;
		__asm__("" : "+f"(first), "+f"(p), "+r"(raw));
		p = p + fifth;
		__asm__("" : "+f"(p));
		p = z * p;
		__asm__("" : "+f"(p));
		p += fourth;
		__asm__("" : "+f"(p));
		p = z * p;
		__asm__("" : "+f"(p));
		p += third;
		__asm__("" : "+f"(p));
		p = z * p;
		__asm__("" : "+f"(p));
		p += second;
		__asm__("" : "+f"(p));
		p = z * p;
		__asm__("" : "+f"(p));
		p += first;
		__asm__("" : "+f"(p));
		r = z * p;
	}

	if (!raw)
		return 1.0f - (0.5f * z - (z * r - x * tail));
	if (magnitude > 0x3f480000) {
		quarter = 0.28125f;
		__asm__("" : "+r"(quarter));
	} else {
		bits.word = magnitude - 0x01000000;
		quarter = bits.value;
	}
	q = quarter;
	__asm__("" : "+f"(q));
	half = 0.5f * z - q;
	return (1.0f - q) - (half - (z * r - x * tail));
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/kf_cos.c.0/rodata.s\"");
