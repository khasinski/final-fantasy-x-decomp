#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    float center[4];
    float radius;
    u8 pad24[0x1C];
} FadeSphere;

#define VU0_DISTANCE_ACCUMULATE \
    "vmul.xyz $vf31, $vf31, $vf31\n\t" \
    "vaddy.x $vf31, $vf31, $vf31y\n\t" \
    "vaddz.x $vf31, $vf31, $vf31z\n\t" \
    "vsqrt Q, $vf31x\n\t" \
    "vwaitq\n\t" \
    "vaddq.x $vf31, $vf0, Q\n\t" \
    "qmfc2 $7, $vf31\n\tmtc1 $7, %0"

/* Euclidean distance between two xyz coordinates. */
#define POINT_DISTANCE(out, point, center) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\t" \
        "lqc2 $vf30, 0(%2)\n\t" \
        "vsub.xyz $vf31, $vf31, $vf30\n\t" \
        VU0_DISTANCE_ACCUMULATE \
        : "=f"(out) : "r"(center), "r"(point) : "$7", "memory")

/* Length of a displacement vector in xyz. */
#define VECTOR_LENGTH(out, delta) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%1)\n\t" \
        VU0_DISTANCE_ACCUMULATE \
        : "=f"(out) : "r"(delta) : "$7", "memory")

void OVL_FADE_POINTS(float *opacity, float (*points)[4], int count,
                   FadeSphere *spheres, int numSpheres)
{
#ifdef STORE_FADE_DISPLACEMENT
    float delta[4] __attribute__((aligned(16)));
#endif
    int i, j;
    for (i = 0; i < count; opacity++, points++, i++) {
        float alpha = 128.0f;
        for (j = 0; j < numSpheres; j++) {
            float distance;
#ifdef STORE_FADE_DISPLACEMENT
            RC_VEC3_SUB(delta, spheres[j].center, *points);
            VECTOR_LENGTH(distance, delta);
#else
            POINT_DISTANCE(distance, *points, spheres[j].center);
#endif
            if (distance < spheres[j].radius) {
                float depth = spheres[j].radius - distance;
                if (depth < 5.0f) {
                    alpha *= 1.0f - depth / 5.0f;
                } else {
                    alpha = 0.0f;
                    break;
                }
            }
        }
        *opacity = alpha;
    }
}
