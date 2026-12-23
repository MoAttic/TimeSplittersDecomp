#ifndef HITTEST_H
#define HITTEST_H

float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);
int hittestBoxBox(float *min1, float *max1, float *min2, float *max2);
int hittestLineBox(float *origin, float *direction, float *min, float *max);
int hittestLineTri(float *origin, float *dir, float *triA, float *triB, float *triC, float *hitOut, float *normalOut);
int hitTestLineBox(float *origin, float *dir, float *minB, float *maxB, float *coord, float *norm);
float hitTestDistancePointToLineSquared(float *pt, float *lp, float *ld, float *closest);
float hittestMoveCircleToLine(float x, float y, float r, float dx, float dy, float ax, float ay, float bx, float by, float *norm);
float hittestMoveCircleToCircle(float x, float y, float radius, float dx, float dy, float otherX, float otherY, float otherRadius, float *normal);
int hittestLinePoly(float *origin, float *dir, float verts[][3], unsigned char *indices, int count, float *n, float *hitOut, float *normalOut);
int hitTestLineCylinder(float origin[3], float dir[3], float p0[3], float p1[3], float radiusSquared, float intersection[3], float normal[3]);
int hitTestLineSphere(float origin[3], float direction[3], float center[3], float radiusSquared, float intersection[3], float normal[3]);
float hitTestDistancePointToLineSegmentSquared(float point[3], float start[3], float end[3], float closest[3]);
float hitTestDistanceLineSegmentToPlane(float start[3], float end[3], float planePoint[3], float normal[3], float segmentHit[3], float planeHit[3]);
float hitTestDistanceLineSegmentToLineSegmentSquared(float p0[3], float p1[3], float q0[3], float q1[3], float segP0[3], float segP1[3]);

extern float hittestBig[];

#endif
