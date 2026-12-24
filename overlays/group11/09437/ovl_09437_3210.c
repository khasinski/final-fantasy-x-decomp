#include "common.h"

#include "vector_ops.h"
#include "externs.h"
extern u8 effect_apply_damage_all[];

extern void blitz_ace_ball_shot_sparks_emit(void);
extern void effect_target_set_visible(s32, s32);
extern s32 particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
extern void effect_color_flash_start(void *, s32);

static inline void lerp_vec(void *dst, float *a, float *b, float t) {
    float v[4];
    float u = 1.0f - t;
    s32 i;
    for (i = 0; i < 3; i++) {
        v[i] = b[i] * u + a[i] * t;
    }
    v[3] = 1.0f;
    copy_vec(dst, v);
}

void blitz_ace_ball_shot_update(void)
{
    u8 *s2 = g_scene_work;
    float t;

    if (*(s32 *)(s2 + 0x1F24) > 0) {
        blitz_ace_ball_shot_sparks_emit();
        *(s32 *)(s2 + 0x1F24) -= 1;
        t = (float)(*(s32 *)(s2 + 0x1F24)) / 12.0f;
    } else {
        t = 1.0f;
    }
    lerp_vec(s2 + 0x1C00, (float *)(s2 + 0x1C30), (float *)(s2 + 0x1C40), t);

    if (*(s32 *)(s2 + 0x1F24) == 0) {
        s32 idx;
        u8 *s0;
        u8 *f;

        particle_mgr_free(g_particle_mgr, s2 + 0x130);
        idx = effect_target_is_flying(0) == 0 ? 4 : 3;
        s0 = s2 + idx * 0x130;
        particle_mgr_start(g_particle_mgr, s0, idx, 0, 0, effect_apply_damage_all, 0.02f);
        copy_vec(s0 + 0xD0, s2 + 0x1C40);
        *(float *)(s0 + 0xC4) = *(float *)(s2 + 0x1F10);

        f = s2 + 0x1C60;
        f[0x82] = 0xFF;
        f[0x81] = 0xFF;
        f[0x80] = 0xFF;
        f[0x83] = 0x80;
        f[0x84] = 0xFF;
        f[0x85] = 0xFF;
        f[0x86] = 0xFF;
        f[0x87] = 0;
        *(s32 *)(f + 0x88) = 0;
        f[0x98] = 0x48;
        f[0x99] = 0;
        effect_color_flash_start(f, 0x14);
        effect_target_set_visible(1, 0);
        *(s32 *)(s2 + 0x1F24) -= 1;
    }
}
