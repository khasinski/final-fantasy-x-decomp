#include "common.h"
#include "reaper_state.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern void *g_reaper_chr;
extern u8 g_target_root_pos[];
extern u8 g_target_optpos16[];
extern int g_reaper_fade_done;

extern void doom_build_reaper_mtx(void *);
struct Chr;
extern void effect_debug_draw_point(void *, float);

int doom_chr_update(void)
{
    u8 unused[0xA0];
    float f = g_reaper_scale;

    (void)unused;
    g_reaper_scale_vec[0] = f;
    g_reaper_scale_vec[1] = f;
    g_reaper_scale_vec[2] = f;
    g_reaper_scale_vec[3] = 1.0f;
    doom_build_reaper_mtx(g_reaper_org_mtx);
    Ch_SetOrgMatrix(g_reaper_chr, g_reaper_org_mtx);
    effect_sys_motion_seq_update(g_reaper_motion_seq);
    effect_debug_draw_point(g_target_root_pos, 5.0f);
    effect_debug_draw_point(g_target_optpos16, 5.0f);
    return g_reaper_fade_done == 0;
}
