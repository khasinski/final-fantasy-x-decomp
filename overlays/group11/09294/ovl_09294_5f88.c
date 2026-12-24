#include "bounce_particle.h"

extern BounceParticle *g_bounce_particle_pool;
extern s32 g_bounce_particle_next_index;
extern s32 g_bounce_particle_pool_size;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void bounce_particle_pool_update(P8Task *);

P8Task *bounce_particle_pool_init(BounceParticle *buf, s32 count) {
    s32 i;
    P8Task *task;

    g_bounce_particle_pool = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    g_bounce_particle_next_index = 0;
    g_bounce_particle_pool_size = count;
    task = effect_task_alloc(bounce_particle_pool_update);
    effect_task_enqueue(task);
    return task;
}

BounceParticle *bounce_particle_pool_alloc(void) {
    s32 i;
    s32 idx;

    idx = g_bounce_particle_next_index;
    for (i = 0; i < g_bounce_particle_pool_size; i++) {
        BounceParticle *p = &g_bounce_particle_pool[idx];

        idx++;
        if (idx >= g_bounce_particle_pool_size) {
            idx = 0;
        }
        if (p->active == 0) {
            p->startColor.packed = 0x80808080;
            p->endColor.packed = 0x80808080;
            p->colorFrame = 0;
            p->friction = 1.0f;
            p->active = 1;
            g_bounce_particle_next_index = idx;
            return p;
        }
    }
    return 0;
}
