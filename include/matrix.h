#ifndef MATRIX_H
#define MATRIX_H

void matrixRotX(float m[4][4], float ang);
void matrixRotY(float m[4][4], float ang);
void matrixRotZ(float m[4][4], float ang);
void matrixRotZXY(float m[4][4], float rx, float ry, float rz);
void matrixTransRotY(float m[4][4], float tx, float ty, float tz, float ry);
void matrixTransRotZXY(float m[4][4], float tx, float ty, float tz, float rx, float ry, float rz);
void matrixTrans(float m[4][4], float x, float y, float z);
void matrixSetTrans(float m[4][4], float x, float y, float z);
void matrixScale(float m[4][4], float s);
void matrixDoScaleX(float m[4][4], float s);
void matrixScaleSet(float m[4][4], float sx, float sy, float sz);
void matrixLook(float m[4][4], float px, float py, float pz, float dx, float dy, float dz, float ux, float uy, float uz);
void matrixLookAt(float m[4][4], float eye[3], float target[3], float up[3]);
void matrixPerspective(float m[4][4], float aspect, float fovy, float near, float far);
void matrixOrtho(float m[4][4], float l, float b, float r, float t, float n, float f);
void matrixVecMul(float m[4][4], float v[3]);
void matrixVecMulAligned(float m[4][4], float v[4]);
void matrixVec3Mul4(float m[4][4], float v[3], float out[4]);
void matrixVec3Mul4Aligned(float m[4][4], float v[4], float out[4]);
void matrixVecRot(float m[4][4], float v[3]);
void matrixVecRotAligned(float m[4][4], float v[4]);
void matrixVecTrans(float m[4][4], float v[3]);
void matrixPrintf(float m[4][4]);
void matrixToQuaternion(float *q, float m[4][4]);
void matrixToQuaternionNew(float *q, float m[4][4]);
void calInbetweenMatrix(float m1[4][4], float m2[4][4], float out[4][4], float t);
void matrixroll(float m[4][4], float *axis, float angle);
void matrixLerp(float m1[4][4], float m2[4][4], float out[4][4], float t);
void matrix2Euler(float m[4][4], float euler[3]);

#if defined(VERSION_US_2_0)
extern const int matrix_rodata_pad[4];
#endif
#endif
