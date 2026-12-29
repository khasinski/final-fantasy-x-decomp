#include "shared/particle/model_particle_scene.h"
#include "shared/battle/effect_api.h"

extern ParticleScene9351 *g_scene_work;
extern u8 g_particle_mgr[];
extern ParticleModel g_slab_burst_model;


void hellfire_slab_emitter_stop(void)
{
    ParticleScene9351 *scene = g_scene_work;
    P8Task *p = scene->updateTask;

    if (p != 0) {
        effect_task_free(p);
        scene->updateTask = 0;
    }
    particle_mgr_free(g_particle_mgr, &g_slab_burst_model);
}
