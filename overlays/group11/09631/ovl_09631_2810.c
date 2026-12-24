#include "common.h"
#include "vu0.h"
#include "externs.h"



void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);

void bahamut_summon_start_emblem_burst(void)
{
    CompactFadeScene *scene = g_scene_work;
    FadeActor *emblem = &scene->actors[4];

    particle_mgr_start(g_particle_mgr, emblem, 4, 0, 0, 0, 0.8f);
    {
        float *dst = scene->actors[4].position;
        MMI_COPY_VEC_A3(dst, scene->origin);
    }
    emblem->rotation[1] = scene->set.yaw;
}
