#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern int g_effect_id;
extern int g_ready_sent;
extern u8 g_res_data[];


int sink_death_init(int effect_id)
{
    g_effect_id = effect_id;
    effect_targets_init_battle(effect_id);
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
