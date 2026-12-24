#include "vu0.h"
#include "p8_motion.h"
#include "effect_script.h"
#include "common.h"

extern u8 g_particle_mgr[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_vault_motion_cmds[];
extern u8 *g_scene_work;

int effect_target_get_handle(int a0);
int op_et_weapon_afterimage(int a0, int a1, int a2, int a3, int a4, int a5, int a6);
int particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
void effect_target_set_org_mtx(int a0, void *a1);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);

void energy_rain_afterimage_start(void)
{
    u8 *s0 = g_scene_work;

    *(int *)(s0 + 0x54BC) = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}

void energy_rain_dash_start(void)
{
    u8 *s0 = g_scene_work;
    u8 *s1 = s0 + 0x850;
    u8 *s2 = s0 + 0xF70;
    u8 *s3;

    particle_mgr_start(g_particle_mgr, s1, 7, 0, 0, 0, 0.15f);
    {
        u8 *dst = s0 + 0x920;
        MMI_COPY_VEC_A3(dst, s2);
    }
    s3 = s0 + 0xD10;
    *(float *)(s1 + 0xC4) = *(float *)(s0 + 0x54A0);
    *(float *)(s1 + 0xD4) -= 0.5f;
    *(float *)(s0 + 0xF50) = 0.0f;
    *(float *)(s0 + 0xF54) = *(float *)(s0 + 0x54A0);
    *(float *)(s0 + 0xF58) = 0.0f;
    *(float *)(s0 + 0xF5C) = 0.0f;
    effect_target_make_scale_rot_mtx(-1, s3, s0 + 0xF50);
    {
        u8 *dst = s0 + 0xD40;
        MMI_COPY_VEC_A3(dst, s2);
    }
    {
        u8 *dst = s0 + 0xF60;
        MMI_COPY_VEC_A3(dst, s2);
    }
    effect_target_set_org_mtx(-1, s3);
}

void energy_rain_approach_step(EffectScript *a0)
{
    u8 *s0 = g_scene_work;
    float t;
    float omt;

    if (*(int *)(s0 + 0x54A8) > 0) {
        *(int *)(s0 + 0x54A8) -= 1;
    }
    t = (float)*(int *)(s0 + 0x54A8) / (float)*(int *)(s0 + 0x54AC);
    omt = 1.0f - t;
    *(float *)(s0 + 0xF60) = *(float *)(s0 + 0xF80) * omt + *(float *)(s0 + 0xF70) * t;
    *(float *)(s0 + 0xF68) = *(float *)(s0 + 0xF88) * omt + *(float *)(s0 + 0xF78) * t;
    if (*(int *)(s0 + 0x54A8) == 8) {
        effect_motion_seq_init(-1, &g_caster_motion_seq, g_vault_motion_cmds);
    }
    if (*(int *)(s0 + 0x54A8) <= 0) {
        a0->state = EFFECT_SCRIPT_RUNNING;
    }
}
