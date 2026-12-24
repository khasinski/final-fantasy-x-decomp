#include "common.h"

#include "ovl_resident.h"
extern void _pppAllFreePObject(void *);
#include "externs.h"
typedef struct {
    u8 raw[0x80];
} Slot2688;

extern void *g_reaper_chr;
extern u8 g_reaper_motion_cmds[];
extern u8 g_particle_heap_mgr[];
extern Slot2688 g_target_parts[];
extern s32 g_reaper_fade_done;
extern float g_soul_gather_pos[4];
extern struct Chr *g_monster_chr;

extern void effect_sys_motion_seq_init(void *, void *, void *);

s32 mega_death_target_part2_close(Slot2688 *a0) {
    s32 idx = a0 - g_target_parts;

    if (idx > g_target_count - 1) {
        return 1;
    }
    if (g_target_death_flags[idx] == 0) {
        return 1;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    _pppAllFreePObject(a0);
    return 1;
}

s32 mega_death_chr_init(void) {
    float f;

    g_reaper_fade_done = 0;
    if (g_reaper_chr == 0) {
        g_reaper_chr = Ch_Allocate(0x3015);
        ChN_ReadSystemMGRP(0x3015, 1);
        Ch_SetMotionType(g_reaper_chr, 1);
        Ch_SetFieldMode(g_reaper_chr, 1);
        Ch_SetGravMode(g_reaper_chr, 0);
    }
    f = g_reaper_scale;
    g_reaper_scale_vec[0] = f;
    g_reaper_scale_vec[1] = f;
    g_reaper_scale_vec[2] = f;
    g_reaper_scale_vec[3] = 1.0f;
    g_reaper_rot[0] = 0.0f;
    g_reaper_rot[1] = 0.0f;
    g_reaper_rot[2] = 0.0f;
    g_reaper_rot[3] = 0.0f;
    g_monster_chr = MsGetChrHandle(20);
    effect_sys_motion_seq_init(g_reaper_motion_seq, g_reaper_motion_cmds, g_reaper_chr);
    sceVu0CopyVector(g_soul_gather_pos, g_reaper_pos);
    g_soul_gather_pos[1] -= 10.0f;
    g_soul_gather_pos[2] -= 10.0f;
    return 1;
}
