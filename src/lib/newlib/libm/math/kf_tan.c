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

#define SET_FLOAT_WORD(d, i) \
	do { \
		FloatShape shape; \
		shape.word = (i); \
		(d) = shape.value; \
	} while (0)

static const float one __attribute__((section(".rodata"))) = 1.0000000000e+00f;
static const float pio4 __attribute__((section(".rodata"))) = 7.8539812565e-01f;
static const float pio4lo __attribute__((section(".rodata"))) = 3.7748947079e-08f;
const float T[] = {
	3.3333334327e-01f, 1.3333334029e-01f, 5.3968254477e-02f, 2.1869488060e-02f,
	8.8632395491e-03f, 3.5920790397e-03f, 1.4562094584e-03f, 5.8804126456e-04f,
	2.4646313977e-04f, 7.8179444245e-05f, 7.1407252108e-05f, -1.8558637748e-05f,
	2.5907305826e-05f,
};

/**
 * Tangent and negated cotangent kernel for an angle already reduced to about [-pi/4, pi/4].
 * @behavior When |x| < 2^-28 it returns x for iy 1, -1/x for iy -1, and +infinity for a zero x with iy -1.
 *     When |x| >= about 0.6744 it evaluates at pi/4 - |x| and maps the result back with the sign of x. Otherwise
 *     it returns x + r from the polynomial T for iy 1, or -1/(x + r) for iy -1, computed with the low 12 bits of
 *     the operands split off to keep precision. It writes no memory.
 * @param x the reduced angle in radians. Callers MUST pass a magnitude of at most about pi/4
 * @param y the tail of x, so the angle is x + y. Callers MUST pass 0 when there is no tail
 * @param iy 1 to get the tangent, -1 to get -1/tangent. Callers MUST NOT pass another value
 * @return tan(x + y) when iy is 1, -1/tan(x + y) when iy is -1
 */
float __kernel_tanf(float x, float y, int iy)
{
	float z, r, v, w, s;
	int ix, hx;

	GET_FLOAT_WORD(hx, x);
	ix = hx & 0x7fffffff;
	if (ix < 0x31800000) {
		if ((int)x == 0) {
			if ((ix | (iy + 1)) == 0)
				return one / fabsf(x);
			if (iy != 1)
				return -one / x;
			/* The barrier keeps the compiler from moving this return into the branch delay slot. */
			__asm__ volatile("");
			return x;
		}
	}
	if (ix >= 0x3f2ca140) {
		if (hx < 0) {
			x = -x;
			y = -y;
		}
		z = pio4 - x;
		w = pio4lo - y;
		x = z + w;
		y = 0.0f;
	}
	z = x * x;
	w = z * z;
	r = T[1] + w * (T[3] + w * (T[5] + w * (T[7] + w * (T[9] + w * T[11]))));
	v = z * (T[2] + w * (T[4] + w * (T[6] + w * (T[8] + w * (T[10] + w * T[12])))));
	s = z * x;
	r = y + z * (s * (r + v) + y);
	r += T[0] * s;
	w = x + r;
	if (ix >= 0x3f2ca140) {
		v = (float)iy;
		return (float)(1 - ((hx >> 30) & 2)) * (v - 2.0f * (x - (w * w / (w + v) - r)));
	}
	if (iy == 1)
		return w;
	else {
		/* Compute -1.0 / (x + r) accurately. */
		float a, t;
		int i;

		z = w;
		GET_FLOAT_WORD(i, z);
		SET_FLOAT_WORD(z, i & 0xfffff000);
		v = r - (z - x);
		t = a = -1.0f / w;
		GET_FLOAT_WORD(i, t);
		SET_FLOAT_WORD(t, i & 0xfffff000);
		s = 1.0f + t * z;
		return t + a * (s + t * v);
	}
}
