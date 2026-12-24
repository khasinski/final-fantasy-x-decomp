#include "common.h"
#include "vu0.h"
#include "externs.h"
#include "scene.h"

void *particle_mgr_start(void *mgr, void *particle, int index, int delay, int trigger, void *onFrame, float scale);

void bahamut_summon_start_emblem_burst(void)
{
    DarkBahamutWork *scene = g_scene_work;
    FadeActor *burst = &scene->actors[4];

    particle_mgr_start(g_particle_mgr, burst, 4, 0, 0, 0, 0.8f);
    MMI_COPY_VEC_A3(burst->position, scene->origin);
    burst->rotation[1] = scene->set.yaw;
}
