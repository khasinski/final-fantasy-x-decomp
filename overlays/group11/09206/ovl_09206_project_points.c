#include "vu0_overlay.h"

/* The matrix is in vf1-vf4 on entry. */
void func_01B02AF0(float *src, float *dst, int n)
{
    OVL_PROJECT_POINTS(src, dst, n);
}
