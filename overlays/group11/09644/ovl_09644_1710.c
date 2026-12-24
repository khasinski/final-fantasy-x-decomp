#include "yojimbo_scene.h"

extern void yojimbo_summon_petals_loop_task(P8Task *);

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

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
