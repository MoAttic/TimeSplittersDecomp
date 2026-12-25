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

Sweeps a circle in 2D along a unit direction toward a fixed point and finds the distance travelled before it first touches the point.

Behavior:

- Returns FLT_MAX (hittestBig[0]) if the point is farther than r from the line of travel. Otherwise computes the contact distance, snapping values in (-1e-5, 0) to 0. A negative distance yields 0 if (distance, perpendicular offset) lies inside the radius, else FLT_MAX. Writes norm when norm is non null; no other side effects.

Parameters:

- `x1`: Circle start x.
- `y1`: Circle start y.
- `r`: Circle radius.
- `dx`: Unit move direction x. The caller MUST normalize (dx, dy).
- `dy`: Unit move direction y.
- `px`: Point x.
- `py`: Point y.
- `norm`: Two floats that receive the unit normal from the point toward the circle centre at contact, or (-dx, -dy) when the contact distance is negative. MAY be null.

Returns: Distance along the direction to the contact, 0 for an accepted negative distance, or FLT_MAX on a miss.

Note: norm is written with (-dx, -dy) even when a negative distance ends in a miss.

### hittestMoveCircleToLine

```c
float hittestMoveCircleToLine(float x, float y, float r, float dx, float dy, float ax, float ay, float bx, float by, float *norm);
```

Original bug: For a face contact the fraction is the perpendicular gap divided by the move length, so an oblique move reports contact earlier than it occurs.

Sweeps a circle in 2D against a one sided wall segment and finds the fraction of the move made before contact.

Behavior:

- Rejects zero moves and moves that do not approach the front of the wall. A start beside an end of the wall, or a zero length wall, is tested with hittestMoveCircleToPoint against that end point (end b for zero length). A start facing the wall face is tested against its plane. Writes norm when non null; no other side effects.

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
- `norm`: Two floats that receive the contact normal. MAY be null. May be written even when the result is not a hit.

Returns: Fraction in [0, 1) up to the contact. 1 when the start is behind the wall or the contact is at or beyond the move length. 2 for a zero move, a move that does not approach the front face, or a start already overlapping the face.

### hittestMoveCircleToCircle

```c
float hittestMoveCircleToCircle(float x, float y, float radius, float dx, float dy, float otherX, float otherY, float otherRadius, float *normal);
```

Original bug: Compares the contact distance with 1 instead of the move length: contacts 1 unit or more away are missed, and for moves shorter than 1 the result can exceed 1.

Sweeps a circle against a fixed circle by testing a point with the sum of both radii.

Behavior:

- Normalizes the move, calls hittestMoveCircleToPoint with radius + otherRadius and converts the distance back to a move fraction. Writes normal as that function does; no other side effects.

Parameters:

- `x`: Circle start x.
- `y`: Circle start y.
- `radius`: Moving circle radius.
- `dx`: Move vector x. (dx, dy) MUST NOT be zero.
- `dy`: Move vector y.
- `otherX`: Fixed circle x.
- `otherY`: Fixed circle y.
- `otherRadius`: Fixed circle radius.
- `normal`: Two floats that receive the contact normal. MAY be null.

Returns: 1 when the contact distance is 1 or more, 0 when it is 0 or less, else distance divided by the move length.

### hittestBoxBox

```c
int hittestBoxBox(float *min1, float *max1, float *min2, float *max2);
```

Tests whether two axis aligned boxes overlap on all three axes.

Behavior:

- Compares the corners only, with no side effects. Boxes that merely touch count as overlapping.

Parameters:

- `min1`: Minimum corner of the first box, 3 floats.
- `max1`: Maximum corner of the first box, 3 floats.
- `min2`: Minimum corner of the second box, 3 floats.
- `max2`: Maximum corner of the second box, 3 floats.

Returns: 1 when the boxes overlap, 0 when they do not.

### hittestLineBox

```c
int hittestLineBox(float *origin, float *direction, float *min, float *max);
```

Tests whether a ray hits an axis aligned box, using the slab method without divisions.

Behavior:

- Mirrors each axis so the direction is non negative, rejects a box wholly behind the origin, then compares slab entry and exit by cross multiplication. No side effects and no hit point. A start inside the box hits.

Parameters:

- `origin`: Ray start, 3 floats.
- `direction`: Ray direction, 3 floats. Any length.
- `min`: Minimum corner of the box.
- `max`: Maximum corner of the box.

Returns: 1 when the ray hits the box, 0 otherwise.

Note: Each axis keeps its own block of temporaries for the slab corners, which keeps the original register use.

### hittestLineTri

```c
int hittestLineTri(float *origin, float *dir, float *triA, float *triB, float *triC, float *hitOut, float *normalOut);
```

Tests a ray against a two sided triangle by intersecting its plane and checking that the hit lies within the edges.

Behavior:

- Rejects parallel rays and planes behind the origin, then compares edge cross products. Writes hitOut and normalOut only on a hit; no other side effects. A hit on an edge counts.

Parameters:

- `origin`: Ray start.
- `dir`: Ray direction. Any length.
- `triA`: First triangle vertex.
- `triB`: Second triangle vertex.
- `triC`: Third triangle vertex.
- `hitOut`: Receives the hit point. MAY be null.
- `normalOut`: Receives (triB - triA) x (triC - triA), not normalized. MAY be null.

Returns: 1 on a hit, 0 otherwise.

### hittestLinePoly

```c
int hittestLinePoly(float *origin, float *dir, float verts[][3], unsigned char *indices, int count, float *n, float *hitOut, float *normalOut);
```

Pointer hazard: indices[count - 1] and every vertex index are used without bounds checks.

Tests a ray against the front face of a convex polygon with a given plane normal.

Behavior:

- Rejects rays not running against n and planes behind the origin, then requires all edge cross products to agree with the closing edge. Writes hitOut and normalOut only on a hit; no other side effects.

Parameters:

- `origin`: Ray start.
- `dir`: Ray direction.
- `verts`: Vertex array of 3 floats each.
- `indices`: Indices into verts, in order around the polygon.
- `count`: Number of indices. MUST be at least 1.
- `n`: Polygon plane normal.
- `hitOut`: Receives the hit point. MAY be null.
- `normalOut`: Receives a copy of n. MAY be null.

Returns: 1 on a hit, 0 otherwise.

### hittestLineCyl

```c
int hittestLineCyl(float *hit, float *normal, float cx, float cy, float cz, float r, float h, float dx, float dy, float dz, float px, float py, float pz);
```

Original bug: normal is the reversed ray direction, not a surface normal. A ray entering through a cap gets the point on the side surface, which can lie above or below the cylinder.

Pointer hazard: hit and normal MUST NOT be null.

Tests a ray against an upright (y axis) cylinder of finite height and gives the hit point.

Behavior:

- Tests the ray in the xz plane, then classifies the entry and exit heights as above, within or below the cylinder. Fails when both are above or both below. On a hit writes hit (the entry point) and normal; no other side effects.

Invariants:

- The distances are horizontal, so (dx, dz) MUST have unit length for the heights and hit point to be right.

Parameters:

- `hit`: Receives the hit point, 3 floats.
- `normal`: Receives the negated ray direction, 3 floats.
- `cx`: Cylinder centre x.
- `cy`: Cylinder base y.
- `cz`: Cylinder centre z.
- `r`: Cylinder radius.
- `h`: Cylinder height.
- `dx`: Ray direction x.
- `dy`: Ray direction y.
- `dz`: Ray direction z.
- `px`: Ray start x.
- `py`: Ray start y.
- `pz`: Ray start z.

Returns: 1 on a hit, 0 otherwise.

Note: Quirk: one register pin on the z term of the projection keeps the original registers for the two products. len keeps the direction length while inv holds its reciprocal, and ez is reused for the distance to the closest approach. The four identical hit blocks are merged by cross jumping.

### hitTestLineCylinder

```c
int hitTestLineCylinder(float origin[3], float dir[3], float p0[3], float p1[3], float radiusSquared, float intersection[3], float normal[3]);
```

Original bug: The side normal subtracts the projection with the wrong sign, so it leans along the axis instead of being radial.
Original bug: Hits behind the origin are not rejected. With both outputs null, the end points are ignored and an infinite cylinder is tested.

Tests a line against a cylinder between two end points and gives the hit point and normal.

Behavior:

- A direction parallel to the axis hits within the radius and reports the end cap plane nearer to the origin. Otherwise requires the line to pass within the radius; unless both outputs are null, rejects hits wholly beyond either end and writes the entry point. No other side effects.

Parameters:

- `origin`: Line start.
- `dir`: Line direction.
- `p0`: First axis end point.
- `p1`: Second axis end point. MUST differ from p0.
- `radiusSquared`: Squared cylinder radius.
- `intersection`: Receives the hit point. MAY be null.
- `normal`: Receives the surface normal, not normalized. MAY be null.

Returns: 1 on a hit, 0 otherwise.

Note: Quirk: register pins and the final empty asm statement keep the original register use in the side hit path. The side hit distance sums the dot product of the direction and the radial vector in dout, which later holds the far end distance.

### hitTestLineSphere

```c
int hitTestLineSphere(float origin[3], float direction[3], float center[3], float radiusSquared, float intersection[3], float normal[3]);
```

Tests a line against a sphere and gives the first intersection along the direction.

Behavior:

- Solves the quadratic. Writes intersection and normal only on a hit; no other side effects.

Parameters:

- `origin`: Line start.
- `direction`: Line direction. MUST be unit length.
- `center`: Sphere centre.
- `radiusSquared`: Squared sphere radius.
- `intersection`: Receives the hit point. MAY be null.
- `normal`: Receives hit point minus centre, not normalized. MAY be null.

Returns: 1 on a hit, 0 otherwise.

Note: A sphere behind the origin still counts as a hit, and a start inside the sphere reports the entry point behind the origin.

### hitTestLineBox

```c
int hitTestLineBox(float *origin, float *dir, float *minB, float *maxB, float *coord, float *norm);
```

Tests a ray against an axis aligned box with the candidate plane method and reports the entry point and face.

Behavior:

- A start inside the box hits at once. Otherwise picks the farthest entry plane and checks the other two axes. Writes coord and norm; coord may be partly written on a miss. No other side effects.

Parameters:

- `origin`: Ray start.
- `dir`: Ray direction. Any length; the distance is unlimited.
- `minB`: Minimum corner of the box.
- `maxB`: Maximum corner of the box.
- `coord`: Receives the hit point, or origin when it starts inside. MAY be null.
- `norm`: Receives the unit face normal. MAY be null. Not written for a start inside, and may be written on a miss.

Returns: 1 on a hit, 0 otherwise.

### hitTestDistancePointToLineSquared

```c
float hitTestDistancePointToLineSquared(float *pt, float *lp, float *ld, float *closest);
```

Pointer hazard: A non unit ld is not detected and gives a wrong closest point and distance.

Finds the squared distance from a point to an infinite line.

Behavior:

- Projects the point onto the line. Writes closest when non null; no other side effects.

Parameters:

- `pt`: Point.
- `lp`: Point on the line.
- `ld`: Direction of the line. MUST be unit length.
- `closest`: Receives the closest point on the line. MAY be null.

Returns: Squared distance.

### hitTestDistancePointToLineSegmentSquared

```c
float hitTestDistancePointToLineSegmentSquared(float point[3], float start[3], float end[3], float closest[3]);
```

Finds the squared distance from a point to a segment, clamped to its end points.

Behavior:

- Projects the point onto the segment. Writes closest when non null; no other side effects. A zero length segment measures to start.

Parameters:

- `point`: Point.
- `start`: Segment start.
- `end`: Segment end.
- `closest`: Receives the closest point on the segment. MAY be null.

Returns: Squared distance.

### hitTestDistanceLineSegmentToPlane

```c
float hitTestDistanceLineSegmentToPlane(float start[3], float end[3], float planePoint[3], float normal[3], float segmentHit[3], float planeHit[3]);
```

Finds where a segment comes closest to a plane and the signed distance there.

Behavior:

- If both ends lie on one side, reports the end nearer the plane and its projection. If the segment crosses, reports the crossing point in both outputs. Writes segmentHit and planeHit when non null; no other side effects.

Parameters:

- `start`: Segment start.
- `end`: Segment end.
- `planePoint`: Point on the plane.
- `normal`: Plane normal. SHOULD be unit length so the distance and projection are true.
- `segmentHit`: Receives the point on the segment. MAY be null.
- `planeHit`: Receives the point on the plane. MAY be null.

Returns: Signed distance along normal of the reported end (negative behind the plane), or 0 when the segment crosses.

### hitTestDistanceLineSegmentToLineSegmentSquared

```c
float hitTestDistanceLineSegmentToLineSegmentSquared(float p0[3], float p1[3], float q0[3], float q1[3], float segP0[3], float segP1[3]);
```

Pointer hazard: A zero length first segment takes the parallel path and measures to q0 only, not to the second segment.

Finds the squared distance between two segments and the closest point on each.

Behavior:

- Minimizes the two parameter quadratic by region, with a separate path when the determinant is below 1e-5 (parallel). Writes segP0 and segP1 when non null; no other side effects.

Parameters:

- `p0`: First segment start.
- `p1`: First segment end.
- `q0`: Second segment start.
- `q1`: Second segment end.
- `segP0`: Receives the closest point on the first segment. MAY be null.
- `segP1`: Receives the closest point on the second segment. MAY be null.

Returns: Squared distance, as an absolute value.

Note: The double precision literals and repeated tails keep the original code.

---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
