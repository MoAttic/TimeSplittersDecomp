#ifndef HITTEST_H
#define HITTEST_H

float hittestMoveCircleToPoint(float x1, float y1, float r, float dx, float dy, float px, float py, float *norm);
int hittestBoxBox(float *min1, float *max1, float *min2, float *max2);
int hittestLineBox(float *origin, float *direction, float *min, float *max);
int hittestLineTri(float *origin, float *dir, float *triA, float *triB, float *triC, float *hitOut, float *normalOut);
int HitTestLineBox(float *origin, float *dir, float *minB, float *maxB, float *coord, float *norm);
float HitTestDistancePointToLineSquared(float *pt, float *lp, float *ld, float *closest);

#endif
