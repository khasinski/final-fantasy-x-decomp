#include "common.h"
#include "shared/battle/resident_api.h"

extern void *g_caster_chr;

int energy_ray_cleanup(void)
{
    Ch_EnClip(g_caster_chr, 1);
    return 0;
}
