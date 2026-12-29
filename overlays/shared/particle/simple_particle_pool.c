#include "shared/battle/effect_types.h"
#include "simple_particle.h"
/* Shared particle pool init & alloc (288 B, 2 funcs; 09411 @ 0x01B075B8). */

extern SimpleParticle *g_simple_particle_pool;
extern int g_simple_particle_next_index;
extern int g_simple_particle_pool_size;
extern int g_part_unk;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void simple_particle_pool_update(P8Task *);

void *simple_particle_pool_init(SimpleParticle *buf, int count)
{
#include "simple_particle_pool_init.inc.c"
}

SimpleParticle *simple_particle_pool_alloc(void)
{
    int i;
    int idx = g_simple_particle_next_index;

    for (i = 0; i < g_simple_particle_pool_size; i++) {
        SimpleParticle *p = &g_simple_particle_pool[idx];
        idx++;
        if (idx >= g_simple_particle_pool_size) {
            idx = 0;
        }
        if (!p->active) {
            p->active = 1;
            p->shape.startColor.packed = 0x80808080;
            p->shape.colorFrame = 0;
            p->shape.endColor.packed = 0x80808080;
            g_simple_particle_next_index = idx;
            p->flags = 0;
            return p;
        }
    }
    return 0;
}
