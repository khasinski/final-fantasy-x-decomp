#include "common.h"

extern void sceVu0ScaleVectorXYZ(float (*dst)[4], float (*src)[4], float s);

void mtx_scale_3x3_100(float (*dst)[4], float (*src)[4])
{
    sceVu0ScaleVectorXYZ(dst, src, 100.0f);
    sceVu0ScaleVectorXYZ(dst + 1, src + 1, 100.0f);
    sceVu0ScaleVectorXYZ(dst + 2, src + 2, 100.0f);
}
