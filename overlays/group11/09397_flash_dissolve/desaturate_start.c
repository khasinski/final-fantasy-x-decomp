#include "shared/battle/effect_types.h"
#include "scene.h"
#include "shared/battle/effect_api.h"

extern DissolveDeathWork *g_scene_work;
extern void dissolve_death_hsv_desat_task(P8Task *);

void dissolve_death_hsv_desat_start(void)
{
    P8Task *task;

    g_scene_work->hsvFrames = 80;
    task = effect_task_alloc(dissolve_death_hsv_desat_task);
    task->group = 1;
    effect_task_enqueue(task);
}
