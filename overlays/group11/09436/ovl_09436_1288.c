#include "common.h"
#include "vu0.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}


extern void effect_target_get_pos(s32, float *, s32);
extern float vec3_distance(void *, float *);

void energy_rain_plan_approach(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    u8 *s = g_scene_work;
    float d;
    s32 n;

    effect_target_get_pos(*(s32 *)(s + 0x54A4), v0, 0);
    v2[0] = 0.0f;
    v2[1] = *(float *)(s + 0x54A0);
    v2[2] = 0.0f;
    v2[3] = 0.0f;
    v1[0] = 0.0f;
    v1[1] = 0.0f;
    v1[2] = effect_target_get_width(*(s32 *)(s + 0x54A4)) + 20.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v2, v0, v1);

    v0[1] = *(float *)(s + 0xF74);
    d = vec3_distance(s + 0xF70, v0);
    copy_vec(s + 0xF80, v0);

    n = (s32)(d / 3.0f);
    *(s32 *)(s + 0x54A8) = n;
    if (n < 9) {
        *(s32 *)(s + 0x54A8) = 9;
    }
    *(s32 *)(s + 0x54AC) = *(s32 *)(s + 0x54A8);
}
