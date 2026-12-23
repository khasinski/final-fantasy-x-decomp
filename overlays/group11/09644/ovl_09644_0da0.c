#include "common.h"

#include "ovl_resident.h"
extern int D_01B08940;
extern int D_01B08944;
extern u8 D_01B0E1E0[];
extern u8 D_01BDC740[];

extern void yojimbo_summon_load_gate(void);
extern void effect_targets_init_battle(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_save_screen_color(void);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

int yojimbo_summon_short_effect_init(int a0)
{
    D_01B08940 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    yojimbo_summon_load_gate();
    op_oef2_set2(D_01B0E1E0);
    effect_tex_clut_cue_range(D_01B0E1E0, 0, 0x12);
    effect_sound_cue_range(D_01B0E1E0, 0, 1000);
    op_oef2_set2(D_01BDC740);
    effect_sound_cue_range(D_01BDC740, 0, 1000);
    op_oef2_set2(D_01BDC740);
    effect_sound_stream_cue(D_01BDC740, 1, 0);
    D_01B08944 = 0;
    return 0;
}
