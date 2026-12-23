#include "common.h"

#include "ovl_resident.h"
extern int D_01B00658;
extern float D_01B0074C;
extern float D_01B00750;
extern int D_01B00768;
extern float D_01B00A00[4];

extern int Ch_SetCalcNorm(int, int);
struct Chr;
extern float Ch_GetThicknessBtl(struct Chr *chr);

void reaper_reset_calc_norm(void)
{
    Ch_SetCalcNorm(D_01B00658, 0);
    D_01B00768 = 0;
}

#define SHARED_FN reaper_compute_anchor_mtx
#include "shared/func_01B036D0_09487.inc.c"
#undef SHARED_FN
