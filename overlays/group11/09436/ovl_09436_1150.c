#include "common.h"

extern void effect_target_set_org_mtx(int, void *);

void energy_rain_clear_caster_mtx(void)
{
    effect_target_set_org_mtx(-1, 0);
}
