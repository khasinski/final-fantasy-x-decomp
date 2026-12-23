#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int D_01B0A34C;
extern u8 D_01BEC6E0[];

extern void effect_targets_init_battle(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_save_screen_color(void);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

int diamond_dust_short_effect_init(int a0)
{
    D_01B0A348 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(&D_01B0FB90);
    effect_tex_clut_cue_range(&D_01B0FB90, 0, 1000);
    effect_sound_cue_range(&D_01B0FB90, 0, 1000);
    op_oef2_set2(D_01BEC6E0);
    effect_sound_cue_range(D_01BEC6E0, 0, 1000);
    op_oef2_set2(D_01BEC6E0);
    effect_sound_stream_cue(D_01BEC6E0, 1, 0);
    D_01B0A34C = 0;
    return 0;
}
