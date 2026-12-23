#ifndef QUATERNION_H
#define QUATERNION_H

void rotx2fquat(float *q, float ang);
void roty2fquat(float *q, float ang);
void rotz2fquat(float *q, float ang);
void rot2fquat(float *rot, float *q);
void quaternionToMatrix(float m[4][4], float *q);
void quaternionSlerp(float *q1, float *q2, float *out, float t);
void quaternionSlerp2(float *q1, float *q2, float *out, float t);
void quaternionLerp(float *q1, float *q2, float *out, float t);
void quaternionMul(float *out, float *q1, float *q2);
void quaternionInvert(float *out, float *in);
void quaternionNormalise(float *q);

#endif
