#include "common.h"
#include "families/death_magic/reaper_scene_globals.h"

extern void *g_reaper_chr;
extern int g_target_dies;
extern u8 g_target_root_pos[];
extern u8 g_target_optpos16[];
extern int g_reaper_fade_done;
struct Chr;
extern void Ch_SetOrgMatrix(struct Chr *, float *);
extern void effect_sys_motion_seq_update(void *);

int death_chr_update(void)
{
    Ch_SetOrgMatrix(g_reaper_chr, g_reaper_org_mtx);
    if (g_target_dies != 0) {
        effect_sys_motion_seq_update(g_target_dies_motion_seq);
    } else {
        effect_sys_motion_seq_update(g_target_survives_motion_seq);
    }
    func_01B04150(g_reaper_pos, 5.0f);
    func_01B04148(g_reaper_org_mtx, 20000.0f);
    func_01B04150(g_target_root_pos, 5.0f);
    func_01B04150(g_target_optpos16, 5.0f);
    return g_reaper_fade_done == 0;
}
