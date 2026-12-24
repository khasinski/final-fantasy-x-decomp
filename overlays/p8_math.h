#ifndef FFX_P8_MATH_H
#define FFX_P8_MATH_H

#include "vector_ops.h"

/* Turns an angle by delta and keeps it between -pi and pi. */
static inline void wrap_angle(float *angle, float delta) {
    float a = *angle + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *angle = a;
}

/* The same angle between -pi and pi. */
static inline float wrapped_angle(float angle) {
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

/* From a (t = 0) to b (t = 1), between -pi and pi. */
static inline float lerp_ang(float a, float b, float t) {
    float r = a * (1.0f - t) + b * t;
    if (r > 3.1415927f) {
        r -= 6.2831855f;
    } else if (r < -3.1415927f) {
        r += 6.2831855f;
    }
    return r;
}

/* Point between two positions: t counts down from 1 (from) to 0 (to). */
static inline void lerp_vec(void *dst, float *from, float *to, float t) {
    float v[4];
    float u = 1.0f - t;
    int i;
    for (i = 0; i < 3; i++) {
        v[i] = to[i] * u + from[i] * t;
    }
    v[3] = 1.0f;
    copy_vec(dst, v);
}

#endif
