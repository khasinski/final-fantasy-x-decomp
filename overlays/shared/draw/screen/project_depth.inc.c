#include "shared/draw/vu0_overlay.h"

/* Each vertex supplies projected coordinates, secondary coordinates and a depth value.
 * The caller preloads the depth limits in DEPTH_LIMITS and zero in vf21. */

void PROJECT_DEPTH(float *matrix, float *src, float *dst, int count,
                   float *secondary, float *secondaryMatrix, unsigned *depth)
{
    OVL_LOAD_MATRIX_PAIR(matrix, secondaryMatrix);
    OVL_PROJECT_POINTS_DEPTH(DEPTH_LIMITS, src, dst, count, secondary, depth);
}
