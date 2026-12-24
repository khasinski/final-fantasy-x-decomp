#include "vu0.h"
#include "p8_types.h"
#include "effect_script.h"
#include "model_trail.h"

extern u8 *g_scene_work;
extern u8 g_particle_mgr[];

int particle_mgr_free(void *a0, void *a1);
void particle_mgr_start(void *a0, void *a1, int a2, float f0, int a3, int a4, void *a5);
void effect_target_set_transparent(int a0, int a1, float f0);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);

#define SHARED_FN bahamut_summon_fade_ascent_emitters_step
#define SHARED_S1 g_scene_work
#define SHARED_S2 particle_mgr_free
#define SHARED_S3 g_particle_mgr
#include "shared/func_01B02C88_09212.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void bahamut_summon_start_descent(void)
{
    u8 *s1 = g_scene_work;
    FadeScene *scene = (FadeScene *)s1;
    u8 *s0 = s1 + 0x130;
    float ang;

    particle_mgr_start(g_particle_mgr, s0, 1, 0.25f, 0, 0, 0);
    {
        u8 *dst = s1 + 0x200;
        u8 *src = s1 + 0xAC0;
        MMI_COPY_VEC_A3(dst, src);
        *(float *)(s0 + 0xC4) = scene->set.yaw;
        *(float *)(s0 + 0xD4) -= 200.0f;
        {
            u8 *dst2 = s1 + 0xAB0;
            MMI_COPY_VEC_A3(dst2, dst);
        }
    }
    *(float *)(s1 + 0xAB4) -= 260.0f;
    effect_target_set_transparent(-1, 1, 0.0f);
    ang = scene->set.yaw + 0.62831855f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *(float *)(s1 + 0xAA4) = ang;
    *(float *)(s1 + 0xAE4) = 0.15707964f;
    *(float *)(s1 + 0xAF4) = 0.0031415927f;
    scene->set.enabled = 1;
}

void bahamut_summon_fade_in_opaque(void)
{
    effect_target_set_transparent(-1, 10, 1.0f);
}

void bahamut_summon_descent_spin_step(void)
{
    u8 *s0 = g_scene_work;
    float *p;
    float vel;
    float ang;
    ModelTrail *trail;
    int i;

    p = (float *)(s0 + 0xAA4);
    vel = *(float *)(s0 + 0xAE4) - *(float *)(s0 + 0xAF4);
    *(float *)(s0 + 0xAE4) = vel;
    ang = *p + vel;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;
    effect_target_make_scale_rot_mtx(-1, s0 + 0x9C0, s0 + 0xAA0);
    *(float *)(s0 + 0xAB4) += 15.0f;
    trail = ((FadeScene *)s0)->set.trails;
    for (i = 3; i >= 0; i--) {
        if (trail->startColor.rgba[3] < 0x18) {
            trail->startColor.rgba[3]++;
        }
        trail++;
    }
}
