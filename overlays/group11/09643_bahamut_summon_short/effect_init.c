/* Effect 09643: init of a short scene in which the summoned caster arrives; it cues the textures and sounds. The
 * scene is a short form of 09212 and uses much of its code. With the map hidden for the first 80 frames, the caster
 * turns and comes down from high above with four trails on its bones. When it lands, the first target appears, and
 * particles, blur and a screen shake follow. The scene deals no damage. */
/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B00EE0..0x01B00F80)
 * .text: 1 function (160 bytes)
 */
#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_effect_id;
extern int g_ready_sent;
extern u8 g_effect_oef2_data[];
extern u8 g_stream_oef2_data[];

void effect_targets_init_battle(int effect_id);
void effect_save_screen_color(void);
void effect_task_pool_init(void);
void effect_list_pool_init(void);
void effect_tex_clut_cue_range(void *resource, u16 first, u16 last);
void effect_sound_cue_range(void *res, int from, int to);
void effect_sound_stream_cue(void *resource, int sound, int stream);

int bahamut_summon_short_init(int effect_id)
{
    g_effect_id = effect_id;
    effect_targets_init_battle(effect_id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 2);
    effect_sound_cue_range(g_effect_oef2_data, 0, 0x3E8);
    op_oef2_set2(g_stream_oef2_data);
    effect_sound_stream_cue(g_stream_oef2_data, 0, 0);
    g_ready_sent = 0;
    return 0;
}
