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

Builds a quaternion for a rotation about x.

Parameters:

- `q`: Receives the quaternion.
- `ang`: Angle in radians.

### roty2fquat

```c
void roty2fquat(float *q, float ang);
```

Builds a quaternion for a rotation about y.

Parameters:

- `q`: Receives the quaternion.
- `ang`: Angle in radians.

### rotz2fquat

```c
void rotz2fquat(float *q, float ang);
```

Builds a quaternion for a rotation about z.

Parameters:

- `q`: Receives the quaternion.
- `ang`: Angle in radians.

### rot2fquat

```c
void rot2fquat(float *rot, float *q);
```

Builds a quaternion from three Euler angles.

Parameters:

- `rot`: The three angles in radians.
- `q`: Receives the quaternion.

### quaternionToMatrix

```c
void quaternionToMatrix(float m[4][4], float *q);
```

Converts a quaternion to a rotation matrix. The quaternion is scaled by its own length so it need not be normalised.

Parameters:

- `m`: Receives the matrix.
- `q`: Quaternion to convert.

### quaternionSlerp

```c
void quaternionSlerp(float *q1, float *q2, float *out, float t);
```

Interpolates two quaternions along the shorter arc.

Parameters:

- `q1`: Quaternion at t of 0.
- `q2`: Quaternion at t of 1.
- `out`: Receives the result.
- `t`: Blend weight.

### quaternionSlerp2

```c
void quaternionSlerp2(float *q1, float *q2, float *out, float t);
```

Interpolates two quaternions. Variant of quaternionSlerp that compiles to a different instruction order.

Parameters:

- `q1`: Quaternion at t of 0.
- `q2`: Quaternion at t of 1.
- `out`: Receives the result.
- `t`: Blend weight.

### quaternionLerp

```c
void quaternionLerp(float *q1, float *q2, float *out, float t);
```

Interpolates two quaternions linearly without renormalising.

Parameters:

- `q1`: Quaternion at t of 0.
- `q2`: Quaternion at t of 1.
- `out`: Receives the result.
- `t`: Blend weight.

### quaternionMul

```c
void quaternionMul(float *out, float *q1, float *q2);
```

Multiplies two quaternions.

Parameters:

- `out`: Receives the product.
- `q1`: Left quaternion.
- `q2`: Right quaternion.

### quaternionInvert

```c
void quaternionInvert(float *out, float *in);
```

Gets the conjugate of a quaternion.

Parameters:

- `out`: Receives the result.
- `in`: Quaternion to invert.

### quaternionNormalise

```c
void quaternionNormalise(float *q);
```

Scales a quaternion to unit length in place.

Parameters:

- `q`: Quaternion to change.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
