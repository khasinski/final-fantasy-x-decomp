#include "common.h"

#include "shared/battle/resident_api.h"
#include "group11/09209_diamond_dust/diamond_dust_scene_state.h"
extern int g_ready_sent;
extern u8 g_sound_oef2_data[];

extern void effect_targets_init_battle(int effect_id);
extern void effect_tex_clut_cue_range(void *, u16, u16);
extern void effect_save_screen_color(void);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

int diamond_dust_short_effect_init(int effect_key)
{
    g_effect_id = effect_key;
    effect_targets_init_battle(effect_key);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(&g_effect_oef2_data);
    effect_tex_clut_cue_range(&g_effect_oef2_data, 0, 1000);
    effect_sound_cue_range(&g_effect_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_cue_range(g_sound_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_stream_cue(g_sound_oef2_data, 1, 0);
    g_ready_sent = 0;
    return 0;
}
