#include "model_particle_scene.h"

extern ParticleScene9351 *D_01B0E828;
extern u8 D_01B0D6B8[];
extern ParticleModel D_01B0D700;

extern void effect_task_free(P8Task *);
extern void particle_mgr_free(void *, void *);

void hellfire_slab_emitter_stop(void)
{
    ParticleScene9351 *s0 = D_01B0E828;
    P8Task *p = s0->updateTask;

    if (p != 0) {
        effect_task_free(p);
        s0->updateTask = 0;
    }
    particle_mgr_free(D_01B0D6B8, &D_01B0D700);
}
