#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
struct Chr;
extern struct Chr *g_reaper_chr;
extern s32 g_reaper_fade_done;
extern float D_01B009E0[4];
extern u8 g_reaper_motion_cmds[];
extern void *g_target_chr;
extern u8 g_target_optpos16[];

extern struct Chr *Ch_Allocate(s32);
extern void Ch_SetMotionType(struct Chr *, s32);
extern void Ch_SetFieldMode(struct Chr *, s32);
extern void Ch_SetGravMode(struct Chr *, s32);
extern void effect_sys_motion_seq_init(void *, void *, struct Chr *);

s32 doom_chr_init(void)
{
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
    D_01B009E0[0] = 0.0f;
    D_01B009E0[1] = 0.0f;
    D_01B009E0[2] = 0.0f;
    D_01B009E0[3] = 0.0f;
    effect_sys_motion_seq_init(g_reaper_motion_seq, g_reaper_motion_cmds, g_reaper_chr);
    Ch_OptposGet(g_target_chr, 0x10, g_target_optpos16);
    return 1;
}
