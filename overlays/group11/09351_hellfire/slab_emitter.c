#include "shared/particle/model_particle_scene.h"

extern ParticleScene9351 *g_scene_work;

extern void hellfire_slab_emitter_hold_step(void);
extern void hellfire_slab_phase1_update(void);
extern void hellfire_debris_particle_step(void);
extern void hellfire_draw_model_particles(void);

void hellfire_slab_emitter_task(P8Task *task)
{
    switch (g_scene_work->emitter.phase) {
    case 0:
        hellfire_slab_emitter_hold_step();
        break;
    case 1:
        hellfire_slab_phase1_update();
        break;
    case 2:
        hellfire_debris_particle_step();
        break;
    }
    hellfire_draw_model_particles();
}
