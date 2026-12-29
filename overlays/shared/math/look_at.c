#include "common.h"

#include "shared/battle/resident_api.h"
typedef int qword __attribute__((mode(TI)));

#include "look_at_vector.h"

extern Vec4Q_09414 g_look_at_up;

void mtx_look_at(float m[4][4], void *eye, void *at)
{
    float dir[4];
    float x[4];
    float y[4];
    float z[4];
    Vec4Q_09414 up = g_look_at_up;

    sceVu0SubVector(dir, at, eye);
    sceVu0Normalize(z, dir);
    sceVu0OuterProduct(x, &up, z);
    sceVu0OuterProduct(y, z, x);
    sceVu0Normalize(x, x);
    sceVu0Normalize(y, y);
    *(qword *)m[3] = 0;
    m[0][0] = x[0];
    m[0][1] = x[1];
    m[0][2] = x[2];
    m[0][3] = 0.0f;
    m[1][0] = y[0];
    m[1][1] = y[1];
    m[1][2] = y[2];
    m[1][3] = 0.0f;
    m[2][0] = z[0];
    m[2][1] = z[1];
    m[2][2] = z[2];
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}
