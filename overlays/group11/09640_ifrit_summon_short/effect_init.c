#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_effect_id;
extern s32 g_ready_sent;
extern u8 g_effect_oef2_data[];
extern u8 g_sound_oef2_data[];

extern void effect_targets_init_battle(int id);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, u16, u16);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);

int rock_swirl_init(int id)
{
    g_effect_id = id;
    effect_targets_init_battle(id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(13312, 2048);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 1000);
    effect_sound_cue_range(g_effect_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_cue_range(g_sound_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_stream_cue(g_sound_oef2_data, 0, 0);
    g_ready_sent = 0;
    return 0;
}
