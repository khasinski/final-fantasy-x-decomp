#include "common.h"

extern void effect_target_get_opt_pos(int, int, void *);

void zanmato_get_blade_tip_pos(void *a0)
{
    effect_target_get_opt_pos(0, 12, a0);
}
