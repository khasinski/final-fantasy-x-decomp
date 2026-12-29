#include "vu0.h"
#include "shared/battle/effect_types.h"
#include "shared/script/effect_script.h"
#include "shared/particle/trail/model_trail.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"

extern u8 *g_scene_work;
extern u8 g_particle_mgr[];


#define SHARED_FN bahamut_summon_fade_ascent_emitters_step
#define SHARED_S1 g_scene_work
#define SHARED_S2 particle_mgr_free
#define SHARED_S3 g_particle_mgr
#include "shared/bahamut_ascent_emitter_fade.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void bahamut_summon_start_descent(void)
{
    FadeScene *scene = (FadeScene *)g_scene_work;
    FadeActor *descentPart = &scene->actors[1];

    particle_mgr_start(g_particle_mgr, descentPart, 1, 0.25f, 0, 0, 0);
    MMI_COPY_VEC_A3(descentPart->position, scene->origin);
    descentPart->rotation[1] = scene->set.yaw;
    descentPart->position[1] -= 200.0f;
    MMI_COPY_VEC_A3(scene->position, descentPart->position);
    scene->position[1] -= 260.0f;
    effect_target_set_transparent(-1, 0.0f, 1);
    scene->angles[1] = wrapped_angle(scene->set.yaw + 0.62831855f);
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
    float vel;
    ModelTrail *trail;
    int i;

    vel = scene->velocity[1] - scene->target[1];
    scene->velocity[1] = vel;
    wrap_angle(&scene->angles[1], vel);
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
