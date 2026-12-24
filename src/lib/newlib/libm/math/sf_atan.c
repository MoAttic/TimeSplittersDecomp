#include "../../../../../include/libm_math.h"

/**
 * Overlay that reads or writes the IEEE 754 binary32 bit pattern of a float.
 * @behavior Both members share the same 32 bits of storage. A store to one member and a load of the other
 *     reinterprets the bits with no numeric conversion.
 */
typedef union {
	float value; /**< The number as a float. */
	int word;    /**< The same bits: sign in bit 31, biased exponent in bits 30 to 23, fraction below. */
} FloatShape;

#define GET_FLOAT_WORD(i, d) \
	do { \
		FloatShape shape; \
		shape.value = (d); \
		(i) = shape.word; \
	} while (0)

static const float atanhi[] __attribute__((section(".rodata"))) = {
	4.6364760399e-01f, 7.8539812565e-01f, 9.8279368877e-01f, 1.5707962513e+00f,
};
static const float atanlo[] __attribute__((section(".rodata"))) = {
	5.0121582440e-09f, 3.7748947079e-08f, 3.4473217170e-08f, 7.5497894159e-08f,
};
static const float aT[] __attribute__((section(".rodata"))) = {
	3.3333334327e-01f, -2.0000000298e-01f, 1.4285714924e-01f, -1.1111110449e-01f,
	9.0908870101e-02f, -7.6918758452e-02f, 6.6610731184e-02f, -5.8335702866e-02f,
	4.9768779427e-02f, -3.6531571299e-02f, 1.6285819933e-02f,
};
static const float one __attribute__((section(".rodata"))) = 1.0f;
static const float huge __attribute__((section(".rodata"))) = 1.0e30f;

/**
 * Arc tangent of a float, in radians.
 * @behavior Reduces |x| against atan(0.5), atan(1), atan(1.5) or atan(infinity) as given by the thresholds
 *     7/16, 11/16, 19/16 and 39/16, then evaluates the polynomial aT and adds the table value back with the sign
 *     of x. It returns x when |x| < 2^-29, pi/2 with the sign of x when |x| >= 2^34 including infinity, and NaN
 *     for NaN. It writes no memory.
 * @param x any float
 * @return the arc tangent in [-pi/2, pi/2]
 */
float atanf(float x)
{
	float w, s1, s2, z;
	int ix, hx, id;

	GET_FLOAT_WORD(hx, x);
	ix = hx & 0x7fffffff;
	if (ix >= 0x50800000) {
		if (ix > 0x7f800000)
			return x + x;
		if (hx > 0)
			return atanhi[3] + atanlo[3];
		else
			return -atanhi[3] - atanlo[3];
	}
	if (ix < 0x3ee00000) {
		if (ix < 0x31000000) {
			if (x + huge > one)
				return x;
		}
		id = -1;
	} else {
		x = fabsf(x);
		if (ix < 0x3f980000) {
			id = 0;
			if (ix < 0x3f300000) {
				x = (2.0f * x - one) / (2.0f + x);
			} else {
				id = 1;
				x = (x - one) / (x + one);
			}
		} else {
			if (ix < 0x401c0000) {
				id = 2;
				x = (x - 1.5f) / (one + 1.5f * x);
			} else {
				id = 3;
				x = -1.0f / x;
			}
		}
	}
	z = x * x;
	w = z * z;
	s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
	s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));
	if (id < 0)
		return x - x * (s1 + s2);
	else {
		z = atanhi[id] - ((x * (s1 + s2) - atanlo[id]) - x);
		return (hx < 0) ? -z : z;
	}
}
