#include "vu0.h"
#include "blur_track.h"
#include "model_trail.h"

#include "ovl_resident.h"
#include "externs.h"


void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
void sceVu0UnitMatrix(void *a0);
void sceVu0RotMatrixY(void *a0, void *a1, float a2);
void sceVu0MulMatrix(void *a0, void *a1, void *a2);
int particle_mgr_start(void *a0, void *a1, int a2, float f0, int a3, int a4, void *a5);
void particle_mgr_free(void *a0, void *a1);
void **particle_mgr_get_shape_anim(void *a0, int a1);
void model_trail_init(ModelTrail *trail, TrailRes *resource);
void effect_target_set_shade_color(int a0, int a1, float f0, float f1, float f2);
void effect_screen_blur_start(BlurTrack *a0, int a1);

void bahamut_summon_approach_spin_step(void)
{
    float m[4][4];
    u8 *s0 = g_scene_work;
    u8 *s1 = s0 + 0x9C0;
    u8 *v0;
    float *p;
    float ang;
    int h;

    *(float *)(s0 + 0xAF0) -= *(float *)(s0 + 0xAE0);
    *(float *)(s0 + 0xAF8) -= *(float *)(s0 + 0xAE8);
    *(float *)(s0 + 0xAB0) = *(float *)(s0 + 0xAF0) + op_random(0.1f);
    *(float *)(s0 + 0xAB8) = *(float *)(s0 + 0xAF8) + op_random(0.1f);
    effect_target_make_scale_rot_mtx(-1, s1, s0 + 0xAA0);
    p = (float *)(s0 + 0xAE4);
    {
        float step = 0.062831856f;
        ang = *(float *)(s0 + 0xAE4) + step;
    }
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, *(float *)(s0 + 0xAE4));
    sceVu0MulMatrix(s1, s1, m);
    v0 = s0 + 0x5F0;
    *(float *)(v0 + 0xD0) -= *(float *)(s0 + 0xAF4);
    *(float *)(v0 + 0xD8) -= *(float *)(s0 + 0xAFC);
    h = *(u16 *)(v0 + 0x74) - 0x11;
    *(u16 *)(v0 + 0x74) = h;
    *(u16 *)(v0 + 0x72) = h;
    *(u16 *)(v0 + 0x70) = h;
}

void bahamut_summon_start_emblem_burst(void)
{
    u8 *s0 = g_scene_work;
    u8 *s1 = s0 + 0x4C0;

    particle_mgr_start(g_particle_mgr, s1, 4, 0.8f, 0, 0, 0);
    {
        u8 *dst = s0 + 0x590;
        u8 *src = s0 + 0xAC0;
        MMI_COPY_VEC_A3(dst, src);
    }
    *(float *)(s1 + 0xC4) = ((FadeScene *)s0)->set.yaw;
}

void bahamut_summon_start_ascent_burst(void)
{
    u8 *s3 = g_scene_work;
    FadeScene *scene = (FadeScene *)s3;
    u8 *s1 = s3 + 0x390;
    u8 *s2 = s3 + 0xAC0;
    void *tex;
    ModelTrail *trail;
    BlurTrack *s4;
    int i;

    particle_mgr_free(g_particle_mgr, s3 + 0x5F0);
    particle_mgr_start(g_particle_mgr, s1, 3, 0.8f, 0, 0, 0);
    {
        u8 *dst = s3 + 0x460;
        MMI_COPY_VEC_A3(dst, s2);
    }
    *(float *)(s1 + 0xC4) = scene->set.yaw;
    *(float *)(s3 + 0xAA0) = 0.0f;
    *(float *)(s3 + 0xAA8) = 0.0f;
    *(float *)(s3 + 0xAE4) = 15.0f;
    *(float *)(s3 + 0xAF4) = 0.75f;
    *(float *)(s3 + 0xAA4) = scene->set.yaw;
    effect_target_make_scale_rot_mtx(-1, s3 + 0x9C0, s3 + 0xAA0);
    {
        u8 *dst = s3 + 0xAB0;
        MMI_COPY_VEC_A3(dst, s2);
    }
    *(float *)(s3 + 0xAB4) += 100.0f;
    tex = *particle_mgr_get_shape_anim(g_particle_mgr, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        model_trail_init(trail, tex);
        trail->steps = 0x96;
        trail->spacing = 4.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    s4 = (BlurTrack *)(s3 + 0xC40);
    effect_target_set_shade_color(-1, 1, 1.0f, 1.0f, 1.0f);
    s4->onFinish = 0;
    s4->start = 0x50;
    s4->end = 0;
    s4->delay = 0;
    effect_screen_blur_start(s4, 0x2D);
}

void bahamut_summon_rise_step(void)
{
    u8 *v1 = g_scene_work;
    *(float *)(v1 + 0xAB4) -= 15.0f;
}

void bahamut_summon_decel_rise_step(void)
{
    u8 *v1 = g_scene_work;
    float f = *(float *)(v1 + 0xAE4) - *(float *)(v1 + 0xAF4);

    *(float *)(v1 + 0xAE4) = f;
    *(float *)(v1 + 0xAB4) -= f;
}
