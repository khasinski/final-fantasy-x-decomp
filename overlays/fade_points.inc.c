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
    "qmfc2 %1, $vf31\n\tmtc1 %1, %0"

/* Euclidean distance between two xyz coordinates. */
#define POINT_DISTANCE(out, bits, point, center) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%2)\n\t" \
        "lqc2 $vf30, 0(%3)\n\t" \
        "vsub.xyz $vf31, $vf31, $vf30\n\t" \
        VU0_DISTANCE_ACCUMULATE \
        : "=f"(out), "=r"(bits) : "r"(center), "r"(point) : "memory")

/* Length of a displacement vector in xyz. */
#define VECTOR_LENGTH(out, bits, delta) \
    __asm__ volatile( \
        "lqc2 $vf31, 0(%2)\n\t" \
        VU0_DISTANCE_ACCUMULATE \
        : "=f"(out), "=r"(bits) : "r"(delta) : "memory")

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
            /* DEBT(REG): EE moves the VU0 result through a3 before the FPU comparison. */
            /* DEBT(REG): Keep bits in $7 for the VECTOR_LENGTH operands. */
            register int bits __asm__("$7");
            float distance;
#ifdef STORE_FADE_DISPLACEMENT
            RC_VEC3_SUB(delta, spheres[j].center, *points);
            VECTOR_LENGTH(distance, bits, delta);
#else
            POINT_DISTANCE(distance, bits, *points, spheres[j].center);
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
