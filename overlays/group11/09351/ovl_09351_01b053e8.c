#include "model_particle_scene.h"

extern ParticleScene9351 *D_01B0E828;

extern void func_01B049F8(void);
extern void hellfire_slab_phase1_update(void);
extern void hellfire_debris_particle_step(void);
extern void hellfire_draw_model_particles(void);

void hellfire_slab_emitter_task(P8Task *task)
{
    switch (D_01B0E828->emitter.phase) {
    case 0:
        func_01B049F8();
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
