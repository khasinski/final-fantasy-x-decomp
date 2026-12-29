#include "shared/draw/vu0_overlay.h"

void vu0_transform_points(float *matrix, float *dst, int count)
{
    OVL_TRANSFORM_POINTS(matrix, dst, count);
}
