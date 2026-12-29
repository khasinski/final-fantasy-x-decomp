#include "common.h"

#include "shared/battle/resident_api.h"
extern struct Chr *g_reaper_chr;

int effect_plight_dispose_done(void)
{
    Ch_SetCalcNorm(g_reaper_chr, 0);
    Sg_PLightDispose();
    return 1;
}
