#include "model_particle_scene.h"

extern u8 D_01B0B130[];
extern ParticleScene9649 *D_01B0B1F8;
extern void effect_task_free(P8Task *);
extern void particle_mgr_free(void *, void *);

void hellfire_slab_emitter_stop(void)
{
    ParticleScene9649 *w = D_01B0B1F8;
    if (w->updateTask != 0) {
        effect_task_free(w->updateTask);
        w->updateTask = 0;
    }
    particle_mgr_free(D_01B0B130, &w->model);
}
