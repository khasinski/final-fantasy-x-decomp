#include "common.h"

#include "ovl_resident.h"
typedef unsigned int u128 __attribute__((mode(TI)));

void ovl_09525_01b035d0(float (*dst)[4], float *dir)
{
    float v0[4];
    float v1[4];
    float v2[4];

    sceVu0Normalize(v2, dir);
    v0[0] = v2[2];
    v0[1] = 0.0f;
    v0[2] = -v2[0];
    sceVu0Normalize(v0, v0);
    sceVu0OuterProduct(v1, v2, v0);
    sceVu0Normalize(v1, v1);

    dst[0][0] = v0[0];
    dst[0][1] = v0[1];
    dst[0][2] = v0[2];
    dst[0][3] = 0.0f;
    dst[1][0] = v1[0];
    dst[1][1] = v1[1];
    dst[1][2] = v1[2];
    dst[1][3] = 0.0f;
    dst[2][0] = v2[0];
    dst[2][1] = v2[1];
    dst[2][2] = v2[2];
    dst[2][3] = 0.0f;
    *(u128 *)dst[3] = 0;
    dst[3][3] = 1.0f;
}
