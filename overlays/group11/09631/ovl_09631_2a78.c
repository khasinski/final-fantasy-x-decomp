#include "vu0.h"
#include "p8_types.h"
#include "effect_script.h"
#include "externs.h"


int particle_mgr_free(void *a0, void *a1);
void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void effect_target_set_transparent(int a0, int a1, float f0);

#define SHARED_FN bahamut_summon_fade_ascent_emitters_step
#define SHARED_S1 (u8 *)g_scene_work
#define SHARED_S2 particle_mgr_free
#define SHARED_S3 g_particle_mgr
#include "shared/func_01B02C88_09212.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

void bahamut_summon_start_descent(void)
{
    CompactFadeScene *scene = g_scene_work;
    FadeActor *actor = &scene->actors[1];
    float ang;

    particle_mgr_start(g_particle_mgr, actor, 1, 0, 0, 0, 0.25f);
    {
        float *dst = scene->actors[1].position;
        float *src = scene->origin;
        MMI_COPY_VEC_A3(dst, src);
        actor->rotation[1] = scene->set.yaw;
        actor->position[1] -= 200.0f;
        {
            float *dst2 = scene->position;
            MMI_COPY_VEC_A3(dst2, dst);
        }
    }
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
