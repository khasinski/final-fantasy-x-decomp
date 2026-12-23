#ifndef PARTICLE_ANGLE_H
#define PARTICLE_ANGLE_H

#include "ffx/particle_light.h"

static inline int particleDirectionAngle(const Vec4 *v, float *out)
{
    float x = v->x;
    float y = v->y;
    float a;
    double t;

    a = x * y; /* DEBT(FAKE): the product shares the result variable (register steering) */
    if (a > 0.0f) {
        a = -3.1415927f;
        if (x > 0.0f) {
            a = 0.0f;
        }
        t = atan(fptodp(y / x));
        a = dptofp(dpadd(fptodp(a), t));
    } else if (a < 0.0f) {
        a = -1.5707964f;
        if (y > 0.0f) {
            a = 1.5707964f;
        }
        t = atan(fptodp(x / y));
        a = dptofp(dpsub(fptodp(a), t));
    } else if (x != 0.0f) {
        a = 3.1415927f;
        if (x > 0.0f) {
            a = 0.0f;
        }
    } else {
        if (y == 0.0f) {
            return 0;
        }
        a = y > 0.0f ? 1.5707964f : -1.5707964f;
    }
    *out = a;
    return 1;
}

#endif
