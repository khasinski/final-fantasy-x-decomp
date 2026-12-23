#include "impact_particle.h"
#include "externs.h"
extern ScaledImpactParticle *D_01B06D68;
extern s32 D_01B06D6C;
extern void stone_breath_particles_draw_task(P8Task *);

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

P8Task *scaled_impact_particle_pool_init(ScaledImpactParticle *a0, s32 a1)
{
    s32 i;
    P8Task *s0;

    D_01B06D68 = a0;
    for (i = 0; i < a1; i++) {
        a0->active = 0;
        a0++;
    }
    D_01B06D6C = 0;
    D_01B06D70 = a1;
    D_01B06D74 = 0;
    s0 = effect_task_alloc(&stone_breath_particles_draw_task);
    effect_task_enqueue(s0);
    return s0;
}

ScaledImpactParticle *scaled_impact_particle_pool_alloc(void)
{
    s32 i;
    s32 idx;
    ScaledImpactParticle *e;

    idx = D_01B06D6C;
    for (i = 0; i < D_01B06D70; i++) {
        e = &D_01B06D68[idx];
        idx++;
        if (idx >= D_01B06D70) {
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
            D_01B06D6C = idx;
            return e;
        }
    }
    return 0;
}
