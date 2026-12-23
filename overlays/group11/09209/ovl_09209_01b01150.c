#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int D_01B0BC2C;
extern u8 D_01BEEE00[]; /* 0x01BEEEF0 */

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);

int diamond_dust_effect_init(int a0)
{
    D_01B0BC28 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B123A0);
    effect_tex_clut_cue_range(D_01B123A0, 0, 0x3E8);
    effect_sound_cue_range(D_01B123A0, 0, 0x3E8);
    op_oef2_set2(D_01BEEE00);
    effect_sound_cue_range(D_01BEEE00, 0, 0x3E8);
    op_oef2_set2(D_01BEEE00);
    effect_sound_stream_cue(D_01BEEE00, 3, 0);
    effect_sound_stream_cue(D_01BEEE00, 4, 1);
    D_01B0BC2C = 0;
    return 0;
}
