#include "common.h"

#include "shared/battle/resident_api.h"
#include "reaper_state.h"
#include "shared/battle/effect_api.h"
struct Chr;
extern struct Chr *g_reaper_chr;
extern s32 g_reaper_fade_done;
extern float g_reaper_rot[4];
extern u8 g_reaper_motion_cmds[];
extern void *g_target_chr;
extern u8 g_target_optpos16[];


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
    g_reaper_rot[0] = 0.0f;
    g_reaper_rot[1] = 0.0f;
    g_reaper_rot[2] = 0.0f;
    g_reaper_rot[3] = 0.0f;
    effect_sys_motion_seq_init(g_reaper_motion_seq, g_reaper_motion_cmds, g_reaper_chr);
    Ch_OptposGet(g_target_chr, 0x10, g_target_optpos16);
    return 1;
}
