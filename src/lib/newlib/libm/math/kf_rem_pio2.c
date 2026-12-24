#include "../../../../../include/libm_math.h"
#include "../../../../../include/libm_common.h"

const int init_jk[] = { 4, 7, 9 };
const float PIo2[] = {
	1.5703125000e+00f, 4.5776367188e-04f, 2.5987625122e-05f, 7.5437128544e-08f,
	6.0026650317e-11f, 7.3896444519e-13f, 5.3845816694e-15f, 5.6378512969e-18f,
	8.3009228831e-20f, 3.2756352257e-22f, 6.3331015649e-25f,
};
static const float zero __attribute__((section(".rodata"))) = 0.0f;
static const float one __attribute__((section(".rodata"))) = 1.0f;
static const float two8 __attribute__((section(".rodata"))) = 256.0f;
static const float twon8 __attribute__((section(".rodata"))) = 3.90625e-03f;

/**
 * Payne-Hanek reduction of a large argument modulo pi/2.
 * @behavior Multiplies the chunks of x by the base 256 digits of 2/pi, keeps the integer part modulo 8 as n
 *     and turns the fraction back into radians with the PIo2 pieces. It pulls in more digits and recomputes when
 *     the fraction cancels to zero. A fraction of one half or more raises n by one and makes the remainder
 *     negative. It reads x, digits, init_jk and PIo2, and writes only y and its own stack.
 * @hazard init_jk has 3 entries, so prec 3 reads past it although a case for 3 exists. Callers MUST pass 0, 1
 *     or 2. The work arrays hold 20 entries and are not bounds checked.
 * @param x the argument as nx chunks of 8 bits each, held as integer valued floats, so the argument is the sum
 *     of x[i] * 2^(e0 - 8i). Callers SHOULD drop trailing zero chunks
 * @param y receives the remainder: y[0] for prec 0, y[0] plus the tail y[1] for prec 1 and 2
 * @param e0 the binary exponent of x[0]
 * @param nx the count of chunks in x
 * @param prec the precision level: 0 single, 1 and 2 extended. It selects 4, 7 or 9 extra digits from init_jk
 * @param digits the 2/pi table, one 8 bit digit per entry. It MUST reach every index the reduction needs, as
 *     two_over_pi does
 * @return n modulo 8, where n counts the quarter turns removed: x - (n * pi/2 + y) is a multiple of 4 pi
 */
int __kernel_rem_pio2f(float *x, float *y, int e0, int nx, int prec, const int *digits)
{
	int jz, jx, jv, jp, jk, carry, n, i, j, k, m, q0, ih;
	int iq[20];
	float z, fw, f[20], fq[20], q[20];

	jk = init_jk[prec];
	jp = jk;
	jx = nx - 1;
	jv = (e0 - 3) / 8;
	if (jv < 0)
		jv = 0;
	q0 = e0 - 8 * (jv + 1);
	j = jv - jx;
	m = jx + jk;
	for (i = 0; i <= m; i++, j++)
		f[i] = j < 0 ? 0.0f : (float)digits[j];
	for (i = 0; i <= jk; i++) {
		for (j = 0, fw = 0.0f; j <= jx; j++)
			fw += x[j] * f[jx + i - j];
		q[i] = fw;
	}
	jz = jk;
recompute:
	/* Carry the convolution into base 256 digits. */
	for (i = 0, j = jz, z = q[jz]; j > 0; i++, j--) {
		fw = (float)(int)(z * 0.00390625f);
		iq[i] = (int)(z - 256.0f * fw);
		z = q[j - 1] + fw;
	}
	z = scalbnf(z, q0);
	z -= 8.0f * floorf(z * 0.125f);
	n = (int)z;
	z -= (float)n;
	ih = 0;
	if (q0 > 0) {
		i = iq[jz - 1] >> (8 - q0);
		n += i;
		iq[jz - 1] -= i << (8 - q0);
		ih = iq[jz - 1] >> (7 - q0);
	} else if (q0 == 0)
		ih = iq[jz - 1] >> 8;
	else if (z >= 0.5f)
		ih = 2;
	if (ih > 0) {
		n++;
		carry = 0;
		for (i = 0; i < jz; i++) {
			j = iq[i];
			if (!carry) {
				if (j) {
					carry = 1;
					iq[i] = 256 - j;
				}
			} else
				iq[i] = 255 - j;
		}
		if (q0 > 0) {
			switch (q0) {
			case 1: iq[jz - 1] &= 127; break;
			case 2: iq[jz - 1] &= 63; break;
			}
		}
		if (ih == 2) {
			z = 1.0f - z;
			if (carry)
				z -= scalbnf(1.0f, q0);
		}
	}
	if (z == 0.0f) {
		j = 0;
		for (i = jz - 1; i >= jk; i--)
			j |= iq[i];
		if (!j) {
			for (k = 1; iq[jk - k] == 0; k++)
				;
			for (i = jz + 1; i <= jz + k; i++) {
				f[jx + i] = (float)digits[jv + i];
				for (j = 0, fw = 0.0f; j <= jx; j++)
					fw += x[j] * f[jx + i - j];
				q[i] = fw;
			}
			jz += k;
			goto recompute;
		}
	}
	if (z == 0.0f) {
		jz--;
		q0 -= 8;
		while (iq[jz] == 0) {
			jz--;
			q0 -= 8;
		}
	} else {
		z = scalbnf(z, -q0);
		if (z >= 256.0f) {
			fw = (float)(int)(z * 0.00390625f);
			iq[jz++] = (int)(z - 256.0f * fw);
			q0 += 8;
			iq[jz] = (int)fw;
		} else
			iq[jz] = (int)z;
	}
	fw = scalbnf(1.0f, q0);
	for (i = jz; i >= 0; i--) {
		q[i] = fw * (float)iq[i];
		fw *= 0.00390625f;
	}
	for (i = jz; i >= 0; i--) {
		for (fw = 0.0f, k = 0; k <= jp && k <= jz - i; k++)
			fw += PIo2[k] * q[i + k];
		fq[jz - i] = fw;
	}
	switch (prec) {
	case 0:
		for (fw = 0.0f, i = jz; i >= 0; i--)
			fw += fq[i];
		y[0] = ih ? -fw : fw;
		break;
	case 1:
	case 2:
		for (fw = 0.0f, i = jz; i >= 0; i--)
			fw += fq[i];
		y[0] = ih ? -fw : fw;
		fw = fq[0] - fw;
		for (i = 1; i <= jz; i++)
			fw += fq[i];
		y[1] = ih ? -fw : fw;
		break;
	case 3:
		for (i = jz; i > 0; i--) {
			fw = fq[i - 1] + fq[i];
			fq[i] += fq[i - 1] - fw;
			fq[i - 1] = fw;
		}
		for (i = jz; i > 1; i--) {
			fw = fq[i - 1] + fq[i];
			fq[i] += fq[i - 1] - fw;
			fq[i - 1] = fw;
		}
		for (fw = 0.0f, i = jz; i >= 2; i--)
			fw += fq[i];
		if (!ih) {
			y[0] = fq[0];
			y[1] = fq[1];
			y[2] = fw;
		} else {
			y[0] = -fq[0];
			y[1] = -fq[1];
			y[2] = -fw;
		}
	}
	return n & 7;
}
