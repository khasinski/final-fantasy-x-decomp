#include "common.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 *D_01B0A480;

extern void vec3_add_rotated_offset(void *a0, void *a1, void *a2);
extern void effect_target_set_org_mtx(s32 a0, void *a1);
extern void effect_target_make_scale_rot_mtx(s32 a0, void *a1, void *a2);

void yojimbo_summon_daigoro_place(void) {
    float v0[4];
    float v1[4];
    u8 *s = D_01B0A480;
    u8 *p_c90;

    v0[0] = 0.0f;
    v0[1] = *(float *)(s + 0xEC8);
    v0[2] = 0.0f;
    v0[3] = 0.0f;
    v1[0] = -20.0f;
    v1[1] = 0.0f;
    v1[2] = -50.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, s + 0xC60, v1);

    effect_target_set_org_mtx(1, s + 0xB50);
    p_c90 = s + 0xC90;
    copy_vec(p_c90, s + 0xC50);
    copy_vec(s + 0xCA0, s + 0xC60);
    effect_target_make_scale_rot_mtx(1, s + 0xB50, p_c90);
}
