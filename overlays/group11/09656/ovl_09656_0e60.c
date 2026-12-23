#include "common.h"

#include "ovl_resident.h"
extern int D_01B0A858;
extern int D_01B0A85C;
extern u8 D_01B100E0[];
extern u8 D_01BABFD0[];

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *a0, int a1, int a2);
extern void effect_sound_cue_range(void *a0, int a1, int a2);

int dark_hellfire_effect_init(int a0)
{
    D_01B0A858 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B100E0);
    effect_tex_clut_cue_range(D_01B100E0, 0, 1000);
    effect_sound_cue_range(D_01B100E0, 0, 1000);
    op_oef2_set2(D_01BABFD0);
    effect_sound_cue_range(D_01BABFD0, 0, 1000);
    D_01B0A85C = 0;
    return 0;
}
