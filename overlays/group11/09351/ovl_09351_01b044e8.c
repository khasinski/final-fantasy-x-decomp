#include "vu0.h"
#include "model_particle_scene.h"

#define COPY_VEC(dst, src) MMI_COPY_VEC_A3(dst, src)

extern void hellfire_foot_sparks_task(P8Task *);
extern u8 g_particle_mgr[];
extern ParticleModel g_rear_stance_model[];
extern ParticleScene9351 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern int particle_mgr_start(void *, void *, s32, float, s32, s32, s32);
extern void effect_screen_shake_start(ParticleShake *, s32);
extern void effect_zoom_blur_start(Burst *, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void hellfire_rear_stance_start(void)
{
    ParticleScene9351 *s2 = g_scene_work;
    ParticleModel *s0;
    ParticleShake *s1;
    Burst *impact;
    P8Task *t;
    float *p;
    float ang;

    s2->facing[0] = 0.0f;
    s2->facing[1] = s2->heading;
    s2->facing[2] = 0.0f;
    p = &s2->facing[1];
    ang = *p + -0.5235988f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;

    effect_target_make_scale_rot_mtx(-1, s2->transform, s2->facing);
    COPY_VEC(s2->transform[3], s2->rear);

    s0 = g_rear_stance_model;
    particle_mgr_start(g_particle_mgr, s0, 2, 0.12f, 0x11, 0, 0);
    COPY_VEC(s0->position, s2->rear);
    s0->pitch = s2->facing[0];
    s0->heading = s2->facing[1];
    s0->position[1] -= 1.0f;
    s0->scale[0] = 10.0f;
    s0->scale[2] = 30.0f;

    s1 = &s2->shakes[0];
    effect_screen_shake_start(s1, 0x10);
    s1->flags |= 3;
    s1->curve[0][1] = 1.0f;
    s1->curve[1][1] = 1.0f;
    s1->curve[0][0] = 2.0f;
    s1->curve[0][2] = 0.0f;
    s1->curve[1][0] = 2.0f;
    s1->curve[1][2] = 0.0f;
    s1->delay = 0xF;

    s1 = &s2->shakes[1];
    effect_screen_shake_start(s1, 0x65);
    SetImpactShake(s1);

    impact = &s2->impact;
    SetImpactBurst(impact, 124);
    effect_zoom_blur_start(impact, 0x50);

    t = effect_task_alloc(hellfire_foot_sparks_task);
    t->arg.half[0] = 0xA;
    t->arg.half[1] = 0x2E;
    effect_task_enqueue(t);
}
