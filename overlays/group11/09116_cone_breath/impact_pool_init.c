#include "shared/particle/impact_particle.h"
extern ImpactParticle *g_impact_particle_pool;
extern int g_impact_particle_next_index;
extern int g_impact_particle_pool_size;
extern int g_impact_particle_active_count;
extern void impact_particle_pool_update(P8Task *);

P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

P8Task *impact_particle_pool_init(ImpactParticle *particles, int count)
{
    int i;
    P8Task *task;

    g_impact_particle_pool = particles;
    for (i = 0; i < count; i++, particles++) {
        particles->active = 0;
    }
    g_impact_particle_next_index = 0;
    g_impact_particle_pool_size = count;
    g_impact_particle_active_count = 0;
    task = effect_task_alloc(impact_particle_pool_update);
    effect_task_enqueue(task);
    return task;
}
