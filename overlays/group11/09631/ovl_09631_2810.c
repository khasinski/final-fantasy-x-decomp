#include "common.h"
#include "vu0.h"
#include "externs.h"
#include "scene.h"

void particle_mgr_start(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);

void bahamut_summon_start_emblem_burst(void)
{
    DarkBahamutWork *scene = g_scene_work;
    FadeActor *burst = &scene->actors[4];

    particle_mgr_start(g_particle_mgr, burst, 4, 0, 0, 0, 0.8f);
    MMI_COPY_VEC_A3(burst->position, scene->origin);
    burst->rotation[1] = scene->set.yaw;
}
