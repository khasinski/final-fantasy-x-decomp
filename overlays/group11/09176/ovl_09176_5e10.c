/* Shared ring-buffer slot allocator (156 B, 64 containers). */

#include "../../animated_particle_slot.h"

extern AnimatedParticleSlot *g_pool;
extern int g_idx;
extern int g_count;

AnimatedParticleSlot *animated_particle_pool_alloc(void)
{
    int i;
    int idx = g_idx;

    for (i = 0; i < g_count; i++) {
        AnimatedParticleSlot *p = &g_pool[idx++];
        if (idx >= g_count) {
            idx = 0;
        }
        if (p->active == 0) {
            p->startColor.packed = 0x80808080U;
            p->endColor.packed = 0x80808080U;
            p->scaleFactor = 1.0f;
            p->delay = 0;
            p->colorFrame = 0;
            p->scaleDuration = 0;
            p->active = 1;
            g_idx = idx;
            p->flags = 0;
            p->angularVelocity = 0.0f;
            return p;
        }
    }
    return 0;
}
