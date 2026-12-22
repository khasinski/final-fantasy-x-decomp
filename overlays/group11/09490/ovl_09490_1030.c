#include "common.h"

#include "ovl_resident.h"
extern s32 D_01B0B2C8;
extern s32 D_01B0B2CC;
extern u8 D_01B10AB0[];

extern void reels_cue_extra_tex(void);
extern void effect_targets_init_battle_no_arg(s32);
extern void effect_tex_clut_cue_range(void *, s32, s32);
extern void effect_save_screen_color(void);
extern void effect_sound_cue_range(void *, s32, s32);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

s32 reels_ovl_init(s32 arg0) {
    D_01B0B2C8 = arg0;
    effect_targets_init_battle_no_arg(arg0);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    reels_cue_extra_tex();
    op_oef2_set2(D_01B10AB0);
    effect_tex_clut_cue_range(D_01B10AB0, 0, 1000);
    effect_sound_cue_range(D_01B10AB0, 0, 1000);
    D_01B0B2CC = 0;
    return 0;
}
