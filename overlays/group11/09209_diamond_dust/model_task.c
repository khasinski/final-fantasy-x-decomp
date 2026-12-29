#include "shared/diamond_dust_scene.h"
#include "shared/battle/effect_api.h"

extern DiamondDustScene *g_scene_work;

extern void diamond_dust_draw_shiva_mdc(void);

void diamond_dust_shiva_mdc_task(P8Task *task)
{
    diamond_dust_draw_shiva_mdc();
}

void diamond_dust_shiva_mdc_start(void)
{
    DiamondDustScene *s = g_scene_work;

    s->shivaMdcFadeFramesLeft = 20;
    s->shivaMdcTask = effect_task_alloc(diamond_dust_shiva_mdc_task);
    effect_task_enqueue(s->shivaMdcTask);
}

void diamond_dust_shiva_mdc_stop(void)
{
    DiamondDustScene *s = g_scene_work;

    if (s->shivaMdcTask != 0) {
        effect_task_free(s->shivaMdcTask);
        s->shivaMdcTask = 0;
    }
}
