#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B0DEA8;
extern s32 D_01B0DEAC;
extern u8 D_01B17DF0;
extern u8 D_01C03DD0;

extern void reels_overdrive_cue_extra_tex(void);
extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

s32 reels_overdrive_ovl_init(void *arg0) {
    D_01B0DEA8 = arg0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    reels_overdrive_cue_extra_tex();
    op_oef2_set2(&D_01B17DF0);
    effect_tex_clut_cue_range(&D_01B17DF0, 0, 0x3E8);
    effect_sound_cue_range(&D_01B17DF0, 0, 1);
    op_oef2_set2(&D_01C03DD0);
    effect_sound_cue_range(&D_01C03DD0, 0, 1);
    D_01B0DEAC = 0;
    return 0;
}
