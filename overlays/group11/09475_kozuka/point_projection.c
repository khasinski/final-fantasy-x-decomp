#include "shared/draw/vu0_overlay.h"

void vu0_project_points_keep_w(float *matrix, float *src, float *dst, int n)
{
    OVL_PROJECT_POINTS_KEEP_W(matrix, src, dst, n);
}
