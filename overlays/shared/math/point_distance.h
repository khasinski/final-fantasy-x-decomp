#ifndef FFX_09193_POINT_DISTANCE_H
#define FFX_09193_POINT_DISTANCE_H

#include "vu0.h"

/* The caller passes two aligned vectors. The planar variant omits the Y lane. */
static __inline__ float pointDistance(void *a, void *b, int includeY)
{
    float tmp[4] __attribute__((aligned(16)));
    float result;

    VU0_LQC2(1, 0, a);
    VU0_LQC2(2, 0, b);
    VU0_OP("vsub.xyzw $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, tmp);
    VU0_LQC2(1, 0, tmp);
    if (includeY) {
        VU0_OP("vmul.xyz $vf1, $vf1, $vf1");
        VU0_OP("vaddy.x $vf1, $vf1, $vf1");
    } else {
        VU0_OP("vmul.xz $vf1, $vf1, $vf1");
    }
    VU0_OP("vaddz.x $vf1, $vf1, $vf1");
    VU0_OP("vsqrt Q, $vf1x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf1, $vf0, Q");
    VU0_QMFC2_TO_FLOAT_A3(result, 1);
    return result;
}

#endif
