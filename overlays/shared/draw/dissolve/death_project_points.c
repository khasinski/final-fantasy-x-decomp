#include "shared/draw/vu0_overlay.h"

/* The matrix is in vf1-vf4 on entry. */
void vu0_project_points_pipelined(float *src, float *dst, int n)
{
    OVL_PROJECT_POINTS_PIPELINED(src, dst, n);
}
