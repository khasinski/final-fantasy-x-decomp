#include "shared/draw/vu0_overlay.h"

/* The matrix is in vf1-vf4 on entry. */
void vu0_project_points_s16(short *src, float *dst, int unused, int count)
{
    OVL_PROJECT_POINTS_S16(src, dst, count);
}
