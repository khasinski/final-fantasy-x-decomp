#include "model_particle_scene.h"

extern ParticleScene9351 *g_scene_work;
extern u8 g_particle_mgr[];
extern ParticleModel g_slab_burst_model;

extern void effect_task_free(P8Task *);
extern void particle_mgr_free(void *, void *);

void hellfire_slab_emitter_stop(void)
{
    ParticleScene9351 *s0 = g_scene_work;
    P8Task *p = s0->updateTask;

    if (p != 0) {
        effect_task_free(p);
        s0->updateTask = 0;
    }
    particle_mgr_free(g_particle_mgr, &g_slab_burst_model);
}
