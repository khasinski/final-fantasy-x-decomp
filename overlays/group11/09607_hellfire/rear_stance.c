#include "shared/particle/model_particle_scene.h"
#include "vu0.h"

extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern ParticleModel *particle_mgr_start(void *, ParticleModel *, int, float, int, int, ParticleModelUpdate);
extern void effect_screen_shake_start(ParticleShake *, s32);
extern void effect_zoom_blur_start(Burst *, s32);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void hellfire_foot_sparks_task(P8Task *);

void hellfire_rear_stance_start(void) {
    ParticleScene9607 *scene = g_scene_work;
    ParticleModel *model;
    ParticleShake *shake;
    P8Task *task;
    float ang;

    scene->facing[0] = 0;
    ang = scene->heading - 0.5235988f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    scene->facing[1] = ang;
    scene->facing[2] = 0;

    effect_target_make_scale_rot_mtx(-1, scene->transform, scene->facing);
    MMI_COPY_VEC_A3(scene->source, scene->offsetPoint);

    model = &scene->burstModel;
    particle_mgr_start(g_particle_mgr, model, 6, 0.12f, 17, 0, 0);
    MMI_COPY_VEC_A3(scene->burstModel.position, scene->offsetPoint);
    model->heading = scene->facing[1];
    model->position[1] -= 1.0f;
    model->scale[0] = 10.0f;
    model->scale[2] = 30.0f;

    shake = &scene->shakes[0];
    effect_screen_shake_start(shake, 0x10);
    shake->curve[0][0] = 2.0f;
    shake->curve[0][1] = 1.0f;
    shake->curve[0][2] = 0;
    shake->flags |= 3;
    shake->curve[1][0] = 2.0f;
    shake->curve[1][1] = 1.0f;
    shake->curve[1][2] = 0;
    shake->delay = 15;

    shake++;
    effect_screen_shake_start(shake, 0x65);
    SetImpactShake(shake);
    SetImpactBurst(&scene->impact, 124);
    effect_zoom_blur_start(&scene->impact, 0x50);

    task = effect_task_alloc(hellfire_foot_sparks_task);
    task->arg.half[0] = 10;
    task->arg.half[1] = 46;
    effect_task_enqueue(task);
}
