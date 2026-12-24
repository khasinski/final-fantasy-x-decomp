#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int g_effect_id;
extern int g_ready_sent;

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *a0, int a1, int a2);
extern void effect_sound_cue_range(void *a0, int a1, int a2);
extern void effect_sound_stream_cue(void *a0, int a1, int a2);

int summon_ovl_init_with_streams(int a0)
{
    g_effect_id = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 4);
    effect_sound_cue_range(g_effect_oef2_data, 0, 1000);
    op_oef2_set2(g_stream_oef2_data);
    effect_sound_stream_cue(g_stream_oef2_data, 0, 0);
    effect_sound_stream_cue(g_stream_oef2_data, 1, 1);
    g_ready_sent = 0;
    return 0;
}
