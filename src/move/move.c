#include "../../include/move.h" /* TimeSplitters (USA) v2.00, move/move.c. */
#include "../../include/types.h"
#include "../../include/lv.h"
#include "../../include/timer.h"

#include "../../include/move_layout.h"
#include "../../include/chr_layout.h"



int bgGetFloors(int room);











float moveFindFloorHeight(Floor **floors, int mask, float *pos, Floor **pfloor);
float propFindFloorHeightRoom(int room, float *pos, int *pflags, void **pprop);
int bgFloorBBIntersectionXZ(float *bb, int *rooms, int maxrooms);


#define MOVE_FLT_MAX 3.40282347e+38f

/* Starting heights and limits of the floor searches. */
float moveFloorMin[1] = { -MOVE_FLT_MAX };
float lastfloorheight = -MOVE_FLT_MAX;
float moveFloorConsts[3] __attribute__((section(".sdata"))) = { -MOVE_FLT_MAX, -MOVE_FLT_MAX, MOVE_FLT_MAX };

float s_HitNormFrac[2] __attribute__((section(".sbss")));

/**
 * Finds the height of the plane through three points at a horizontal position.
 *
 * @behavior Computes the plane normal from two edges and solves the plane for y. Changes nothing.
 * @param a First point as x, y, z.
 * @param b Second point as x, y, z.
 * @param c Third point as x, y, z.
 * @param x Position x.
 * @param z Position z.
 * @return The plane height at (x, z).
 * @hazard The points MUST NOT form a vertical or degenerate plane, which divides by zero.
 */
float calcfloorheight(float *a, float *b, float *c, float x, float z) {
    float ab[3];
    float bc[3];
    float ax = a[0];
    float ay = a[1];
    float az = a[2];
    float nx, ny, nz;
    int i;

    for (i = 0; i < 3; i++) {
        ab[i] = b[i] - a[i];
        bc[i] = c[i] - b[i];
    }
    nx = ab[1] * bc[2] - bc[1] * ab[2];
    ny = ab[2] * bc[0] - bc[2] * ab[0];
    nz = ab[0] * bc[1] - bc[0] * ab[1];
    return (nx * ax + ny * ay + nz * az - nx * x - nz * z) / ny;
}


/**
 * Tests whether a position lies inside a floor polygon seen from above.
 *
 * @behavior Counts edge crossings in the x, z plane. Changes nothing.
 * @param f Floor polygon with at least one vertex.
 * @param pos Position as x, y, z. y is ignored.
 * @param z Position z, used to classify the last vertex. Callers pass pos[2].
 * @return 1 when inside, else 0.
 */
static inline int moveInsideFloor(Floor *f, float *pos, float z) {
    unsigned int n = f->nverts;
    int inside = 0;
    FloorVert *prev = &f->verts[n - 1];
    int prevAbove = z <= prev->z;
    unsigned int j;
    for (j = 0; j < n; j++) {
        FloorVert *cur = &f->verts[j];
        int curAbove = pos[2] <= cur->z;
        if (prevAbove != curAbove) {
            if (((prev->x - cur->x) * (cur->z - pos[2]) >= (cur->x - pos[0]) * (prev->z - cur->z)) == curAbove) {
                inside = 1 - inside;
            }
        }
        prev = cur;
        prevAbove = curAbove;
    }
    return inside;
}

/**
 * Finds the highest floor under a position among a list of floor polygons.
 *
 * @behavior Skips floors whose nonzero layer bits miss mask. A floor with flag 0x10 is flat at the
 * height of its first vertex, others use the plane of their first three vertices. Keeps the highest
 * height below pos[1] whose polygon contains the position.
 * @param floors Null terminated array of floor pointers.
 * @param mask Layer bits. With 0, only floors with no layer bits are tested.
 * @param pos Position as x, y, z. Only floors below pos[1] count.
 * @param[out] pfloor Receives the chosen floor, or 0 when none. May be null.
 * @return The floor height, or the starting value when no floor is found: the word just below
 * lastfloorheight, -FLT_MAX in the built image.
 */
float moveFindFloorHeight(Floor **floors, int mask, float *pos, Floor **pfloor) {
    float best = moveFloorMin[0];
    Floor *bestfloor = 0;
    Floor *f;
    int i;
    for (i = 0; (f = floors[i]) != 0; i++) {
        if (f->mask != 0 && !(f->mask & mask)) {
            continue;
        }
        if ((f->flags & 0x10) && !(f->verts[0].y < pos[1])) {
            continue;
        }
        if (moveInsideFloor(f, pos, pos[2])) {
            float h;
            if (f->flags & 0x10) {
                h = f->verts[0].y;
            } else {
                h = calcfloorheight(&f->verts[0].x, &f->verts[1].x, &f->verts[2].x, pos[0], pos[2]);
            }
            if (h > best && h < pos[1]) {
                best = h;
                bestfloor = f;
            }
        }
    }
    if (pfloor) {
        *pfloor = bestfloor;
    }
    return best;
}

/**
 * Finds the highest floor under a position in one room, counting floors carried by props.
 *
 * @behavior Tests the room's floor list with the layer bits from its room definition, then
 * propFindFloorHeightRoom, and keeps the higher result.
 * @param room Room number, indexes roomprops.
 * @param pos Position as x, y, z.
 * @param[out] pflags Receives the chosen floor polygon pointer as an int, or 0 when none. May be null.
 * @param[out] pprop Receives the prop whose floor won, or 0 for a room floor. May be null.
 * @return The floor height, or a very low value when there is no floor.
 */
float moveFindFloorRoom(int room, float *pos, int *pflags, void **pprop) {
    int flags;
    int pflags2;
    void *prop;
    int floors = bgGetFloors(room);
    float h;
    float ph;
    flags = 0;
    h = moveFindFloorHeight((Floor **)floors, roomprops[room]->ob->flags, pos, (Floor **)&flags);
    ph = propFindFloorHeightRoom(room, pos, &pflags2, &prop);
    if (h < ph) {
        h = ph;
        flags = pflags2;
        if (pprop) {
            *pprop = prop;
        }
    } else if (pprop) {
        *pprop = 0;
    }
    if (pflags) {
        *pflags = flags;
    }
    return h;
}


int bgPortalCrossed(float *pos, float *dir, int room, int prev, int flags);

/**
 * Finds the room that holds a body standing at a position.
 *
 * @behavior Takes up to 20 rooms whose floor bounds overlap the body box, picks the highest floor
 * under pos[1] + height, then walks bgPortalCrossed from that floor point toward pos until no more
 * portals are crossed. Sets lastfloorheight to the floor height when the room is above 0.
 * @param pos Feet position as x, y, z.
 * @param height Height of the test point above pos.
 * @param rad Horizontal half size of the search box.
 * @return The room number, or 0 when no floor is found.
 */
int moveFindRoom(float *pos, float height, float rad) {
    float testpos[3];
    float bb[6];
    int rooms[24];
    float dir[3];
    float p[3];
    int i;
    int n;
    int room = 0;
    float best = moveFloorConsts[0];
    testpos[0] = pos[0];
    testpos[1] = pos[1] + height;
    testpos[2] = pos[2];
    bb[1] = pos[1];
    bb[0] = pos[0] - rad;
    bb[2] = pos[2] - rad;
    bb[3] = pos[0] + rad;
    bb[4] = pos[1] + height;
    bb[5] = pos[2] + rad;
    n = bgFloorBBIntersectionXZ(bb, rooms, 20);
    for (i = 0; i < n; i++) {
        float h = moveFindFloorRoom(rooms[i], testpos, 0, 0);
        if (h > best) {
            room = rooms[i];
            best = h;
        }
    }
    if (best != moveFloorConsts[0]) {
        int cur = room;
        int prev = 0;
        int next = 0;
        p[0] = pos[0];
        p[1] = best;
        p[2] = pos[2];
        dir[0] = pos[0] - p[0];
        dir[1] = pos[1] - p[1];
        dir[2] = pos[2] - p[2];
        if (cur) {
            do {
                next = bgPortalCrossed(p, dir, cur, prev, 0);
                prev = cur;
                cur = next;
            } while (next != prev);
        }
        room = next;
    }
    if (room > 0) {
        lastfloorheight = best;
    }
    return room;
}

/**
 * Finds the floor under a body across every room its box touches.
 *
 * @behavior Takes up to 20 rooms whose floor bounds overlap the box and keeps the highest
 * moveFindFloorRoom result below pos[1] + yoff. Changes nothing else.
 * @param pos Feet position as x, y, z.
 * @param[out] pflags Receives the floor polygon pointer as an int, or 0. May be null.
 * @param[out] pprop Receives the prop that carries the floor, or 0. May be null.
 * @param yoff Height of the test point above pos.
 * @param rad Horizontal half size of the search box.
 * @return The floor height, or -1.0 when no floor is found.
 */
float moveFindFloor(float *pos, int *pflags, void **pprop, float yoff, float rad) {
    float testpos[3];
    float bb[6];
    int rooms[24];
    int i;
    int bestflags = 0;
    void *bestprop = 0;
    float best = moveLastfloorheight[2];
    int n;
    bb[0] = pos[0] - rad;
    bb[3] = pos[0] + rad;
    bb[1] = pos[1];
    bb[4] = pos[1] + yoff;
    bb[2] = pos[2] - rad;
    bb[5] = pos[2] + rad;
    n = bgFloorBBIntersectionXZ(bb, rooms, 20);
    testpos[0] = pos[0];
    testpos[1] = pos[1] + yoff;
    testpos[2] = pos[2];
    for (i = 0; i < n; i++) {
        int fl = 0;
        void *pr = 0;
        float h = moveFindFloorRoom(rooms[i], testpos, &fl, &pr);
        if (h > best) {
            best = h;
            bestflags = fl;
            bestprop = pr;
        }
    }
    if (pflags) *pflags = bestflags;
    if (pprop) *pprop = bestprop;
    return bestflags ? best : -1.0f;
}

float sqrtf(float x);

/**
 * Measures the squared horizontal distance from a position to the front of a wall segment.
 *
 * @behavior Projects the position on the segment from wall words 1 and 3 to words 5 and 7, clamped to
 * its ends. Writes normal only when the result is below limit.
 * @param pos Position as x, y, z. y is ignored.
 * @param wall Wall record as floats.
 * @param height Not read.
 * @param[out] normal Receives the unit wall normal as x, z. May be null.
 * @param limit Squared distance below which normal is written.
 * @return The squared distance, or FLT_MAX when the position is behind the wall.
 * @hazard A zero length wall with normal requested divides by zero.
 */
float distFromWallSq(float *pos, float *wall, float height, float *normal, float limit) {
    float delta[2], edge[2];
    float dot, lengthSq, distSq;

    edge[0] = wall[5] - wall[1];
    delta[0] = pos[0] - wall[1];
    delta[1] = pos[2] - wall[3];
    edge[1] = wall[7] - wall[3];
    if (edge[1] * delta[0] + -edge[0] * delta[1] < 0.0f) {
        return moveLastfloorheight[3];
    }
    dot = delta[0] * edge[0] + delta[1] * edge[1];
    lengthSq = edge[0] * edge[0] + edge[1] * edge[1];
    if (dot > 0.0f) {
        if (dot >= lengthSq) {
            delta[0] -= edge[0];
            delta[1] -= edge[1];
        } else {
            dot /= lengthSq;
            delta[0] -= dot * edge[0];
            delta[1] -= dot * edge[1];
        }
    }
    distSq = delta[0] * delta[0] + delta[1] * delta[1];
    if (normal && distSq < limit) {
        float length = sqrtf(lengthSq);
        normal[0] = edge[1] / length;
        normal[1] = -edge[0] / length;
    }
    return distSq;
}
float hittestMoveCircleToLine(float x, float z, float r, float dx, float dz,
                             float ax, float az, float bx, float bz, float *normal);

/**
 * Sweeps a circular body against a wall list and reports the first hit and the closest overlap.
 *
 * @behavior Walls with nonzero layer bits must share one with mask. With a zero move it measures
 * overlap with walls around the body. Otherwise it sweeps walls overlapping bounds, keeps the smallest
 * hit fraction and tracks the closest wall within the radius. Writes only the non null outputs.
 * @param walls Null terminated array of wall records.
 * @param mask Layer bits.
 * @param bounds Box of the whole move as min x, y, z then max x, y, z.
 * @param pos Start position as x, y, z.
 * @param radius Body radius.
 * @param height Body height.
 * @param move Displacement as x, z.
 * @param[out] fraction Fraction of the move before the first hit, 1.0 when none.
 * @param[out] normal Normal x, z of the wall hit. Valid only when fraction is below 1.
 * @param[out] distance Distance to the closest overlapping wall, or radius when none.
 * @param[out] nearest Normal x, z of that closest wall. Valid only when distance is below radius.
 * @note Quirk: in a sweep, a wall whose fraction is at most 1 but not below the best so far is not
 * checked for overlap.
 */
void moveTestWall(float **walls, int mask, float *bounds, float *pos, float radius, float height,
                  float *move, float *fraction, float *normal,
                  float *distance, float *nearest) {
    float hit[2], close[2], box[6];
    float best = 1.0f;
    float limit = radius * radius;
    float *wall;
    int i;
    for (i = 0; (wall = walls[i]) != 0; i++) {
        if (!*(u16 *)wall || (*(u16 *)wall & mask)) {
            if (wall[1] < wall[5]) {
                box[0] = wall[1];
                box[3] = wall[5];
            } else {
                box[0] = wall[5];
                box[3] = wall[1];
            }
            box[1] = wall[2];
            box[4] = wall[4];
            if (wall[3] < wall[7]) {
                box[2] = wall[3];
                box[5] = wall[7];
            } else {
                box[2] = wall[7];
                box[5] = wall[3];
            }
            if (move[0] == 0.0f && move[1] == 0.0f) {
                if (box[0] < pos[0] + radius && pos[0] - radius < box[3] &&
                    box[1] < pos[1] + height && pos[1] < box[4] &&
                    box[2] < pos[2] + radius && pos[2] - radius < box[5]) {
                    float n[2];
                    float d = distFromWallSq(pos, wall, height, n, limit);
                    if (d < limit) {
                        limit = d;
                        close[0] = n[0];
                        close[1] = n[1];
                    }
                }
            } else if (bounds[3] > box[0] && bounds[0] < box[3] &&
                       bounds[4] > box[1] && bounds[1] < box[4] &&
                       bounds[5] > box[2] && bounds[2] < box[5]) {
                float n[2];
                float t = hittestMoveCircleToLine(pos[0], pos[2], radius, move[0], move[1],
                                                  wall[1], wall[3], wall[5], wall[7], n);
                if (t > 1.0f) {
                    float m[2];
                    float d = distFromWallSq(pos, wall, height, m, limit);
                    if (d < limit) {
                        limit = d;
                        close[0] = m[0];
                        close[1] = m[1];
                    }
                } else if (t < best) {
                    float m[2];
                    float d = distFromWallSq(pos, wall, height, m, limit);
                    best = t;
                    hit[0] = n[0];
                    hit[1] = n[1];
                    if (d < limit) {
                        limit = d;
                        close[0] = m[0];
                        close[1] = m[1];
                    }
                }
            }
        }
    }
    if (fraction) *fraction = best;
    if (normal) {
        normal[0] = hit[0];
        normal[1] = hit[1];
    }
    if (distance) *distance = sqrtf(limit);
    if (nearest) {
        nearest[0] = close[0];
        nearest[1] = close[1];
    }
}

int bgWallBBIntersection(float *, int *, int);
void *bgGetWalls(int);
int propMoveTestRoom(int, int, float *, float *, float, float, float *, float *, float *, float *, float *, int);
void bgGlassMoveTestRoom(int, int, float *, float *, float, float);

/**
 * Moves a character toward a target, stopping at walls and props and settling it on the floor.
 *
 * @behavior Tests walls and props between from and to. Always writes to when blocked, and out when
 * given, slid along what was hit. Sets the height from the floor, the chr's part and hit fields and
 * s_HitNormFrac. With update set, also writes the chr's blocked, floor, room and prop and breaks glass.
 * @param id Index into chrinfo.
 * @param from Start position as x, y, z.
 * @param[in,out] to Wanted position. Receives the stopping position.
 * @param height Body height.
 * @param radius Body radius.
 * @param[out] out Receives the slid position, or null to stop without sliding.
 * @param[out] room Receives the floor value moveFindFloor gives in pflags. May be null.
 * @param update Nonzero to commit the result to the character.
 * @return Bits: 1 final height set by the floor, 2 blocked, 4 swept hit, 8 overlapping an obstacle.
 * @hazard With no swept hit, s_HitNormFrac receives an uninitialised stack value.
 */
int moveTest(int id, float *from, float *to, float height, float radius, float *out, int *room, int update) {
    float move[2], bounds[6], hit[2];
    int rooms[20];
    float scratch[2]; /* Preserve the original stack slot between rooms and normals. */
    float close[2], wn[2], wc[2], pn[2], pc[2], slide[2], push[2];
    float wt, wd, pt, pd;
    int flags;
    void *prop;
    float y = from[1], target = to[1];
    float best = 1, distance = radius;
    int i, count, result = 0;
    CnChr *chr = &chrinfo[id];
    int moving, part;
    float *dest;
    part = -1;
    moving = 1;
    if (!chr->blocked && to[0] == from[0] && target == y && to[2] == from[2]) moving = 0;
    move[0] = to[0] - from[0];
    move[1] = to[2] - from[2];
    if (from[0] < to[0]) {
        bounds[0] = from[0] - radius;
        bounds[3] = to[0] + radius;
    } else {
        bounds[0] = to[0] - radius;
        bounds[3] = from[0] + radius;
    }
    bounds[1] = y;
    bounds[4] = y + height;
    if (from[2] < to[2]) {
        bounds[2] = from[2] - radius;
        bounds[5] = to[2] + radius;
    } else {
        bounds[2] = to[2] - radius;
        bounds[5] = from[2] + radius;
    }
    if (moving) {
        count = bgWallBBIntersection(bounds, rooms, 20);
        for (i = 0; i < count; i++) {
            float **walls = bgGetWalls(rooms[i]);
            moveTestWall(walls, roomprops[rooms[i]]->ob->flags, bounds, from, radius, height, move, &wt, wn, &wd, wc);
            if (wd < distance) {
                distance = wd;
                close[0] = wc[0];
                close[1] = wc[1];
            }
            if (wt < best) {
                best = wt;
                hit[0] = wn[0];
                hit[1] = wn[1];
            }
        }
    }
    count = bgFloorBBIntersectionXZ(bounds, rooms, 20);
    for (i = 0; i < count; i++) {
        int p;
        if (moving) {
            p = propMoveTestRoom(id, rooms[i], bounds, from, radius, height, move, &pt, pn, &pd, pc, 0);
            if (pd < distance) {
                distance = pd;
                close[0] = pc[0];
                close[1] = pc[1];
            }
            if (pt < best) {
                best = pt;
                hit[0] = pn[0];
                hit[1] = pn[1];
                part = p;
            }
        }
        p = propMoveTestRoom(id, rooms[i], bounds, from, radius, height, move, &pt, pn, &pd, pc, 1);
        if (pd < distance) {
            distance = pd;
            close[0] = pc[0];
            close[1] = pc[1];
        }
        if (pt < best) {
            best = pt;
            hit[0] = pn[0];
            hit[1] = pn[1];
            part = p;
        }
    }
    if (best < 1 || distance < radius) {
        result = 2;
        if (update) chr->blocked = 1;
        if (best < 1) result |= 4;
        if (distance < radius) result |= 8;
        if (out) {
            int adjust = 1;
            if ((result & 12) == 8 && move[0]*close[0] + move[1]*close[1] < 0) {
                hit[0] = close[0];
                hit[1] = close[1];
                best = 0;
            }
            if (result & 12) {
                float dot, length;
                slide[0] = hit[1];
                slide[1] = -hit[0];
                dot = move[0]*slide[0] + move[1]*slide[1];
                if (dot < 0) {
                    slide[0] = -slide[0];
                    slide[1] = -slide[1];
                    dot = -dot;
                }
                length = slide[0]*slide[0] + slide[1]*slide[1];
                if (length > 0) {
                    float scale = (1 - best)*dot/length;
                    slide[0] *= scale;
                    slide[1] *= scale;
                } else {
                    slide[0] = slide[1] = 0;
                }
            } else {
                slide[0] = slide[1] = 0;
            }
            if ((result & 12) == 12 && hit[0]*close[0] + hit[1]*close[1] <= 0) {
                if (slide[0]*close[0] + slide[1]*close[1] <= 0) {
                    to[0] = out[0] = from[0];
                    to[1] = out[1] = from[1];
                    to[2] = out[2] = from[2];
                    adjust = 0;
                } else {
                    push[0] = push[1] = 0;
                }
            } else if (result & 8) {
#ifdef VERSION_EU
                float scale = (radius - distance) / radius * 4 * updateframesf / 50.0f + 0.005f;
#else
                float scale = (radius - distance) / radius * 4 * updateframesf / 60.0f + 0.005f;
#endif
                push[0] = scale * close[0];
                push[1] = scale * close[1];
                if (move[0]*close[0] + move[1]*close[1] < 0) best = 0;
            } else {
                push[0] = push[1] = 0;
            }
            if (adjust) {
                if (result & 4) {
                    to[0] = from[0] + best*move[0] + hit[0]*0.001f + push[0];
                    to[1] = from[1];
                    to[2] = from[2] + best*move[1] + hit[1]*0.001f + push[1];
                } else {
                    to[0] = from[0] + best*move[0] + push[0];
                    to[1] = from[1];
                    to[2] = from[2] + best*move[1] + push[1];
                }
                moveTest(id, from, to, height, radius, 0, 0, 0);
                out[0] = to[0] + slide[0];
                out[1] = to[1];
                out[2] = to[2] + slide[1];
            }
        } else if (((result & 12) == 12 && hit[0]*close[0] + hit[1]*close[1] <= 0) ||
                   ((result & 8) && move[0]*close[0] + move[1]*close[1] < 0)) {
            to[0] = from[0];
            to[1] = from[1];
            to[2] = from[2];
        } else {
            to[0] = from[0] + best*move[0];
            to[1] = from[1];
            to[2] = from[2] + best*move[1];
        }
    } else {
        if (update) chr->blocked = 0;
        if (out) {
            out[0] = to[0];
            out[1] = to[1];
            out[2] = to[2];
        }
    }
    if (moving && update) {
        for (i = 0; i < count; i++) bgGlassMoveTestRoom(id, rooms[i], from, to, height, radius);
    }
    dest = out ? out : to;
    moving = 1;
    if (dest[0] == from[0] && dest[2] == from[2]) moving = 0;
    if (!moving && chr->floorHeight <= from[1]) {
        dest[1] = chr->floorHeight;
        if (room) *room = chr->stamp;
        if (dest[1] < target) dest[1] = target;
        else result |= 1;
    } else {
        dest[1] = y;
        dest[1] = moveFindFloor(dest, &flags, &prop, 1.01f, radius);
        if (update) {
            chr->floorHeight = dest[1];
            chr->stamp = flags;
            chr->floor = prop;
        }
        if (room) *room = flags;
        if (dest[1] < target) dest[1] = target;
        else result |= 1;
    }
    s_HitNormFrac[0] = hit[0];
    s_HitNormFrac[1] = hit[1];
    if (part >= 0) {
        chr->attacker = part;
        chr->hitMarker = 1;
    } else chr->hitMarker = 0;
    return result;
}

/**
 * Puts back the hit and part of a character when a later movement pass cleared them.
 * @behavior Writes hit and part into the character only when hit is nonzero and the character's hit
 * is zero.
 * @param[in,out] chr Character record to restore.
 * @param hit Hit flag saved after the first pass.
 * @param part Part saved with that hit.
 */
static inline void moveKeepHit(CnChr *chr, int hit, int part) {
    if (hit && !chr->hitMarker) {
        chr->hitMarker = hit;
        chr->attacker = part;
    }
}

/**
 * Moves a character with extra sliding passes so players glide along walls and do not jitter.
 *
 * @behavior Calls moveTest and writes the slid result to to. Characters with id at or above
 * lvnumplayers get one recheck. Players may get further slide passes, and a move shorter than a small
 * threshold is undone, restoring the previous floor and room when the room was nonzero. Keeps the
 * first test's hit and part when later passes clear them.
 * @param id Index into chrinfo. Ids below lvnumplayers are players.
 * @param from Start position as x, y, z.
 * @param[in,out] to Wanted position. Receives the final position.
 * @param[out] room Receives the floor value of the last test or the restored one. May be null.
 * @param mask Forwarded to moveTest as its update flag.
 * @param radius Forwarded to moveTest as the body height.
 * @param height Forwarded to moveTest as the body radius.
 * @return The moveTest bits of the last pass, with bit 1 added when a restored floor sets the height.
 * @note The names radius and height are the reverse of their use: enemy callers pass 1.8 as radius
 * and the body radius as height.
 */
int moveTestDoSlide(int id, float *from, float *to, int *room, int mask, float radius, float height) {
    float a[3], b[3], normal[2], dir[2], dest[3], delta[2], slide[2], remain[2];
    CnChr *chr = &chrinfo[id];
    float oldfloor = chr->floorHeight;
    int oldroom = chr->stamp;
    float oldy = to[1];
    int result;
    int hit;
    int wall = 0, part, moved = 0;
    float dx, dz, limit;
    dir[0] = to[0] - from[0];
    dir[1] = to[2] - from[2];
    dest[0] = to[0];
    dest[1] = to[1];
    dest[2] = to[2];
    result = moveTest(id, from, to, radius, height, a, room, mask);
    hit = chr->hitMarker;
    part = chr->attacker;
    if (id >= lvnumplayers) {
        if ((result & 2) && (to[0] != a[0] || to[2] != a[2])) {
            result = moveTest(id, to, a, radius, height, 0, room, mask);
        }
        to[0] = a[0];
        to[1] = a[1];
        to[2] = a[2];
        moveKeepHit(chr, hit, part);
        return result;
    } else {
        if ((result & 2) && (to[0] != a[0] || to[2] != a[2])) {
            if (result & 4) {
                wall = 1;
                normal[0] = s_HitNormFrac[0];
                normal[1] = s_HitNormFrac[1];
            }
            delta[0] = a[0] - to[0];
            delta[1] = a[2] - to[2];
            if (dir[0]*delta[0] + dir[1]*delta[1] > 0.0f) {
                result = moveTest(id, to, a, radius, height, b, room, mask);
                if ((result & 2) && (a[0] != b[0] || a[2] != b[2])) {
                    slide[0] = b[0] - a[0];
                    slide[1] = b[2] - a[2];
                    if (dir[0]*slide[0] + dir[1]*slide[1] > 0.0f) {
                        float scale = 1.0f / sqrtf(slide[0]*slide[0] + slide[1]*slide[1]);
                        float t;
                        slide[0] *= scale;
                        slide[1] *= scale;
                        remain[0] = dest[0] - a[0];
                        remain[1] = dest[2] - a[2];
                        t = remain[0]*slide[0] + remain[1]*slide[1];
                        if (t > 0.0f) {
                            b[0] = a[0] + t*slide[0];
                            b[2] = a[2] + t*slide[1];
                            moved = 1;
                            result = moveTest(id, a, b, radius, height, 0, room, mask);
                            a[0] = b[0];
                            a[1] = b[1];
                            a[2] = b[2];
                        }
                    }
                }
            }
        }
        to[0] = a[0];
        to[1] = a[1];
        to[2] = a[2];
        dx = from[0] - to[0];
        dz = from[2] - to[2];
        if ((result & 4) && wall && normal[0]*s_HitNormFrac[0] + normal[1]*s_HitNormFrac[1] < 0.9f)
            limit = 0.0001f;
        else limit = moved ? 0.000001f : 0.00001f;
        if (dx*dx + dz*dz < limit) {
            to[0] = from[0];
            to[1] = from[1];
            to[2] = from[2];
            if (oldroom) {
                chr->floorHeight = oldfloor;
                to[1] = oldfloor;
                chr->stamp = oldroom;
                if (room) *room = oldroom;
                if (to[1] < oldy) to[1] = oldy;
                else result |= 1;
            }
        }
    }
    moveKeepHit(chr, hit, part);
    return result;
}


void *memdbAlloc(int size);
void dlSetClipTag(int id);
float sinf(float angle);
float cosf(float angle);

/**
 * Queues a debug drawing of an upright eight sided cylinder.
 *
 * @behavior Allocates 784 bytes with memdbAlloc, links them into the display list through gfxtag, and
 * writes GIF tags, 32 vertices, 32 colors and a VU program start between two dlSetClipTag calls.
 * @param x Center x.
 * @param y Base height.
 * @param z Center z.
 * @param height Height above the base.
 * @param radius Cylinder radius.
 */
void moveCylGfx(float x, float y, float z, float height, float radius) {
    u32 *p = memdbAlloc(784);
    int i;
    dlSetClipTag(0);
    gfxtag->id = 48;
    gfxtag->next = p;
    gfxtag->qwc = 49;
    gfxtag++;
    *p++ = 0x6c088000;
    for (i = 0; i < 8; i++) {
        *p++ = i == 7 ? 0x8004 : 4;
        *p++ = 0x30264000;
        *p++ = 1042;
        *p++ = 0;
    }
    *p++ = 0x6c208018;
    for (i = 0; i < 8; i++) {
        float a = i * 360.0f / 8.0f * 3.14159265f / 180.0f;
        float sx = sinf(a);
        float cz = cosf(a);
        float b = (i + 1) * 360.0f / 8.0f * 3.14159265f / 180.0f;
        float tx = sinf(b);
        float dz = cosf(b);
        *(float *)p++ = x + sx * radius;
        *(float *)p++ = y;
        *(float *)p++ = z + cz * radius;
        *(float *)p++ = 1.0f;
        *(float *)p++ = x + sx * radius;
        *(float *)p++ = y + height;
        *(float *)p++ = z + cz * radius;
        *(float *)p++ = 1.0f;
        *(float *)p++ = x + tx * radius;
        *(float *)p++ = y;
        *(float *)p++ = z + dz * radius;
        *(float *)p++ = 1.0f;
        *(float *)p++ = x + tx * radius;
        *(float *)p++ = y + height;
        *(float *)p++ = z + dz * radius;
        *(float *)p++ = 1.0f;
    }
    *p++ = 0x6e20c058;
    for (i = 0; i < 8; i++) {
        u32 b, colour;
        u32 a = (i & 1) ? 0x80ff0000 : 0x80000000;
        b = (i & 2) ? a | 0xff00 : a;
        colour = (i & 4) ? b | 0xff : b;
        *p++ = colour;
        *p++ = colour;
        *p++ = colour;
        *p++ = colour;
    }
    *p = 0x14000000;
    dlSetClipTag(1);
}
