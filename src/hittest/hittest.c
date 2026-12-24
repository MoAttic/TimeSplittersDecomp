/* TimeSplitters (USA) v2.00, hittest/hittest.c. */

#include "../../include/hittest.h"

float sqrtf(float x);

__asm__(".include \"asm/data/hittest/hittest.c.0/sdata.s\"");


float hittestSqrtf(float x) __asm__("sqrtf");

/**
 * Sweeps a circle in 2D along a unit direction toward a fixed point and finds the distance
 * travelled before it first touches the point.
 * @behavior Returns FLT_MAX (hittestBig[0]) if the point is farther than r from the line of travel.
 *   Otherwise computes the contact distance, snapping values in (-1e-5, 0) to 0. A negative
 *   distance yields 0 if (distance, perpendicular offset) lies inside the radius, else FLT_MAX.
 *   Writes norm when norm is non null; no other side effects.
 * @param x1 Circle start x.
 * @param y1 Circle start y.
 * @param r Circle radius.
 * @param dx Unit move direction x. The caller MUST normalize (dx, dy).
 * @param dy Unit move direction y.
 * @param px Point x.
 * @param py Point y.
 * @param norm Two floats that receive the unit normal from the point toward the circle centre at
 *   contact, or (-dx, -dy) when the contact distance is negative. MAY be null.
 * @return Distance along the direction to the contact, 0 for an accepted negative distance, or
 *   FLT_MAX on a miss.
 * @note norm is written with (-dx, -dy) even when a negative distance ends in a miss. Quirk: hand
 *   written float asm keeps the R5900 encodings and register order.
 */
float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm) {
    float ex = px - x1;
    float ey = py - y1;
    float cross = ey * dx - ex * dy;
    float dot, t;
    float s;

    if (r < cross || r < -cross) {
        return hittestBig[0];
    }
    {
        float lo = r - cross;
        register float hi __asm__("$f3") = r + cross;
        register float a __asm__("$f2");
        float b;
        float prod;

        __asm__("" : "+f" (ex) : "f" (hi), "f" (lo));
        a = ex * dx;
        __asm__("" : "+f" (ey) : "f" (a));
        b = ey * dy;
        dot = a + b;
        __asm__("mul.s %0,%1,%2" : "=f" (prod) : "f" (hi), "f" (lo), "f" (b));

        __asm__("sqrt.s %0,%1" : "=f" (s) : "f" (prod));
        if (s != s) {
            s = hittestSqrtf(prod);
        }
    }
    t = dot - s;
    if (t > -1e-5f) {
        if (t < 0.0f) {
            t = 0.0f;
        }
    }
    if (t < 0.0f) {
        if (norm) {
            norm[0] = -dx;
            norm[1] = -dy;
        }
        if (t * t + cross * cross < r * r - 1e-5f) {
            return 0.0f;
        }
        return hittestBig[0];
    }
    if (norm) {
        float len;
        float n1 = s * dy;
        float q1;
        register float n0 __asm__("$f1");
        float q0;
        float sq1;
        float sq0;

        __asm__("neg.s %0,%1" : "=f" (q1) : "f" (dx), "f" (n1));
        __asm__("mul.s %0,%1,%2" : "=f" (n0) : "f" (s), "f" (dx), "f" (q1));
        __asm__("neg.s %0,%0" : "+f" (n1) : "f" (n0));
        __asm__("mul.s %0,%1,%0" : "+f" (q1) : "f" (cross), "f" (n1));
        __asm__("neg.s %0,%0" : "+f" (n0) : "f" (q1));
        __asm__("mul.s %0,%1,%2" : "=f" (q0) : "f" (cross), "f" (dy), "f" (n0));
        __asm__("add.s %0,%0,%1" : "+f" (n1) : "f" (q1), "f" (q0));
        __asm__("add.s %0,%0,%1" : "+f" (n0) : "f" (q0), "f" (n1));
        __asm__("mul.s %0,%1,%1" : "=f" (sq1) : "f" (n1), "f" (n0));
        __asm__("swc1 %1,%0" : "=m" (norm[1]) : "f" (n1), "f" (sq1));
        __asm__("mul.s %0,%1,%1" : "=f" (sq0) : "f" (n0), "m" (norm[1]));
        __asm__("swc1 %1,%0" : "=m" (norm[0]) : "f" (n0), "f" (sq0));
        {
            float arg;

            __asm__("add.s %0,%1,%2" : "=f" (arg) : "f" (sq0), "f" (sq1), "m" (norm[0]));
            len = sqrtf(arg);
        }
        len = 1.0f / len;
        norm[0] *= len;
        norm[1] *= len;
    }
    return t;
}
float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);

/**
 * Sweeps a circle in 2D against a one sided wall segment and finds the fraction of the move made
 * before contact.
 * @behavior Rejects zero moves and moves that do not approach the front of the wall. A start beside
 *   an end of the wall, or a zero length wall, is tested with hittestMoveCircleToPoint against that
 *   end point (end b for zero length). A start facing the wall face is tested against its plane.
 *   Writes norm when non null; no other side effects.
 * @param x Circle start x.
 * @param y Circle start y.
 * @param r Circle radius.
 * @param dx Move vector x.
 * @param dy Move vector y.
 * @param ax Wall start x.
 * @param ay Wall start y.
 * @param bx Wall end x.
 * @param by Wall end y.
 * @param norm Two floats that receive the contact normal. MAY be null. May be written even when the
 *   result is not a hit.
 * @return Fraction in [0, 1) up to the contact. 1 when the start is behind the wall or the contact
 *   is at or beyond the move length. 2 for a zero move, a move that does not approach the front
 *   face, or a start already overlapping the face.
 * @bug For a face contact the fraction is the perpendicular gap divided by the move length, so an
 *   oblique move reports contact earlier than it occurs.
 */
float hittestMoveCircleToLine(float x, float y, float r, float dx, float dy, float ax, float ay,
        float bx, float by, float *norm) {
    float len = sqrtf(dx * dx + dy * dy);
    float unused[4];
    float lx, ly, inv, l2, qx, qy, proj, il, nx, ny, d0, d1, t;

    if (len == 0.0f) {
        return 2.0f;
    }
    lx = bx - ax;
    ly = by - ay;
    inv = 1.0f / len;
    l2 = lx * lx + ly * ly;
    if (l2 > 0.0f) {
        if (ly * dx - lx * dy >= 0.0f) {
            return 2.0f;
        }
        qx = x - ax;
        qy = y - ay;
        if (ly * qx - lx * qy < 0.0f) {
            return 1.0f;
        }
        proj = qx * lx + qy * ly;
        if (proj < 0.0f) {
            t = hittestMoveCircleToPoint(x, y, r, dx * inv, dy * inv, ax, ay, norm);
        } else if (l2 < proj) {
            t = hittestMoveCircleToPoint(x, y, r, dx * inv, dy * inv, bx, by, norm);
        } else {
            il = 1.0f / sqrtf(l2);
            nx = ly * il;
            ny = -lx * il;
            if (norm) {
                norm[0] = nx;
                norm[1] = ny;
            }
            d0 = nx * qx + ny * qy;
            d1 = nx * (x + dx - ax) + ny * (y + dy - ay);
            if (d0 != d1) {
                goto unequal;
            }
fail:
            return 2.0f;
unequal:
            if (d0 < d1) {
                if (r <= d0 || d1 <= -r) {
                    t = len;
                } else if (d0 <= -r) {
                    t = -d0 - r;
                } else {
                    goto fail;
                }
            } else {
                if (r <= d1 || d0 <= -r) {
                    t = len;
                } else if (r <= d0) {
                    t = d0 - r;
                } else {
                    goto fail;
                }
            }
        }
    } else {
        t = hittestMoveCircleToPoint(x, y, r, dx * inv, dy * inv, bx, by, norm);
    }
    if (len <= t) {
        return 1.0f;
    }
    if (t <= 0.0f) {
        return 0.0f;
    }
    return t * inv;
}

float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);

/**
 * Sweeps a circle against a fixed circle by testing a point with the sum of both radii.
 * @behavior Normalizes the move, calls hittestMoveCircleToPoint with radius + otherRadius and
 *   converts the distance back to a move fraction. Writes normal as that function does; no other
 *   side effects.
 * @param x Circle start x.
 * @param y Circle start y.
 * @param radius Moving circle radius.
 * @param dx Move vector x. (dx, dy) MUST NOT be zero.
 * @param dy Move vector y.
 * @param otherX Fixed circle x.
 * @param otherY Fixed circle y.
 * @param otherRadius Fixed circle radius.
 * @param normal Two floats that receive the contact normal. MAY be null.
 * @return 1 when the contact distance is 1 or more, 0 when it is 0 or less, else distance divided
 *   by the move length.
 * @bug Compares the contact distance with 1 instead of the move length: contacts 1 unit or more
 *   away are missed, and for moves shorter than 1 the result can exceed 1.
 */
float hittestMoveCircleToCircle(float x, float y, float radius, float dx,
        float dy, float otherX, float otherY, float otherRadius, float *normal) {
    float inverseLength = 1.0f / sqrtf(dx * dx + dy * dy);
    float distance = hittestMoveCircleToPoint(x, y, radius + otherRadius,
            dx * inverseLength, dy * inverseLength, otherX, otherY, normal);

    if (distance >= 1.0f) {
        return 1.0f;
    }
    if (distance <= 0.0f) {
        return 0.0f;
    }
    return distance * inverseLength;
}

/**
 * Tests whether two axis aligned boxes overlap on all three axes.
 * @behavior Compares the corners only, with no side effects. Boxes that merely touch count as
 *   overlapping.
 * @param min1 Minimum corner of the first box, 3 floats.
 * @param max1 Maximum corner of the first box, 3 floats.
 * @param min2 Minimum corner of the second box, 3 floats.
 * @param max2 Maximum corner of the second box, 3 floats.
 * @return 1 when the boxes overlap, 0 when they do not.
 */
int hittestBoxBox(float *min1, float *max1, float *min2, float *max2) {
    if (min1[0] > max2[0] || max1[0] < min2[0] ||
        min1[1] > max2[1] || max1[1] < min2[1] ||
        min1[2] > max2[2] || max1[2] < min2[2]) {
        return 0;
    }
    return 1;
}

/**
 * Tests whether a ray hits an axis aligned box, using the slab method without divisions.
 * @behavior Mirrors each axis so the direction is non negative, rejects a box wholly behind the
 *   origin, then compares slab entry and exit by cross multiplication. No side effects and no hit
 *   point. A start inside the box hits.
 * @param origin Ray start, 3 floats.
 * @param direction Ray direction, 3 floats. Any length.
 * @param min Minimum corner of the box.
 * @param max Maximum corner of the box.
 * @return 1 when the ray hits the box, 0 otherwise.
 * @note Quirk: pinned float registers keep the original instruction order. farD is left unassigned
 *   on one path because it shares register f7 with dx.
 */
int hittestLineBox(float *origin, float *direction, float *min, float *max) {
    register float dx __asm__("$f7");
    register float lx __asm__("$f3");
    register float hx __asm__("$f5");
    float dy;
    register float ly __asm__("$f2");
    float hy;
    float a;
    float b;
    float c;
    float d;
    register float nearN __asm__("$f10");
    float nearD;
    register float farN __asm__("$f8");
    register float farD __asm__("$f7");
    float dz;
    float lz;
    float hz;
    float swap;

    {
        float zero = 0.0f;
        register float o __asm__("$f0");
        register float hi __asm__("$f1");
        register float lo __asm__("$f2");

        dx = direction[0];
        o = origin[0];
        hi = max[0];
        lo = min[0];
        hx = hi - o;
        lx = lo - o;
        if (dx < zero) {
            dx = -dx;
            lx = -lx;
            hx = -hx;
        }
        if (lx < zero && hx < zero) {
            goto fail;
        }
    }
    if (hx < lx) {
        swap = lx;
        lx = hx;
        hx = swap;
    }
    {
        float zero;
        float o;
        float hi;
        float lo;

        __asm__("mtc1 $0,%0" : "=f" (zero));
        dy = direction[1];
        o = origin[1];
        hi = max[1];
        lo = min[1];
        hy = hi - o;
        ly = lo - o;
        if (dy < zero) {
            dy = -dy;
            ly = -ly;
            hy = -hy;
        }
        if (ly < zero && hy < zero) {
            goto fail;
        }
    }
    if (hy < ly) {
        swap = ly;
        ly = hy;
        hy = swap;
    }
    a = lx * dy;
    b = ly * dx;
    c = hx * dy;
    d = hy * dx;
    if (b < a) {
        if (d < a) {
            goto fail;
        }
        nearN = lx;
        nearD = dx;
    } else {
        if (c < b) {
            goto fail;
        }
        nearN = ly;
        nearD = dy;
    }
    if (c < d) {
        farN = hx;
    } else {
        farN = hy;
        farD = dy;
    }
    {
        float zero = 0.0f;
        float o;
        float hi;
        float lo;

        dz = direction[2];
        o = origin[2];
        hi = max[2];
        lo = min[2];
        hz = hi - o;
        lz = lo - o;
        if (dz < zero) {
            dz = -dz;
            lz = -lz;
            hz = -hz;
        }
        if (lz < zero && hz < zero) {
            goto fail;
        }
    }
    if (hz < lz) {
        swap = lz;
        lz = hz;
        hz = swap;
    }
    {
        register float t __asm__("$f2") = nearN * dz;

        float u = lz * nearD;

        if (t < u) {
            register float v __asm__("$f1") = lz * farD;
            register float w __asm__("$f0");

            w = farN * dz;

            if (w < v) {
fail:
                return 0;
            }
        } else {
            float w = hz * nearD;

            if (w < t) {
                return 0;
            }
        }
        return 1;
    }
}
/**
 * Tests a ray against a two sided triangle by intersecting its plane and checking that the hit lies
 * within the edges.
 * @behavior Rejects parallel rays and planes behind the origin, then compares edge cross products.
 *   Writes hitOut and normalOut only on a hit; no other side effects. A hit on an edge counts.
 * @param origin Ray start.
 * @param dir Ray direction. Any length.
 * @param triA First triangle vertex.
 * @param triB Second triangle vertex.
 * @param triC Third triangle vertex.
 * @param hitOut Receives the hit point. MAY be null.
 * @param normalOut Receives (triB - triA) x (triC - triA), not normalized. MAY be null.
 * @return 1 on a hit, 0 otherwise.
 */
int hittestLineTri(float *origin, float *dir, float *triA, float *triB, float *triC, float *hitOut, float *normalOut) {
    float e[3];
    float w[3];
    float n[3];
    float hit[3];
    float c0[3];
    float c1[3];
    float denom, d, t;

    e[0] = triB[0] - triA[0];
    e[1] = triB[1] - triA[1];
    e[2] = triB[2] - triA[2];
    w[0] = triC[0] - triA[0];
    w[1] = triC[1] - triA[1];
    w[2] = triC[2] - triA[2];
    n[0] = e[1] * w[2] - e[2] * w[1];
    n[1] = e[2] * w[0] - e[0] * w[2];
    n[2] = e[0] * w[1] - e[1] * w[0];
    denom = n[0] * dir[0] + n[1] * dir[1] + n[2] * dir[2];
    d = n[0] * triA[0] + n[1] * triA[1] + n[2] * triA[2];
    if (denom == 0.0f) {
        return 0;
    }
    t = (d - (n[0] * origin[0] + n[1] * origin[1] + n[2] * origin[2])) / denom;
    if (t < 0.0f) {
        return 0;
    }
    hit[0] = origin[0] + t * dir[0];
    hit[1] = origin[1] + t * dir[1];
    hit[2] = origin[2] + t * dir[2];
    w[0] = triB[0] - hit[0];
    w[1] = triB[1] - hit[1];
    w[2] = triB[2] - hit[2];
    c0[0] = e[1] * w[2] - e[2] * w[1];
    c0[1] = e[2] * w[0] - e[0] * w[2];
    c0[2] = e[0] * w[1] - e[1] * w[0];
    e[0] = triC[0] - triB[0];
    e[1] = triC[1] - triB[1];
    e[2] = triC[2] - triB[2];
    w[0] = triC[0] - hit[0];
    w[1] = triC[1] - hit[1];
    w[2] = triC[2] - hit[2];
    c1[0] = e[1] * w[2] - e[2] * w[1];
    c1[1] = e[2] * w[0] - e[0] * w[2];
    c1[2] = e[0] * w[1] - e[1] * w[0];
    if (c0[0] * c1[0] + c0[1] * c1[1] + c0[2] * c1[2] < 0.0f) {
        return 0;
    }
    e[0] = triA[0] - triC[0];
    e[1] = triA[1] - triC[1];
    e[2] = triA[2] - triC[2];
    w[0] = triA[0] - hit[0];
    w[1] = triA[1] - hit[1];
    w[2] = triA[2] - hit[2];
    c1[0] = e[1] * w[2] - e[2] * w[1];
    c1[1] = e[2] * w[0] - e[0] * w[2];
    c1[2] = e[0] * w[1] - e[1] * w[0];
    if (c0[0] * c1[0] + c0[1] * c1[1] + c0[2] * c1[2] < 0.0f) {
        return 0;
    }
    if (hitOut) {
        hitOut[0] = hit[0];
        hitOut[1] = hit[1];
        hitOut[2] = hit[2];
    }
    if (normalOut) {
        normalOut[0] = n[0];
        normalOut[1] = n[1];
        normalOut[2] = n[2];
    }
    return 1;
}
/**
 * Tests a ray against the front face of a convex polygon with a given plane normal.
 * @behavior Rejects rays not running against n and planes behind the origin, then requires all edge
 *   cross products to agree with the closing edge. Writes hitOut and normalOut only on a hit; no
 *   other side effects.
 * @param origin Ray start.
 * @param dir Ray direction.
 * @param verts Vertex array of 3 floats each.
 * @param indices Indices into verts, in order around the polygon.
 * @param count Number of indices. MUST be at least 1.
 * @param n Polygon plane normal.
 * @param hitOut Receives the hit point. MAY be null.
 * @param normalOut Receives a copy of n. MAY be null.
 * @return 1 on a hit, 0 otherwise.
 * @hazard indices[count - 1] and every vertex index are used without bounds checks.
 */
int hittestLinePoly(float *origin, float *dir, float verts[][3], unsigned char *indices,
        int count, float *n, float *hitOut, float *normalOut) {
    float e[3];
    float w[3];
    float hit[3];
    float c0[3];
    float c1[3];
    float denom, d, t;
    float *vertex, *previous;
    register int stride;
    register float (*vertices)[3] = verts;
    int i;
    register int offset;
    register float *first __asm__("$6");

    denom = n[0] * dir[0] + n[1] * dir[1] + n[2] * dir[2];
    if (denom >= 0.0f) {
        return 0;
    }
    stride = 12;
    offset = indices[0] * stride;
    first = (float *)((char *)vertices + offset);
    d = n[0] * first[0] + n[1] * first[1] + n[2] * first[2];
    t = (d - (n[0] * origin[0] + n[1] * origin[1] + n[2] * origin[2])) / denom;
    __asm__("" : : "r" (first));
    if (t < 0.0f) {
        return 0;
    }
    hit[0] = origin[0] + t * dir[0];
    hit[1] = origin[1] + t * dir[1];
    hit[2] = origin[2] + t * dir[2];
    __asm__("addu %0,%1,%2" : "=r" (vertex) : "r" (vertices), "r" (offset));
    previous = (float *)((char *)vertices + indices[count - 1] * stride);
    e[0] = vertex[0] - previous[0];
    e[1] = vertex[1] - previous[1];
    e[2] = vertex[2] - previous[2];
    w[0] = vertex[0] - hit[0];
    w[1] = vertex[1] - hit[1];
    w[2] = vertex[2] - hit[2];
    c0[0] = e[1] * w[2] - e[2] * w[1];
    c0[1] = e[2] * w[0] - e[0] * w[2];
    c0[2] = e[0] * w[1] - e[1] * w[0];
    previous = vertex;
    for (i = 1; i < count; i++) {
        vertex = vertices[indices[i]];
        e[0] = vertex[0] - previous[0];
        e[1] = vertex[1] - previous[1];
        e[2] = vertex[2] - previous[2];
        w[0] = vertex[0] - hit[0];
        w[1] = vertex[1] - hit[1];
        w[2] = vertex[2] - hit[2];
        c1[0] = e[1] * w[2] - e[2] * w[1];
        c1[1] = e[2] * w[0] - e[0] * w[2];
        c1[2] = e[0] * w[1] - e[1] * w[0];
        if (c0[0] * c1[0] + c0[1] * c1[1] + c0[2] * c1[2] < 0.0f) {
            return 0;
        }
        c0[0] = c1[0];
        c0[1] = c1[1];
        c0[2] = c1[2];
        previous = vertex;
    }
    if (hitOut) {
        hitOut[0] = hit[0];
        hitOut[1] = hit[1];
        hitOut[2] = hit[2];
    }
    if (normalOut) {
        normalOut[0] = n[0];
        normalOut[1] = n[1];
        normalOut[2] = n[2];
    }
    return 1;
}
/**
 * Tests a ray against an upright (y axis) cylinder of finite height and gives the hit point.
 * @behavior Tests the ray in the xz plane, then classifies the entry and exit heights as above,
 *   within or below the cylinder. Fails when both are above or both below. On a hit writes hit (the
 *   entry point) and normal; no other side effects.
 * @param hit Receives the hit point, 3 floats.
 * @param normal Receives the negated ray direction, 3 floats.
 * @param cx Cylinder centre x.
 * @param cy0 Cylinder base y.
 * @param cz Cylinder centre z.
 * @param r Cylinder radius.
 * @param h0 Cylinder height.
 * @param dx0 Ray direction x.
 * @param dy0 Ray direction y.
 * @param dz0 Ray direction z.
 * @param px0 Ray start x.
 * @param py0 Ray start y.
 * @param pz0 Ray start z.
 * @return 1 on a hit, 0 otherwise.
 * @bug normal is the reversed ray direction, not a surface normal. A ray entering through a cap
 *   gets the point on the side surface, which can lie above or below the cylinder.
 * @hazard hit and normal MUST NOT be null.
 * @invariant The distances are horizontal, so (dx0, dz0) MUST have unit length for the heights and
 *   hit point to be right.
 * @note Quirk: register pinning and hand written asm keep the original code; the hit blocks sit on
 *   one line so cross jumping merges them.
 */
int hittestLineCyl(float *hit, float *normal, float cx, float cy0, float cz, float r, float h0,
        float dx0, float dy0, float dz0, float px0, float py0, float pz0) {
    float dx = dx0;
    float dz = dz0;
    float px = px0;
    float pz = pz0;
    float py = py0;
    float h = h0;
    float cy = cy0;
    float dy = dy0;
    float ex = px - cx;
    float ez = pz - cz;
    float len = sqrtf(dx * dx + dz * dz);
    register float inv __asm__("$f3");
    register float one __asm__("$f0") = 1.0f;
    float ca = ez * dx;
    float cb = ex * dz;
    float cross;
    float s;
    register float y __asm__("$f0");
    float top;
    register float d __asm__("$f22");
    float tEnter;
    register float tExit __asm__("$f3");
    float m;
    int c1, c2;

    inv = one / len;
    cross = (ca - cb) * inv;

    if (r < cross || r < -cross) {
        return 0;
    }
    {
        register float lo __asm__("$f1") = r - cross;
        float hi = r + cross;
        register float da __asm__("$f2") = ez * dz;
        register float db __asm__("$f0") = ex * dx;

        d = (db + da) * -inv;
        s = sqrtf(hi * lo);
    }
    tEnter = d - s;
    tExit = d + s;
    if (tEnter < 0.0f) {
        if (r * r < tEnter * tEnter + cross * cross) {
            return 0;
        }
    }
    if (tExit < 0.0f) {
        if (r * r < tExit * tExit + cross * cross) {
            return 0;
        }
    }
    top = cy + h;
    m = tEnter * dy;
    y = py + m;
    if (top < y) {
        c1 = 1;
    } else if (y < cy) {
        c1 = 3;
    } else {
        c1 = 2;
    }
    {
        float m = tExit * dy;

        y = py + m;
    }
    if (top < y) {
        c2 = 1;
    } else if (y < cy) {
        c2 = 3;
    } else {
        c2 = 2;
    }
#define HITTEST_CYL_HIT() { \
    float hz = tEnter * dz; \
    float hy; \
    float hx; \
    register float nx __asm__("$f4"); \
    float ny; \
    float nz; \
    __asm__("mul.s %0,%1,%2" : "=f" (hx) : "f" (tEnter), "f" (dx), "f" (hz)); \
    __asm__("add.s %0,%1,%2" : "=f" (hy) : "f" (py), "f" (m), "f" (hx)); \
    __asm__("add.s %0,%1,%0" : "+f" (hz) : "f" (pz), "f" (hy)); \
    __asm__("add.s %0,%1,%0" : "+f" (hx) : "f" (px), "f" (hz)); \
    __asm__("swc1 %1,%0" : "=m" (hit[1]) : "f" (hy), "f" (hx)); \
    __asm__("neg.s %0,%1" : "=f" (nx) : "f" (dx), "m" (hit[1])); \
    __asm__("neg.s %0,%1" : "=f" (ny) : "f" (dy), "f" (nx)); \
    __asm__("swc1 %1,%0" : "=m" (hit[2]) : "f" (hz), "f" (ny)); \
    __asm__("neg.s %0,%1" : "=f" (nz) : "f" (dz), "m" (hit[2])); \
    __asm__("swc1 %1,%0" : "=m" (hit[0]) : "f" (hx), "f" (nz)); \
    __asm__("swc1 %1,%0" : "=m" (normal[0]) : "f" (nx), "m" (hit[0])); \
    __asm__("swc1 %1,%0" : "=m" (normal[1]) : "f" (ny), "m" (normal[0])); \
    __asm__("swc1 %1,%0" : "=m" (normal[2]) : "f" (nz), "m" (normal[1])); \
    goto found; }
    /* All copies of the hit block sit on one line so cross jumping merges them. */
    if (c1 == c2) { if (c1 == 2) HITTEST_CYL_HIT(); return 0; } switch (c1) { case 1: HITTEST_CYL_HIT(); case 2: HITTEST_CYL_HIT(); case 3: HITTEST_CYL_HIT(); }
found:
    return 1;
}
#undef HITTEST_CYL_HIT
double sqrt(double x);
#define HTLC_ABS(x) ((x) >= 0 ? (x) : -(x))
#define HTLC_ARM ({ \
    double q_ = sqrt(rr); \
    register float m0_ __asm__("$f0") = o[0]; \
    register float m1_ __asm__("$f1") = o[1]; \
    register float m2_ __asm__("$f12"); \
    d0 = dir[0]; \
    d1 = dir[1]; \
    m0_ = d0 * m0_; \
    m2_ = o[2]; \
    m1_ = d1 * m1_; \
    d2 = dir[2]; \
    m2_ = d2 * m2_; \
    m0_ = m0_ + m1_; \
    m2_ = m0_ + m2_; \
    q_ / m2_; \
})
#define HTLC_FABS(x) ((x) >= zero ? (x) : -(x))
/**
 * Tests a line against a cylinder between two end points and gives the hit point and normal.
 * @behavior A direction parallel to the axis hits within the radius and reports the end cap plane
 *   nearer to the origin. Otherwise requires the line to pass within the radius; unless both
 *   outputs are null, rejects hits wholly beyond either end and writes the entry point. No other
 *   side effects.
 * @param origin Line start.
 * @param dir Line direction.
 * @param p0 First axis end point.
 * @param p1 Second axis end point. MUST differ from p0.
 * @param radiusSquared Squared cylinder radius.
 * @param intersection Receives the hit point. MAY be null.
 * @param normal Receives the surface normal, not normalized. MAY be null.
 * @return 1 on a hit, 0 otherwise.
 * @bug The side normal subtracts the projection with the wrong sign, so it leans along the axis
 *   instead of being radial.
 * @bug Hits behind the origin are not rejected. With both outputs null, the end points are ignored
 *   and an infinite cylinder is tested.
 */
int hitTestLineCylinder(float origin[3], float dir[3], float p0[3], float p1[3],
        float radiusSquared, float intersection[3], float normal[3]) {
    float rc[3];
    float n[3];
    float d3[3];
    float o[3];
    float axis[3];
    float len;
    float inv;
    float ln;
#define rs radiusSquared
    float one;
    float zero;

    axis[0] = p1[0] - p0[0];
    axis[1] = p1[1] - p0[1];
    axis[2] = p1[2] - p0[2];
    len = sqrtf(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    one = 1.0f;
    inv = one / len;
    axis[0] *= inv;
    axis[1] *= inv;
    axis[2] *= inv;
    n[0] = dir[1] * axis[2] - dir[2] * axis[1];
    n[1] = dir[2] * axis[0] - dir[0] * axis[2];
    n[2] = dir[0] * axis[1] - dir[1] * axis[0];
    rc[0] = origin[0] - p0[0];
    rc[1] = origin[1] - p0[1];
    rc[2] = origin[2] - p0[2];
    ln = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    zero = 0.0f;
    if (ln == zero) {
        float m[3];
        float t;
        float d;

        d = rc[0] * axis[0] + rc[1] * axis[1] + rc[2] * axis[2];
        d3[0] = rc[0] - d * axis[0];
        d3[1] = rc[1] - d * axis[1];
        d3[2] = rc[2] - d * axis[2];
        if (rs < d3[0] * d3[0] + d3[1] * d3[1] + d3[2] * d3[2]) {
            return 0;
        }
        if (intersection == 0 && normal == 0) {
            return 1;
        }
        m[0] = -axis[0];
        m[1] = -axis[1];
        m[2] = -axis[2];
        rc[0] = origin[0] - p1[0];
        rc[1] = origin[1] - p1[1];
        rc[2] = origin[2] - p1[2];
        t = rc[0] * m[0] + rc[1] * m[1] + rc[2] * m[2];
        if (HTLC_FABS(d) < HTLC_FABS(t)) {
            if (intersection) {
                intersection[0] = origin[0] - d * axis[0];
                intersection[1] = origin[1] - d * axis[1];
                intersection[2] = origin[2] - d * axis[2];
            }
            if (normal) {
                normal[0] = m[0];
                normal[1] = m[1];
                normal[2] = m[2];
            }
        } else {
            if (intersection) {
                intersection[0] = origin[0] - t * m[0];
                intersection[1] = origin[1] - t * m[1];
                intersection[2] = origin[2] - t * m[2];
            }
            if (normal) {
                normal[0] = axis[0];
                normal[1] = axis[1];
                normal[2] = axis[2];
            }
        }
        return 1;
    } else {
        float pin[3];
        float pout[3];
        float vin[3];
        float vout[3];
        float neg[3];
        float c[3];
        float dd;
        float t;
        float s;
        double sr;
        register float d0 __asm__("$f20");
        float d1;
        float d2;
        register float din __asm__("$f8");
        register float dout __asm__("$f0");
        register float d __asm__("$f8");
        float inv2;
        float rr;
        float n0;
        float n1;
        float n2;
        float r0;
        float r1;
        float r2;
        float axisX;
        float axisY;
        float axisZ;

        ln = one / ln;
        {
            register float x0 __asm__("$f0") = n[0];
            float x1 = n[1];
            register float x2 __asm__("$f2") = n[2];

            r0 = rc[0];
            r1 = rc[1];
            r2 = rc[2];
            n1 = x1 * ln;
            n0 = x0 * ln;
            n2 = x2 * ln;
        }
        n[1] = n1;
        n[0] = n0;
        n[2] = n2;
        {
            float m1 = r1 * n1;
            register float m0 __asm__("$f0") = r0 * n0;
            register float m2 __asm__("$f1") = r2 * n2;

            d = m0 + m1 + m2;
        }
        d = HTLC_FABS(d);
        dd = d * d;
        if (rs < dd) {
            return 0;
        }
        if (intersection == 0 && normal == 0) {
            return 1;
        }
        axisX = axis[0];
        axisY = axis[1];
        axisZ = axis[2];
        {
            register float o0 __asm__("$f0");
            float o1;
            register float o2 __asm__("$f3");
            float c0;
            float c1;
            register float c2 __asm__("$f4");

            register float ta __asm__("$f4");
            float tb;
            float tc;
            register float te __asm__("$f5");
            register float sq __asm__("$f12");

            o1 = n2 * axisX;
            ta = n2 * axisY;
            tb = n0 * axisZ;
            o0 = n1 * axisZ;
            o2 = n0 * axisY;
            o1 = o1 - tb;
            o0 = o0 - ta;
            tc = n1 * axisX;
            ta = r2 * axisY;
            o[1] = o1;
            c1 = r2 * axisX;
            o[0] = o0;
            te = r0 * axisZ;
            c0 = r1 * axisZ;
            o2 = o2 - tc;
            o0 = o0 * o0;
            o1 = o1 * o1;
            c0 = c0 - ta;
            o[2] = o2;
            c1 = c1 - te;
            c2 = r0 * axisY;
            te = r1 * axisX;
            o0 = o0 + o1;
            o2 = o2 * o2;
            c0 = c0 * n0;
            c2 = c2 - te;
            c1 = c1 * n1;
            sq = o0 + o2;
            c2 = c2 * n2;
            c0 = c0 + c1;
            c0 = c0 + c2;
            neg[0] = -axisX;
            neg[1] = -axisY;
            neg[2] = -axisZ;
            t = -c0 * ln;
            len = sqrtf(sq);
        }
        inv2 = one / len;
        o[0] *= inv2;
        o[1] *= inv2;
        o[2] *= inv2;
        rr = rs - dd;
        s = sqrt(rr) / (dir[0] * o[0] + dir[1] * o[1] + dir[2] * o[2]) >= 0
            ? HTLC_ARM : -HTLC_ARM;
        {
            float tin = t - s;
            float tout = t + s;
            float x = origin[0];
            float y = origin[1];
            float z = origin[2];
            register float q0 __asm__("$f3");
            float q1;
            register float q2 __asm__("$f2");
            float e0 = p1[0];
            float e1 = p1[1];
            float e2 = p1[2];
            float g0 = neg[0];
            float g1 = neg[1];
            float g2 = neg[2];

            q0 = x + tin * d0;
            q1 = y + tin * d1;
            q2 = z + tin * d2;
            pin[0] = q0;
            pin[1] = q1;
            pin[2] = q2;
            {
                float u1 = tout * d1;
                register float u0 __asm__("$f7") = tout * d0;

                q0 = q0 - e0;
                q1 = q1 - e1;
                y = y + u1;
                x = x + u0;
                vin[0] = q0;
                tout = tout * d2;
                vin[1] = q1;
                q2 = q2 - e2;
                pout[1] = y;
                pout[0] = x;
                z = z + tout;
                vin[2] = q2;
                pout[2] = z;
            }
            x = x - e0;
            y = y - e1;
            z = z - e2;
            vout[0] = x;
            vout[1] = y;
            vout[2] = z;
            q0 = q0 * g0;
            q1 = q1 * g1;
            q0 = q0 + q1;
            q2 = q2 * g2;
            x = x * g0;
            y = y * g1;
            din = q0 + q2;
            z = z * g2;
            x = x + y;
            dout = x + z;
        }
        {
            float zero1 = 0.0f;

            if (din < zero1 && dout < zero1) {
                return 0;
            }
        }
        {
            float i0 = pin[0];
            register float i1 __asm__("$f15") = pin[1];
            register float i2 __asm__("$f13") = pin[2];
            float b0 = axis[0];
            register float b1 __asm__("$f12") = axis[1];
            float b2 = axis[2];

            {
                register float baseX __asm__("$f0") = p0[0];
                register float baseY __asm__("$f6") = p0[1];
                register float baseZ __asm__("$f9") = p0[2];
                register float w0 __asm__("$f7") = i0 - baseX;
                register float w1 __asm__("$f8") = i1 - baseY;
                register float w2 __asm__("$f5") = i2 - baseZ;
                float h0 = pout[0] - baseX;
                float h1 = pout[1] - baseY;
                register float h2 __asm__("$f0");
                register float s4 __asm__("$f4");
                register float s1 __asm__("$f1");
                register float s6 __asm__("$f6");
                register float s5 __asm__("$f5");

                s4 = w0 * b0;
                s1 = w1 * b1;
                h2 = pout[2] - baseZ;
                s4 = s4 + s1;
                vin[2] = w2;
                s6 = w2 * b2;
                vin[1] = w1;
                vout[0] = h0;
                s1 = h0 * b0;
                vin[0] = w0;
                s5 = h1 * b1;
                vout[1] = h1;
                din = s4 + s6;
                vout[2] = h2;
                s1 = s1 + s5;
                h2 = h2 * b2;
                dout = s1 + h2;
            }
            {
                float zero2 = 0.0f;

                if (din < zero2 && dout < zero2) {
                    return 0;
                }
            }
            if (intersection) {
                intersection[0] = i0;
                intersection[1] = i1;
                intersection[2] = i2;
            }
            if (normal) {
                float baseZ = p0[2];
                float baseY = p0[1];
                register float baseX __asm__("$f1") = p0[0];

                c[2] = baseZ - din * b2;
                c[0] = baseX - din * b0;
                c[1] = baseY - din * b1;
                normal[2] = i2 - c[2];
                normal[0] = i0 - c[0];
                normal[1] = i1 - c[1];
                __asm__ volatile ("" : : "f" (b0), "f" (b1), "f" (b2), "f" (i0), "f" (i1), "f" (i2), "f" (din));
            }
        }
        return 1;
    }
}
/**
 * Tests a line against a sphere and gives the first intersection along the direction.
 * @behavior Solves the quadratic. Writes intersection and normal only on a hit; no other side
 *   effects.
 * @param origin Line start.
 * @param direction Line direction. MUST be unit length.
 * @param center Sphere centre.
 * @param radiusSquared Squared sphere radius.
 * @param intersection Receives the hit point. MAY be null.
 * @param normal Receives hit point minus centre, not normalized. MAY be null.
 * @return 1 on a hit, 0 otherwise.
 * @note A sphere behind the origin still counts as a hit, and a start inside the sphere reports the
 *   entry point behind the origin.
 */
int hitTestLineSphere(float origin[3], float direction[3], float center[3],
        float radiusSquared, float intersection[3], float normal[3]) {
    float offset[3];
    float point[3];
    float projection;
    float distanceSquared;
    float discriminant;

    offset[0] = origin[0] - center[0];
    offset[1] = origin[1] - center[1];
    offset[2] = origin[2] - center[2];
    projection = offset[0] * direction[0] + offset[1] * direction[1] + offset[2] * direction[2];
    distanceSquared = offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
    discriminant = projection * projection - (distanceSquared - radiusSquared);
    if (discriminant >= 0.0f) {
        if (intersection || normal) {
            float root, time;

            /* The square root needs two delay instructions before it. */
            
            root = sqrtf(discriminant);
            time = -projection - root;
            point[0] = origin[0] + time * direction[0];
            point[1] = origin[1] + time * direction[1];
            point[2] = origin[2] + time * direction[2];
            if (intersection) {
                intersection[0] = point[0];
                intersection[1] = point[1];
                intersection[2] = point[2];
            }
            if (normal) {
                normal[0] = point[0] - center[0];
                normal[1] = point[1] - center[1];
                normal[2] = point[2] - center[2];
            }
        }
        return 1;
    }
    return 0;
}
/**
 * Tests a ray against an axis aligned box with the candidate plane method and reports the entry
 * point and face.
 * @behavior A start inside the box hits at once. Otherwise picks the farthest entry plane and
 *   checks the other two axes. Writes coord and norm; coord may be partly written on a miss. No
 *   other side effects.
 * @param origin Ray start.
 * @param dir Ray direction. Any length; the distance is unlimited.
 * @param minB Minimum corner of the box.
 * @param maxB Maximum corner of the box.
 * @param coord Receives the hit point, or origin when it starts inside. MAY be null.
 * @param norm Receives the unit face normal. MAY be null. Not written for a start inside, and may
 *   be written on a miss.
 * @return 1 on a hit, 0 otherwise.
 */
int hitTestLineBox(float *origin, float *dir, float *minB, float *maxB, float *coord, float *norm) {
    int inside = 1;
    int quadrant[3];
    int i;
    int whichPlane;
    float maxT[3];
    float candidatePlane[3];
    float dummy[3];
    float *hit = coord ? coord : dummy;

    for (i = 0; i < 3; i++) {
        if (origin[i] < minB[i]) {
            quadrant[i] = 1;
            candidatePlane[i] = minB[i];
            inside = 0;
        } else if (origin[i] > maxB[i]) {
            quadrant[i] = 0;
            candidatePlane[i] = maxB[i];
            inside = 0;
        } else {
            quadrant[i] = 2;
        }
    }
    if (inside) {
        hit[0] = origin[0];
        hit[1] = origin[1];
        hit[2] = origin[2];
        return 1;
    }
    for (i = 0; i < 3; i++) {
        if (quadrant[i] != 2 && dir[i] != 0.0f) {
            maxT[i] = (candidatePlane[i] - origin[i]) / dir[i];
        } else {
            maxT[i] = -1.0f;
        }
    }
    whichPlane = 0;
    for (i = 1; i < 3; i++) {
        if (maxT[whichPlane] < maxT[i]) {
            whichPlane = i;
        }
    }
    if (maxT[whichPlane] < 0.0f) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (whichPlane != i) {
            hit[i] = origin[i] + maxT[whichPlane] * dir[i];
            if (hit[i] < minB[i] || hit[i] > maxB[i]) {
                return 0;
            }
        } else {
            hit[i] = candidatePlane[i];
            if (norm) {
                norm[0] = norm[1] = norm[2] = 0.0f;
                norm[i] = (candidatePlane[i] == minB[i]) ? -1.0f : 1.0f;
            }
        }
    }
    return 1;
}

/**
 * Finds the squared distance from a point to an infinite line.
 * @behavior Projects the point onto the line. Writes closest when non null; no other side effects.
 * @param pt Point.
 * @param lp Point on the line.
 * @param ld Direction of the line. MUST be unit length.
 * @param closest Receives the closest point on the line. MAY be null.
 * @return Squared distance.
 * @hazard A non unit ld is not detected and gives a wrong closest point and distance.
 */
float hitTestDistancePointToLineSquared(float *pt, float *lp, float *ld, float *closest) {
    float diff[3];
    float proj[3];
    float t;
    diff[0] = pt[0] - lp[0];
    diff[1] = pt[1] - lp[1];
    diff[2] = pt[2] - lp[2];
    t = diff[0] * ld[0] + diff[1] * ld[1] + diff[2] * ld[2];
    proj[0] = t * ld[0];
    proj[1] = t * ld[1];
    proj[2] = t * ld[2];
    if (closest) {
        closest[0] = lp[0] + proj[0];
        closest[1] = lp[1] + proj[1];
        closest[2] = lp[2] + proj[2];
    }
    diff[0] -= proj[0];
    diff[1] -= proj[1];
    diff[2] -= proj[2];
    return diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
}

/**
 * Finds the squared distance from a point to a segment, clamped to its end points.
 * @behavior Projects the point onto the segment. Writes closest when non null; no other side
 *   effects. A zero length segment measures to start.
 * @param point Point.
 * @param start Segment start.
 * @param end Segment end.
 * @param closest Receives the closest point on the segment. MAY be null.
 * @return Squared distance.
 */
float hitTestDistancePointToLineSegmentSquared(float point[3],
        float start[3], float end[3], float closest[3]) {
    float offset[3];
    float segment[3];
    float fraction;
    float lengthSquared;

    offset[0] = point[0] - start[0];
    offset[1] = point[1] - start[1];
    offset[2] = point[2] - start[2];
    segment[0] = end[0] - start[0];
    segment[1] = end[1] - start[1];
    segment[2] = end[2] - start[2];
    fraction = offset[0] * segment[0] + offset[1] * segment[1] + offset[2] * segment[2];

    if (fraction <= 0.0f) {
        fraction = 0.0f;
    } else {
        lengthSquared = segment[0] * segment[0] + segment[1] * segment[1] + segment[2] * segment[2];
        if (fraction >= lengthSquared) {
            fraction = 1.0f;
            offset[0] -= segment[0];
            offset[1] -= segment[1];
            offset[2] -= segment[2];
        } else {
            /* Keep the R5900 division out of the branch delay slot. */
            
            fraction /= lengthSquared;
            offset[0] -= fraction * segment[0];
            offset[1] -= fraction * segment[1];
            offset[2] -= fraction * segment[2];
        }
    }
    if (closest) {
        closest[0] = start[0] + fraction * segment[0];
        closest[1] = start[1] + fraction * segment[1];
        closest[2] = start[2] + fraction * segment[2];
    }
    return offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
}

/**
 * Finds where a segment comes closest to a plane and the signed distance there.
 * @behavior If both ends lie on one side, reports the end nearer the plane and its projection. If
 *   the segment crosses, reports the crossing point in both outputs. Writes segmentHit and planeHit
 *   when non null; no other side effects.
 * @param start Segment start.
 * @param end Segment end.
 * @param planePoint Point on the plane.
 * @param normal Plane normal. SHOULD be unit length so the distance and projection are true.
 * @param segmentHit Receives the point on the segment. MAY be null.
 * @param planeHit Receives the point on the plane. MAY be null.
 * @return Signed distance along normal of the reported end (negative behind the plane), or 0 when
 *   the segment crosses.
 */
float hitTestDistanceLineSegmentToPlane(float start[3], float end[3],
        float planePoint[3], float normal[3], float segmentHit[3],
        float planeHit[3]) {
    float endOffset[3];
    float hit[3];
    register float startZ __asm__("$f11") = start[2];
    float startDistance;
    float endDistance;
    int startClosest = 0;
    int endClosest = 0;

    startDistance = (start[0] - planePoint[0]) * normal[0]
                  + (start[1] - planePoint[1]) * normal[1]
                  + (startZ - planePoint[2]) * normal[2];
    endOffset[0] = end[0] - planePoint[0];
    endOffset[1] = end[1] - planePoint[1];
    endOffset[2] = end[2] - planePoint[2];
    endDistance = endOffset[0] * normal[0] + endOffset[1] * normal[1] + endOffset[2] * normal[2];
    if (startDistance <= 0.0f && endDistance <= 0.0f) {
        if (endDistance < startDistance) {
            startClosest = 1;
        } else {
            endClosest = 1;
        }
    } else if (startDistance >= 0.0f && endDistance >= 0.0f) {
        if (startDistance < endDistance) {
            startClosest = 1;
        } else {
            endClosest = 1;
        }
    }
    if (startClosest) {
        if (planeHit) {
            planeHit[0] = start[0] - startDistance * normal[0];
            planeHit[1] = start[1] - startDistance * normal[1];
            planeHit[2] = start[2] - startDistance * normal[2];
        }
        if (segmentHit) {
            segmentHit[0] = start[0];
            segmentHit[1] = start[1];
            segmentHit[2] = start[2];
        }
        return startDistance;
    }
    if (endClosest) {
        if (planeHit) {
            planeHit[0] = end[0] - endDistance * normal[0];
            planeHit[1] = end[1] - endDistance * normal[1];
            planeHit[2] = end[2] - endDistance * normal[2];
        }
        if (segmentHit) {
            segmentHit[0] = end[0];
            segmentHit[1] = end[1];
            segmentHit[2] = end[2];
        }
        return endDistance;
    }
    if (segmentHit || planeHit) {
        register float span __asm__("$f0");
        float startMagnitude;
        float zero = 0.0f;
        register float fraction __asm__("$f4");
        register float dx __asm__("$f0");
        register float dy __asm__("$f1");
        register float dz __asm__("$f2");
        float hitX;
        register float hitY __asm__("$f1");
        register float hitZ __asm__("$f0");

        span = startDistance;
        if (!(span >= zero)) {
            span = -span;
        }
        startMagnitude = startDistance >= zero ? startDistance : -startDistance;
        if (endDistance >= zero) {
            span += endDistance;
        } else {
            span -= endDistance;
        }
        fraction = startMagnitude / span;
        dx = end[0] - start[0];
        dy = end[1] - start[1];
        dz = end[2] - startZ;
        dx = fraction * dx;
        dy = fraction * dy;
        __asm__ ("" : "+f" (dz) : "f" (dx), "f" (dy));
        dz = fraction * dz;
        __asm__ ("" : "+f" (dx), "+f" (dy), "+f" (dz));
        hitX = start[0] + dx;
        __asm__ ("" : "+f" (dy) : "f" (hitX));
        hitY = start[1] + dy;
        __asm__ ("" : "+f" (dz) : "f" (hitY));
        hitZ = startZ + dz;
        __asm__ ("" : "+f" (hitX), "+f" (hitY), "+f" (hitZ));
        hit[0] = hitX;
        hit[1] = hitY;
        hit[2] = hitZ;
        if (planeHit) {
            planeHit[0] = hit[0];
            planeHit[1] = hit[1];
            planeHit[2] = hit[2];
        }
        if (segmentHit) {
            segmentHit[0] = hit[0];
            segmentHit[1] = hit[1];
            segmentHit[2] = hit[2];
        }
    }
    return 0.0f;
}
/* Eberly style segment/segment squared distance: float values, double literals (0.0, 1.0, 2.0, 1e-05),
 * so every compare with 0.0 and every 2.0*x term goes through fptodp/dpcmp/dpadd as in the original.
 * The three `t = -b1 / a11` tails stay separate C copies (register allocation needs them) and are merged
 * by post-reload cross jumping. Each copy starts with the same non-volatile asm on the same #line: it is
 * identical RTL, so cross jumping merges it, and as an asm it stops reorg from stealing the div.s into
 * the branch delay slots.
 * 1e-05: us-2.0 keeps it in this unit's .rodata (the literal replaces the rodata.s include); us-1.1 and
 * eu load the last word of mcard.c .rodata, named htssEps in the symbol table. */
#define HTSS_ABS(x) ((x) >= 0.0f ? (x) : -(x))
#if defined(VERSION_US_1_1) || defined(VERSION_EU)
/* load like a constant pool literal: one unsplit `ld` macro through $at */
#define HTSS_EPS ({ double e_; __asm__ volatile (".set noat\n\t.set noreorder\n\tlui\t$1,%%hi(htssEps)\n\tld\t%0,%%lo(htssEps)($1)\n\t.set reorder\n\t.set at" : "=r"(e_)); e_; })
#else
#define HTSS_EPS 1e-05
#endif
/**
 * Finds the squared distance between two segments and the closest point on each.
 * @behavior Minimizes the two parameter quadratic by region, with a separate path when the
 *   determinant is below 1e-5 (parallel). Writes segP0 and segP1 when non null; no other side
 *   effects.
 * @param p0 First segment start.
 * @param p1 First segment end.
 * @param q0 Second segment start.
 * @param q1 Second segment end.
 * @param segP0 Receives the closest point on the first segment. MAY be null.
 * @param segP1 Receives the closest point on the second segment. MAY be null.
 * @return Squared distance, as an absolute value.
 * @hazard A zero length first segment takes the parallel path and measures to q0 only, not to the
 *   second segment.
 * @note The double precision literals and repeated tails keep the original code. us-1.1 and eu load
 *   1e-05 from htssEps.
 */
float hitTestDistanceLineSegmentToLineSegmentSquared(float p0[3], float p1[3],
        float q0[3], float q1[3], float segP0[3], float segP1[3]) {
    float diff[3];
    float d0[3];
    float d1[3];
    float a00, a01, a11, b0, b1, c, det, s, t, sqr, tmp;

    diff[0] = p0[0] - q0[0];
    diff[1] = p0[1] - q0[1];
    diff[2] = p0[2] - q0[2];
    d0[0] = p1[0] - p0[0];
    d0[1] = p1[1] - p0[1];
    d0[2] = p1[2] - p0[2];
    d1[0] = q1[0] - q0[0];
    d1[1] = q1[1] - q0[1];
    d1[2] = q1[2] - q0[2];
    a00 = d0[0] * d0[0] + d0[1] * d0[1] + d0[2] * d0[2];
    a01 = -(d0[0] * d1[0] + d0[1] * d1[1] + d0[2] * d1[2]);
    a11 = d1[0] * d1[0] + d1[1] * d1[1] + d1[2] * d1[2];
    b0 = diff[0] * d0[0] + diff[1] * d0[1] + diff[2] * d0[2];
    c = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
    det = HTSS_ABS(a00 * a11 - a01 * a01);

    if (det >= HTSS_EPS) {
        b1 = -(diff[0] * d1[0] + diff[1] * d1[1] + diff[2] * d1[2]);
        s = a01 * b1 - a11 * b0;
        t = a01 * b0 - a00 * b1;
        if (s >= 0.0) {
            if (s <= det) {
                if (t >= 0.0) {
                    if (t <= det) {
                        /* region 0 */
                        float inv = 1.0 / det;

                        s *= inv;
                        t *= inv;
                        sqr = s * (a00 * s + a01 * t + 2.0 * b0) + t * (a01 * s + a11 * t + 2.0 * b1) + c;
                    } else {
                        /* region 3 */
                        t = 1.0f;
                        tmp = a01 + b0;
                        if (tmp >= 0.0) {
                            s = 0.0f;
                            sqr = a11 + 2.0 * b1 + c;
                        } else if (-tmp >= a00) {
                            s = 1.0f;
                            sqr = a00 + a11 + c + 2.0 * (b1 + tmp);
                        } else {
                            s = -tmp / a00;
                            sqr = tmp * s + a11 + 2.0 * b1 + c;
                        }
                    }
                } else {
                    /* region 7 */
                    t = 0.0f;
                    if (b0 >= 0.0) {
                        s = 0.0f;
                        sqr = c;
                    } else if (-b0 >= a00) {
                        s = 1.0f;
                        sqr = a00 + 2.0 * b0 + c;
                    } else {
                        s = -b0 / a00;
                        __asm__ volatile ("");
                        sqr = b0 * s + c;
                    }
                }
            } else {
                if (t >= 0.0) {
                    if (t <= det) {
                        /* region 1 */
                        s = 1.0f;
                        tmp = a01 + b1;
                        if (tmp >= 0.0) {
                            t = 0.0f;
                            sqr = a00 + 2.0 * b0 + c;
                        } else if (-tmp >= a11) {
                            t = 1.0f;
                            sqr = a00 + a11 + c + 2.0 * (b0 + tmp);
                        } else {
                            t = -tmp / a11;
                            sqr = tmp * t + a00 + 2.0 * b0 + c;
                        }
                    } else {
                        /* region 2 */
                        tmp = a01 + b0;
                        if (-tmp <= a00) {
                            t = 1.0f;
                            if (tmp >= 0.0) {
                                s = 0.0f;
                                sqr = a11 + 2.0 * b1 + c;
                            } else {
                                s = -tmp / a00;
                                sqr = tmp * s + a11 + 2.0 * b1 + c;
                            }
                        } else {
                            s = 1.0f;
                            tmp = a01 + b1;
                            if (tmp >= 0.0) {
                                t = 0.0f;
                                sqr = a00 + 2.0 * b0 + c;
                            } else if (-tmp >= a11) {
                                t = 1.0f;
                                sqr = a00 + a11 + c + 2.0 * (b0 + tmp);
                            } else {
                                t = -tmp / a11;
                                sqr = tmp * t + a00 + 2.0 * b0 + c;
                            }
                        }
                    }
                } else {
                    /* region 8 */
                    if (-b0 < a00) {
                        t = 0.0f;
                        if (b0 >= 0.0) {
                            s = 0.0f;
                            sqr = c;
                        } else {
                            s = -b0 / a00;
                            sqr = b0 * s + c;
                        }
                    } else {
                        s = 1.0f;
                        tmp = a01 + b1;
                        if (tmp >= 0.0) {
                            t = 0.0f;
                            sqr = a00 + 2.0 * b0 + c;
                        } else if (-tmp >= a11) {
                            t = 1.0f;
                            sqr = a00 + a11 + c + 2.0 * (b0 + tmp);
                        } else {
                            t = -tmp / a11;
                            sqr = tmp * t + a00 + 2.0 * b0 + c;
                        }
                    }
                }
            }
        } else {
            if (t >= 0.0) {
                if (t <= det) {
                    /* region 5 */
                    s = 0.0f;
                    if (b1 >= 0.0) {
                        t = 0.0f;
                        sqr = c;
                    } else if (-b1 >= a11) {
                        t = 1.0f;
                        sqr = a11 + 2.0 * b1 + c;
                    } else {
#line 5000
                        t = -b1 / a11;
                        sqr = b1 * t + c;
                    }
                } else {
                    /* region 4 */
                    tmp = a01 + b0;
                    if (tmp < 0.0) {
                        t = 1.0f;
                        if (-tmp >= a00) {
                            s = 1.0f;
                            sqr = a00 + a11 + c + 2.0 * (b1 + tmp);
                        } else {
                            s = -tmp / a00;
                            sqr = tmp * s + a11 + 2.0 * b1 + c;
                        }
                    } else {
                        s = 0.0f;
                        if (b1 >= 0.0) {
                            t = 0.0f;
                            sqr = c;
                        } else if (-b1 >= a11) {
                            t = 1.0f;
                            sqr = a11 + 2.0 * b1 + c;
                        } else {
#line 5000
                            t = -b1 / a11;
                            sqr = b1 * t + c;
                        }
                    }
                }
            } else {
                /* region 6 */
                if (b0 < 0.0) {
                    t = 0.0f;
                    if (-b0 >= a00) {
                        s = 1.0f;
                        sqr = a00 + 2.0 * b0 + c;
                    } else {
                        s = -b0 / a00;
                        sqr = b0 * s + c;
                    }
                } else {
                    s = 0.0f;
                    if (b1 >= 0.0) {
                        t = 0.0f;
                        sqr = c;
                    } else if (-b1 >= a11) {
                        t = 1.0f;
                        sqr = a11 + 2.0 * b1 + c;
                    } else {
#line 5000
                        __asm__ ("" : "+f"(a11));
                        t = -b1 / a11;
                        sqr = b1 * t + c;
                    }
                }
            }
        }
    } else {
        /* parallel segments */
        if (a01 > 0.0) {
            if (b0 >= 0.0) {
                t = 0.0f;
                s = 0.0f;
                sqr = c;
            } else if (-b0 <= a00) {
                t = 0.0f;
                s = -b0 / a00;
                __asm__ volatile ("");
                sqr = b0 * s + c;
            } else {
                b1 = -(diff[0] * d1[0] + diff[1] * d1[1] + diff[2] * d1[2]);
                tmp = a00 + b0;
                s = 1.0f;
                if (-tmp >= a01) {
                    t = 1.0f;
                    sqr = a00 + a11 + c + 2.0 * (a01 + b0 + b1);
                } else {
                    t = -tmp / a01;
                    sqr = a00 + 2.0 * b0 + c + t * (a11 * t + 2.0 * (a01 + b1));
                }
            }
        } else {
            if (-b0 >= a00) {
                t = 0.0f;
                s = 1.0f;
                sqr = a00 + 2.0 * b0 + c;
            } else if (b0 <= 0.0) {
                s = -b0 / a00;
                t = 0.0f;
                sqr = b0 * s + c;
            } else {
                b1 = -(diff[0] * d1[0] + diff[1] * d1[1] + diff[2] * d1[2]);
                s = 0.0f;
                if (b0 >= -a01) {
                    t = 1.0f;
                    sqr = a11 + 2.0 * b1 + c;
                } else {
                    t = -b0 / a01;
                    sqr = c + t * (2.0 * b1 + a11 * t);
                }
            }
        }
    }
    if (segP0) {
        segP0[0] = p0[0] + s * d0[0];
        segP0[1] = p0[1] + s * d0[1];
        segP0[2] = p0[2] + s * d0[2];
    }
    if (segP1) {
        segP1[0] = q0[0] + t * d1[0];
        segP1[1] = q0[1] + t * d1[1];
        segP1[2] = q0[2] + t * d1[2];
    }
    return HTSS_ABS(sqr);
}
