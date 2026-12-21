<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Crc) | [Up](Home) | [Next](Misc)

# Matrix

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

No docblock yet.

### matrixRotY

```c
void matrixRotY(float m[4][4], float ang);
```

No docblock yet.

### matrixRotZ

```c
void matrixRotZ(float m[4][4], float ang);
```

No docblock yet.

### matrixRotZXY

```c
void matrixRotZXY(float m[4][4], float rx, float ry, float rz);
```

No docblock yet.

### matrixTransRotY

```c
void matrixTransRotY(float m[4][4], float tx, float ty, float tz, float ry);
```

No docblock yet.

### matrixTransRotZXY

```c
void matrixTransRotZXY(float m[4][4], float tx, float ty, float tz, float rx, float ry, float rz);
```

No docblock yet.

### matrixTrans

```c
void matrixTrans(float m[4][4], float x, float y, float z);
```

No docblock yet.

### matrixSetTrans

```c
void matrixSetTrans(float m[4][4], float x, float y, float z);
```

No docblock yet.

### matrixScale

```c
void matrixScale(float m[4][4], float s);
```

No docblock yet.

### matrixDoScaleX

```c
void matrixDoScaleX(float m[4][4], float s);
```

No docblock yet.

### matrixScaleSet

```c
void matrixScaleSet(float m[4][4], float sx, float sy, float sz);
```

No docblock yet.

### matrixLook

```c
void matrixLook(float m[4][4], float px, float py, float pz, float dx, float dy, float dz, float ux, float uy, float uz);
```

No docblock yet.

### matrixLookAt

```c
void matrixLookAt(float m[4][4], float eye[3], float target[3], float up[3]);
```

No docblock yet.

### matrixPerspective

```c
void matrixPerspective(float m[4][4], float aspect, float fovy, float near, float far);
```

No docblock yet.

### matrixOrtho

```c
void matrixOrtho(float m[4][4], float l, float b, float r, float t, float n, float f);
```

No docblock yet.

### matrixVecMul

```c
void matrixVecMul(float m[4][4], float v[3]);
```

No docblock yet.

### matrixVecMulAligned

```c
void matrixVecMulAligned(float m[4][4], float v[4]);
```

No docblock yet.

### matrixVec3Mul4

```c
void matrixVec3Mul4(float m[4][4], float v[3], float out[4]);
```

No docblock yet.

### matrixVec3Mul4Aligned

```c
void matrixVec3Mul4Aligned(float m[4][4], float v[4], float out[4]);
```

No docblock yet.

### matrixVecRot

```c
void matrixVecRot(float m[4][4], float v[3]);
```

No docblock yet.

### matrixVecRotAligned

```c
void matrixVecRotAligned(float m[4][4], float v[4]);
```

No docblock yet.

### matrixVecTrans

```c
void matrixVecTrans(float m[4][4], float v[3]);
```

No docblock yet.

### matrixPrintf

```c
void matrixPrintf(float m[4][4]);
```

No docblock yet.

### matrixToQuaternion

```c
void matrixToQuaternion(float *q, float m[4][4]);
```

No docblock yet.

### matrixToQuaternionNew

```c
void matrixToQuaternionNew(float *q, float m[4][4]);
```

No docblock yet.

### calInbetweenMatrix

```c
void calInbetweenMatrix(float m1[4][4], float m2[4][4], float out[4][4], float t);
```

No docblock yet.

### matrixroll

```c
void matrixroll(float m[4][4], float *axis, float angle);
```

No docblock yet.

### matrixLerp

```c
void matrixLerp(float m1[4][4], float m2[4][4], float out[4][4], float t);
```

No docblock yet.

### matrix2Euler

```c
void matrix2Euler(float m[4][4], float euler[3]);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
