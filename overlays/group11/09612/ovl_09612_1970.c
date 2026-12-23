#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int D_01B0A3BC;

extern void effect_targets_init_battle(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_save_screen_color(void);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

int dark_ifrit_summon_init(int a0)
{
    D_01B0A3B8 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B0FC10);
    effect_tex_clut_cue_range(D_01B0FC10, 0, 1000);
    effect_sound_cue_range(D_01B0FC10, 0, 1000);
    op_oef2_set2(D_01C00070);
    effect_sound_cue_range(D_01C00070, 0, 1000);
    op_oef2_set2(D_01C00070);
    effect_sound_stream_cue(D_01C00070, 0, 1);
    D_01B0A3BC = 0;
    return 0;
}
