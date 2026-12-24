#include "attached_particle.h"
extern AttachedParticle *g_attached_particle_pool;
extern s32 g_attached_particle_next_index;
extern s32 g_attached_particle_pool_size;

AttachedParticle *attached_particle_pool_alloc(void)
{
    s32 i;
    s32 idx = g_attached_particle_next_index;

    for (i = 0; i < g_attached_particle_pool_size; i++) {
        AttachedParticle *e = &g_attached_particle_pool[idx];
        idx++;
        if (idx >= g_attached_particle_pool_size) {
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
            g_attached_particle_next_index = idx;
            return e;
        }
    }
    return 0;
}
