#include "common.h"
#include "vu0.h"
#include "ovl_resident.h"
#include "externs.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}


extern void effect_target_get_pos(s32, float *, s32);
extern float vec3_distance(void *, float *);
extern void effect_targets_get_center_pos(void *);
extern float effect_target_get_ground_y(s32);
extern void vec3_dir_to_pitch_yaw(void *, float *, void *);

void energy_rain_plan_backflip(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    u8 *s = g_scene_work;
    float d;
    s32 n;

    if (*(s32 *)(s + 0x54C4) == -1) {
        v1[1] = -80.0f;
    } else {
        v1[1] = -30.0f;
    }

    effect_target_get_pos(*(s32 *)(s + 0x54A4), v0, 0);
    v2[0] = 0.0f;
    v2[1] = *(float *)(s + 0x54A0);
    v2[2] = 0.0f;
    v2[3] = 0.0f;
    v1[0] = 0.0f;
    v1[2] = effect_target_get_width(*(s32 *)(s + 0x54A4)) + 50.0f;
    v1[3] = 1.0f;
    v0[1] = *(float *)(s + 0xF74);
    vec3_add_rotated_offset(v2, v0, v1);

    copy_vec(s + 0xFA0, v0);
    *(float *)(s + 0xFB4) = *(float *)(s + 0x54A0);
    d = vec3_distance(s + 0xF90, v0);
    n = (s32)(d * 0.5f);
    if (n < 35) {
        n = 35;
    }
    *(s32 *)(s + 0x54B4) = n;
    *(s32 *)(s + 0x54B8) = n;
    effect_targets_get_center_pos(s + 0xFC0);
    if (MsGetBattleScene() == 0x018B0046) {
        *(float *)(s + 0xFC4) = *(float *)(s + 0xF74);
    } else {
        *(float *)(s + 0xFC4) = effect_target_get_ground_y(0);
    }
    vec3_dir_to_pitch_yaw(s + 0xFB0, v0, s + 0xFC0);
}
