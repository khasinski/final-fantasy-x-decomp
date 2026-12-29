#include "shared/particle/model_particle_scene.h"

extern ParticleScene9607 *g_scene_work;

void hellfire_slab_emitter_hold_step(void);
void hellfire_slab_emitter_throw_step(void);
void hellfire_debris_particle_step(void);
void hellfire_draw_slab_particles(void);

void hellfire_slab_emitter_task(P8Task *task)
{
#include "group11/09607_hellfire/hellfire_slab_emitter_task.inc.c"
}
