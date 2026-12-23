#include "attached_particle.h"
extern AttachedParticle *D_01B0B5FC;
extern s32 D_01B0B600;
extern s32 D_01B0B604;

AttachedParticle *attached_particle_pool_alloc(void)
{
    s32 i;
    s32 idx = D_01B0B600;

    for (i = 0; i < D_01B0B604; i++) {
        AttachedParticle *e = &D_01B0B5FC[idx];
        idx++;
        if (idx >= D_01B0B604) {
            idx = 0;
        }
        if (e->active == 0) {
            e->startColor.packed = 0x80808080;
            e->endColor.packed = 0x80808080;
            e->delay = 0;
            e->colorFrame = 0;
            e->growFrames = 0;
            e->scaleFactor = 1.0f;
            e->flags = 0;
            e->angularVelocity = 0.0f;
            e->active = 1;
            D_01B0B600 = idx;
            return e;
        }
    }
    return 0;
}
