#include "ovl_resident.h"
#include "externs.h"
typedef unsigned char u8;

extern int g_ovl_9884;

extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);

int tanker_explosion_init(int a0)
{
    g_ovl_9880 = a0;
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(&g_ovl_f140);
    effect_tex_clut_cue_range(&g_ovl_f140, 0, 14);
    effect_sound_cue_range(&g_ovl_f140, 0, 1000);
    g_ovl_9884 = 0;
    return 0;
}
