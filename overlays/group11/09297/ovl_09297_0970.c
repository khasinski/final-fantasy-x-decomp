#include "common.h"

#include "ovl_resident.h"
extern int g_effect_id;
extern int g_ready_sent;
extern u8 g_res_data[];

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);

int sink_death_init(int arg0)
{
    g_effect_id = arg0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_res_data);
    effect_tex_clut_cue_range(g_res_data, 0, 8);
    effect_sound_cue_range(g_res_data, 0, 1000);
    g_ready_sent = 0;
    return 0;
}
