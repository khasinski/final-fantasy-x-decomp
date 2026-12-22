#include "vu0_overlay.h"

/* The matrix is in vf1-vf4 on entry. */
void func_01B00E40(float *src, float *dst, int n)
{
    OVL_PROJECT_POINTS_PIPELINED(src, dst, n);
}
