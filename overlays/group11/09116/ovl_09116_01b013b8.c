#include "impact_particle.h"
extern ImpactParticle *D_01B06D28;
extern int D_01B06D2C;
extern int D_01B06D30;

ImpactParticle *impact_particle_pool_alloc(void)
{
    int i;
    int idx;
    ImpactParticle *p;

    idx = D_01B06D2C;
    for (i = 0; i < D_01B06D30; i++) {
        p = &D_01B06D28[idx];
        idx++;
        if (idx >= D_01B06D30) {
            idx = 0;
        }
        if (p->active == 0) {
            p->active = 1;
            p->motion.startColor.packed = 0x80808080;
            p->motion.endColor.packed = 0x80808080;
            p->stopOnLastFrame = 0;
            p->colorFrame = 0;
            D_01B06D2C = idx;
            return p;
        }
    }
    return 0;
}
