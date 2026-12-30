#include "../../include/quaternion.h" /* TimeSplitters (USA) v2.00, util/quaternion.c. */
#include "../../include/libm_math.h"
#include "../../include/eesync.h"



/**
 * Builds a quaternion for a rotation about the x axis.
 *
 * @behavior Writes w, x, y, z order, with w in q[0].
 * @param q Receives the quaternion.
 * @param ang Angle in radians.
 * @hazard quaternionToMatrix and quaternionMul read x, y, z, w order, so this result MUST be
 *   reordered before use with them.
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
 * Builds a quaternion for a rotation about the y axis.
 *
 * @behavior Writes w, x, y, z order, with w in q[0].
 * @param q Receives the quaternion.
 * @param ang Angle in radians.
 * @hazard quaternionToMatrix and quaternionMul read x, y, z, w order, so this result MUST be
 *   reordered before use with them.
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
 * Builds a quaternion for a rotation about the z axis.
 *
 * @behavior Writes w, x, y, z order, with w in q[0].
 * @param q Receives the quaternion.
 * @param ang Angle in radians.
 * @hazard quaternionToMatrix and quaternionMul read x, y, z, w order, so this result MUST be
 *   reordered before use with them.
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
 * @behavior Composes the half angle terms and writes w, x, y, z order, with w in q[0].
 * @param rot Angles about x, y and z in radians.
 * @param q Receives the quaternion.
 * @hazard quaternionToMatrix and quaternionMul read x, y, z, w order, so this result MUST be
 *   reordered before use with them.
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
 * Converts a quaternion to a rotation matrix.
 *
 * @behavior Overwrites all of m, dividing by the squared length so q need not be normalized.
 * @param m Receives the matrix.
 * @param q Quaternion as x, y, z, w. It MUST NOT be all zero.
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



/**
 * Copies a quaternion on VU0.
 *
 * @param out Receives the result. It MUST be 16 byte aligned.
 * @param in Quaternion to copy. It MUST be 16 byte aligned.
 */
static __inline__ void vuCopy(float *out, float *in)
{
	EE_VU_LOAD(1, 0, in);
	EE_VU_STORE(1, 0, out);
}

/**
 * Squares the difference of each component of two quaternions on VU0.
 *
 * @param out Receives the result. It MUST be 16 byte aligned.
 * @param a First quaternion. It MUST be 16 byte aligned.
 * @param b Second quaternion. It MUST be 16 byte aligned.
 */
static __inline__ void vuSquareDifference(float *out, float *a, float *b)
{
	EE_VU_LOAD(1, 0, a);
	EE_VU_LOAD(2, 0, b);
	EE_VU_SUB_XYZW(1, 1, 2);
	EE_VU_MUL_XYZW(1, 1, 1);
	EE_VU_STORE(1, 0, out);
}

/**
 * Squares the sum of each component of two quaternions on VU0.
 *
 * @param out Receives the result. It MUST be 16 byte aligned.
 * @param a First quaternion. It MUST be 16 byte aligned.
 * @param b Second quaternion. It MUST be 16 byte aligned.
 */
static __inline__ void vuSquareSum(float *out, float *a, float *b)
{
	EE_VU_LOAD(1, 0, a);
	EE_VU_LOAD(2, 0, b);
	EE_VU_ADD_XYZW(1, 1, 2);
	EE_VU_MUL_XYZW(1, 1, 1);
	EE_VU_STORE(1, 0, out);
}

/**
 * Interpolates two quaternions along the shorter arc.
 *
 * @behavior Negates a copy of q2 when that brings it closer to q1, then blends by spherical
 *   weights, or linearly when the two are nearly equal. A t of exactly 0 or 1 copies q1 or q2.
 * @param q1 Quaternion at t of 0. It MUST be 16 byte aligned.
 * @param q2 Quaternion at t of 1. It MUST be 16 byte aligned.
 * @param out Receives the result. It MUST be 16 byte aligned.
 * @param t Blend weight, 0 through 1.
 * @bug The weight of q1 divides by the sine inside sinf rather than dividing the result of sinf.
 */
void quaternionSlerp(float *q1, float *q2, float *out, float t)
{
	float qt[4];
	float a[4];
	float b[4];
	float cosom, omega, sinom, s1, s2;
	if (t == 0.0f) {
		vuCopy(out, q1);
		return;
	}
	if (t == 1.0f) {
		vuCopy(out, q2);
		return;
	}
	vuSquareDifference(a, q1, q2);
	vuSquareSum(b, q1, q2);
	if (a[0] + a[1] + a[2] + a[3] > b[0] + b[1] + b[2] + b[3]) {
		EE_VU_LOAD(1, 0, q2);
		EE_VU_SUB_XYZW(2, 0, 0);
		EE_VU_SUB_XYZW(2, 2, 1);
		EE_VU_STORE(2, 0, qt);
	} else {
		EE_VU_LOAD(1, 0, q2);
		EE_VU_STORE(1, 0, qt);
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
 * Interpolates two quaternions along the shorter arc, with scalar distance tests.
 *
 * @behavior Negates a copy of q2 when that brings it closer to q1, then blends by spherical
 *   weights, or linearly when the two are nearly equal. A t of exactly 0 copies q1.
 * @param q1 Quaternion at t of 0. It MUST be 16 byte aligned.
 * @param q2 Quaternion at t of 1. It MUST be 16 byte aligned.
 * @param out Receives the result. It MUST be 16 byte aligned.
 * @param t Blend weight, 0 through 1.
 * @bug A t of exactly 1 copies an uninitialized local to out instead of q2.
 * @bug The weight of q1 divides by the sine inside sinf rather than dividing the result of sinf.
 */
void quaternionSlerp2(float *q1, float *q2, float *out, float t)
{
	float qt[4];
	float d, s, cosom, omega, sinom, s1, s2;
	if (t == 0.0f) {
		vuCopy(out, q1);
		return;
	}
	if (t == 1.0f) {
		vuCopy(out, qt);
		return;
	}
	d = (q1[0] - q2[0]) * (q1[0] - q2[0]) + (q1[1] - q2[1]) * (q1[1] - q2[1]) + (q1[2] - q2[2]) * (q1[2] - q2[2]) + (q1[3] - q2[3]) * (q1[3] - q2[3]);
	s = (q1[0] + q2[0]) * (q1[0] + q2[0]) + (q1[1] + q2[1]) * (q1[1] + q2[1]) + (q1[2] + q2[2]) * (q1[2] + q2[2]) + (q1[3] + q2[3]) * (q1[3] + q2[3]);
	if (d < s) {
		EE_VU_LOAD(1, 0, q2);
		EE_VU_SUB_XYZW(2, 0, 0);
		EE_VU_SUB_XYZW(2, 2, 1);
		EE_VU_STORE(2, 0, qt);
	} else {
		EE_VU_LOAD(1, 0, q2);
		EE_VU_STORE(1, 0, qt);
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
 * Blends two quaternions linearly.
 *
 * @behavior Writes (1 - t) * q1 + t * q2 without normalizing or choosing the shorter arc.
 * @param q1 Quaternion at t of 0.
 * @param q2 Quaternion at t of 1.
 * @param out Receives the result.
 * @param t Blend weight, 0 through 1.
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
 * @behavior Writes the Hamilton product q1 times q2 in x, y, z, w order.
 * @param out Receives the product. It MUST NOT be q1 or q2.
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
 * Gets the conjugate of a quaternion, which is the inverse of a unit one.
 *
 * @behavior Negates x, y and z and copies w.
 * @param out Receives the conjugate.
 * @param in Quaternion as x, y, z, w.
 */
void quaternionInvert(float *out, float *in)
{
	out[0] = -in[0];
	out[1] = -in[1];
	out[2] = -in[2];
	out[3] = in[3];
}

/**
 * Scales a quaternion to unit length.
 *
 * @behavior Divides all four components by the length, in place.
 * @param q Quaternion to change. It MUST NOT be all zero.
 */
void quaternionNormalise(float *q)
{
	float inv = 1.0f / sqrtf(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);
	q[0] *= inv;
	q[1] *= inv;
	q[2] *= inv;
	q[3] *= inv;
}
