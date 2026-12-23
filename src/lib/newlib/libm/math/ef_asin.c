#include "../../../../../include/libm_math.h"
extern float absolute(float x) __asm__("fabsf");
extern float __ieee754_sqrtf(float x);

float __ieee754_asinf(float x)
{
	const float half = 1.5707962513e+0f, tail = 7.5497894159e-8f;
	register int word __asm__("$17"), magnitude __asm__("$16");
	float t, p, q;
	register float w __asm__("$f8");
	register float s __asm__("$f7");
	register float r __asm__("$f5");

	register int raw __asm__("$2"), bound __asm__("$3");
	__asm__("mfc1 %0,%1" : "=r"(raw) : "f"(x));
	__asm__("daddu %0,%1,$0" : "=r"(word) : "r"(raw));
	__asm__("" : "+r"(word) : : "$2", "$31");
	__asm__("lui %0,0x7fff\n\tori %0,%0,0xffff\n\tlui %1,0x3f80" : "=r"(raw), "=r"(bound) : "r"(word) : "$16", "$f22", "$f21");
	magnitude = word & raw;
	if (magnitude == bound)
		return x * half + x * tail;
	raw = magnitude > bound;
	__asm__("" : "+r"(raw));
	if (raw)
		return (x - x) / (x - x);
	__asm__ volatile("");
	if (magnitude < 0x3f000000) {
		if (magnitude < 0x32000000) {
			if (1.0e30f + x > 1.0f)
				return x;
		} else
			t = x * x;
		p = t * (1.6666667163e-1f + t * (-3.2556581497e-1f + t * (2.0121252537e-1f +
	       t * (-4.0055535734e-2f + t * (7.9153501429e-4f + t * 3.4793309169e-5f)))));
		q = 1.0f + t * (-2.4033949375e+0f + t * (2.0209457874e+0f +
	       t * (-6.8828397989e-1f + t * 7.7038154006e-2f)));
		w = p / q;
		return x + x * w;
	}
	w = 1.0f - absolute(x);
	t = w * 0.5f;
	p = t * (1.6666667163e-1f + t * (-3.2556581497e-1f + t * (2.0121252537e-1f +
	       t * (-4.0055535734e-2f + t * (7.9153501429e-4f + t * 3.4793309169e-5f)))));
	q = 1.0f + t * (-2.4033949375e+0f + t * (2.0209457874e+0f +
	       t * (-6.8828397989e-1f + t * 7.7038154006e-2f)));
	s = __ieee754_sqrtf(t);

	if (magnitude >= 0x3f79999a) {
		register float angle __asm__("$f1");
		w = p / q;
		angle = s * w;
		__asm__("" : "+f"(angle));
		angle = s + angle;
		__asm__("" : "+f"(angle));
		t = half - (2.0f * angle - tail);
	} else {
		register float c __asm__("$f0"), twice __asm__("$f1"), twice_high __asm__("$f2");
		register float tail_low __asm__("$f3"), sum __asm__("$f4"), base __asm__("$f6");

		/* Split the root and recover the low part from its squared residual. */
		__asm__ volatile("mfc1 %0,%3\n\tdaddu %1,%0,$0\n\tlui %0,0xffff\n\tori %0,%0,0xf000\n\tand %1,%1,%0\n\tmtc1 %1,%2"
			: "=r"(raw), "=r"(bound), "=f"(w) : "f"(s));
#define STEP(dst, expr, next) do { dst = (expr); __asm__ volatile("" : "+f"(dst), "+f"(next)); } while (0)
		c = w * w;
		__asm__ volatile("li.s %0,7.5497894159e-8" : "=f"(tail_low) : "f"(c));
		__asm__ volatile("li.s %0,7.8539818525e-1" : "=f"(base), "+f"(c), "+f"(s));
		STEP(c, t - c, w);
		STEP(sum, s + w, p);
		STEP(r, p / q, s);
		STEP(twice, s + s, c);
		STEP(c, c / sum, w);
		STEP(twice_high, w + w, twice);
		STEP(twice, twice * r, base);
		STEP(q, base - twice_high, c);
		STEP(c, c + c, tail_low);
		STEP(tail_low, tail_low - c, twice);
		p = twice - tail_low;
		t = base - (p - q);
#undef STEP
	}
	__asm__(".align 3" : "+f"(t));
	if (word > 0)
		return t;
	__asm__("" : "+f"(t));
	return -t;
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/ef_asin.c.0/rodata.s\"");
