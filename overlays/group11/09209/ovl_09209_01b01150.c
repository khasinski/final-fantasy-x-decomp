#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int g_ready_sent;
extern u8 g_sound_oef2_data[]; /* 0x01BEEEF0 */

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);

int diamond_dust_effect_init(int a0)
{
    g_effect_id = a0;
    effect_targets_init_battle();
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
