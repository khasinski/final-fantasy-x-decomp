#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern s32 D_01B09714;

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void magus_summon_load_sisters(void);
extern void effect_tex_clut_cue_range(void *, s32, s32);
extern void effect_sound_cue_range(void *, s32, s32);

s32 magus_summon_short_init(s32 a0)
{
    D_01B09710 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    magus_summon_load_sisters();
    op_oef2_set2(D_01B0EFE0);
    effect_tex_clut_cue_range(D_01B0EFE0, 0, 1000);
    effect_sound_cue_range(D_01B0EFE0, 0, 1000);
    op_oef2_set2(D_01BC3630);
    effect_sound_cue_range(D_01BC3630, 0, 1000);
    D_01B09714 = 0;
    return 0;
}
