#include "bounce_particle.h"

extern BounceParticle *D_01B0CC60;
extern s32 D_01B0CC64;
extern s32 D_01B0CC68;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void func_01B060A0(P8Task *);

P8Task *func_01B05F88(BounceParticle *buf, s32 count) {
    s32 i;
    P8Task *task;

    D_01B0CC60 = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    D_01B0CC64 = 0;
    D_01B0CC68 = count;
    task = effect_task_alloc(func_01B060A0);
    effect_task_enqueue(task);
    return task;
}

BounceParticle *func_01B06010(void) {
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
