#ifndef P9_OVERLAY_H
#define P9_OVERLAY_H

/* Package p9 (overlay families F8/F11/F9/F13): shared declarations. */

#include "common.h"

/* Resident sceVu0-style helpers (handwritten VU0 macro code in the main ELF). */
void sceVu0ApplyMatrix(float out[4], float m[4][4], float v[4]);        /* out = m * v */
void sceVu0MulMatrix(float dst[4][4], float a[4][4], float b[4][4]);  /* matrix multiply */
void sceVu0AddVector(float dst[4], float a[4], float b[4]);           /* dst = a + b */
void sceVu0UnitMatrix(float m[4][4]);                                  /* unit matrix */
void sceVu0RotMatrixZ(float dst[4][4], float src[4][4], float rz);     /* rotate about Z */
void sceVu0RotMatrixX(float dst[4][4], float src[4][4], float rx);     /* rotate about X */
void sceVu0RotMatrixY(float dst[4][4], float src[4][4], float ry);     /* rotate about Y */
void sceVu0InterVectorXYZ(float dst[4], float a[4], float b[4], float t);  /* a*t + b*(1-t) */
void sceVu0ScaleVectorXYZ(float dst[4], float src[4], float s);            /* dst.xyz = src.xyz * s */

/* Resident libm (soft-double sqrt, float atan2). */
double func_002E9290(double x);
float func_002E94A0(float y, float x);

/* Resident memset and the effect primitive submit used by the F11 motion code. */
void *func_002EF0D0(void *dst, int c, int n);
struct ShapeDrawParams;
void *op_shape_draw(void *prim, struct ShapeDrawParams *ctx);

#include "effect_camera.h"

#endif
