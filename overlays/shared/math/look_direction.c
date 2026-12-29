#include "common.h"

#include "shared/battle/resident_api.h"
typedef unsigned int u128 __attribute__((mode(TI)));

void mtx_look_dir(float (*dst)[4], float *dir)
{
    float x_axis[4];
    float y_axis[4];
    float z_axis[4];

    sceVu0Normalize(z_axis, dir);
    x_axis[0] = z_axis[2];
    x_axis[1] = 0.0f;
    x_axis[2] = -z_axis[0];
    sceVu0Normalize(x_axis, x_axis);
    sceVu0OuterProduct(y_axis, z_axis, x_axis);
    sceVu0Normalize(y_axis, y_axis);

    dst[0][0] = x_axis[0];
    dst[0][1] = x_axis[1];
    dst[0][2] = x_axis[2];
    dst[0][3] = 0.0f;
    dst[1][0] = y_axis[0];
    dst[1][1] = y_axis[1];
    dst[1][2] = y_axis[2];
    dst[1][3] = 0.0f;
    dst[2][0] = z_axis[0];
    dst[2][1] = z_axis[1];
    dst[2][2] = z_axis[2];
    dst[2][3] = 0.0f;
    *(u128 *)dst[3] = 0;
    dst[3][3] = 1.0f;
}
