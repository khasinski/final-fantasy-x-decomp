#include "model_particle_scene.h"

extern ParticleScene9649 *D_01B0B1F8;
extern void hellfire_draw_slab_particles(void);
extern void func_01B02890(void);
extern void func_01B02DB8(void);
extern void hellfire_debris_particle_step(void);

void hellfire_slab_emitter_task(P8Task *task)
{
    switch (D_01B0B1F8->emitter.phase) {
    case 0:
        func_01B02890();
        break;
    case 1:
        func_01B02DB8();
        break;
    case 2:
        hellfire_debris_particle_step();
        break;
    }
    hellfire_draw_slab_particles();
}
