<!-- cakeunbake:generated, do not edit by hand -->

[Prev](crc.md) | [Up](../../Home.md) | [Next](misc.md)

# matrix

Source: `src/util/matrix.c`

## Data

### struct MatrixNxt

```c
struct MatrixNxt
```

No docblock yet.

## Functions

### matrixRotX

```c
void matrixRotX(float m[4][4], float ang);
```

Builds a rotation matrix about the x axis.

Parameters:

- `m`: Receives the matrix.
- `ang`: Angle in radians.

### matrixRotY

```c
void matrixRotY(float m[4][4], float ang);
```

Builds a rotation matrix about the y axis.

Parameters:

- `m`: Receives the matrix.
- `ang`: Angle in radians.

### matrixRotZ

```c
void matrixRotZ(float m[4][4], float ang);
```

Builds a rotation matrix about the z axis.

Parameters:

- `m`: Receives the matrix.
- `ang`: Angle in radians.

### matrixRotZXY

```c
void matrixRotZXY(float m[4][4], float rx, float ry, float rz);
```

Builds a rotation matrix from three angles, applied in z, x, y order.

Parameters:

- `m`: Receives the matrix.
- `rx`: Angle about x in radians.
- `ry`: Angle about y in radians.
- `rz`: Angle about z in radians.

### matrixTransRotY

```c
void matrixTransRotY(float m[4][4], float tx, float ty, float tz, float ry);
```

Builds a matrix that rotates about y and then moves by a translation.

Parameters:

- `m`: Receives the matrix.
- `tx`: Translation x.
- `ty`: Translation y.
- `tz`: Translation z.
- `ry`: Angle about y in radians.

### matrixTransRotZXY

```c
void matrixTransRotZXY(float m[4][4], float tx, float ty, float tz, float rx, float ry, float rz);
```

Builds a matrix that rotates in z, x, y order and then moves by a translation.

Parameters:

- `m`: Receives the matrix.
- `tx`: Translation x.
- `ty`: Translation y.
- `tz`: Translation z.
- `rx`: Angle about x in radians.
- `ry`: Angle about y in radians.
- `rz`: Angle about z in radians.

### matrixTrans

```c
void matrixTrans(float m[4][4], float x, float y, float z);
```

Builds a pure translation matrix.

Parameters:

- `m`: Receives the matrix.
- `x`: Translation x.
- `y`: Translation y.
- `z`: Translation z.

### matrixSetTrans

```c
void matrixSetTrans(float m[4][4], float x, float y, float z);
```

Overwrites the translation row of a matrix and leaves the rest alone.

Parameters:

- `m`: Matrix to change.
- `x`: Translation x.
- `y`: Translation y.
- `z`: Translation z.

### matrixScale

```c
void matrixScale(float m[4][4], float s);
```

Builds a uniform scale matrix.

Parameters:

- `m`: Receives the matrix.
- `s`: Scale factor.

### matrixDoScaleX

```c
void matrixDoScaleX(float m[4][4], float s);
```

Scales the x column of a matrix in place.

Parameters:

- `m`: Matrix to change.
- `s`: Scale factor.

### matrixScaleSet

```c
void matrixScaleSet(float m[4][4], float sx, float sy, float sz);
```

Builds a scale matrix with one factor per axis.

Parameters:

- `m`: Receives the matrix.
- `sx`: Scale x.
- `sy`: Scale y.
- `sz`: Scale z.

### matrixLook

```c
void matrixLook(float m[4][4], float px, float py, float pz, float dx, float dy, float dz, float ux, float uy, float uz);
```

Builds a view matrix from a position, a look direction and an up vector. The direction is normalised inside.

Parameters:

- `m`: Receives the matrix.
- `px`: Eye x.
- `py`: Eye y.
- `pz`: Eye z.
- `dx`: Direction x.
- `dy`: Direction y.
- `dz`: Direction z.
- `ux`: Up x.
- `uy`: Up y.
- `uz`: Up z.

### matrixLookAt

```c
void matrixLookAt(float m[4][4], float eye[3], float target[3], float up[3]);
```

Builds a view matrix that looks from an eye point to a target.

Parameters:

- `m`: Receives the matrix.
- `eye`: Eye position.
- `target`: Point looked at.
- `up`: Up vector.

### matrixPerspective

```c
void matrixPerspective(float m[4][4], float aspect, float fovy, float near, float far);
```

Builds a perspective projection matrix.

Parameters:

- `m`: Receives the matrix.
- `aspect`: Width over height.
- `fovy`: Vertical field of view in radians.
- `near`: Near plane distance.
- `far`: Far plane distance.

### matrixOrtho

```c
void matrixOrtho(float m[4][4], float l, float b, float r, float t, float n, float f);
```

Builds an orthographic projection matrix.

Parameters:

- `m`: Receives the matrix.
- `l`: Left plane.
- `b`: Bottom plane.
- `r`: Right plane.
- `t`: Top plane.
- `n`: Near plane.
- `f`: Far plane.

### matrixVecMul

```c
void matrixVecMul(float m[4][4], float v[3]);
```

Transforms a point by a matrix in place, translation included.

Parameters:

- `m`: Transform.
- `v`: Point to change.

### matrixVecMulAligned

```c
void matrixVecMulAligned(float m[4][4], float v[4]);
```

Transforms a 16 byte aligned point by a matrix in place using VU0 code. The fourth component is kept for the multiply.

Parameters:

- `m`: Transform.
- `v`: Aligned point to change.

### matrixVec3Mul4

```c
void matrixVec3Mul4(float m[4][4], float v[3], float out[4]);
```

Transforms a point by a matrix into a four component result.

Parameters:

- `m`: Transform.
- `v`: Point to transform.
- `out`: Receives the four components.

### matrixVec3Mul4Aligned

```c
void matrixVec3Mul4Aligned(float m[4][4], float v[4], float out[4]);
```

Transforms an aligned point by a matrix into a four component result using VU0 code.

Parameters:

- `m`: Transform.
- `v`: Aligned point to transform.
- `out`: Receives the four components.

### matrixVecRot

```c
void matrixVecRot(float m[4][4], float v[3]);
```

Rotates a vector by a matrix in place and ignores the translation.

Parameters:

- `m`: Transform.
- `v`: Vector to change.

### matrixVecRotAligned

```c
void matrixVecRotAligned(float m[4][4], float v[4]);
```

Rotates an aligned vector by a matrix in place using VU0 code and ignores the translation.

Parameters:

- `m`: Transform.
- `v`: Aligned vector to change.

### matrixVecTrans

```c
void matrixVecTrans(float m[4][4], float v[3]);
```

Adds the translation row of a matrix to a point in place.

Parameters:

- `m`: Matrix holding the translation.
- `v`: Point to change.

### matrixPrintf

```c
void matrixPrintf(float m[4][4]);
```

Prints the 16 values of a matrix.

Parameters:

- `m`: Matrix to print.

### matrixToQuaternion

```c
void matrixToQuaternion(float *q, float m[4][4]);
```

Converts a rotation matrix to a quaternion.

Parameters:

- `q`: Receives the quaternion.
- `m`: Rotation matrix.

### matrixToQuaternionNew

```c
void matrixToQuaternionNew(float *q, float m[4][4]);
```

Converts a rotation matrix to a quaternion by choosing the largest diagonal term. Newer form of matrixToQuaternion.

Parameters:

- `q`: Receives the quaternion.
- `m`: Rotation matrix.

### calInbetweenMatrix

```c
void calInbetweenMatrix(float m1[4][4], float m2[4][4], float out[4][4], float t);
```

Blends two matrices by weight t into a new matrix.

Parameters:

- `m1`: Matrix at t of 0.
- `m2`: Matrix at t of 1.
- `out`: Receives the blended matrix.
- `t`: Blend weight.

### matrixroll

```c
void matrixroll(float m[4][4], float *axis, float angle);
```

Rotates a matrix about an axis by an angle given in degrees.

Parameters:

- `m`: Matrix to change.
- `axis`: Axis of the rotation.
- `angle`: Angle in degrees.

### matrixLerp

```c
void matrixLerp(float m1[4][4], float m2[4][4], float out[4][4], float t);
```

Interpolates two matrices element by element.

Parameters:

- `m1`: Matrix at t of 0.
- `m2`: Matrix at t of 1.
- `out`: Receives the result.
- `t`: Blend weight.

### matrix2Euler

```c
void matrix2Euler(float m[4][4], float euler[3]);
```

Extracts the Euler angles of a rotation matrix.

Parameters:

- `m`: Rotation matrix.
- `euler`: Receives the three angles in radians.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
