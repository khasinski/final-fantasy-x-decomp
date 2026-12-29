#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern s32 g_effect_id;
extern s32 g_ready_sent;
extern u8 g_effect_oef2_data[];
extern u8 g_sound_oef2_data[];


s32 shiva_summon_effect_init(s32 effect_id)
{
    g_effect_id = effect_id;
    effect_targets_init_battle(effect_id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 1000);
    effect_sound_cue_range(g_effect_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_cue_range(g_sound_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_stream_cue(g_sound_oef2_data, 4, 0);
    effect_sound_stream_cue(g_sound_oef2_data, 5, 1);
    g_ready_sent = 0;
    return 0;
}
