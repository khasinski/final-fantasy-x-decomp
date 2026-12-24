#include "vu0.h"
#include "p8_types.h"
#include "model_trail.h"
#include "externs.h"


void **particle_mgr_get_shape_anim(void *a0, int a1);
void model_trail_init(ModelTrail *trail, TrailRes *resource);
void particle_mgr_free(void *a0, void *a1);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);
void bahamut_summon_fading_model_task(P8Task *);

void bahamut_summon_start_lit_descent(void)
{
    CompactFadeScene *scene = (CompactFadeScene *)g_scene_work;
    void *s4;
    ModelTrail *trail;
    FadeActor *first;
    FadeActor *second;
    float ang;
    P8Task *t;
    int i;

    s4 = *particle_mgr_get_shape_anim(g_particle_mgr, 8);
    trail = scene->set.trails;
    for (i = 0; i < 4; i++) {
        model_trail_init(trail, s4);
        trail->steps = 0x96;
        trail->spacing = 2.0f;
        trail->startColor.rgba[3] = 0x18;
        trail++;
    }
    scene->set.enabled = 1;
    particle_mgr_free(g_particle_mgr, &scene->actors[1]);
    first = &scene->actors[6];
    particle_mgr_start(g_particle_mgr, first, 6, 0, 0, 0, 0.3f);
    {
        u8 *dst = (u8 *)scene->actors[6].position;
        u8 *src = (u8 *)scene->origin;
        MMI_COPY_VEC_A3(dst, src);
    }
    first->position[1] += -850.0f;
    first->rotation[1] = scene->set.yaw;
    first->scale[1] *= 1.5f;
    second = &scene->actors[7];
    particle_mgr_start(g_particle_mgr, second, 7, 0, 0, 0, 0.075f);
    {
        u8 *dst = (u8 *)scene->actors[7].position;
        u8 *src = (u8 *)scene->origin;
        MMI_COPY_VEC_A3(dst, src);
    }
    second->position[1] += -1070.0f;
    second->rotation[1] = scene->set.yaw;
    scene->position[1] = scene->origin[1] - 1100.0f;
    ang = scene->set.yaw + 2.8274333f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    scene->angles[1] = ang;
    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    INIT_TRAIL_LIGHTING(scene);
    scene->set.state = 1;
    scene->set.fadeFrames = 100;
    t = effect_task_alloc(bahamut_summon_fading_model_task);
    scene->set.drawTask = t;
    effect_task_enqueue(t);
}
