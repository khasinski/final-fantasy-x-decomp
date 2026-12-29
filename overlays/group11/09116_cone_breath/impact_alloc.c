#include "shared/particle/impact_particle.h"
extern ImpactParticle *g_impact_particle_pool;
extern int g_impact_particle_next_index;
extern int g_impact_particle_pool_size;

ImpactParticle *impact_particle_pool_alloc(void)
{
    int i;
    int idx;
    ImpactParticle *p;

    idx = g_impact_particle_next_index;
    for (i = 0; i < g_impact_particle_pool_size; i++) {
        p = &g_impact_particle_pool[idx];
        idx++;
        if (idx >= g_impact_particle_pool_size) {
            idx = 0;
        }
        if (p->active == 0) {
            p->active = 1;
            p->motion.startColor.packed = 0x80808080;
            p->motion.endColor.packed = 0x80808080;
            p->stopOnLastFrame = 0;
            p->colorFrame = 0;
            g_impact_particle_next_index = idx;
            return p;
        }
    }
    return 0;
}
