/* TimeSplitters (USA) v2.00, hittest/hittest.c. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

float sqrtf(float x);

#ifdef VERSION_US_2_0
__asm__(".include \"asm/data/hittest/hittest.c.0/rodata.s\"");
#endif
__asm__(".include \"asm/data/hittest/hittest.c.0/sdata.s\"");

__asm__(".pushsection .sdata,\"aw\",@progbits\n.set hittestBig, . - 4\n.popsection");
extern float hittestBig[];
float hittestSqrtf(float x) __asm__("sqrtf");

__asm__(".macro sqrt.s destination, source\n"
        ".ifc \\destination,$f0\n.word 0x460c0004\n.endif\n"
        ".ifc \\destination,$f1\n.word 0x460c0044\n.endif\n"
        ".ifc \\destination,$f2\n.word 0x460c0084\n.endif\n"
        ".ifc \\destination,$f3\n.word 0x460c00c4\n.endif\n"
        ".endm\n"
        ".macro mtc1 source, destination\n"
        ".ifc \\destination,$f0\n.word 0x44800000\n.endif\n"
        ".ifc \\destination,$f4\n.word 0x44802000\n.endif\n"
        ".endm");
float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm) {
    register float ex __asm__("$f2") = px - x1;
    register float ey __asm__("$f18") = py - y1;
    float cross = ey * dx - ex * dy;
    float dot, t;
    register float s __asm__("$f1");

    if (r < cross || r < -cross) {
        return hittestBig[0];
    }
    {
        register float lo __asm__("$f1") = r - cross;
        register float hi __asm__("$f3") = r + cross;
        register float a __asm__("$f2");
        register float b __asm__("$f0");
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
        register float n1 __asm__("$f0") = s * dy;
        register float q1 __asm__("$f2");
        register float n0 __asm__("$f1");
        register float q0 __asm__("$f3");
        register float sq1 __asm__("$f4");
        register float sq0 __asm__("$f2");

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
__asm__(".purgem sqrt.s\n.purgem mtc1");
float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);

__asm__(".macro sqrt.s destination, source\n"
        ".ifc \\destination,$f0\n.word 0x460c0004\n.endif\n"
        ".ifc \\destination,$f27\n.word 0x460c06c4\n.endif\n"
        ".endm\n"
        ".macro mtc1 source, destination\n"
        ".ifc \\destination,$f1\n.word 0x44800800\n.endif\n"
        ".ifc \\destination,$f2\n.word 0x44801000\n.endif\n"
        ".endm");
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
__asm__(".purgem sqrt.s\n.purgem mtc1");

float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);

/* GNU as uses the MIPS IV sqrt encoding and inserts an mtc1 delay here. */
__asm__(".macro sqrt.s destination, source\n"
        ".word 0x460c0004\n"
        ".endm\n"
        ".macro mtc1 source, destination\n"
        ".word 0x44800800\n"
        ".endm");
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
__asm__(".purgem mtc1\n.purgem sqrt.s");

int hittestBoxBox(float *min1, float *max1, float *min2, float *max2) {
    if (min1[0] > max2[0] || max1[0] < min2[0] ||
        min1[1] > max2[1] || max1[1] < min2[1] ||
        min1[2] > max2[2] || max1[2] < min2[2]) {
        return 0;
    }
    return 1;
}

int hittestLineBox(float *origin, float *direction, float *min, float *max) {
    register float dx __asm__("$f7");
    register float lx __asm__("$f3");
    register float hx __asm__("$f5");
    register float dy __asm__("$f4");
    register float ly __asm__("$f2");
    register float hy __asm__("$f1");
    register float a __asm__("$f6");
    register float b __asm__("$f0");
    register float c __asm__("$f9");
    register float d __asm__("$f8");
    register float nearN __asm__("$f10");
    register float nearD __asm__("$f6");
    register float farN __asm__("$f8");
    register float farD __asm__("$f7");
    register float dz __asm__("$f4");
    register float lz __asm__("$f1");
    register float hz __asm__("$f3");
    register float swap __asm__("$f0");

    {
        register float zero __asm__("$f4") = 0.0f;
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
        register float zero __asm__("$f6");
        register float o __asm__("$f2");
        register float hi __asm__("$f1");
        register float lo __asm__("$f0");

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
        register float zero __asm__("$f5") = 0.0f;
        register float o __asm__("$f2");
        register float hi __asm__("$f1");
        register float lo __asm__("$f0");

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

        register float u __asm__("$f0") = lz * nearD;

        if (t < u) {
            register float v __asm__("$f1") = lz * farD;
            register float w __asm__("$f0");

            __asm__("" : "+f" (farN) : "f" (v));
            w = farN * dz;

            if (w < v) {
fail:
                return 0;
            }
        } else {
            register float w __asm__("$f0") = hz * nearD;

            if (w < t) {
                return 0;
            }
        }
        return 1;
    }
}
int hittestLineTri(float *origin, float *dir, float *v0, float *v1, float *v2, float *hitOut, float *normalOut) {
    float e[3];
    float w[3];
    float n[3];
    float hit[3];
    float c0[3];
    float c1[3];
    float denom, d, t;

    e[0] = v1[0] - v0[0];
    e[1] = v1[1] - v0[1];
    e[2] = v1[2] - v0[2];
    w[0] = v2[0] - v0[0];
    w[1] = v2[1] - v0[1];
    w[2] = v2[2] - v0[2];
    n[0] = e[1] * w[2] - e[2] * w[1];
    n[1] = e[2] * w[0] - e[0] * w[2];
    n[2] = e[0] * w[1] - e[1] * w[0];
    denom = n[0] * dir[0] + n[1] * dir[1] + n[2] * dir[2];
    d = n[0] * v0[0] + n[1] * v0[1] + n[2] * v0[2];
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
    w[0] = v1[0] - hit[0];
    w[1] = v1[1] - hit[1];
    w[2] = v1[2] - hit[2];
    c0[0] = e[1] * w[2] - e[2] * w[1];
    c0[1] = e[2] * w[0] - e[0] * w[2];
    c0[2] = e[0] * w[1] - e[1] * w[0];
    e[0] = v2[0] - v1[0];
    e[1] = v2[1] - v1[1];
    e[2] = v2[2] - v1[2];
    w[0] = v2[0] - hit[0];
    w[1] = v2[1] - hit[1];
    w[2] = v2[2] - hit[2];
    c1[0] = e[1] * w[2] - e[2] * w[1];
    c1[1] = e[2] * w[0] - e[0] * w[2];
    c1[2] = e[0] * w[1] - e[1] * w[0];
    if (c0[0] * c1[0] + c0[1] * c1[1] + c0[2] * c1[2] < 0.0f) {
        return 0;
    }
    e[0] = v0[0] - v2[0];
    e[1] = v0[1] - v2[1];
    e[2] = v0[2] - v2[2];
    w[0] = v0[0] - hit[0];
    w[1] = v0[1] - hit[1];
    w[2] = v0[2] - hit[2];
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
__asm__(".include \"asm/fn/hittestLinePoly.s\"");
__asm__(".macro sqrt.s destination, source\n"
        ".ifc \\destination,$f0\n.word 0x460c0004\n.endif\n"
        ".ifc \\destination,$f1\n.word 0x460c0044\n.endif\n"
        ".ifc \\destination,$f2\n.word 0x460c0084\n.endif\n"
        ".ifc \\destination,$f3\n.word 0x460c00c4\n.endif\n"
        ".ifc \\destination,$f4\n.word 0x460c0104\n.endif\n"
        ".endm\n"
        ".macro mtc1 source, destination\n"
        ".ifc \\destination,$f0\n.word 0x44800000\n.endif\n"
        ".endm");
int hittestLineCyl(float *hit, float *normal, float cx, float cy0, float cz, float r, float h0,
        float dx0, float dy0, float dz0, float px0, float py0, float pz0) {
    register float dx __asm__("$f23") = dx0;
    register float dz __asm__("$f24") = dz0;
    register float px __asm__("$f30") = px0;
    register float pz __asm__("$f29") = pz0;
    register float py __asm__("$f28") = py0;
    register float h __asm__("$f31") = h0;
    register float cy __asm__("$f26") = cy0;
    register float dy __asm__("$f25") = dy0;
    register float ex __asm__("$f27") = px - cx;
    register float ez __asm__("$f22") = pz - cz;
    register float len __asm__("$f3") = sqrtf(dx * dx + dz * dz);
    register float inv __asm__("$f3");
    register float one __asm__("$f0") = 1.0f;
    register float ca __asm__("$f1") = ez * dx;
    register float cb __asm__("$f2") = ex * dz;
    float cross;
    float s;
    register float y __asm__("$f0");
    register float top __asm__("$f16");
    register float d __asm__("$f22");
    register float t1 __asm__("$f4");
    register float t2 __asm__("$f3");
    float m;
    int c1, c2;

    inv = one / len;
    cross = (ca - cb) * inv;

    if (r < cross || r < -cross) {
        return 0;
    }
    {
        register float lo __asm__("$f1") = r - cross;
        register float hi __asm__("$f4") = r + cross;
        register float da __asm__("$f2") = ez * dz;
        register float db __asm__("$f0") = ex * dx;

        d = (db + da) * -inv;
        s = sqrtf(hi * lo);
    }
    t1 = d - s;
    t2 = d + s;
    if (t1 < 0.0f) {
        if (r * r < t1 * t1 + cross * cross) {
            return 0;
        }
    }
    if (t2 < 0.0f) {
        if (r * r < t2 * t2 + cross * cross) {
            return 0;
        }
    }
    top = cy + h;
    m = t1 * dy;
    y = py + m;
    if (top < y) {
        c1 = 1;
    } else if (y < cy) {
        c1 = 3;
    } else {
        c1 = 2;
    }
    {
        register float m __asm__("$f0") = t2 * dy;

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
    register float hz __asm__("$f0") = t1 * dz; \
    register float hy __asm__("$f2"); \
    register float hx __asm__("$f1"); \
    register float nx __asm__("$f4"); \
    register float ny __asm__("$f3"); \
    register float nz __asm__("$f2"); \
    __asm__("mul.s %0,%1,%2" : "=f" (hx) : "f" (t1), "f" (dx), "f" (hz)); \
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
__asm__(".purgem sqrt.s\n.purgem mtc1");
__asm__(".include \"asm/fn/HitTestLineCylinder.s\"");
/* The R5900 and MIPS IV use different encodings for sqrt.s. */
__asm__(".macro sqrt.s destination, source\n"
        ".word 0x460c0104\n"
        ".endm");
int HitTestLineSphere(const float origin[3], const float direction[3], const float center[3],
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
            __asm__ volatile ("" : "+f" (discriminant));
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
__asm__(".purgem sqrt.s");
int HitTestLineBox(float *origin, float *dir, float *minB, float *maxB, float *coord, float *norm) {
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

float HitTestDistancePointToLineSquared(float *pt, float *lp, float *ld, float *closest) {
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

float HitTestDistancePointToLineSegmentSquared(const float point[3],
        const float start[3], const float end[3], float closest[3]) {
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
            __asm__ volatile ("");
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

/* On the R5900 the float compare can follow these zero moves immediately. */
__asm__(".macro mtc1 source, destination\n"
        ".ifnc \\source,$0\n.error \"unexpected plane zero source\"\n.endif\n"
        ".ifc \\destination,$f0\n.word 0x44800000\n.endif\n"
        ".ifc \\destination,$f1\n.word 0x44800800\n.endif\n"
        ".ifc \\destination,$f2\n.word 0x44801000\n.endif\n"
        ".ifc \\destination,$f3\n.word 0x44801800\n.endif\n"
        ".endm");
float HitTestDistanceLineSegmentToPlane(const float start[3], const float end[3],
        const float planePoint[3], const float normal[3], float segmentHit[3],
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
        register float startMagnitude __asm__("$f1");
        register float zero __asm__("$f3") = 0.0f;
        register float fraction __asm__("$f4");
        register float dx __asm__("$f0");
        register float dy __asm__("$f1");
        register float dz __asm__("$f2");
        register float hitX __asm__("$f4");
        register float hitY __asm__("$f1");
        register float hitZ __asm__("$f0");

        __asm__ ("mov.s %0,%1" : "=f" (span) : "f" (startDistance), "f" (zero));
        if (!(span >= zero)) {
            span = -span;
        }
        startMagnitude = startDistance >= zero ? startDistance : -startDistance;
        if (endDistance >= zero) {
            span += endDistance;
        } else {
            span -= endDistance;
        }
        __asm__ ("" : "+f" (span), "+f" (startMagnitude));
        fraction = startMagnitude / span;
        __asm__ ("" : "+f" (fraction));
        __asm__ ("" : "+f" (startZ) : "f" (fraction));
        dx = end[0] - start[0];
        dy = end[1] - start[1];
        dz = end[2] - startZ;
        __asm__ ("" : "+f" (dx), "+f" (dy), "+f" (dz));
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
__asm__(".purgem mtc1");
__asm__(".include \"asm/fn/HitTestDistanceLineSegmentToLineSegmentSquared.s\"");
__asm__("\t.pushsection .text,\"ax\",@progbits\n\t.p2align 3\n\t.popsection\n");
