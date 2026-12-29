#include "common.h"

#include "shared/battle/resident_api.h"
#include "families/death_magic/reaper_scene_globals.h"
extern struct Chr *g_reaper_chr;
#ifdef FFX_EFFECT_JP
extern s32 g_target_dies;
#else
extern const s32 g_target_dies;
#endif
extern s32 g_reaper_fade_done;
extern float g_reaper_rot[4];
extern float g_reaper_scale[4];
extern u8 g_target_dies_motion_cmds[];
extern u8 g_target_survives_motion_cmds[];

struct Chr;
extern void effect_sys_motion_seq_init(void *, void *, struct Chr *);

s32 death_chr_init(void)
{
    g_reaper_fade_done = 0;
    if (g_reaper_chr == 0) {
        ChN_ReadSystemMGRP(0x3015, 1);
        g_reaper_chr = Ch_Allocate(0x3015);
        Ch_SetMotionType(g_reaper_chr, 1);
        Ch_SetFieldMode(g_reaper_chr, 1);
        Ch_SetGravMode(g_reaper_chr, 0);
    }
    g_reaper_scale[0] = 1.0f;
    g_reaper_scale[1] = 1.0f;
    g_reaper_scale[2] = 1.0f;
    g_reaper_scale[3] = 1.0f;
    g_reaper_rot[0] = 0.0f;
    g_reaper_rot[1] = 0.0f;
    g_reaper_rot[2] = 0.0f;
    g_reaper_rot[3] = 0.0f;
    if (g_target_dies != 0) {
        effect_sys_motion_seq_init(g_target_dies_motion_seq, g_target_dies_motion_cmds, g_reaper_chr);
    } else {
        effect_sys_motion_seq_init(g_target_survives_motion_seq, g_target_survives_motion_cmds, g_reaper_chr);
    }
    return 1;
}
