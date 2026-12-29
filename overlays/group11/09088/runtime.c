#include "shared/target/target_list_scene.h"

#include "shared/battle/resident_api.h"
extern struct Oef2Hdr g_effect_oef2_data;
void effect_set_map_color_mod(int);
void effect_task_pool_init(void);

int effect_simple_ovl_init(int id)
{
    g_effect_id = id;
    effect_targets_init_battle(id);
    effect_save_screen_color_no_bg();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(&g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(&g_effect_oef2_data, 0, 1000, 1);
    op_oef2_sound_cue_multi(&g_effect_oef2_data, 0, 1000, 1);
    g_ready_sent = 0;
    return 0;
}

int effect_simple_ovl_fini(int a)
{
    effect_restore_screen_color_no_bg();
    effect_set_map_color_mod(0);
    return effect_empty_callback_stub(a);
}
