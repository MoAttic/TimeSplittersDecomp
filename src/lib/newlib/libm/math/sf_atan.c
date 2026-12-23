#include "../../../../../include/libm_math.h"
extern float absolute(float x) __asm__("fabsf");

static float high[] __attribute__((section(".rodata"))) = {
	4.6364760399e-1f,
	7.8539812565e-1f,
	9.8279368877e-1f,
	1.5707962513e+0f
};
static float low[] __attribute__((section(".rodata"))) = {
	5.0121582440e-9f,
	3.7748947079e-8f,
	3.4473217170e-8f,
	7.5497894159e-8f
};
static float a[] __attribute__((section(".rodata"))) = {
	3.3333334327e-1f,
	-2.0000000298e-1f,
	1.4285714924e-1f,
	-1.1111110449e-1f,
	9.0908870101e-2f,
	-7.6918758452e-2f,
	6.6610731184e-2f,
	-5.8335702866e-2f,
	4.9768779427e-2f,
	-3.6531571299e-2f,
	1.6285819933e-2f
};
static const float one __attribute__((section(".rodata"))) = 1.0f;
static const float huge __attribute__((section(".rodata"))) = 1.0e30f;

float atanf(float x)
{
	int word, magnitude, id;
	register int mask __asm__("$3");
	register int threshold __asm__("$2");
	float z, w, odd, even;

	__asm__("mfc1 %0,%1" : "=r"(threshold) : "f"(x));
	word = threshold;
	__asm__("" : "+r"(word));
	__asm__ volatile("" : : "r"(word) : "memory");
	__asm__("li %0,0x7fffffff" : "=r"(mask) : "r"(word));
	__asm__("lui %0,0x507f" : "=r"(threshold), "+r"(mask));
	magnitude = word & mask;
	__asm__("" : "+r"(threshold), "+r"(magnitude));
	threshold |= 0xffff;
	if (magnitude > threshold) {
		if (magnitude > 0x7f800000)
			return x + x;
		__asm__(".align 3");
		if (word > 0)
			return high[3] + low[3];
		return -high[3] - low[3];
	}
	if (magnitude < 0x3ee00000) {
		if (magnitude < 0x31000000 && 1.0e30f + x > 1.0f)
			return x;
		id = -1;
	} else {
		x = absolute(x);
		if (magnitude < 0x3f980000) {
			id = 0;
			if (magnitude < 0x3f300000) {
				x = (2.0f * x - 1.0f) / (2.0f + x);
			} else {
				id = 1;
				x = (x - 1.0f) / (x + 1.0f);
			}
		} else if (magnitude < 0x401c0000) {
			id = 2;
			x = (x - 1.5f) / (1.0f + 1.5f * x);
		} else {
			id = 3;
			x = -1.0f / x;
		}
	}
	z = x * x;
	w = z * z;
	odd = z * (a[0] + w * (a[2] + w * (a[4] + w * (a[6] + w * (a[8] + w * a[10])))));
	even = w * (a[1] + w * (a[3] + w * (a[5] + w * (a[7] + w * a[9]))));
	if (id < 0)
		return x - x * (odd + even);
	z = high[id] - ((x * (odd + even) - low[id]) - x);
	return word < 0 ? -z : z;
}

__asm__(".text\n.align 3");
