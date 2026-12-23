#include "common.h"

extern int g_reaper_chr;
extern int g_reaper_mdc;
extern int Ch_SetCalcNorm(int, int);

void reaper_reset_calc_norm(void)
{
    Ch_SetCalcNorm(g_reaper_chr, 0);
    g_reaper_mdc = 0;
}
