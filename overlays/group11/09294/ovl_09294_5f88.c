#include "bounce_particle.h"

extern BounceParticle *D_01B0CC60;
extern s32 D_01B0CC64;
extern s32 D_01B0CC68;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void bounce_particle_pool_update(P8Task *);

P8Task *bounce_particle_pool_init(BounceParticle *buf, s32 count) {
    s32 i;
    P8Task *task;

    D_01B0CC60 = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    D_01B0CC64 = 0;
    D_01B0CC68 = count;
    task = effect_task_alloc(bounce_particle_pool_update);
    effect_task_enqueue(task);
    return task;
}

BounceParticle *bounce_particle_pool_alloc(void) {
    s32 i;
    s32 idx;

    idx = D_01B0CC64;
    for (i = 0; i < D_01B0CC68; i++) {
        BounceParticle *p = &D_01B0CC60[idx];

        idx++;
        if (idx >= D_01B0CC68) {
            idx = 0;
        }
        if (p->active == 0) {
            p->startColor.packed = 0x80808080;
            p->endColor.packed = 0x80808080;
            p->colorFrame = 0;
            p->friction = 1.0f;
            p->active = 1;
            D_01B0CC64 = idx;
            return p;
        }
    }
    return 0;
}
