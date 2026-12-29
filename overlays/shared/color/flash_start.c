/* Shared 09518-family task spawner (64 B). */
#include "shared/particle/trail/trail_flight.h"

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_color_flash_task(P8Task *);

void effect_color_flash_start(TrailFlash *flash, int duration)
{
    P8Task *task;

    flash->hold = 0;
    flash->duration = duration;
    flash->remaining = duration;
    task = effect_task_alloc(effect_color_flash_task);
    task->arg.work = flash;
    effect_task_enqueue(task);
}
