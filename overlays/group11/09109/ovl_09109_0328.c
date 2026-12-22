/* Shared init routine (136 B, 09109 @ 0x01B00328). */

#include "common.h"

#include "ovl_resident.h"
extern void *g_52d0;
extern int g_52d4;
extern u8 g_b410[];

extern void fn_0a58(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void fn_0528(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);

int effect_ovl_init_with_setup(void *a0)
{
    g_52d0 = a0;
    fn_0a58();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    fn_0528();
    op_oef2_set2(g_b410);
    effect_tex_clut_cue_range(g_b410, 0, 1000);
    effect_sound_cue_range(g_b410, 0, 1000);
    g_52d4 = 0;
    return 0;
}
