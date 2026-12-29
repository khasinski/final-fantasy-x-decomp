#include "shared/particle/impact_particle.h"
extern ImpactParticle *g_impact_particle_pool;
extern int g_impact_particle_next_index;
extern int g_impact_particle_pool_size;
extern int g_impact_particle_active_count;
extern void impact_particle_pool_update(P8Task *);

P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

P8Task *impact_particle_pool_init(ImpactParticle *a0, int a1)
{
    int i;
    P8Task *s0;

    g_impact_particle_pool = a0;
    for (i = 0; i < a1; i++, a0++) {
        a0->active = 0;
    }
    g_impact_particle_next_index = 0;
    g_impact_particle_pool_size = a1;
    g_impact_particle_active_count = 0;
    s0 = effect_task_alloc(impact_particle_pool_update);
    effect_task_enqueue(s0);
    return s0;
}
