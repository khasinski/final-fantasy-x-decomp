#include "common.h"

typedef struct {
    s32 unk0;
    s32 count;
} Cnt1160;

extern u8 *g_scene_work;
extern Cnt1160 g_targets;

extern void effect_target_get_pos(s32, float *, s32);
extern float vec3_distance(void *, float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);

void energy_rain_find_closest_target(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    u8 *s = g_scene_work;
    float best = 10000.0f;
    s32 best_idx = 0;
    s32 i;

    for (i = 0; i < g_targets.count; i++) {
        float d;
        effect_target_get_pos(i, v0, 0);
        d = vec3_distance(s + 0xF70, v0);
        if (d < best) {
            best = d;
            best_idx = i;
        }
    }

    effect_target_get_pos(-1, v1, 0);
    effect_target_get_pos(best_idx, v0, 0);
    vec3_dir_to_pitch_yaw(v2, v1, v0);
    *(s32 *)(s + 0x54A4) = best_idx;
    *(float *)(s + 0x54A0) = v2[1];
}
