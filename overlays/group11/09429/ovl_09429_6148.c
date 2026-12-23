#include "attached_particle.h"
#include "externs.h"
extern AttachedParticle *g_b5fc;
extern int g_b600;
extern void attached_particle_pool_update(P8Task *);

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

P8Task *attached_particle_pool_init(AttachedParticle *pool, int count)
{
    int i;
    P8Task *t;

    g_b5fc = pool;
    for (i = 0; i < count; i++, pool++) {
        pool->active = 0;
    }
    g_b600 = 0;
    g_b604 = count;
    g_b608 = 0;
    t = effect_task_alloc(attached_particle_pool_update);
    effect_task_enqueue(t);
    return t;
}
