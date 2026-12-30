<!-- cakeunbake:generated, do not edit by hand -->

[Prev](crc.md) | [Up](../../Home.md) | [Next](misc.md)

# matrix

Source: `src/util/matrix.c`

## Data

### struct MatrixNxt

```c
struct MatrixNxt
```

The table of the next axis, used to convert a rotation matrix to a quaternion.

Behavior:

- matrixToQuaternion and matrixToQuaternionNew copy it from matrix_rodata_pad, then take j as the axis after the largest diagonal term i and k as the axis after j.

Invariants:

- `v` is indexed by an axis 0 through 2 and gives the following axis. The values MUST be 1, 2 and 0.

## Functions

### matrixRotX

```c
void matrixRotX(float m[4][4], float ang);
```

Builds a rotation matrix about the x axis.

Behavior:

- Overwrites all of m with the rotation in row vector form.

Parameters:

- `m`: Receives the matrix.
- `ang`: Angle in radians.

### matrixRotY

```c
void matrixRotY(float m[4][4], float ang);
```

Builds a rotation matrix about the y axis.

Behavior:

- Overwrites all of m with the rotation in row vector form.

Parameters:

- `m`: Receives the matrix.
- `ang`: Angle in radians.

### matrixRotZ

```c
void matrixRotZ(float m[4][4], float ang);
```

Builds a rotation matrix about the z axis.

Behavior:

- Overwrites all of m with the rotation in row vector form.

Parameters:

- `m`: Receives the matrix.
- `ang`: Angle in radians.

### matrixRotZXY

```c
void matrixRotZXY(float m[4][4], float rx, float ry, float rz);
```

Builds one rotation matrix from three angles applied in z, x, y order.

Behavior:

- Overwrites all of m, with no translation.

Parameters:

- `m`: Receives the matrix.
- `rx`: Angle about x in radians.
- `ry`: Angle about y in radians.
- `rz`: Angle about z in radians.

### matrixTransRotY

```c
void matrixTransRotY(float m[4][4], float tx, float ty, float tz, float ry);
```

Builds a matrix that rotates about y and then translates.

Behavior:

- Overwrites all of m.

Parameters:

- `m`: Receives the matrix.
- `tx`: Translation along x.
- `ty`: Translation along y.
- `tz`: Translation along z.
- `ry`: Angle about y in radians.

### matrixTransRotZXY

```c
void matrixTransRotZXY(float m[4][4], float tx, float ty, float tz, float rx, float ry, float rz);
```

Builds a matrix that rotates in z, x, y order and then translates.

Behavior:

- Overwrites all of m.

Parameters:

- `m`: Receives the matrix.
- `tx`: Translation along x.
- `ty`: Translation along y.
- `tz`: Translation along z.
- `rx`: Angle about x in radians.
- `ry`: Angle about y in radians.
- `rz`: Angle about z in radians.

### matrixTrans

```c
void matrixTrans(float m[4][4], float x, float y, float z);
```

Builds a pure translation matrix.

Behavior:

- Sets m to identity with the translation in row 3.

Parameters:

- `m`: Receives the matrix.
- `x`: Translation along x.
- `y`: Translation along y.
- `z`: Translation along z.

### matrixSetTrans

```c
void matrixSetTrans(float m[4][4], float x, float y, float z);
```

Replaces the translation of a matrix.

Behavior:

- Writes the first three values of row 3 and leaves the rest of m.

Parameters:

- `m`: Matrix to change.
- `x`: Translation along x.
- `y`: Translation along y.
- `z`: Translation along z.

### matrixScale

```c
void matrixScale(float m[4][4], float s);
```

Builds a uniform scale matrix.

Behavior:

- Overwrites all of m.

Parameters:

- `m`: Receives the matrix.
- `s`: Scale factor on all three axes.

### matrixDoScaleX

```c
void matrixDoScaleX(float m[4][4], float s);
```

Scales the x output of a matrix.

Behavior:

- Multiplies column 0 of all four rows, the translation included, in place.

Parameters:

- `m`: Matrix to change.
- `s`: Scale factor.

### matrixScaleSet

```c
void matrixScaleSet(float m[4][4], float sx, float sy, float sz);
```

Builds a scale matrix with a factor for each axis.

Behavior:

- Overwrites all of m.

Parameters:

- `m`: Receives the matrix.
- `sx`: Scale along x.
- `sy`: Scale along y.
- `sz`: Scale along z.

### matrixLook

```c
void matrixLook(float m[4][4], float px, float py, float pz, float dx, float dy, float dz, float ux, float uy, float uz);
```

Pointer hazard: The direction MUST NOT be zero or parallel to the up hint, since either divides by zero.

Builds a view matrix from an eye position, a look direction and an up hint.

Behavior:

- Normalizes the reversed direction, derives the right and true up axes, and writes the whole of m with the eye moved to the origin.

Parameters:

- `m`: Receives the view matrix.
- `px`: Eye position x.
- `py`: Eye position y.
- `pz`: Eye position z.
- `dx`: Look direction x.
- `dy`: Look direction y.
- `dz`: Look direction z.
- `ux`: Up hint x.
- `uy`: Up hint y.
- `uz`: Up hint z.

### matrixLookAt

```c
void matrixLookAt(float m[4][4], float eye[3], float target[3], float up[3]);
```

Builds a view matrix that looks from an eye point at a target point.

Behavior:

- Calls matrixLook with target - eye as the direction.

Parameters:

- `m`: Receives the view matrix.
- `eye`: Eye position.
- `target`: Point looked at. It MUST differ from eye.
- `up`: Up hint, not parallel to the view direction.

### matrixPerspective

```c
void matrixPerspective(float m[4][4], float aspect, float fovy, float near, float far);
```

Builds a perspective projection matrix.

Behavior:

- Overwrites all of m, mapping view space along negative z.

Parameters:

- `m`: Receives the matrix.
- `aspect`: Width divided by height.
- `fovy`: Vertical field of view in radians.
- `near`: Near plane distance.
- `far`: Far plane distance. It MUST differ from near.

### matrixOrtho

```c
void matrixOrtho(float m[4][4], float l, float b, float r, float t, float n, float f);
```

Builds an orthographic projection matrix.

Behavior:

- Overwrites all of m, mapping the box onto -1 to 1 on each axis.

Parameters:

- `m`: Receives the matrix.
- `l`: Left plane.
- `b`: Bottom plane.
- `r`: Right plane. It MUST differ from l.
- `t`: Top plane. It MUST differ from b.
- `n`: Near plane.
- `f`: Far plane. It MUST differ from n.

### matrixVecMul

```c
void matrixVecMul(float m[4][4], float v[3]);
```

Transforms a point by a matrix in place.

Behavior:

- Applies rotation, scale and translation to the three components of v.

Parameters:

- `m`: Transform, row vector form.
- `v`: Point to transform.

### matrixVecMulAligned

```c
void matrixVecMulAligned(float m[4][4], float v[4]);
```

Transforms a point by a matrix in place on VU0.

Behavior:

- Writes x, y and z with the translation applied and leaves w as it was.

Parameters:

- `m`: Transform. It MUST be 16 byte aligned.
- `v`: Point to transform. It MUST be 16 byte aligned.

### matrixVec3Mul4

```c
void matrixVec3Mul4(float m[4][4], float v[3], float out[4]);
```

Transforms a point into a homogeneous four component result.

Behavior:

- Multiplies v, with an implied w of 1, by all four columns of m.

Parameters:

- `m`: Transform, row vector form.
- `v`: Point to transform.
- `out`: Receives x, y, z and w.

### matrixVec3Mul4Aligned

```c
void matrixVec3Mul4Aligned(float m[4][4], float v[4], float out[4]);
```

Transforms a point into a homogeneous four component result on VU0.

Behavior:

- Multiplies v, with an implied w of 1, by all four columns of m.

Parameters:

- `m`: Transform. It MUST be 16 byte aligned.
- `v`: Point to transform. It MUST be 16 byte aligned.
- `out`: Receives x, y, z and w. It MUST be 16 byte aligned.

### matrixVecRot

```c
void matrixVecRot(float m[4][4], float v[3]);
```

Rotates a vector by a matrix in place, ignoring translation.

Behavior:

- Applies the upper 3x3 of m to v.

Parameters:

- `m`: Transform, row vector form.
- `v`: Vector to change.

### matrixVecRotAligned

```c
void matrixVecRotAligned(float m[4][4], float v[4]);
```

Rotates a vector by a matrix in place on VU0, ignoring translation.

Behavior:

- Applies the upper 3x3 of m to x, y and z and leaves w as it was.

Parameters:

- `m`: Transform. It MUST be 16 byte aligned.
- `v`: Vector to change. It MUST be 16 byte aligned.

### matrixVecTrans

```c
void matrixVecTrans(float m[4][4], float v[3]);
```

Offsets a point by the translation of a matrix.

Behavior:

- Adds row 3 of m to v in place.

Parameters:

- `m`: Matrix holding the translation.
- `v`: Point to change.

### matrixPrintf

```c
void matrixPrintf(float m[4][4]);
```

Holds the place of a matrix debug print.

Behavior:

- Loops over the 16 elements and prints nothing.

Parameters:

- `m`: Matrix that would be printed.

### matrixToQuaternion

```c
void matrixToQuaternion(float *q, float m[4][4]);
```

Converts a rotation matrix to a quaternion.

Behavior:

- Uses the trace when it is positive, and else builds from the largest diagonal term.

Parameters:

- `q`: Receives the quaternion as x, y, z, w.
- `m`: Rotation matrix.

### vuCopyVector

```c
static __inline__ void vuCopyVector(float *out, float *in);
```

Copies four floats through VU0.

Parameters:

- `out`: Receives the copy. It MUST be 16 byte aligned.
- `in`: Floats to copy. They MUST be 16 byte aligned.

### matrixToQuaternionNew

```c
void matrixToQuaternionNew(float *q, float m[4][4]);
```

Converts a rotation matrix to a quaternion through aligned VU0 copies.

Behavior:

- Computes the same result as matrixToQuaternion in a local buffer and copies it to q with VU0.

Parameters:

- `q`: Receives the quaternion as x, y, z, w. It MUST be 16 byte aligned.
- `m`: Rotation matrix.

### calInbetweenMatrix

```c
void calInbetweenMatrix(float m1[4][4], float m2[4][4], float out[4][4], float t);
```

Stands in for a matrix blend and returns the second matrix.

Behavior:

- Copies m2 to out and ignores m1 and t.

Parameters:

- `m1`: Start matrix, unused.
- `m2`: End matrix.
- `out`: Receives a copy of m2.
- `t`: Blend weight, unused.

### matrixroll

```c
void matrixroll(float m[4][4], float *axis, float angle);
```

Builds a rotation of a given angle about an axis.

Behavior:

- Overwrites all of m with the axis angle rotation. The old contents are discarded.

Parameters:

- `m`: Receives the matrix.
- `axis`: Three component axis. It MUST be unit length for a pure rotation.
- `angle`: Angle in degrees.

### matrixLerp

```c
void matrixLerp(float m1[4][4], float m2[4][4], float out[4][4], float t);
```

Blends two matrices element by element.

Behavior:

- Writes (1 - t) * m1 + t * m2 to all 16 elements, without keeping the result orthonormal.

Parameters:

- `m1`: Matrix at t of 0.
- `m2`: Matrix at t of 1.
- `out`: Receives the blend.
- `t`: Blend weight, 0 through 1.

### matrix2Euler

```c
void matrix2Euler(float m[4][4], float euler[3]);
```

Original bug: The case that divides by the cosine of the first angle runs only when that cosine is 0, the gimbal lock case. All other inputs take euler[1] from -m[3][2] and leave euler[2] at 0.

Extracts three angles from a rotation matrix.

Behavior:

- Writes asin(-m[1][3]) to euler[0], then fills the other two from one of two cases.

Parameters:

- `m`: Rotation matrix.
- `euler`: Receives the three angles in radians.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
