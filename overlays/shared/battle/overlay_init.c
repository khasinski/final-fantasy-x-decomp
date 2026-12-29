#include "resident_api.h"
/* Shared 09486-family overlay setup (128 B). */

extern int g_effect_id;
extern int g_ready_sent;
extern unsigned char g_ovl_res[];

extern void effect_targets_init_battle(int);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, unsigned short, unsigned short);
extern void effect_sound_cue_range(void *, int, int);

int effect_ovl_init(int effectId)
{
    g_effect_id = effectId;
    effect_targets_init_battle(effectId);
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(g_ovl_res);
    effect_tex_clut_cue_range(g_ovl_res, 0, 1000);
    effect_sound_cue_range(g_ovl_res, 0, 1000);
    g_ready_sent = 0;
    return 0;
}
