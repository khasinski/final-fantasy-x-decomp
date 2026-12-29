#include "common.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"
extern int g_ready_sent;
extern u8 g_sound_oef2_data[]; /* 0x01BEEEF0 */


int diamond_dust_effect_init(int effect_id)
{
    g_effect_id = effect_id;
    effect_targets_init_battle(effect_id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 0x3E8);
    effect_sound_cue_range(g_effect_oef2_data, 0, 0x3E8);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_cue_range(g_sound_oef2_data, 0, 0x3E8);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_stream_cue(g_sound_oef2_data, 3, 0);
    effect_sound_stream_cue(g_sound_oef2_data, 4, 1);
    g_ready_sent = 0;
    return 0;
}
