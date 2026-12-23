#include "model_particle_scene.h"

extern u8 D_01B0BB70[];
extern ParticleScene9607 *D_01B0BC98;

void effect_task_free(P8Task *a0);
void particle_mgr_free(void *a0, void *a1);

void dark_hellfire_slab_emitter_stop(void)
{
    ParticleScene9607 *s1 = D_01B0BC98;

    if (s1->updateTask != 0) {
        effect_task_free(s1->updateTask);
        s1->updateTask = 0;
    }
    particle_mgr_free(D_01B0BB70, &s1->sourceModel);
    particle_mgr_free(D_01B0BB70, &s1->model);
}
