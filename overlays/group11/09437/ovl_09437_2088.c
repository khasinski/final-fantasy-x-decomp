#include "common.h"

#include "vector_ops.h"
#include "externs.h"

extern s32 particle_mgr_start(void *, void *, s32, s32, s32, s32, float);

void blitz_ace_dash_start(void)
{
    u8 *s0 = g_scene_work;
    u8 *s1 = s0 + 0xBE0;
    u8 *s2;
    u8 *s3;

    particle_mgr_start(g_particle_mgr, s1, 10, 0, 0, 0, 0.015f);
    s2 = s0 + 0x1C10;
    copy_vec(s0 + 0xCB0, s2);
    *(float *)(s1 + 0xC4) = *(float *)(s0 + 0x1F10);
    *(float *)(s1 + 0xD4) -= 0.5f;
    s3 = s0 + 0x1B50;
    *(float *)(s0 + 0x1B90) = 0.0f;
    *(float *)(s0 + 0x1B94) = *(float *)(s0 + 0x1F10);
    *(float *)(s0 + 0x1B98) = 0.0f;
    *(float *)(s0 + 0x1B9C) = 0.0f;
    effect_target_make_scale_rot_mtx(-1, s3, s0 + 0x1B90);
    copy_vec(s0 + 0x1B80, s2);
    copy_vec(s0 + 0x1BA0, s2);
    effect_target_set_org_mtx(-1, s3);
    effect_screen_fade_gray_start(s0 + 0x1DD0, 30, 0, 1.0f, 0.5f);
}
