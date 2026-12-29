#include "task_api.h"

extern void boss_hsv_death_hsv_shift_task(P8Task *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

void boss_hsv_death_hsv_shift_start(void)
{
    P8Task *t;
    g_scene_work->hsvFrames = 80;
    t = effect_task_alloc(boss_hsv_death_hsv_shift_task);
    t->group = 1;
    effect_task_enqueue(t);
}
