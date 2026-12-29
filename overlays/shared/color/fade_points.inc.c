#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

typedef struct {
    u8 pad00[0x10];
    float center[4];
    float radius;
    u8 pad24[0x1C];
} FadeSphere;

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
            OVL_LENGTH_XYZ_VF31(distance, delta);
#else
            OVL_DISTANCE_XYZ_VF31(distance, spheres[j].center, *points);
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
