#include "../../include/matrix.h" /* TimeSplitters (USA) v2.00, util/matrix.c. */
extern void sceVu0UnitMatrix(float m[4][4]);
extern void sceVu0CopyMatrix(float dst[4][4], float src[4][4]);
extern float sinf(float x);
extern float cosf(float x);
extern void matrixLook(float m[4][4], float px, float py, float pz, float dx, float dy, float dz, float ux, float uy, float uz);

/**
 * Builds a rotation matrix about the x axis.
 *
 * @param m Receives the matrix.
 * @param ang Angle in radians.
 */
void matrixRotX(float m[4][4], float ang)
{
	float s, c;
	sceVu0UnitMatrix(m);
	s = sinf(ang);
	c = cosf(ang);
	m[1][2] = s;
	m[1][1] = c;
	m[2][2] = c;
	m[2][1] = -s;
}

/**
 * Builds a rotation matrix about the y axis.
 *
 * @param m Receives the matrix.
 * @param ang Angle in radians.
 */
void matrixRotY(float m[4][4], float ang)
{
	float s, c;
	sceVu0UnitMatrix(m);
	s = sinf(ang);
	c = cosf(ang);
	m[2][0] = s;
	m[2][2] = c;
	m[0][0] = c;
	m[0][2] = -s;
}

/**
 * Builds a rotation matrix about the z axis.
 *
 * @param m Receives the matrix.
 * @param ang Angle in radians.
 */
void matrixRotZ(float m[4][4], float ang)
{
	float s, c;
	sceVu0UnitMatrix(m);
	s = sinf(ang);
	c = cosf(ang);
	m[0][1] = s;
	m[0][0] = c;
	m[1][1] = c;
	m[1][0] = -s;
}

/**
 * Builds a rotation matrix from three angles, applied in z, x, y order.
 *
 * @param m Receives the matrix.
 * @param rx Angle about x in radians.
 * @param ry Angle about y in radians.
 * @param rz Angle about z in radians.
 */
void matrixRotZXY(float m[4][4], float rx, float ry, float rz)
{
	float sx = sinf(rx);
	float cx = cosf(rx);
	float sy = sinf(ry);
	float cy = cosf(ry);
	float sz = sinf(rz);
	float cz = cosf(rz);
	float sxsy = sx * sy;
	float sxcy = sx * cy;
	m[0][0] = cz * cy + sz * sxsy;
	m[0][1] = sz * cx;
	m[0][2] = cz * (-sy) + sz * sxcy;
	m[0][3] = 0.0f;
	m[1][0] = (-sz) * cy + cz * sxsy;
	m[1][1] = cz * cx;
	m[1][2] = sz * sy + cz * sxcy;
	m[1][3] = 0.0f;
	m[2][0] = cx * sy;
	m[2][1] = -sx;
	m[2][2] = cx * cy;
	m[2][3] = 0.0f;
	m[3][0] = 0.0f;
	m[3][1] = 0.0f;
	m[3][2] = 0.0f;
	m[3][3] = 1.0f;
}

/**
 * Builds a matrix that rotates about y and then moves by a translation.
 *
 * @param m Receives the matrix.
 * @param tx Translation x.
 * @param ty Translation y.
 * @param tz Translation z.
 * @param ry Angle about y in radians.
 */
void matrixTransRotY(float m[4][4], float tx, float ty, float tz, float ry)
{
	float s, c;
	sceVu0UnitMatrix(m);
	s = sinf(ry);
	c = cosf(ry);
	m[3][2] = tz;
	m[3][0] = tx;
	m[3][1] = ty;
	m[2][0] = s;
	m[2][2] = c;
	m[0][2] = -s;
	m[0][0] = c;
}

/**
 * Builds a matrix that rotates in z, x, y order and then moves by a translation.
 *
 * @param m Receives the matrix.
 * @param tx Translation x.
 * @param ty Translation y.
 * @param tz Translation z.
 * @param rx Angle about x in radians.
 * @param ry Angle about y in radians.
 * @param rz Angle about z in radians.
 */
void matrixTransRotZXY(float m[4][4], float tx, float ty, float tz, float rx, float ry, float rz)
{
	float sx = sinf(rx);
	float cx = cosf(rx);
	float sy = sinf(ry);
	float cy = cosf(ry);
	float sz = sinf(rz);
	float cz = cosf(rz);
	float sxsy = sx * sy;
	float sxcy = sx * cy;
	m[0][0] = cz * cy + sz * sxsy;
	m[0][1] = sz * cx;
	m[0][2] = cz * (-sy) + sz * sxcy;
	m[0][3] = 0.0f;
	m[1][0] = (-sz) * cy + cz * sxsy;
	m[1][1] = cz * cx;
	m[1][2] = sz * sy + cz * sxcy;
	m[1][3] = 0.0f;
	m[2][0] = cx * sy;
	m[2][1] = -sx;
	m[2][2] = cx * cy;
	m[2][3] = 0.0f;
	m[3][0] = tx;
	m[3][1] = ty;
	m[3][2] = tz;
	m[3][3] = 1.0f;
}

/**
 * Builds a pure translation matrix.
 *
 * @param m Receives the matrix.
 * @param x Translation x.
 * @param y Translation y.
 * @param z Translation z.
 */
void matrixTrans(float m[4][4], float x, float y, float z)
{
	sceVu0UnitMatrix(m);
	m[3][0] = x;
	m[3][1] = y;
	m[3][2] = z;
}

/**
 * Overwrites the translation row of a matrix and leaves the rest alone.
 *
 * @param m Matrix to change.
 * @param x Translation x.
 * @param y Translation y.
 * @param z Translation z.
 */
void matrixSetTrans(float m[4][4], float x, float y, float z)
{
	m[3][0] = x;
	m[3][1] = y;
	m[3][2] = z;
}

/**
 * Builds a uniform scale matrix.
 *
 * @param m Receives the matrix.
 * @param s Scale factor.
 */
void matrixScale(float m[4][4], float s)
{
	sceVu0UnitMatrix(m);
	m[0][0] = s;
	m[1][1] = s;
	m[2][2] = s;
}

/**
 * Scales the x column of a matrix in place.
 *
 * @param m Matrix to change.
 * @param s Scale factor.
 */
void matrixDoScaleX(float m[4][4], float s)
{
	m[0][0] *= s;
	m[1][0] *= s;
	m[2][0] *= s;
	m[3][0] *= s;
}

/**
 * Builds a scale matrix with one factor per axis.
 *
 * @param m Receives the matrix.
 * @param sx Scale x.
 * @param sy Scale y.
 * @param sz Scale z.
 */
void matrixScaleSet(float m[4][4], float sx, float sy, float sz)
{
	sceVu0UnitMatrix(m);
	m[0][0] = sx;
	m[1][1] = sy;
	m[2][2] = sz;
}

extern float sqrtf(float x);

/**
 * Builds a view matrix from a position, a look direction and an up vector. The direction is
 * normalised inside.
 *
 * @param m Receives the matrix.
 * @param px Eye x.
 * @param py Eye y.
 * @param pz Eye z.
 * @param dx Direction x.
 * @param dy Direction y.
 * @param dz Direction z.
 * @param ux Up x.
 * @param uy Up y.
 * @param uz Up z.
 */
void matrixLook(float m[4][4], float px, float py, float pz, float dx, float dy, float dz, float ux, float uy, float uz)
{
	float right[3];
	float scale = -1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
	dx *= scale;
	dy *= scale;
	dz *= scale;
	right[0] = uy * dz - uz * dy;
	right[1] = uz * dx - ux * dz;
	right[2] = ux * dy - uy * dx;
	scale = 1.0f / sqrtf(right[0] * right[0] + right[1] * right[1] + right[2] * right[2]);
	right[0] *= scale;
	right[1] *= scale;
	right[2] *= scale;
	ux = dy * right[2] - dz * right[1];
	uy = dz * right[0] - dx * right[2];
	uz = dx * right[1] - dy * right[0];
	{
		register float len = sqrtf(ux * ux + uy * uy + uz * uz);
		
		scale = 1.0f / len;
	}
	ux *= scale;
	uy *= scale;
	uz *= scale;
	m[0][0] = right[0];
	m[0][3] = 0.0f;
	m[1][3] = 0.0f;
	m[2][3] = 0.0f;
	m[3][3] = 1.0f;
	m[1][0] = right[1];
	m[2][0] = right[2];
	m[0][1] = ux;
	m[1][1] = uy;
	m[2][1] = uz;
	m[0][2] = dx;
	m[1][2] = dy;
	m[2][2] = dz;
	m[3][0] = -(px * right[0] + py * right[1] + pz * right[2]);
	m[3][1] = -(px * ux + py * uy + pz * uz);
	m[3][2] = -(px * dx + py * dy + pz * dz);
}

/**
 * Builds a view matrix that looks from an eye point to a target.
 *
 * @param m Receives the matrix.
 * @param eye Eye position.
 * @param target Point looked at.
 * @param up Up vector.
 */
void matrixLookAt(float m[4][4], float eye[3], float target[3], float up[3])
{
	matrixLook(m, eye[0], eye[1], eye[2],
		target[0] - eye[0], target[1] - eye[1], target[2] - eye[2],
		up[0], up[1], up[2]);
}
/**
 * Builds a perspective projection matrix.
 *
 * @param m Receives the matrix.
 * @param aspect Width over height.
 * @param fovy Vertical field of view in radians.
 * @param near Near plane distance.
 * @param far Far plane distance.
 */
void matrixPerspective(float m[4][4], float aspect, float fovy, float near, float far)
{
	float half = fovy * 0.5f;
	float df = far - near;
	float cot = cosf(half) / sinf(half);
	m[3][3] = 0.0f;
	m[2][3] = -1.0f;
	m[0][1] = 0.0f;
	m[0][2] = 0.0f;
	m[0][3] = 0.0f;
	m[1][0] = 0.0f;
	m[1][1] = cot;
	m[1][2] = 0.0f;
	m[1][3] = 0.0f;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[3][0] = 0.0f;
	m[3][1] = 0.0f;
	m[0][0] = cot / aspect;
	m[2][2] = -(near + far) / df;
	m[3][2] = -(near * far * 2.0f) / df;
}

/**
 * Builds an orthographic projection matrix.
 *
 * @param m Receives the matrix.
 * @param l Left plane.
 * @param b Bottom plane.
 * @param r Right plane.
 * @param t Top plane.
 * @param n Near plane.
 * @param f Far plane.
 */
void matrixOrtho(float m[4][4], float l, float b, float r, float t, float n, float f)
{
	m[0][0] = 2.0f / (r - l);
	m[0][1] = 0.0f;
	m[0][2] = 0.0f;
	m[0][3] = 0.0f;
	m[1][0] = 0.0f;
	m[1][1] = 2.0f / (t - b);
	m[1][2] = 0.0f;
	m[1][3] = 0.0f;
	m[2][0] = 0.0f;
	m[2][1] = 0.0f;
	m[2][2] = 2.0f / (n - f);
	m[2][3] = 0.0f;
	m[3][0] = (r + l) / (l - r);
	m[3][1] = (t + b) / (b - t);
	m[3][2] = (f + n) / (n - f);
	m[3][3] = 1.0f;
}

/**
 * Transforms a point by a matrix in place, translation included.
 *
 * @param m Transform.
 * @param v Point to change.
 */
void matrixVecMul(float m[4][4], float v[3])
{
	float tmp[3];
	float *m0 = &m[0][0];
	float *m1 = &m[1][0];
	float *m2 = &m[2][0];
	float *m3 = &m[3][0];
	int i;
	for (i = 0; i < 3; i++) {
		tmp[i] = v[0] * m0[i] + v[1] * m1[i] + v[2] * m2[i] + m3[i];
	}
	for (i = 0; i < 3; i++) {
		v[i] = tmp[i];
	}
}
/**
 * Transforms a 16 byte aligned point by a matrix in place using VU0 code. The fourth component is
 * kept for the multiply.
 *
 * @param m Transform.
 * @param v Aligned point to change.
 */
void matrixVecMulAligned(float m[4][4], float v[4])
{
	__asm__ __volatile__(
		".set push\n.set arch=r5900\n"
		"lqc2 $vf8,0(%1)\n"
		"lqc2 $vf4,0(%0)\n"
		"lqc2 $vf5,16(%0)\n"
		"lqc2 $vf6,32(%0)\n"
		"lqc2 $vf7,48(%0)\n"
		"vmulax.xyz $ACC,$vf4,$vf8x\n"
		"vmadday.xyz $ACC,$vf5,$vf8y\n"
		"vmaddaz.xyz $ACC,$vf6,$vf8z\n"
		"vmaddw.xyz $vf8,$vf7,$vf0w\n"
		"sqc2 $vf8,0(%1)\n"
		".set pop\n"
		: : "r"(m), "r"(v) : "memory");
}
/**
 * Transforms a point by a matrix into a four component result.
 *
 * @param m Transform.
 * @param v Point to transform.
 * @param out Receives the four components.
 */
void matrixVec3Mul4(float m[4][4], float v[3], float out[4])
{
	int i;
	float *m0 = &m[0][0];
	float *m1 = &m[1][0];
	float *m2 = &m[2][0];
	float *m3 = &m[3][0];
	for (i = 0; i < 4; i++) {
		out[i] = v[0] * m0[i] + v[1] * m1[i] + v[2] * m2[i] + m3[i];
	}
}
/**
 * Transforms an aligned point by a matrix into a four component result using VU0 code.
 *
 * @param m Transform.
 * @param v Aligned point to transform.
 * @param out Receives the four components.
 */
void matrixVec3Mul4Aligned(float m[4][4], float v[4], float out[4])
{
	__asm__ __volatile__(
		".set push\n.set arch=r5900\n"
		"lqc2 $vf8,0(%1)\n"
		"lqc2 $vf4,0(%0)\n"
		"lqc2 $vf5,16(%0)\n"
		"lqc2 $vf6,32(%0)\n"
		"lqc2 $vf7,48(%0)\n"
		"vmulax.xyzw $ACC,$vf4,$vf8x\n"
		"vmadday.xyzw $ACC,$vf5,$vf8y\n"
		"vmaddaz.xyzw $ACC,$vf6,$vf8z\n"
		"vmaddw.xyzw $vf9,$vf7,$vf0w\n"
		"sqc2 $vf9,0(%2)\n"
		".set pop\n"
		: : "r"(m), "r"(v), "r"(out) : "memory");
}
/**
 * Rotates a vector by a matrix in place and ignores the translation.
 *
 * @param m Transform.
 * @param v Vector to change.
 */
void matrixVecRot(float m[4][4], float v[3])
{
	float tmp[3];
	float *m0 = &m[0][0];
	float *m1 = &m[1][0];
	float *m2 = &m[2][0];
	int i;
	for (i = 0; i < 3; i++) {
		tmp[i] = v[0] * m0[i] + v[1] * m1[i] + v[2] * m2[i];
	}
	for (i = 0; i < 3; i++) {
		v[i] = tmp[i];
	}
}

/**
 * Rotates an aligned vector by a matrix in place using VU0 code and ignores the translation.
 *
 * @param m Transform.
 * @param v Aligned vector to change.
 */
void matrixVecRotAligned(float m[4][4], float v[4])
{
	__asm__ __volatile__(
		".set push\n.set arch=r5900\n"
		"lqc2 $vf8,0(%1)\n"
		"lqc2 $vf4,0(%0)\n"
		"lqc2 $vf5,16(%0)\n"
		"lqc2 $vf6,32(%0)\n"
		"vmulax.xyz $ACC,$vf4,$vf8x\n"
		"vmadday.xyz $ACC,$vf5,$vf8y\n"
		"vmaddz.xyz $vf8,$vf6,$vf8z\n"
		"sqc2 $vf8,0(%1)\n"
		".set pop\n"
		: : "r"(m), "r"(v) : "memory");
}

/**
 * Adds the translation row of a matrix to a point in place.
 *
 * @param m Matrix holding the translation.
 * @param v Point to change.
 */
void matrixVecTrans(float m[4][4], float v[3])
{
	int i;
	for (i = 0; i < 3; i++) {
		v[i] += m[3][i];
	}
}

/**
 * Prints the 16 values of a matrix.
 *
 * @param m Matrix to print.
 */
void matrixPrintf(float m[4][4])
{
	int i, j;
	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++) {
		}
	}
}

typedef struct {
	int v[3];
} MatrixNxt;
#ifdef VERSION_US_2_0
/* Here the next-axis table sits in the util/rtc.c read only range. */
extern const int matrix_rodata_pad[4];
#else
static const int matrix_rodata_pad[4];
#endif
extern float sqrtf(float x);
#define MATRIX_AT(m, r, c) (*(float *)((char *)(m) + ((r) * 16 + (c) * 4)))

/**
 * Converts a rotation matrix to a quaternion.
 *
 * @param q Receives the quaternion.
 * @param m Rotation matrix.
 */
void matrixToQuaternion(float *q, float m[4][4])
{
	float tr, s;
	float qt[4];
	MatrixNxt nxt;
	int i, j, k;

	nxt = *(const MatrixNxt *)matrix_rodata_pad;
	tr = m[0][0] + m[1][1] + m[2][2];
	if (tr > 0.0f) {
		s = sqrtf(tr + 1.0f);
		q[3] = s * 0.5f;
		s = 0.5f / s;
		q[0] = (m[1][2] - m[2][1]) * s;
		q[1] = (m[2][0] - m[0][2]) * s;
		q[2] = (m[0][1] - m[1][0]) * s;
	} else {
		i = 0;
		if (m[1][1] > m[0][0]) {
			i = 1;
		}
		if (m[2][2] > m[i][i]) {
			i = 2;
		}
		j = nxt.v[i];
		k = nxt.v[j];
		s = sqrtf((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
		qt[i] = s * 0.5f;
		s = 0.5f / s;
		qt[j] = (MATRIX_AT(m, i, j) + MATRIX_AT(m, j, i)) * s;
		qt[k] = (MATRIX_AT(m, i, k) + MATRIX_AT(m, k, i)) * s;
		q[0] = qt[0];
		q[1] = qt[1];
		q[2] = qt[2];
		q[3] = (MATRIX_AT(m, j, k) - MATRIX_AT(m, k, j)) * s;
	}
}

/**
 * Converts a rotation matrix to a quaternion by choosing the largest diagonal term. Newer form of
 * matrixToQuaternion.
 *
 * @param q Receives the quaternion.
 * @param m Rotation matrix.
 */
void matrixToQuaternionNew(float *q, float m[4][4])
{
	float pad[4];
	MatrixNxt nxt;
	float qt[4] __attribute__((aligned(16)));
	float tr, s;
	int i, j, k;

	nxt = *(const MatrixNxt *)matrix_rodata_pad;
	__asm__ __volatile__(".set push\n.set arch=r5900\nlqc2 $vf1,0(%1)\nsqc2 $vf1,0(%0)\n.set pop\n" : : "r"(qt), "r"(q) : "memory");
	tr = m[0][0] + m[1][1] + m[2][2];
	if (tr > 0.0f) {
		s = sqrtf(tr + 1.0f);
		qt[3] = s * 0.5f;
		s = 0.5f / s;
		qt[0] = (m[1][2] - m[2][1]) * s;
		qt[1] = (m[2][0] - m[0][2]) * s;
		qt[2] = (m[0][1] - m[1][0]) * s;
	} else {
		i = 0;
		if (m[1][1] > m[0][0]) {
			i = 1;
		}
		if (m[2][2] > m[i][i]) {
			i = 2;
		}
		j = nxt.v[i];
		k = nxt.v[j];
		s = sqrtf((m[i][i] - (m[j][j] + m[k][k])) + 1.0f);
		qt[i] = s * 0.5f;
		s = 0.5f / s;
		qt[3] = (MATRIX_AT(m, j, k) - MATRIX_AT(m, k, j)) * s;
		qt[j] = (MATRIX_AT(m, i, j) + MATRIX_AT(m, j, i)) * s;
		qt[k] = (MATRIX_AT(m, i, k) + MATRIX_AT(m, k, i)) * s;
	}
	__asm__ __volatile__(".set push\n.set arch=r5900\nlqc2 $vf1,0(%1)\nsqc2 $vf1,0(%0)\n.set pop\n" : : "r"(q), "r"(qt) : "memory");
}

/**
 * Blends two matrices by weight t into a new matrix.
 *
 * @param m1 Matrix at t of 0.
 * @param m2 Matrix at t of 1.
 * @param out Receives the blended matrix.
 * @param t Blend weight.
 */
void calInbetweenMatrix(float m1[4][4], float m2[4][4], float out[4][4], float t)
{
	float tmp[16];
	sceVu0CopyMatrix(out, m2);
}

/**
 * Rotates a matrix about an axis by an angle given in degrees.
 *
 * @param m Matrix to change.
 * @param axis Axis of the rotation.
 * @param angle Angle in degrees.
 */
void matrixroll(float m[4][4], float *axis, float angle)
{
	float a = angle * 3.14159265f / 180.0f;
	float s = sinf(a);
	float c = cosf(a);
	float t = 1.0f - c;
	float x = axis[0];
	float y = axis[1];
	float z = axis[2];
	sceVu0UnitMatrix(m);
	m[3][3] = 1.0f;
	m[0][0] = t * (x * x) + c;
	m[0][1] = t * x * y - s * z;
	m[0][2] = t * x * z + s * y;
	m[1][0] = t * x * y + s * z;
	m[1][1] = t * (y * y) + c;
	m[1][2] = t * y * z - s * x;
	m[3][0] = m[3][1] = m[3][2] = m[0][3] = m[1][3] = m[2][3] = 0.0f;
	m[2][0] = t * x * z - s * y;
	m[2][1] = t * y * z + s * x;
	m[2][2] = t * (z * z) + c;
}
/**
 * Interpolates two matrices element by element.
 *
 * @param m1 Matrix at t of 0.
 * @param m2 Matrix at t of 1.
 * @param out Receives the result.
 * @param t Blend weight.
 */
void matrixLerp(float m1[4][4], float m2[4][4], float out[4][4], float t)
{
	float s = 1.0f - t;
	out[0][0] = s * m1[0][0] + t * m2[0][0];
	out[1][0] = s * m1[1][0] + t * m2[1][0];
	out[2][0] = s * m1[2][0] + t * m2[2][0];
	out[3][0] = s * m1[3][0] + t * m2[3][0];
	out[0][1] = s * m1[0][1] + t * m2[0][1];
	out[1][1] = s * m1[1][1] + t * m2[1][1];
	out[2][1] = s * m1[2][1] + t * m2[2][1];
	out[3][1] = s * m1[3][1] + t * m2[3][1];
	out[0][2] = s * m1[0][2] + t * m2[0][2];
	out[1][2] = s * m1[1][2] + t * m2[1][2];
	out[2][2] = s * m1[2][2] + t * m2[2][2];
	out[3][2] = s * m1[3][2] + t * m2[3][2];
	out[0][3] = s * m1[0][3] + t * m2[0][3];
	out[1][3] = s * m1[1][3] + t * m2[1][3];
	out[2][3] = s * m1[2][3] + t * m2[2][3];
	out[3][3] = s * m1[3][3] + t * m2[3][3];
}
extern float asinf(float x);
extern double sqrt(double x);

/**
 * Extracts the Euler angles of a rotation matrix.
 *
 * @param m Rotation matrix.
 * @param euler Receives the three angles in radians.
 */
void matrix2Euler(float m[4][4], float euler[3])
{
	float s = -m[1][3];
	euler[0] = asinf(s);
	if (s == 1.0f) {
		float c;
		float inv;
		s *= s;
		c = 1.0f - s;
		inv = 1.0 / sqrt((double)c);
		euler[1] = asinf(m[2][3] * inv);
		euler[2] = asinf(m[1][2] * inv);
	} else {
		euler[1] = asinf(-m[3][2]);
		euler[2] = 0.0f;
	}
}

#ifndef VERSION_US_2_0
static const int matrix_rodata_pad[4] __attribute__((section(".rodata"))) = { 1, 2, 0, 0 };
#endif
