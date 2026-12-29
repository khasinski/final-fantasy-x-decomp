#include "common.h"

#include "shared/battle/resident_api.h"
extern u32 g_effect_id;
extern u32 g_ready_sent;
extern u8 g_effect_oef2_data[];
extern u8 g_sound_oef2_data[];

void effect_targets_init_battle(int);
void effect_save_screen_color(void);
void effect_task_pool_init(void);
void effect_list_pool_init(void);
void effect_tex_clut_cue_range(void *res, u16 from, u16 to);
void effect_sound_cue_range(void *res, int from, int to);
void effect_sound_stream_cue(void *res, int index, int stream);

int yojimbo_summon_effect_init(u32 eff_id)
{
    g_effect_id = eff_id;
    effect_targets_init_battle(eff_id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 0x12);
    effect_sound_cue_range(g_effect_oef2_data, 0, 0x3E8);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_cue_range(g_sound_oef2_data, 0, 0x3E8);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_stream_cue(g_sound_oef2_data, 3, 0);
    effect_sound_stream_cue(g_sound_oef2_data, 4, 1);
    g_ready_sent = 0;
    return 0;
}
