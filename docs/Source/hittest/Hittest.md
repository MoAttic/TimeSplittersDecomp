<!-- cakeunbake:generated, do not edit by hand -->

[Prev](Gun) | [Up](Home) | [Next](Hud)

# Hittest

Source: `src/hittest/hittest.c`

## Data

None.

## Functions

### hittestMoveCircleToPoint

```c
float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);
```

No docblock yet.

### hittestMoveCircleToLine

```c
float hittestMoveCircleToLine(float x, float y, float r, float dx, float dy, float ax, float ay, float bx, float by, float *norm);
```

No docblock yet.

### hittestMoveCircleToCircle

```c
float hittestMoveCircleToCircle(float x, float y, float radius, float dx, float dy, float otherX, float otherY, float otherRadius, float *normal);
```

No docblock yet.

### hittestBoxBox

```c
int hittestBoxBox(float *min1, float *max1, float *min2, float *max2);
```

No docblock yet.

### hittestLineBox

```c
int hittestLineBox(float *origin, float *direction, float *min, float *max);
```

No docblock yet.

### hittestLineTri

```c
int hittestLineTri(float *origin, float *dir, float *v0, float *v1, float *v2, float *hitOut, float *normalOut);
```

No docblock yet.

### hittestLinePoly

```c
int hittestLinePoly(float *origin, float *dir, float verts[][3], unsigned char *indices, int count, float *n, float *hitOut, float *normalOut);
```

No docblock yet.

### hittestLineCyl

```c
int hittestLineCyl(float *hit, float *normal, float cx, float cy0, float cz, float r, float h0, float dx0, float dy0, float dz0, float px0, float py0, float pz0);
```

No docblock yet.

### HitTestLineCylinder

```c
int HitTestLineCylinder(const float origin[3], const float dir[3], const float p0[3], const float p1[3], float radiusSquared, float intersection[3], float normal[3]);
```

No docblock yet.

### HitTestLineSphere

```c
int HitTestLineSphere(const float origin[3], const float direction[3], const float center[3], float radiusSquared, float intersection[3], float normal[3]);
```

No docblock yet.

### HitTestLineBox

```c
int HitTestLineBox(float *origin, float *dir, float *minB, float *maxB, float *coord, float *norm);
```

No docblock yet.

### HitTestDistancePointToLineSquared

```c
float HitTestDistancePointToLineSquared(float *pt, float *lp, float *ld, float *closest);
```

No docblock yet.

### HitTestDistancePointToLineSegmentSquared

```c
float HitTestDistancePointToLineSegmentSquared(const float point[3], const float start[3], const float end[3], float closest[3]);
```

No docblock yet.

### HitTestDistanceLineSegmentToPlane

```c
float HitTestDistanceLineSegmentToPlane(const float start[3], const float end[3], const float planePoint[3], const float normal[3], float segmentHit[3], float planeHit[3]);
```

No docblock yet.

### HitTestDistanceLineSegmentToLineSegmentSquared

```c
float HitTestDistanceLineSegmentToLineSegmentSquared(const float p0[3], const float p1[3], const float q0[3], const float q1[3], float segP0[3], float segP1[3]);
```

No docblock yet.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
