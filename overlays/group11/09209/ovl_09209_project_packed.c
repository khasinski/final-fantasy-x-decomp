#include "vu0_overlay.h"

/* The matrix is in vf1-vf4 on entry. */
void func_01B01548(short *src, float *dst, int unused, int count)
{
    OVL_PROJECT_POINTS_S16(src, dst, count);
}
