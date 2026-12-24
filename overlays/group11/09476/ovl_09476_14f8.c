#include "wakizashi.h"

extern void ribbon_trail_draw(Ribbon *, RibbonVector *, RibbonVector *);
extern void effect_target_get_opt_pos(int, int, void *);
extern void effect_task_free(void *);

void wakizashi_blade_ribbon_task(void *task)
{
    RibbonVector right;
    RibbonVector left;
    WakizashiScene *scene = g_scene;
    Ribbon *ribbon;

    effect_target_get_opt_pos(-1, 0xC, &right);
    effect_target_get_opt_pos(-1, 0xB, &left);
    ribbon = &scene->bladeRibbon;
    if (ribbon->colors[1].channel[3] < 2) {
        effect_task_free(task);
    } else {
        ribbon->colors[1].channel[3] -= 2;
        ribbon_trail_draw(ribbon, &left, &right);
    }
}
