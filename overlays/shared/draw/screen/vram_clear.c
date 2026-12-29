#include "common.h"
#include "shared/battle/resident_api.h"
/* Shared 09146-family overlay setup (144 B). */

extern int g_ovl_arg;
extern int g_ready_sent;
extern unsigned char g_ovl_res[];

extern void effect_targets_init_battle(int);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, u16, u16);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);

int effect_ovl_init_with_vram_clear(int effectId)
{
    g_ovl_arg = effectId;
    effect_targets_init_battle(effectId);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_ovl_res);
    effect_tex_clut_cue_range(g_ovl_res, 0, 1000);
    effect_sound_cue_range(g_ovl_res, 0, 1000);
    effect_sound_stream_cue(g_ovl_res, 2, 0);
    g_ready_sent = 0;
    return 0;
}
