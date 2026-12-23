#include "../../include/quaternion.h" /* TimeSplitters (USA) v2.00, util/quaternion.c. */
extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

/**
 * Builds a quaternion for a rotation about x.
 *
 * @param q Receives the quaternion.
 * @param ang Angle in radians.
 */
void rotx2fquat(float *q, float ang)
{
	float half = ang * 0.5f;
	q[0] = cosf(half);
	q[1] = sinf(half);
	q[2] = 0.0f;
	q[3] = 0.0f;
}

/**
 * Builds a quaternion for a rotation about y.
 *
 * @param q Receives the quaternion.
 * @param ang Angle in radians.
 */
void roty2fquat(float *q, float ang)
{
	float half = ang * 0.5f;
	q[0] = cosf(half);
	q[1] = 0.0f;
	q[2] = sinf(half);
	q[3] = 0.0f;
}

/**
 * Builds a quaternion for a rotation about z.
 *
 * @param q Receives the quaternion.
 * @param ang Angle in radians.
 */
void rotz2fquat(float *q, float ang)
{
	float half = ang * 0.5f;
	q[0] = cosf(half);
	q[1] = 0.0f;
	q[2] = 0.0f;
	q[3] = sinf(half);
}

/**
 * Builds a quaternion from three Euler angles.
 *
 * @param rot The three angles in radians.
 * @param q Receives the quaternion.
 */
void rot2fquat(float *rot, float *q)
{
	float x = rot[0] * 0.5f;
	float y = rot[1] * 0.5f;
	float z = rot[2] * 0.5f;
	float sx = sinf(x), cx = cosf(x);
	float sy = sinf(y), cy = cosf(y);
	float sz = sinf(z), cz = cosf(z);
	float cxcy = cx * cy;
	float cxsy = cx * sy;
	float sxcy = sx * cy;
	float sxsy = sx * sy;
	q[0] = cxcy * cz + sxsy * sz;
	q[1] = sxcy * cz - cxsy * sz;
	q[2] = cxsy * cz + sxcy * sz;
	q[3] = cxcy * sz - sxsy * cz;
}

/**
 * Converts a quaternion to a rotation matrix. The quaternion is scaled by its own length so it
 * need not be normalised.
 *
 * @param m Receives the matrix.
 * @param q Quaternion to convert.
 */
void quaternionToMatrix(float m[4][4], float *q)
{
	float s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;
	s = 2.0f / (q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
	xs = q[0] * s;
	ys = q[1] * s;
	zs = q[2] * s;
	wx = q[3] * xs;
	wy = q[3] * ys;
	wz = q[3] * zs;
	xx = q[0] * xs;
	xy = q[0] * ys;
	xz = q[0] * zs;
	yy = q[1] * ys;
	yz = q[1] * zs;
	zz = q[2] * zs;
	m[0][0] = 1.0f - (yy + zz);
	m[0][1] = xy + wz;
	m[0][2] = xz - wy;
	m[1][0] = xy - wz;
	m[1][1] = 1.0f - (xx + zz);
	m[1][2] = yz + wx;
	m[2][0] = xz + wy;
	m[2][1] = yz - wx;
	m[2][2] = 1.0f - (xx + yy);
	m[3][3] = 1.0f;
	m[3][0] = m[3][1] = m[3][2] = m[0][3] = m[1][3] = m[2][3] = 0.0f;
}


extern float acosf(float x);
#define VU_COPY(d, s) __asm__ __volatile__(".set push\n.set arch=r5900\nlqc2 $vf1,0(%1)\nsqc2 $vf1,0(%0)\n.set pop" : : "r"(d), "r"(s))
#define VU_SUBSQ(d, a, b) __asm__ __volatile__(".set push\n.set arch=r5900\nlqc2 $vf1,0(%1)\nlqc2 $vf2,0(%2)\nvsub.xyzw $vf1,$vf1,$vf2\nvmul.xyzw $vf1,$vf1,$vf1\nsqc2 $vf1,0(%0)\n.set pop" : : "r"(d), "r"(a), "r"(b))
#define VU_ADDSQ(d, a, b) __asm__ __volatile__(".set push\n.set arch=r5900\nlqc2 $vf1,0(%1)\nlqc2 $vf2,0(%2)\nvadd.xyzw $vf1,$vf1,$vf2\nvmul.xyzw $vf1,$vf1,$vf1\nsqc2 $vf1,0(%0)\n.set pop" : : "r"(d), "r"(a), "r"(b))
#define VU_NEG(d, s) __asm__ __volatile__(".set push\n.set arch=r5900\nlqc2 $vf1,0(%1)\nvsub.xyzw $vf2,$vf0,$vf0\nvsub.xyzw $vf2,$vf2,$vf1\nsqc2 $vf2,0(%0)\n.set pop" : : "r"(d), "r"(s))
/**
 * Interpolates two quaternions along the shorter arc.
 *
 * @param q1 Quaternion at t of 0.
 * @param q2 Quaternion at t of 1.
 * @param out Receives the result.
 * @param t Blend weight.
 */
void quaternionSlerp(float *q1, float *q2, float *out, float t)
{
	float qt[4];
	float a[4];
	float b[4];
	float cosom, omega, sinom, s1, s2;
	if (t == 0.0f) {
		VU_COPY(out, q1);
		return;
	}
	if (t == 1.0f) {
		VU_COPY(out, q2);
		return;
	}
	VU_SUBSQ(a, q1, q2);
	VU_ADDSQ(b, q1, q2);
	if (a[0] + a[1] + a[2] + a[3] > b[0] + b[1] + b[2] + b[3]) {
		VU_NEG(qt, q2);
	} else {
		VU_COPY(qt, q2);
	}
	cosom = q1[0] * qt[0] + q1[1] * qt[1] + q1[2] * qt[2] + q1[3] * qt[3];
	if (1.0f + cosom > 1.1920929e-7f) {
		if (1.0f - cosom > 1.1920929e-7f) {
			omega = acosf(cosom);
			sinom = sinf(omega);
			s1 = sinf((1.0f - t) * omega / sinom);
			s2 = sinf(t * omega) / sinom;
		} else {
			s1 = 1.0f - t;
			s2 = t;
		}
		out[0] = s1 * q1[0] + s2 * qt[0];
		out[1] = s1 * q1[1] + s2 * qt[1];
		out[2] = s1 * q1[2] + s2 * qt[2];
		out[3] = s1 * q1[3] + s2 * qt[3];
	} else {
		s1 = sinf((1.0f - t) * 1.57079637f);
		s2 = sinf(t * 1.57079637f);
		out[0] = s1 * q1[0] - s2 * qt[0];
		out[1] = s1 * q1[1] - s2 * qt[1];
		out[2] = s1 * q1[2] - s2 * qt[2];
		out[3] = s1 * q1[3] - s2 * qt[3];
	}
}
/**
 * Interpolates two quaternions. Variant of quaternionSlerp that compiles to a different
 * instruction order.
 *
 * @param q1 Quaternion at t of 0.
 * @param q2 Quaternion at t of 1.
 * @param out Receives the result.
 * @param t Blend weight.
 */
void quaternionSlerp2(float *q1, float *q2, float *out, float t)
{
	float qt[4];
	float d, s, cosom, omega, sinom, s1, s2;
	if (t == 0.0f) {
		VU_COPY(out, q1);
		return;
	}
	if (t == 1.0f) {
		VU_COPY(out, qt);
		return;
	}
	d = (q1[0] - q2[0]) * (q1[0] - q2[0]) + (q1[1] - q2[1]) * (q1[1] - q2[1]) + (q1[2] - q2[2]) * (q1[2] - q2[2]) + (q1[3] - q2[3]) * (q1[3] - q2[3]);
	s = (q1[0] + q2[0]) * (q1[0] + q2[0]) + (q1[1] + q2[1]) * (q1[1] + q2[1]) + (q1[2] + q2[2]) * (q1[2] + q2[2]) + (q1[3] + q2[3]) * (q1[3] + q2[3]);
	if (d < s) {
		VU_NEG(qt, q2);
	} else {
		VU_COPY(qt, q2);
	}
	cosom = q1[0] * qt[0] + q1[1] * qt[1] + q1[2] * qt[2] + q1[3] * qt[3];
	if (1.0f + cosom > 1.1920929e-7f) {
		if (1.0f - cosom > 1.1920929e-7f) {
			omega = acosf(cosom);
			sinom = sinf(omega);
			s1 = sinf((1.0f - t) * omega / sinom);
			s2 = sinf(t * omega) / sinom;
		} else {
			s1 = 1.0f - t;
			s2 = t;
		}
		out[0] = s1 * q1[0] + s2 * qt[0];
		out[1] = s1 * q1[1] + s2 * qt[1];
		out[2] = s1 * q1[2] + s2 * qt[2];
		out[3] = s1 * q1[3] + s2 * qt[3];
	} else {
		s1 = sinf((1.0f - t) * 1.57079637f);
		s2 = sinf(t * 1.57079637f);
		out[0] = s1 * q1[0] - s2 * qt[0];
		out[1] = s1 * q1[1] - s2 * qt[1];
		out[2] = s1 * q1[2] - s2 * qt[2];
		out[3] = s1 * q1[3] - s2 * qt[3];
	}
}

/**
 * Interpolates two quaternions linearly without renormalising.
 *
 * @param q1 Quaternion at t of 0.
 * @param q2 Quaternion at t of 1.
 * @param out Receives the result.
 * @param t Blend weight.
 */
void quaternionLerp(float *q1, float *q2, float *out, float t)
{
	float s = 1.0f - t;
	out[0] = s * q1[0] + t * q2[0];
	out[1] = s * q1[1] + t * q2[1];
	out[2] = s * q1[2] + t * q2[2];
	out[3] = s * q1[3] + t * q2[3];
}

/**
 * Multiplies two quaternions.
 *
 * @param out Receives the product.
 * @param q1 Left quaternion.
 * @param q2 Right quaternion.
 */
void quaternionMul(float *out, float *q1, float *q2)
{
	out[0] = q1[3] * q2[0] + q1[0] * q2[3] + q1[1] * q2[2] - q1[2] * q2[1];
	out[1] = q1[3] * q2[1] + q1[1] * q2[3] + q1[2] * q2[0] - q1[0] * q2[2];
	out[2] = q1[3] * q2[2] + q1[2] * q2[3] + q1[0] * q2[1] - q1[1] * q2[0];
	out[3] = q1[3] * q2[3] - q1[0] * q2[0] - q1[1] * q2[1] - q1[2] * q2[2];
}

/**
 * Gets the conjugate of a quaternion.
 *
 * @param out Receives the result.
 * @param in Quaternion to invert.
 */
void quaternionInvert(float *out, float *in)
{
	out[0] = -in[0];
	out[1] = -in[1];
	out[2] = -in[2];
	out[3] = in[3];
}

/**
 * Scales a quaternion to unit length in place.
 *
 * @param q Quaternion to change.
 */
void quaternionNormalise(float *q)
{
	float inv = 1.0f / sqrtf(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
	q[0] *= inv;
	q[1] *= inv;
	q[2] *= inv;
	q[3] *= inv;
}
__asm__(".pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection");
