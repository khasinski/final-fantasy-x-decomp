/* Shared ee-gcc2.96 helper (TU rank 432, 10 containers): normalize 3D vector and return length. */
#include "common.h"

extern double sqrt(double);

float vec3_normalize_len(float *v)
{
#ifdef FFX_TARGET_INTL
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    len = (float)sqrt((double)len);
#else
    double d = sqrt((double)(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]));
    float len = (float)d;
#endif
    if (len != 0.0f) {
        float inv = 1.0f / len;
        v[0] *= inv;
        v[1] *= inv;
        v[2] *= inv;
    }
    return len;
}
