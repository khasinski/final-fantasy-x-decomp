#include "common.h"
#include "shared/math/random_unit.h"

#include "shared/battle/resident_api.h"
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vec15D0;

extern Vec15D0 g_soul_path_up_dir;
extern float g_soul_path_side_jitter;
extern float g_soul_path_y_jitter;

void mega_death_build_jittered_path(float *start, float *end, float *points, s32 count) {
    float diff[4];
    float tmp[4];
    Vec15D0 up;
    float side[4];
    float t;
    float step;
    s32 i;

    up = g_soul_path_up_dir;
    t = 0.0f;
    sceVu0SubVector(diff, end, start);
    step = 1.0f / (float)(count - 1);
#ifdef FFX_EFFECT_JP
    for (i = 0; i < count; i++, t += step) {
        float *point;
#else
    for (i = 0; i < count; i++, points += 4) {
        float *point = points;
#endif
        sceVu0ScaleVectorXYZ(tmp, diff, t);
#ifdef FFX_EFFECT_JP
        point = points + 4 * i;
#else
        t += step;
#endif
        sceVu0AddVector(point, start, tmp);
        if (i != 0 && i != count - 1) {
            sceVu0OuterProduct(side, &up, diff);
            sceVu0Normalize(side, side);
            sceVu0ScaleVectorXYZ(tmp, side, g_soul_path_side_jitter * RANDOM_SIGNED());
            sceVu0AddVector(point, point, tmp);
            point[1] += g_soul_path_y_jitter * RANDOM_SIGNED();
        }
    }
}
