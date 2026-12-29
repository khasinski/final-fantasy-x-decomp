#include "common.h"
#include "shared/battle/resident_api.h"

extern void *g_reaper_chr;
extern void *g_reaper_mdc;

void reaper_reset_calc_norm(void)
{
    Ch_SetCalcNorm(g_reaper_chr, 0);
    g_reaper_mdc = 0;
}
