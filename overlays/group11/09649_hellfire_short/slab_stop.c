#include "shared/particle/model_particle_scene.h"

extern u8 g_particle_mgr[];
extern ParticleScene9649 *g_scene_work;
extern void effect_task_free(P8Task *);
extern int particle_mgr_free(void *, void *);

void hellfire_slab_emitter_stop(void)
{
    ParticleScene9649 *w = g_scene_work;
    if (w->updateTask != 0) {
        effect_task_free(w->updateTask);
        w->updateTask = 0;
    }
    particle_mgr_free(g_particle_mgr, &w->model);
}
