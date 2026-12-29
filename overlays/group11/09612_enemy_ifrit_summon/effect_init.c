#include "common.h"

#include "shared/battle/resident_api.h"
#include "scene_resources.h"
extern int g_ready_sent;

extern void effect_targets_init_battle(int);
extern void effect_tex_clut_cue_range(void *, u16, u16);
extern void effect_save_screen_color(void);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

int dark_ifrit_summon_init(int effectId)
{
    g_effect_id = effectId;
    effect_targets_init_battle(effectId);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 1000);
    effect_sound_cue_range(g_effect_oef2_data, 0, 1000);
    op_oef2_set2(g_tex_se_oef2_data);
    effect_sound_cue_range(g_tex_se_oef2_data, 0, 1000);
    op_oef2_set2(g_tex_se_oef2_data);
    effect_sound_stream_cue(g_tex_se_oef2_data, 0, 1);
    g_ready_sent = 0;
    return 0;
}
