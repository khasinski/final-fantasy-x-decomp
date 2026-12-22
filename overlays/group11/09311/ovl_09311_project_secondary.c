#include "vu0_overlay.h"

/* The matrix is in vf1-vf4 on entry. */
void func_01B00BE0(float *src, float *dst, int n, float *secondary, float *matrix)
{
    OVL_PROJECT_POINTS_BOTH(src, dst, n, secondary, matrix);
}
