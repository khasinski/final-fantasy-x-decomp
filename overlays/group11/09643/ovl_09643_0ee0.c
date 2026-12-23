/* EE Battle-Effect Overlay: group 0x11, file 09643 (0x01B00EE0..0x01B00F80)
 * .text: 1 function (160 bytes)
 */
#include "common.h"

#include "ovl_resident.h"
extern int D_01B09358;
extern int D_01B0935C;
extern u8 D_01B0EBE0[];
extern u8 D_01BDE0A0[];

void effect_targets_init_battle(void);
void effect_save_screen_color(void);
void effect_task_pool_init(void);
void effect_list_pool_init(void);
void effect_tex_clut_cue_range(void *a0, int a1, int a2);
void effect_sound_cue_range(void *a0, int a1, int a2);
void effect_sound_stream_cue(void *a0, int a1, int a2);

int bahamut_summon_short_init(int a0)
{
    D_01B09358 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B0EBE0);
    effect_tex_clut_cue_range(D_01B0EBE0, 0, 2);
    effect_sound_cue_range(D_01B0EBE0, 0, 0x3E8);
    op_oef2_set2(D_01BDE0A0);
    effect_sound_stream_cue(D_01BDE0A0, 0, 0);
    D_01B0935C = 0;
    return 0;
}
