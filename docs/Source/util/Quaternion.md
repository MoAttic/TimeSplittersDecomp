<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Profile) | [Up](Home) | [Next](Rnd)

# Quaternion

Source: `src/util/quaternion.c`

## Data

None.

## Functions

### rotx2fquat

```c
void rotx2fquat(float *q, float ang);
```

No docblock yet.

### roty2fquat

```c
void roty2fquat(float *q, float ang);
```

No docblock yet.

### rotz2fquat

```c
void rotz2fquat(float *q, float ang);
```

No docblock yet.

### rot2fquat

```c
void rot2fquat(float *rot, float *q);
```

No docblock yet.

### quaternionToMatrix

```c
void quaternionToMatrix(float m[4][4], float *q);
```

No docblock yet.

### quaternionSlerp

```c
void quaternionSlerp(float *q1, float *q2, float *out, float t);
```

No docblock yet.

### quaternionSlerp2

```c
void quaternionSlerp2(float *q1, float *q2, float *out, float t);
```

No docblock yet.

### quaternionLerp

```c
void quaternionLerp(float *q1, float *q2, float *out, float t);
```

No docblock yet.

### quaternionMul

```c
void quaternionMul(float *out, float *q1, float *q2);
```

No docblock yet.

### quaternionInvert

```c
void quaternionInvert(float *out, float *in);
```

No docblock yet.

### quaternionNormalise

```c
void quaternionNormalise(float *q);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
