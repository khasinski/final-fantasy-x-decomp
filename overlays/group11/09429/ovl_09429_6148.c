#include "attached_particle.h"
#include "externs.h"
extern AttachedParticle *g_b5fc;
extern int g_b600;
extern void fn_6290(P8Task *);

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

P8Task *ovl_09429_6148(AttachedParticle *pool, int count)
{
    int i;
    P8Task *t;

    g_b5fc = pool;
    for (i = 0; i < count; i++, pool++) {
        pool->active = 0;
    }
    g_b600 = 0;
    g_b604 = count;
    g_b608 = 0;
    t = effect_task_alloc(fn_6290);
    effect_task_enqueue(t);
    return t;
}
