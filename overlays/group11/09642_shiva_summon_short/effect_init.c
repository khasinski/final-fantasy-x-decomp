#include "shared/battle/resident_api.h"
typedef unsigned char u8;

extern int g_effect_id;
extern int g_ready_sent;
extern u8 g_effect_oef2_data[];
extern u8 g_sound_oef2_data[];

extern void effect_targets_init_battle(int effect_id);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void shiva_summon_short_load_cloak(void);
extern void effect_tex_clut_cue_range(void *, unsigned short, unsigned short);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);

int shiva_summon_short_effect_init(int effect_id)
{
    g_effect_id = effect_id;
    effect_targets_init_battle(effect_id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    shiva_summon_short_load_cloak();
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 1000);
    effect_sound_cue_range(g_effect_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_cue_range(g_sound_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_stream_cue(g_sound_oef2_data, 2, 0);
    effect_sound_stream_cue(g_sound_oef2_data, 3, 1);
    g_ready_sent = 0;
    return 0;
}
