#include "common.h"

#include "shared/battle/resident_api.h"
#include "families/death_magic/death_heap_globals.h"
extern u8 g_reaper_anchor_mtx;
extern struct Chr *g_caster_chr;
extern u8 g_reaper_org_mtx;

extern void reaper_compute_anchor_mtx(void *, struct Chr *);
extern void effect_sys_motion_seq_update(void *);

int death_fury_chr_update(void)
{
    float mat[4][4];

    reaper_compute_anchor_mtx(&g_reaper_anchor_mtx, g_caster_chr);
    mtx_make_scale_uniform(mat, g_reaper_scale * 0.00100000005f);
    sceVu0MulMatrix(&g_reaper_org_mtx, &g_reaper_anchor_mtx, mat);
    Ch_SetOrgMatrix(g_reaper_chr, &g_reaper_org_mtx);
    effect_sys_motion_seq_update(&g_reaper_motion_seq);
    return g_reaper_fade_done == 0;
}
