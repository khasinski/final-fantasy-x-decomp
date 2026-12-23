#include "impact_particle.h"
extern ImpactParticle *D_01B06D28;
extern int D_01B06D2C;
extern int D_01B06D30;
extern int D_01B06D34;
extern void impact_particle_pool_update(P8Task *);

P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

P8Task *impact_particle_pool_init(ImpactParticle *a0, int a1)
{
    int i;
    P8Task *s0;

    D_01B06D28 = a0;
    for (i = 0; i < a1; i++, a0++) {
        a0->active = 0;
    }
    D_01B06D2C = 0;
    D_01B06D30 = a1;
    D_01B06D34 = 0;
    s0 = effect_task_alloc(impact_particle_pool_update);
    effect_task_enqueue(s0);
    return s0;
}
