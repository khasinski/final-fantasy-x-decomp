#include "attached_particle.h"
#include "ray_emitter.h"
extern AttachedParticle *g_attached_particle_pool;
extern int g_attached_particle_next_index;
extern void attached_particle_pool_update(P8Task *);

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

P8Task *attached_particle_pool_init(AttachedParticle *pool, int count)
{
    int i;
    P8Task *t;

    g_attached_particle_pool = pool;
    for (i = 0; i < count; i++, pool++) {
        pool->active = 0;
    }
    g_attached_particle_next_index = 0;
    g_attached_particle_pool_size = count;
    g_active_particle_count = 0;
    t = effect_task_alloc(attached_particle_pool_update);
    effect_task_enqueue(t);
    return t;
}
