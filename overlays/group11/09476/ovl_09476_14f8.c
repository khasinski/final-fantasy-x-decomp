#include "../../ribbon.h"

typedef struct {
    u8 pad00[0xF80];
    Ribbon ribbon;
} Ovl09476Work_14f8;

extern Ovl09476Work_14f8 *D_01B08868;

extern void ribbon_trail_draw(Ribbon *, RibbonVector *, RibbonVector *);
extern void effect_target_get_opt_pos(int, int, void *);
extern void effect_task_free(void *);

void wakizashi_blade_ribbon_task(void *a0)
{
    RibbonVector right;
    RibbonVector left;
    Ovl09476Work_14f8 *w = D_01B08868;
    Ribbon *ribbon;

    effect_target_get_opt_pos(-1, 0xC, &right);
    effect_target_get_opt_pos(-1, 0xB, &left);
    ribbon = &w->ribbon;
    if (ribbon->colors[1].channel[3] < 2) {
        effect_task_free(a0);
    } else {
        ribbon->colors[1].channel[3] -= 2;
        ribbon_trail_draw(ribbon, &left, &right);
    }
}
