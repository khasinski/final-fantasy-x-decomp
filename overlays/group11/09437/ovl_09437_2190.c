#include "common.h"

#include "vector_ops.h"
#include "ovl_resident.h"
#include "externs.h"

extern void effect_target_get_pos(s32, void *, s32);
extern float effect_target_get_width(s32);
extern s32 particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void vec3_add_rotated_offset(void *, void *, void *);

void blitz_ace_approach_target(void)
{
    u8 *s0 = g_scene_work;
    float v0[4];
    float v1[4];
    u8 *s2 = s0 + 0x1C20;
    u8 *s3;
    float r;

    v0[0] = 0.0f;
    v0[1] = *(float *)(s0 + 0x1F10);
    v0[2] = 0.0f;
    v1[0] = 0.0f;
    v1[1] = 0.0f;
    v1[2] = effect_target_get_width(0) + 35.0f;
    effect_target_get_pos(0, s2, 3);
    *(float *)(s0 + 0x1C24) = *(float *)(s0 + 0x1C14);
    vec3_add_rotated_offset(v0, s2, v1);
    copy_vec(s0 + 0x1BA0, s2);

    s3 = s0 + 0xE40;
    r = (op_random(0.2f) + 1.0f) * 0.0125f;
    particle_mgr_start(g_particle_mgr, s3, 9, 0, 0, 0, r);
    copy_vec(s0 + 0xF10, s2);
    *(float *)(s3 + 0xC4) = *(float *)(s0 + 0x1F10);
    *(float *)(s3 + 0xE8) = -5.0f;

    s3 = s0 + 0xF70;
    r = (op_random(0.2f) + 1.0f) * 0.0125f;
    particle_mgr_start(g_particle_mgr, s3, 9, 5, 0, 0, r);
    copy_vec(s0 + 0x1040, s2);
    *(float *)(s3 + 0xC4) = *(float *)(s0 + 0x1F10);
    *(float *)(s3 + 0xE8) = -13.0f;
    *(float *)(s3 + 0xE0) = 5.0f;

    s3 = s0 + 0x10A0;
    r = (op_random(0.2f) + 1.0f) * 0.0125f;
    particle_mgr_start(g_particle_mgr, s3, 9, 8, 0, 0, r);
    copy_vec(s0 + 0x1170, s2);
    *(float *)(s3 + 0xC4) = *(float *)(s0 + 0x1F10);
    *(float *)(s3 + 0xE8) = -17.0f;
    *(float *)(s3 + 0xE0) = -3.0f;
}
