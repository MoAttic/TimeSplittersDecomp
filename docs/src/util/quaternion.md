<!-- cakeunbake:generated, do not edit by hand -->

[Prev](profile.md) | [Up](../../Home.md) | [Next](rnd.md)

# quaternion

Source: `src/util/quaternion.c`

## Data

None.

## Functions

### rotx2fquat

```c
void rotx2fquat(float *q, float ang);
```

Pointer hazard: quaternionToMatrix and quaternionMul read x, y, z, w order, so this result MUST be reordered before use with them.

Builds a quaternion for a rotation about the x axis.

Behavior:

- Writes w, x, y, z order, with w in q[0].

Parameters:

- `q`: Receives the quaternion.
- `ang`: Angle in radians.

### roty2fquat

```c
void roty2fquat(float *q, float ang);
```

Pointer hazard: quaternionToMatrix and quaternionMul read x, y, z, w order, so this result MUST be reordered before use with them.

Builds a quaternion for a rotation about the y axis.

Behavior:

- Writes w, x, y, z order, with w in q[0].

Parameters:

- `q`: Receives the quaternion.
- `ang`: Angle in radians.

### rotz2fquat

```c
void rotz2fquat(float *q, float ang);
```

Pointer hazard: quaternionToMatrix and quaternionMul read x, y, z, w order, so this result MUST be reordered before use with them.

Builds a quaternion for a rotation about the z axis.

Behavior:

- Writes w, x, y, z order, with w in q[0].

Parameters:

- `q`: Receives the quaternion.
- `ang`: Angle in radians.

### rot2fquat

```c
void rot2fquat(float *rot, float *q);
```

Pointer hazard: quaternionToMatrix and quaternionMul read x, y, z, w order, so this result MUST be reordered before use with them.

Builds a quaternion from three Euler angles.

Behavior:

- Composes the half angle terms and writes w, x, y, z order, with w in q[0].

Parameters:

- `rot`: Angles about x, y and z in radians.
- `q`: Receives the quaternion.

### quaternionToMatrix

```c
void quaternionToMatrix(float m[4][4], float *q);
```

Converts a quaternion to a rotation matrix.

Behavior:

- Overwrites all of m, dividing by the squared length so q need not be normalized.

Parameters:

- `m`: Receives the matrix.
- `q`: Quaternion as x, y, z, w. It MUST NOT be all zero.

### vuCopy

```c
static __inline__ void vuCopy(float *out, float *in);
```

Copies a quaternion on VU0.

Parameters:

- `out`: Receives the result. It MUST be 16 byte aligned.
- `in`: Quaternion to copy. It MUST be 16 byte aligned.

### vuSquareDifference

```c
static __inline__ void vuSquareDifference(float *out, float *a, float *b);
```

Squares the difference of each component of two quaternions on VU0.

Parameters:

- `out`: Receives the result. It MUST be 16 byte aligned.
- `a`: First quaternion. It MUST be 16 byte aligned.
- `b`: Second quaternion. It MUST be 16 byte aligned.

### vuSquareSum

```c
static __inline__ void vuSquareSum(float *out, float *a, float *b);
```

Squares the sum of each component of two quaternions on VU0.

Parameters:

- `out`: Receives the result. It MUST be 16 byte aligned.
- `a`: First quaternion. It MUST be 16 byte aligned.
- `b`: Second quaternion. It MUST be 16 byte aligned.

### quaternionSlerp

```c
void quaternionSlerp(float *q1, float *q2, float *out, float t);
```

Original bug: The weight of q1 divides by the sine inside sinf rather than dividing the result of sinf.

Interpolates two quaternions along the shorter arc.

Behavior:

- Negates a copy of q2 when that brings it closer to q1, then blends by spherical weights, or linearly when the two are nearly equal. A t of exactly 0 or 1 copies q1 or q2.

Parameters:

- `q1`: Quaternion at t of 0. It MUST be 16 byte aligned.
- `q2`: Quaternion at t of 1. It MUST be 16 byte aligned.
- `out`: Receives the result. It MUST be 16 byte aligned.
- `t`: Blend weight, 0 through 1.

### quaternionSlerp2

```c
void quaternionSlerp2(float *q1, float *q2, float *out, float t);
```

Original bug: A t of exactly 1 copies an uninitialized local to out instead of q2.
Original bug: The weight of q1 divides by the sine inside sinf rather than dividing the result of sinf.

Interpolates two quaternions along the shorter arc, with scalar distance tests.

Behavior:

- Negates a copy of q2 when that brings it closer to q1, then blends by spherical weights, or linearly when the two are nearly equal. A t of exactly 0 copies q1.

Parameters:

- `q1`: Quaternion at t of 0. It MUST be 16 byte aligned.
- `q2`: Quaternion at t of 1. It MUST be 16 byte aligned.
- `out`: Receives the result. It MUST be 16 byte aligned.
- `t`: Blend weight, 0 through 1.

### quaternionLerp

```c
void quaternionLerp(float *q1, float *q2, float *out, float t);
```

Blends two quaternions linearly.

Behavior:

- Writes (1 - t) * q1 + t * q2 without normalizing or choosing the shorter arc.

Parameters:

- `q1`: Quaternion at t of 0.
- `q2`: Quaternion at t of 1.
- `out`: Receives the result.
- `t`: Blend weight, 0 through 1.

### quaternionMul

```c
void quaternionMul(float *out, float *q1, float *q2);
```

Multiplies two quaternions.

Behavior:

- Writes the Hamilton product q1 times q2 in x, y, z, w order.

Parameters:

- `out`: Receives the product. It MUST NOT be q1 or q2.
- `q1`: Left quaternion.
- `q2`: Right quaternion.

### quaternionInvert

```c
void quaternionInvert(float *out, float *in);
```

Gets the conjugate of a quaternion, which is the inverse of a unit one.

Behavior:

- Negates x, y and z and copies w.

Parameters:

- `out`: Receives the conjugate.
- `in`: Quaternion as x, y, z, w.

### quaternionNormalise

```c
void quaternionNormalise(float *q);
```

Scales a quaternion to unit length.

Behavior:

- Divides all four components by the length, in place.

Parameters:

- `q`: Quaternion to change. It MUST NOT be all zero.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
