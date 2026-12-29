/* Effect 09656 (Hellfire, second version of 09607): init that loads textures and sounds. The scene is started by
 * overlays/group11/09607_hellfire/particle_scene_start.inc.c and runs on two scripts. The picture gets darker; a piece of the battle ground
 * is made into a slab that follows bone 17 of the caster, flies to a point above the targets and breaks into 18
 * parts. A white flash follows, then three bursts appear on each target, and the last one deals the damage. */
#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_effect_id;
extern int g_ready_sent;
extern u8 g_effect_oef2_data[];
extern u8 g_sound_oef2_data[];

extern void effect_targets_init_battle(int id);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *res, u16 from, u16 to);
extern void effect_sound_cue_range(void *res, int from, int to);

int dark_hellfire_effect_init(int id)
{
    g_effect_id = id;
    effect_targets_init_battle(id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_effect_oef2_data);
    effect_tex_clut_cue_range(g_effect_oef2_data, 0, 1000);
    effect_sound_cue_range(g_effect_oef2_data, 0, 1000);
    op_oef2_set2(g_sound_oef2_data);
    effect_sound_cue_range(g_sound_oef2_data, 0, 1000);
    g_ready_sent = 0;
    return 0;
}
