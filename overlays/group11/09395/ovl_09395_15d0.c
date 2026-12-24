#include "common.h"

#include "ovl_resident.h"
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
    for (i = 0; i < s3; i++, s0 += 4) {
        sceVu0ScaleVectorXYZ(tmp, diff, t);
        t += step;
        sceVu0AddVector(s0, s5, tmp);
        if (i != 0 && i != s3 - 1) {
            sceVu0OuterProduct(side, &up, diff);
            sceVu0Normalize(side, side);
            sceVu0ScaleVectorXYZ(tmp, side, g_soul_path_side_jitter * (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f));
            sceVu0AddVector(s0, s0, tmp);
            s0[1] += g_soul_path_y_jitter * (((float)(rand() & 0x7FFF) / 32767.0f - 0.5f) * 2.0f);
        }
    }
}
