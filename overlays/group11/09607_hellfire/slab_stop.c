#include "shared/particle/model_particle_scene.h"

extern u8 g_particle_mgr[];
extern ParticleScene9607 *g_scene_work;

void effect_task_free(P8Task *task);
int particle_mgr_free(void *mgr, void *particle);

void dark_hellfire_slab_emitter_stop(void)
{
    ParticleScene9607 *scene = g_scene_work;

    if (scene->updateTask != 0) {
        effect_task_free(scene->updateTask);
        scene->updateTask = 0;
    }
    particle_mgr_free(g_particle_mgr, &scene->sourceModel);
    particle_mgr_free(g_particle_mgr, &scene->model);
}
