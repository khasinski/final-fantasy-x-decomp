#include "common.h"

#include "shared/battle/resident_api.h"
#include "doom_scene_state.h"
extern void *g_reaper_chr;
extern u8 g_reaper_motion_cmds[];
extern float g_reaper_rot[4];
extern u8 g_target_root_pos[];
extern u8 g_target_optpos16[];
extern s32 g_reaper_fade_done;
extern u8 g_reaper_motion_seq[];

extern void effect_sys_motion_seq_init(void *, void *, void *);
extern void doom_build_reaper_mtx(void *);
extern void effect_sys_motion_seq_update(void *);
extern void effect_debug_draw_point(void *, float);

s32 doom_chr_init(void) {
    g_reaper_fade_done = 0;
    if (g_reaper_chr == 0) {
        ChN_ReadSystemMGRP(0x3015, 1);
        g_reaper_chr = Ch_Allocate(0x3015);
        Ch_SetMotionType(g_reaper_chr, 1);
        Ch_SetFieldMode(g_reaper_chr, 1);
        Ch_SetGravMode(g_reaper_chr, 0);
    }
    g_reaper_scale_vec[0] = g_reaper_scale;
    g_reaper_scale_vec[1] = g_reaper_scale;
    g_reaper_scale_vec[2] = g_reaper_scale;
    g_reaper_scale_vec[3] = 1.0f;
    g_reaper_rot[0] = 0.0f;
    g_reaper_rot[1] = 0.0f;
    g_reaper_rot[2] = 0.0f;
    g_reaper_rot[3] = 0.0f;
    effect_sys_motion_seq_init(g_reaper_motion_seq, g_reaper_motion_cmds, g_reaper_chr);
    Ch_OptposGet(g_target_chr, 0x10, g_target_optpos16);
    return 1;
}

s32 doom_chr_update(void) {
    u8 unused[0xA0]; /* DEBT(PADDING): stack space that nothing uses */

    g_reaper_scale_vec[0] = g_reaper_scale;
    g_reaper_scale_vec[1] = g_reaper_scale;
    g_reaper_scale_vec[2] = g_reaper_scale;
    g_reaper_scale_vec[3] = 1.0f;
    doom_build_reaper_mtx(g_reaper_org_mtx);
    Ch_SetOrgMatrix(g_reaper_chr, g_reaper_org_mtx);
    effect_sys_motion_seq_update(g_reaper_motion_seq);
    effect_debug_draw_point(g_target_root_pos, 5.0f);
    effect_debug_draw_point(g_target_optpos16, 5.0f);
    return g_reaper_fade_done == 0;
}
