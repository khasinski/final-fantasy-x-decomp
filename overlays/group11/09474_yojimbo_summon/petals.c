#include "shared/math/vector_ops.h"
#include "shared/yojimbo_scene.h"

extern P8PObj *particle_obj_pool_alloc(void);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_free(void *);
extern void effect_task_enqueue(P8Task *);

#include "shared/yojimbo_petals_loop_task.inc.c"

void yojimbo_summon_petals_loop_start(void)
{
    YojimboWork *w = g_scene;
    P8Task *task;

    w->petalsFrames = 1;
    task = effect_task_alloc(yojimbo_summon_petals_loop_task);
    task->group = 1;
    effect_task_enqueue(task);
    w->petalsTask = task;
}

void yojimbo_summon_petals_loop_stop(void)
{
    YojimboWork *w = g_scene;

    if (w->petalsTask != 0) {
        effect_task_free(w->petalsTask);
        w->petalsTask = 0;
    }
}
