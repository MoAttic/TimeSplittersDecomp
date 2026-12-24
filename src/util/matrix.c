#include "../../include/matrix.h" /* TimeSplitters (USA) v2.00, util/matrix.c. */
#include "../../include/libvu0.h"
#include "../../include/libm_math.h"



/**
 * Builds a rotation matrix about the x axis.
 *
 * @behavior Overwrites all of m with the rotation in row vector form.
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
 * @behavior Overwrites all of m with the rotation in row vector form.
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
 * @behavior Overwrites all of m with the rotation in row vector form.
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
 * Builds one rotation matrix from three angles applied in z, x, y order.
 *
 * @behavior Overwrites all of m, with no translation.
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
 * Builds a matrix that rotates about y and then translates.
 *
 * @behavior Overwrites all of m.
 * @param m Receives the matrix.
 * @param tx Translation along x.
 * @param ty Translation along y.
 * @param tz Translation along z.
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
 * Builds a matrix that rotates in z, x, y order and then translates.
 *
 * @behavior Overwrites all of m.
 * @param m Receives the matrix.
 * @param tx Translation along x.
 * @param ty Translation along y.
 * @param tz Translation along z.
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
 * @behavior Sets m to identity with the translation in row 3.
 * @param m Receives the matrix.
 * @param x Translation along x.
 * @param y Translation along y.
 * @param z Translation along z.
 */
void matrixTrans(float m[4][4], float x, float y, float z)
{
	sceVu0UnitMatrix(m);
	m[3][0] = x;
	m[3][1] = y;
	m[3][2] = z;
}

/**
 * Replaces the translation of a matrix.
 *
 * @behavior Writes the first three values of row 3 and leaves the rest of m.
 * @param m Matrix to change.
 * @param x Translation along x.
 * @param y Translation along y.
 * @param z Translation along z.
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
 * @behavior Overwrites all of m.
 * @param m Receives the matrix.
 * @param s Scale factor on all three axes.
 */
void matrixScale(float m[4][4], float s)
{
	sceVu0UnitMatrix(m);
	m[0][0] = s;
	m[1][1] = s;
	m[2][2] = s;
}

/**
 * Scales the x output of a matrix.
 *
 * @behavior Multiplies column 0 of all four rows, the translation included, in place.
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
 * Builds a scale matrix with a factor for each axis.
 *
 * @behavior Overwrites all of m.
 * @param m Receives the matrix.
 * @param sx Scale along x.
 * @param sy Scale along y.
 * @param sz Scale along z.
 */
void matrixScaleSet(float m[4][4], float sx, float sy, float sz)
{
	sceVu0UnitMatrix(m);
	m[0][0] = sx;
	m[1][1] = sy;
	m[2][2] = sz;
}



/**
 * Builds a view matrix from an eye position, a look direction and an up hint.
 *
 * @behavior Normalizes the reversed direction, derives the right and true up axes, and writes the
 *   whole of m with the eye moved to the origin.
 * @param m Receives the view matrix.
 * @param px Eye position x.
 * @param py Eye position y.
 * @param pz Eye position z.
 * @param dx Look direction x.
 * @param dy Look direction y.
 * @param dz Look direction z.
 * @param ux Up hint x.
 * @param uy Up hint y.
 * @param uz Up hint z.
 * @hazard The direction MUST NOT be zero or parallel to the up hint, since either divides by
 *   zero.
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
 * Builds a view matrix that looks from an eye point at a target point.
 *
 * @behavior Calls matrixLook with target - eye as the direction.
 * @param m Receives the view matrix.
 * @param eye Eye position.
 * @param target Point looked at. It MUST differ from eye.
 * @param up Up hint, not parallel to the view direction.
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
 * @behavior Overwrites all of m, mapping view space along negative z.
 * @param m Receives the matrix.
 * @param aspect Width divided by height.
 * @param fovy Vertical field of view in radians.
 * @param near Near plane distance.
 * @param far Far plane distance. It MUST differ from near.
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
 * @behavior Overwrites all of m, mapping the box onto -1 to 1 on each axis.
 * @param m Receives the matrix.
 * @param l Left plane.
 * @param b Bottom plane.
 * @param r Right plane. It MUST differ from l.
 * @param t Top plane. It MUST differ from b.
 * @param n Near plane.
 * @param f Far plane. It MUST differ from n.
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
 * Transforms a point by a matrix in place.
 *
 * @behavior Applies rotation, scale and translation to the three components of v.
 * @param m Transform, row vector form.
 * @param v Point to transform.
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
 * Transforms a point by a matrix in place on VU0.
 *
 * @behavior Writes x, y and z with the translation applied and leaves w as it was.
 * @param m Transform. It MUST be 16 byte aligned.
 * @param v Point to transform. It MUST be 16 byte aligned.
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
 * Transforms a point into a homogeneous four component result.
 *
 * @behavior Multiplies v, with an implied w of 1, by all four columns of m.
 * @param m Transform, row vector form.
 * @param v Point to transform.
 * @param out Receives x, y, z and w.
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
 * Transforms a point into a homogeneous four component result on VU0.
 *
 * @behavior Multiplies v, with an implied w of 1, by all four columns of m.
 * @param m Transform. It MUST be 16 byte aligned.
 * @param v Point to transform. It MUST be 16 byte aligned.
 * @param out Receives x, y, z and w. It MUST be 16 byte aligned.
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
 * Rotates a vector by a matrix in place, ignoring translation.
 *
 * @behavior Applies the upper 3x3 of m to v.
 * @param m Transform, row vector form.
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
 * Rotates a vector by a matrix in place on VU0, ignoring translation.
 *
 * @behavior Applies the upper 3x3 of m to x, y and z and leaves w as it was.
 * @param m Transform. It MUST be 16 byte aligned.
 * @param v Vector to change. It MUST be 16 byte aligned.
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
 * Offsets a point by the translation of a matrix.
 *
 * @behavior Adds row 3 of m to v in place.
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
 * Holds the place of a matrix debug print.
 *
 * @behavior Loops over the 16 elements and prints nothing.
 * @param m Matrix that would be printed.
 */
void matrixPrintf(float m[4][4])
{
	int i, j;
	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++) {
		}
	}
}

/**
 * The table of the next axis, used to convert a rotation matrix to a quaternion.
 * @behavior matrixToQuaternion and matrixToQuaternionNew copy it from matrix_rodata_pad, then take
 *   j as the axis after the largest diagonal term i and k as the axis after j.
 * @invariant `v` is indexed by an axis 0 through 2 and gives the following axis. The values MUST be
 *   1, 2 and 0.
 */
typedef struct {
	/** The axis that follows each axis. */
	int v[3];
} MatrixNxt;
#ifdef VERSION_US_2_0
/* Here the next-axis table sits in the util/rtc.c read only range. */
#else
static const int matrix_rodata_pad[4];
#endif

#define MATRIX_AT(m, r, c) (*(float *)((char *)(m) + ((r) * 16 + (c) * 4)))

/**
 * Converts a rotation matrix to a quaternion.
 *
 * @behavior Uses the trace when it is positive, and else builds from the largest diagonal term.
 * @param q Receives the quaternion as x, y, z, w.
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
 * Converts a rotation matrix to a quaternion through aligned VU0 copies.
 *
 * @behavior Computes the same result as matrixToQuaternion in a local buffer and copies it to q
 *   with VU0.
 * @param q Receives the quaternion as x, y, z, w. It MUST be 16 byte aligned.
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
 * Stands in for a matrix blend and returns the second matrix.
 *
 * @behavior Copies m2 to out and ignores m1 and t.
 * @param m1 Start matrix, unused.
 * @param m2 End matrix.
 * @param out Receives a copy of m2.
 * @param t Blend weight, unused.
 */
void calInbetweenMatrix(float m1[4][4], float m2[4][4], float out[4][4], float t)
{
	float tmp[16];
	sceVu0CopyMatrix(out, m2);
}

/**
 * Builds a rotation of a given angle about an axis.
 *
 * @behavior Overwrites all of m with the axis angle rotation. The old contents are discarded.
 * @param m Receives the matrix.
 * @param axis Three component axis. It MUST be unit length for a pure rotation.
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
 * Blends two matrices element by element.
 *
 * @behavior Writes (1 - t) * m1 + t * m2 to all 16 elements, without keeping the result
 *   orthonormal.
 * @param m1 Matrix at t of 0.
 * @param m2 Matrix at t of 1.
 * @param out Receives the blend.
 * @param t Blend weight, 0 through 1.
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



/**
 * Extracts three angles from a rotation matrix.
 *
 * @behavior Writes asin(-m[1][3]) to euler[0], then fills the other two from one of two cases.
 * @param m Rotation matrix.
 * @param euler Receives the three angles in radians.
 * @bug The case that divides by the cosine of the first angle runs only when that cosine is 0,
 *   the gimbal lock case. All other inputs take euler[1] from -m[3][2] and leave euler[2] at 0.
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
