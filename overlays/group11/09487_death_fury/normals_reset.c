#include "common.h"

#include "shared/battle/resident_api.h"
extern struct Chr *g_reaper_chr;
extern float g_reaper_anchor_back_dist;
extern float g_reaper_anchor_offset_y;
extern void *g_reaper_mdc;
extern float g_reaper_anchor_pos[4];

struct Chr;
extern float Ch_GetThicknessBtl(struct Chr *chr);

void reaper_reset_calc_norm(void)
{
    Ch_SetCalcNorm(g_reaper_chr, 0);
    g_reaper_mdc = 0;
}

#define SHARED_FN reaper_compute_anchor_mtx
#include "families/death_magic/reaper_anchor_matrix.inc.c"
#undef SHARED_FN
