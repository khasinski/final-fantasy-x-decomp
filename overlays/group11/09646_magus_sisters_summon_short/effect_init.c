#include "common.h"

#include "shared/battle/resident_api.h"
#include "scene_resources.h"
extern s32 g_ready_sent;

extern void effect_targets_init_battle(int effect_id);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void magus_summon_load_sisters(void);
extern void effect_tex_clut_cue_range(void *, s32, s32);
extern void effect_sound_cue_range(void *, s32, s32);

s32 magus_summon_short_init(s32 effect_id)
{
    g_effect_id = effect_id;
    effect_targets_init_battle(effect_id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    magus_summon_load_sisters();
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 1000);
    effect_sound_cue_range(g_effect_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_cue_range(g_sound_oef2_data, 0, 1000);
    g_ready_sent = 0;
    return 0;
}
