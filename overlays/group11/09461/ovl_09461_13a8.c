#include "impact_particle.h"
#include "externs.h"
extern ScaledImpactParticle *g_scaled_impact_particle_pool;
extern s32 g_scaled_impact_particle_next_index;
extern void stone_breath_particles_draw_task(P8Task *);

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

P8Task *scaled_impact_particle_pool_init(ScaledImpactParticle *a0, s32 a1)
{
    s32 i;
    P8Task *s0;

    g_scaled_impact_particle_pool = a0;
    for (i = 0; i < a1; i++) {
        a0->active = 0;
        a0++;
    }
    g_scaled_impact_particle_next_index = 0;
    g_scaled_impact_particle_pool_size = a1;
    g_scaled_impact_particle_active_count = 0;
    s0 = effect_task_alloc(&stone_breath_particles_draw_task);
    effect_task_enqueue(s0);
    return s0;
}

ScaledImpactParticle *scaled_impact_particle_pool_alloc(void)
{
    s32 i;
    s32 idx;
    ScaledImpactParticle *e;

    idx = g_scaled_impact_particle_next_index;
    for (i = 0; i < g_scaled_impact_particle_pool_size; i++) {
        e = &g_scaled_impact_particle_pool[idx];
        idx++;
        if (idx >= g_scaled_impact_particle_pool_size) {
            idx = 0;
        }
        if (e->active == 0) {
            e->motion.startColor.packed = 0x80808080;
            e->motion.endColor.packed = 0x80808080;
            e->endScale = 1.0f;
            e->active = 1;
            e->stopOnLastFrame = 0;
            e->colorFrame = 0;
            e->scaleDuration = 0;
            g_scaled_impact_particle_next_index = idx;
            return e;
        }
    }
    return 0;
}
