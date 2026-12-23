#include "ovl_resident.h"
typedef unsigned char u8;

extern int g_ovl_8fd8;
extern int g_ovl_8fdc;
extern u8 g_ovl_e8a0[];
extern u8 g_ovl_1bc6ba0[];

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void shiva_summon_short_load_cloak(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);

int shiva_summon_short_effect_init(int a0)
{
    g_ovl_8fd8 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    shiva_summon_short_load_cloak();
    op_oef2_set2(g_ovl_e8a0);
    effect_tex_clut_cue_range(g_ovl_e8a0, 0, 1000);
    effect_sound_cue_range(g_ovl_e8a0, 0, 1000);
    op_oef2_set2(g_ovl_1bc6ba0);
    effect_sound_cue_range(g_ovl_1bc6ba0, 0, 1000);
    op_oef2_set2(g_ovl_1bc6ba0);
    effect_sound_stream_cue(g_ovl_1bc6ba0, 2, 0);
    effect_sound_stream_cue(g_ovl_1bc6ba0, 3, 1);
    g_ovl_8fdc = 0;
    return 0;
}
