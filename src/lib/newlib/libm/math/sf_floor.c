#include "../../../../../include/libm_math.h"

typedef union {
	float value;
	int word;
} FloatShape;

#define GET_FLOAT_WORD(i, d) \
	do { \
		FloatShape shape; \
		shape.value = (d); \
		(i) = shape.word; \
	} while (0)

#define SET_FLOAT_WORD(d, i) \
	do { \
		FloatShape shape; \
		shape.word = (i); \
		(d) = shape.value; \
	} while (0)

static const float huge __attribute__((section(".rodata"))) = 1.0e30f;

float floorf(float x)
{
	int i0, j0;
	unsigned int i;

	GET_FLOAT_WORD(i0, x);
	j0 = ((i0 >> 23) & 0xff) - 0x7f;
	if (j0 < 23) {
		if (j0 < 0) {
			if (huge + x > 0.0f) {
				if (i0 >= 0)
					i0 = 0;
				else if (i0 & 0x7fffffff)
					i0 = 0xbf800000;
			}
		} else {
			i = 0x007fffff >> j0;
			if ((i0 & i) == 0)
				return x;
			if (huge + x > 0.0f) {
				if (i0 < 0)
					i0 += 0x00800000 >> j0;
				i0 &= ~i;
			}
		}
	} else {
		if (j0 == 0x80)
			return x + x;
		else
			return x;
	}
	SET_FLOAT_WORD(x, i0);
	return x;
}
