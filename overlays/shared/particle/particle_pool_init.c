#include "shared/battle/effect_types.h"
#include "shared/particle/animated/animated_particle_slot.h"

extern AnimatedParticleSlot *g_pool;
extern int g_animated_particle_next_index;
extern int g_pool_max;
extern int g_pool_cnt;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_update(P8Task *);

void *animated_particle_pool_init(AnimatedParticleSlot *buf, int count)
{
    int i;
    P8Task *task;

    g_pool = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    g_animated_particle_next_index = 0;
    g_pool_max = count;
    g_pool_cnt = 0;
    task = effect_task_alloc(animated_particle_pool_update);
    effect_task_enqueue(task);
    return task;
}
