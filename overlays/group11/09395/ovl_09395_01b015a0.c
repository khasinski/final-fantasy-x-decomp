#include "common.h"

extern int D_01B00788;
extern int D_01B00978;
extern int Ch_SetCalcNorm(int, int);

void reaper_reset_calc_norm(void)
{
    Ch_SetCalcNorm(D_01B00788, 0);
    D_01B00978 = 0;
}
