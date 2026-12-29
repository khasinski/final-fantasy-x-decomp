#include "common.h"
#include "vu0.h"
#include "particle_manager.h"
#include "scene_work.h"

void *particle_mgr_start(void *mgr, void *particle, int index, float scale, int delay, int trigger, void *onFrame);

void bahamut_summon_start_emblem_burst(void)
{
    DarkBahamutWork *scene = g_scene_work;
    FadeActor *burst = &scene->actors[4];

    particle_mgr_start(g_particle_mgr, burst, 4, 0.8f, 0, 0, 0);
    MMI_COPY_VEC_A3(burst->position, scene->origin);
    burst->rotation[1] = scene->set.yaw;
}
