#include "vu0.h"
#include "shared/particle/model_particle_scene.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"

extern void hellfire_foot_sparks_task(P8Task *);
extern u8 g_particle_mgr[];
extern ParticleModel g_rear_stance_model[];
extern ParticleScene9351 *g_scene_work;


void hellfire_rear_stance_start(void)
{
    ParticleScene9351 *scene = g_scene_work;
    ParticleModel *model;
    ParticleShake *shake;
    Burst *impact;
    P8Task *t;

    scene->facing[0] = 0.0f;
    scene->facing[1] = scene->heading;
    scene->facing[2] = 0.0f;
    wrap_angle(&scene->facing[1], -0.5235988f);

    effect_target_make_scale_rot_mtx(-1, scene->transform, scene->facing);
    copy_vec(scene->transform[3], scene->rear);

    model = g_rear_stance_model;
    particle_mgr_start(g_particle_mgr, model, 2, 0.12f, 0x11, 0, 0);
    copy_vec(model->position, scene->rear);
    model->pitch = scene->facing[0];
    model->heading = scene->facing[1];
    model->position[1] -= 1.0f;
    model->scale[0] = 10.0f;
    model->scale[2] = 30.0f;

    shake = &scene->shakes[0];
    effect_screen_shake_start(shake, 0x10);
    shake->flags |= 3;
    shake->curve[0][1] = 1.0f;
    shake->curve[1][1] = 1.0f;
    shake->curve[0][0] = 2.0f;
    shake->curve[0][2] = 0.0f;
    shake->curve[1][0] = 2.0f;
    shake->curve[1][2] = 0.0f;
    shake->delay = 0xF;

    shake = &scene->shakes[1];
    effect_screen_shake_start(shake, 0x65);
    SetImpactShake(shake);

    impact = &scene->impact;
    SetImpactBurst(impact, 124);
    effect_zoom_blur_start(impact, 0x50);

    t = effect_task_alloc(hellfire_foot_sparks_task);
    t->arg.half[0] = 0xA;
    t->arg.half[1] = 0x2E;
    effect_task_enqueue(t);
}
