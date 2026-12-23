#include "common.h"

#include "ovl_resident.h"
extern s32 D_01B0C6F8;
extern s32 D_01B0C6FC;
extern u8 D_01B11E30[];
extern u8 D_01BCD960[];

extern void effect_targets_init_battle(void);
extern void effect_tex_clut_cue_range(void *, s32, s32);
extern void effect_save_screen_color(void);
extern void effect_sound_cue_range(void *, s32, s32);
extern void effect_sound_stream_cue(void *, s32, s32);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

s32 shiva_summon_effect_init(s32 a0)
{
    D_01B0C6F8 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B11E30);
    effect_tex_clut_cue_range(D_01B11E30, 0, 1000);
    effect_sound_cue_range(D_01B11E30, 0, 1000);
    op_oef2_set2(D_01BCD960);
    effect_sound_cue_range(D_01BCD960, 0, 1000);
    op_oef2_set2(D_01BCD960);
    effect_sound_stream_cue(D_01BCD960, 4, 0);
    effect_sound_stream_cue(D_01BCD960, 5, 1);
    D_01B0C6FC = 0;
    return 0;
}
