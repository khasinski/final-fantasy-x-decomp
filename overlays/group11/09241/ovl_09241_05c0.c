#include "ovl_resident.h"
/* Shared 09241-family overlay setup (120 B, 4+ containers). */

extern int g_effect_id;
extern int g_ready_sent;
extern unsigned char g_ovl_res[];

extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);

int effect_ovl_init_no_targets(int arg)
{
    g_effect_id = arg;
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
