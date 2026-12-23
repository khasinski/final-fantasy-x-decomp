#include "scene.h"

#include "ovl_resident.h"
extern struct Oef2Hdr D_01B07A10;
void effect_set_map_color_mod(int);
void effect_task_pool_init(void);

int effect_simple_ovl_init(int id)
{
    D_01B02C40 = id;
    effect_targets_init_battle(id);
    effect_save_screen_color_no_bg();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(&D_01B07A10);
    op_oef2_tex_clut_cue_multi(&D_01B07A10, 0, 1000, 1);
    op_oef2_sound_cue_multi(&D_01B07A10, 0, 1000, 1);
    D_01B02C44 = 0;
    return 0;
}

int effect_simple_ovl_fini(int a)
{
    effect_restore_screen_color_no_bg();
    effect_set_map_color_mod(0);
    return func_01B008D8(a);
}
