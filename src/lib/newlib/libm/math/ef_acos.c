#include "../../../../../include/libm_math.h"
extern float __ieee754_sqrtf(float x);

float __ieee754_acosf(float x)
{
	const float pi = 3.1415925026f, half = 1.5707962513f, tail = 7.5497894159e-8f;
	register int raw __asm__("$2"), word __asm__("$4"), bound __asm__("$5");
	register int magnitude __asm__("$3");
	float z, p, q;
	register float r __asm__("$f12");
	register float product __asm__("$f1"), residual __asm__("$f0");
	register float one __asm__("$f20");
	register int high __asm__("$3");
	float s;
	register float root __asm__("$f10");

	__asm__("" : "+f"(x) : : "$31");
	__asm__("mfc1 %0,%3\n\tdaddu %1,%0,$0\n\tlui %0,0x7fff\n\tori %0,%0,0xffff\n\tlui %2,0x3f80"
	        : "=r"(raw), "=r"(word), "=r"(bound) : "f"(x) : "$f21", "$f22");
	magnitude = word & raw;
	if (magnitude == bound) {
		float result = 0.0f;
		if (word <= 0)
			result = pi + 2.0f * tail;
		return result;
	}
	__asm__(".align 3");
	raw = magnitude > bound;
	__asm__("" : "+r"(raw));
	if (raw)
		return (x - x) / (x - x);
	__asm__ volatile("");
	if (magnitude < 0x3f000000) {
		if (magnitude <= 0x23000000)
			return half + tail;
		z = x * x;
		p = z * (1.6666667163e-1f + z * (-3.2556581497e-1f + z * (2.0121252537e-1f +
		         z * (-4.0055535734e-2f + z * (7.9153501429e-4f + z * 3.4793309169e-5f)))));
		q = 1.0f + z * (-2.4033949375e+0f + z * (2.0209457874e+0f +
		         z * (-6.8828397989e-1f + z * 7.7038154006e-2f)));
		r = p / q;
		product = x * r;
		__asm__("" : "+f"(product));
		return half - (x - (tail - product));
	}
	if (word < 0) {
		z = (1.0f + x) * 0.5f;
		p = z * (1.6666667163e-1f + z * (-3.2556581497e-1f + z * (2.0121252537e-1f +
		         z * (-4.0055535734e-2f + z * (7.9153501429e-4f + z * 3.4793309169e-5f)))));
		q = 1.0f + z * (-2.4033949375e+0f + z * (2.0209457874e+0f +
		         z * (-6.8828397989e-1f + z * 7.7038154006e-2f)));
		root = __ieee754_sqrtf(z);
		__asm__("" : "+f"(root));
		s = root;
		r = p / q;
		residual = r * s;
		__asm__("" : "+f"(residual));
		residual -= tail;
		residual = s + residual;
		__asm__("" : "+f"(residual));
		return pi - 2.0f * residual;
	}
	one = 1.0f;
	__asm__("" : "+f"(one));
	z = (one - x) * 0.5f;
	{
		register float num __asm__("$f0"), den __asm__("$f1"), correction __asm__("$f2");
		register float sum __asm__("$f3"), p4 __asm__("$f4"), q3 __asm__("$f5");
		register float p2 __asm__("$f6"), p0 __asm__("$f7"), p1 __asm__("$f8"), p3 __asm__("$f9");
		register float ratio __asm__("$f12"), numerator __asm__("$f20"), denominator __asm__("$f22");

		/* Clear the low twelve fraction bits to split the root. */
		__asm__ volatile("mfc1 %0,%4\n\tmtc1 %0,%1\n\tlui %2,0xffff\n\tori %2,%2,0xf000\n\tand %0,%0,%2\n\tmtc1 %0,%3"
			: "=r"(high), "=f"(root), "=r"(raw), "=f"(num) : "f"(__ieee754_sqrtf(z)));
		correction = num * num;

		/* Interleave the residual with the two Horner chains. */
#define COEFF(dst, value, prev) __asm__ volatile("li.s %0," #value : "=f"(dst), "+f"(z) : "f"(prev))
#define STEP(dst, expr, next) do { dst = (expr); __asm__ volatile("" : "+f"(dst), "+f"(next)); } while (0)
		COEFF(num, 3.4793309169e-5, correction);
		COEFF(p4, 7.9153501429e-4, num);
		num = z * num;
		COEFF(den, 7.7038154006e-2, num);
		COEFF(p3, -4.0055535734e-2, den);
		STEP(correction, z - correction, den);
		den = z * den;
		COEFF(q3, -6.8828397989e-1, den);
		__asm__ volatile("" : "+f"(num));
		num += p4;
		COEFF(p1, -3.2556581497e-1, num);
		__asm__ volatile("mtc1 %1,%0" : "=f"(p2), "+r"(high));
		__asm__ volatile("" : "+f"(den), "+f"(num));
		den += q3;
		COEFF(p4, 2.0209457874e+0, den);
		num = z * num;
		COEFF(p0, 1.6666667163e-1, num);
		__asm__ volatile("" : "+f"(root));
		sum = root + p2;
		COEFF(p2, 2.0121252537e-1, sum);
		STEP(den, z * den, num);
		STEP(num, num + p3, correction);
		STEP(correction, correction / sum, den);
		den += p4;
		COEFF(sum, -2.4033949375e+0, den);
		STEP(num, z * num, den);
		STEP(den, z * den, num);
		STEP(num, num + p2, den);
		STEP(den, den + sum, num);
		STEP(num, z * num, den);
		STEP(den, z * den, num);
		STEP(num, num + p1, den);
		STEP(denominator, den + one, num);
		num = z * num;
		__asm__ volatile("mtc1 %1,%0" : "=f"(den), "+r"(high), "+f"(num));
		STEP(num, num + p0, z);
		STEP(numerator, z * num, denominator);
		STEP(ratio, numerator / denominator, root);
		STEP(num, ratio * root, correction);
		num += correction;
		return 2.0f * (den + num);
#undef STEP
#undef COEFF
	}
}

__asm__(".text\n.align 3");
__asm__(".include \"asm/data/lib/newlib/libm/math/ef_acos.c.0/rodata.s\"");
