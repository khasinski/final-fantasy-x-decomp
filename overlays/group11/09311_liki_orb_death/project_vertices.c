#include "shared/draw/vu0_overlay.h"

/* The matrix is in vf1-vf4 on entry. */
void vu0_project_points_both(float *src, float *dst, int n, float *secondary, float *matrix)
{
    OVL_PROJECT_POINTS_BOTH(src, dst, n, secondary, matrix);
}
