<!-- cakeunbake:generated, do not edit by hand -->

[Prev](../gun/gun.md) | [Up](../../Home.md) | [Next](../hud/hud.md)

# hittest

Source: `src/hittest/hittest.c`

## Data

None.

## Functions

### hittestMoveCircleToPoint

```c
float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);
```

Sweeps a moving circle in 2D toward a fixed point and finds how far along the move it first touches the point.

Parameters:

- `x1`: Circle start x.
- `y1`: Circle start y.
- `r`: Circle radius.
- `dx`: Move direction x. The caller normalizes it.
- `dy`: Move direction y. The caller normalizes it.
- `px`: Point x.
- `py`: Point y.
- `norm`: Receives the unit contact normal when there is a hit.

Returns: Distance along the move to the contact, or a large value when the circle misses.

Note: Quirk: local sqrt.s and mtc1 macros emit the R5900 encodings.

### hittestMoveCircleToLine

```c
float hittestMoveCircleToLine(float x, float y, float r, float dx, float dy, float ax, float ay, float bx, float by, float *norm);
```

Sweeps a moving circle in 2D against a wall segment and finds how far along the move it first touches the wall.

Parameters:

- `x`: Circle start x.
- `y`: Circle start y.
- `r`: Circle radius.
- `dx`: Move vector x.
- `dy`: Move vector y.
- `ax`: Wall start x.
- `ay`: Wall start y.
- `bx`: Wall end x.
- `by`: Wall end y.
- `norm`: Receives the contact normal when there is a hit.

Returns: Fraction of the move up to the contact, or 2 when there is no hit. Back facing walls and zero moves count as no hit.

Note: Quirk: end points are tested through hittestMoveCircleToPoint.

### hittestMoveCircleToCircle

```c
float hittestMoveCircleToCircle(float x, float y, float radius, float dx, float dy, float otherX, float otherY, float otherRadius, float *normal);
```

Sweeps a moving circle against a fixed circle by growing the point test radius to the sum of both radii.

Parameters:

- `x`: Circle start x.
- `y`: Circle start y.
- `radius`: Moving circle radius.
- `dx`: Move vector x.
- `dy`: Move vector y.
- `otherX`: Fixed circle x.
- `otherY`: Fixed circle y.
- `otherRadius`: Fixed circle radius.
- `normal`: Receives the contact normal.

Returns: Fraction of the move up to the contact, or 1 when there is no hit.

### hittestBoxBox

```c
int hittestBoxBox(float *min1, float *max1, float *min2, float *max2);
```

Tests whether two axis aligned boxes overlap.

Parameters:

- `min1`: Minimum corner of the first box.
- `max1`: Maximum corner of the first box.
- `min2`: Minimum corner of the second box.
- `max2`: Maximum corner of the second box.

Returns: 1 when the boxes overlap, 0 when they do not.

### hittestLineBox

```c
int hittestLineBox(float *origin, float *direction, float *min, float *max);
```

Tests a ray against an axis aligned box with the slab method.

Parameters:

- `origin`: Ray start.
- `direction`: Ray direction.
- `min`: Minimum corner of the box.
- `max`: Maximum corner of the box.

Returns: Nonzero when the ray hits the box.

Note: Quirk: pinned float registers keep the original instruction order.

### hittestLineTri

```c
int hittestLineTri(float *origin, float *dir, float *triA, float *triB, float *triC, float *hitOut, float *normalOut);
```

Tests a ray against a triangle. It finds the plane hit and checks that the hit lies inside the three edges.

Parameters:

- `origin`: Ray start.
- `dir`: Ray direction.
- `triA`: First triangle vertex.
- `triB`: Second triangle vertex.
- `triC`: Third triangle vertex.
- `hitOut`: Receives the hit point.
- `normalOut`: Receives the triangle normal.

Returns: 1 on a hit, 0 otherwise. Rays parallel to the plane never hit.

### hittestLinePoly

```c
int hittestLinePoly(float *origin, float *dir, float verts[][3], unsigned char *indices, int count, float *n, float *hitOut, float *normalOut);
```

Tests a ray against a convex polygon with a given plane normal. Only front facing hits count.

Parameters:

- `origin`: Ray start.
- `dir`: Ray direction.
- `verts`: Vertex array.
- `indices`: Vertex indices around the polygon.
- `count`: Number of indices.
- `n`: Polygon plane normal.
- `hitOut`: Receives the hit point.
- `normalOut`: Receives the normal.

Returns: 1 on a hit, 0 otherwise.

### hittestLineCyl

```c
int hittestLineCyl(float *hit, float *normal, float cx, float cy0, float cz, float r, float h0, float dx0, float dy0, float dz0, float px0, float py0, float pz0);
```

Tests a ray against an upright cylinder and gives the hit point and normal.

Parameters:

- `hit`: Receives the hit point.
- `normal`: Receives the surface normal.
- `cx`: Cylinder center x.
- `cy0`: Cylinder base y.
- `cz`: Cylinder center z.
- `r`: Cylinder radius.
- `h0`: Cylinder height.
- `dx0`: Ray direction x.
- `dy0`: Ray direction y.
- `dz0`: Ray direction z.
- `px0`: Ray start x.
- `py0`: Ray start y.
- `pz0`: Ray start z.

Returns: Nonzero on a hit.

Note: Quirk: heavy register pinning keeps the original code.

### HitTestLineCylinder

```c
int HitTestLineCylinder(const float origin[3], const float dir[3], const float p0[3], const float p1[3], float radiusSquared, float intersection[3], float normal[3]);
```

Tests a ray against a capped cylinder between two end points.

Parameters:

- `origin`: Ray start.
- `dir`: Ray direction.
- `p0`: First axis end point.
- `p1`: Second axis end point.
- `radiusSquared`: Squared cylinder radius.
- `intersection`: Receives the hit point. May be null.
- `normal`: Receives the surface normal. May be null.

Returns: Nonzero on a hit.

### HitTestLineSphere

```c
int HitTestLineSphere(const float origin[3], const float direction[3], const float center[3], float radiusSquared, float intersection[3], float normal[3]);
```

Tests a ray against a sphere. It solves the quadratic and returns the first hit.

Parameters:

- `origin`: Ray start.
- `direction`: Unit ray direction.
- `center`: Sphere center.
- `radiusSquared`: Squared sphere radius.
- `intersection`: Receives the hit point. May be null.
- `normal`: Receives the surface normal. May be null.

Returns: Nonzero on a hit.

Note: Quirk: the square root has two delay slots in front of it.

### HitTestLineBox

```c
int HitTestLineBox(float *origin, float *dir, float *minB, float *maxB, float *coord, float *norm);
```

Tests a ray against an axis aligned box with the candidate plane method.

Parameters:

- `origin`: Ray start.
- `dir`: Ray direction.
- `minB`: Minimum corner of the box.
- `maxB`: Maximum corner of the box.
- `coord`: Receives the hit point. May be null.
- `norm`: Receives the face normal. May be null.

Returns: Nonzero on a hit. A start inside the box hits at the origin.

### HitTestDistancePointToLineSquared

```c
float HitTestDistancePointToLineSquared(float *pt, float *lp, float *ld, float *closest);
```

Finds the squared distance from a point to an infinite line.

Parameters:

- `pt`: Point.
- `lp`: Point on the line.
- `ld`: Unit direction of the line.
- `closest`: Receives the closest point on the line. May be null.

Returns: Squared distance.

### HitTestDistancePointToLineSegmentSquared

```c
float HitTestDistancePointToLineSegmentSquared(const float point[3], const float start[3], const float end[3], float closest[3]);
```

Finds the squared distance from a point to a segment, clamped to the end points.

Parameters:

- `point`: Point.
- `start`: Segment start.
- `end`: Segment end.
- `closest`: Receives the closest point on the segment.

Returns: Squared distance.

### HitTestDistanceLineSegmentToPlane

```c
float HitTestDistanceLineSegmentToPlane(const float start[3], const float end[3], const float planePoint[3], const float normal[3], float segmentHit[3], float planeHit[3]);
```

Finds the closest approach between a segment and a plane. A segment that crosses the plane has distance zero.

Parameters:

- `start`: Segment start.
- `end`: Segment end.
- `planePoint`: Point on the plane.
- `normal`: Plane normal.
- `segmentHit`: Receives the point on the segment.
- `planeHit`: Receives the point on the plane.

Returns: The distance between the two points.

### HitTestDistanceLineSegmentToLineSegmentSquared

```c
float HitTestDistanceLineSegmentToLineSegmentSquared(const float p0[3], const float p1[3], const float q0[3], const float q1[3], float segP0[3], float segP1[3]);
```

Finds the squared distance between two segments and the closest point on each.

Parameters:

- `p0`: First segment start.
- `p1`: First segment end.
- `q0`: Second segment start.
- `q1`: Second segment end.
- `segP0`: Receives the closest point on the first segment.
- `segP1`: Receives the closest point on the second segment.

Returns: Squared distance.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
