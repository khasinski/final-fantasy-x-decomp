#include "vu0_overlay.h"

void vu0_transform_points(float *matrix, float *dst, int n)
{
    OVL_TRANSFORM_POINTS(matrix, dst, n);
}
