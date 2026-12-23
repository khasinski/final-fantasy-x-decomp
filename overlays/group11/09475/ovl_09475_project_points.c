#include "vu0_overlay.h"

void func_01B019C0(float *matrix, float *src, float *dst, int n)
{
    OVL_PROJECT_POINTS_KEEP_W(matrix, src, dst, n);
}
