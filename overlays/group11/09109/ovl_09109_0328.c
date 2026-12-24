/* Shared init routine (136 B, 09109 @ 0x01B00328). */

#include "common.h"

#include "ovl_resident.h"
extern void *g_effect_id;
extern int g_ready_sent;
extern u8 g_main_oef2_data[];

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_ovl_setup_hook(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);

int effect_ovl_init_with_setup(void *a0)
{
    g_effect_id = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    effect_ovl_setup_hook();
    op_oef2_set2(g_main_oef2_data);
    effect_tex_clut_cue_range(g_main_oef2_data, 0, 1000);
    effect_sound_cue_range(g_main_oef2_data, 0, 1000);
    g_ready_sent = 0;
    return 0;
}
