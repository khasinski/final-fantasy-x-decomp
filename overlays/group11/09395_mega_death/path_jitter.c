#include "common.h"
#include "shared/math/random_unit.h"

#include "shared/battle/resident_api.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vec15D0;

extern Vec15D0 g_soul_path_up_dir;
extern float g_soul_path_side_jitter;
extern float g_soul_path_y_jitter;

void mega_death_build_jittered_path(float *s5, float *a1, float *s0, s32 s3) {
    float diff[4];
    float tmp[4];
    Vec15D0 up;
    float side[4];
    float t;
    float step;
    s32 i;

    up = g_soul_path_up_dir;
    t = 0.0f;
    sceVu0SubVector(diff, a1, s5);
    step = 1.0f / (float)(s3 - 1);
#ifdef FFX_EFFECT_JP
    for (i = 0; i < s3; i++, t += step) {
        float *point;
#else
    for (i = 0; i < s3; i++, s0 += 4) {
        float *point = s0;
#endif
        sceVu0ScaleVectorXYZ(tmp, diff, t);
#ifdef FFX_EFFECT_JP
        point = s0 + 4 * i;
#else
        t += step;
#endif
        sceVu0AddVector(point, s5, tmp);
        if (i != 0 && i != s3 - 1) {
            sceVu0OuterProduct(side, &up, diff);
            sceVu0Normalize(side, side);
            sceVu0ScaleVectorXYZ(tmp, side, g_soul_path_side_jitter * RANDOM_SIGNED());
            sceVu0AddVector(point, point, tmp);
            point[1] += g_soul_path_y_jitter * RANDOM_SIGNED();
        }
    }
}
