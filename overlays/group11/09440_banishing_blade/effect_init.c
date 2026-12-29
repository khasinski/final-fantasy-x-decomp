/* EE Battle-Effect Overlay: group 0x11, file 09440 (0x01B00A70..0x01B00B00)
 * .text: 1 function (144 bytes)
 */
#include "common.h"

#include "shared/battle/resident_api.h"
#include "limit_resources.h"
extern int g_ready_sent;

void effect_targets_init_battle(int effectKey);
void effect_save_screen_color(void);
void effect_task_pool_init(void);
void effect_list_pool_init(void);
void effect_tex_clut_cue_range(void *resource, u16 first, u16 last);
void effect_sound_cue_range(void *resource, int first, int last);
void effect_sound_stream_cue(void *resource, int sound, int stream);

int banishing_blade_effect_init(int effectKey)
{
    g_effect_id = effectKey;
    effect_targets_init_battle(effectKey);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 0x3E8);
    effect_sound_cue_range(g_effect_oef2_data, 0, 0x3E8);
    effect_sound_stream_cue(g_effect_oef2_data, 5, 0);
    g_ready_sent = 0;
    return 0;
}
