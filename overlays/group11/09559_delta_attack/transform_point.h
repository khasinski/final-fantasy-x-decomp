#ifndef OVL_09559_TRANSFORM_POINT_H
#define OVL_09559_TRANSFORM_POINT_H

#include "vu0.h"

/* Transform the position as a point with a fourth coordinate of one. */
#define TRANSFORM_POINT(dst, mat, pos) \
    VU0_ABM_APPLY_POINT(dst, mat, pos)

#endif
