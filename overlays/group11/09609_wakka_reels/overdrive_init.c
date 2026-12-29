#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/packet/packet_state.h"
extern s32 g_effect_id;
extern s32 g_ready_sent;
extern u8 g_effect_oef2_data;
extern u8 g_tex_se_oef2_data;

extern void reels_overdrive_cue_extra_tex(void);
extern void effect_targets_init_battle(s32 effect_id);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

s32 reels_overdrive_ovl_init(s32 effect_id) {
    g_effect_id = effect_id;
    effect_targets_init_battle(effect_id);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    reels_overdrive_cue_extra_tex();
    op_oef2_set2(&g_effect_oef2_data);
    effect_tex_clut_cue_range(&g_effect_oef2_data, 0, 0x3E8);
    effect_sound_cue_range(&g_effect_oef2_data, 0, 1);
    op_oef2_set2(&g_tex_se_oef2_data);
    effect_sound_cue_range(&g_tex_se_oef2_data, 0, 1);
    g_ready_sent = 0;
    return 0;
}
