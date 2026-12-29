#include "shared/battle/effect_types.h"
#include "scene.h"
#include "shared/battle/effect_api.h"

extern DissolveDeathWork *g_scene_work;
extern void dissolve_death_hsv_desat_task(P8Task *);

void dissolve_death_hsv_desat_start(void)
{
    P8Task *v0;

    g_scene_work->hsvFrames = 80;
    v0 = effect_task_alloc(dissolve_death_hsv_desat_task);
    v0->group = 1;
    effect_task_enqueue(v0);
}
