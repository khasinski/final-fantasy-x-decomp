#include "model_particle_scene.h"

extern ParticleScene9351 *D_01B0E828;

extern void func_01B049F8(void);
extern void func_01B04F20(void);
extern void func_01B052C0(void);
extern void hellfire_draw_slab_particles(void);

void func_01B053E8(P8Task *task)
{
    switch (D_01B0E828->emitter.phase) {
    case 0:
        func_01B049F8();
        break;
    case 1:
        func_01B04F20();
        break;
    case 2:
        func_01B052C0();
        break;
    }
    hellfire_draw_slab_particles();
}
