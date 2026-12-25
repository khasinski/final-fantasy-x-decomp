#include "vu0.h"
#include "p8_types.h"
#include "effect_script.h"
#include "model_trail.h"
#include "p8_api.h"

extern u8 *g_scene_work;
extern u8 g_particle_mgr[];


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
    FadeScene *scene = (FadeScene *)g_scene_work;
    FadeActor *descentPart = &scene->actors[1];
    float ang;

    particle_mgr_start(g_particle_mgr, descentPart, 1, 0.25f, 0, 0, 0);
    MMI_COPY_VEC_A3(descentPart->position, scene->origin);
    descentPart->rotation[1] = scene->set.yaw;
    descentPart->position[1] -= 200.0f;
    MMI_COPY_VEC_A3(scene->position, descentPart->position);
    scene->position[1] -= 260.0f;
    effect_target_set_transparent(-1, 0.0f, 1);
    ang = scene->set.yaw + 0.62831855f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    scene->angles[1] = ang;
    scene->velocity[1] = 0.15707964f;
    scene->target[1] = 0.0031415927f;
    scene->set.enabled = 1;
}

void bahamut_summon_fade_in_opaque(void)
{
    effect_target_set_transparent(-1, 1.0f, 10);
}

void bahamut_summon_descent_spin_step(void)
{
    FadeScene *scene = (FadeScene *)g_scene_work;
    float *yaw;
    float vel;
    float ang;
    ModelTrail *trail;
    int i;

    yaw = &scene->angles[1];
    vel = scene->velocity[1] - scene->target[1];
    scene->velocity[1] = vel;
    ang = *yaw + vel;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *yaw = ang;
    effect_target_make_scale_rot_mtx(-1, scene->model, scene->angles);
    scene->position[1] += 15.0f;
    trail = scene->set.trails;
    for (i = 3; i >= 0; i--) {
        if (trail->startColor.rgba[3] < 0x18) {
            trail->startColor.rgba[3]++;
        }
        trail++;
    }
}
