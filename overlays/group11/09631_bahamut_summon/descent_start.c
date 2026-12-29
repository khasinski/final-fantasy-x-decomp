#include "vu0.h"
#include "shared/script/effect_script.h"
#include "scene_work.h"

extern u8 g_particle_mgr[];

int particle_mgr_free(void *mgr, void *particle);
void *particle_mgr_start(void *mgr, void *particle, int index, float scale, int delay, int trigger, void *onFrame);
void effect_target_set_transparent(int idx, int frames, float alpha);

#define SHARED_FN bahamut_summon_fade_ascent_emitters_step
#define SHARED_S1 g_scene_work
#define SHARED_S2 particle_mgr_free
#define SHARED_S3 g_particle_mgr
#define SHARED_S4 DarkBahamutWork
#include "group11/09212_bahamut_summon/bahamut_ascent_emitter_fade.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void bahamut_summon_start_descent(void)
{
    DarkBahamutWork *scene = g_scene_work;
    FadeActor *descent = &scene->actors[1];
    float ang;

    particle_mgr_start(g_particle_mgr, descent, 1, 0.25f, 0, 0, 0);
    MMI_COPY_VEC_A3(descent->position, scene->origin);
    descent->rotation[1] = scene->set.yaw;
    descent->position[1] -= 200.0f;
    MMI_COPY_VEC_A3(scene->position, descent->position);
    scene->position[1] -= 260.0f;
    effect_target_set_transparent(-1, 1, 0.0f);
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
