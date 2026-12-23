/* EE Battle-Effect Overlay: group 0x11, file 09440 (0x01B00A70..0x01B00B00)
 * .text: 1 function (144 bytes)
 */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int D_01B0A1F4;

void effect_targets_init_battle(void);
void effect_save_screen_color(void);
void effect_task_pool_init(void);
void effect_list_pool_init(void);
void effect_tex_clut_cue_range(void *a0, int a1, int a2);
void effect_sound_cue_range(void *a0, int a1, int a2);
void effect_sound_stream_cue(void *a0, int a1, int a2);

int banishing_blade_effect_init(int a0)
{
    D_01B0A1F0 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B10910);
    effect_tex_clut_cue_range(D_01B10910, 0, 0x3E8);
    effect_sound_cue_range(D_01B10910, 0, 0x3E8);
    effect_sound_stream_cue(D_01B10910, 5, 0);
    D_01B0A1F4 = 0;
    return 0;
}
