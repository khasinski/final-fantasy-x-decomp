#include "common.h"

#include "ovl_resident.h"
extern u32 D_01B0A2F0;
extern u32 D_01B0A2F4;
extern u8 D_01B0FA30[];
extern u8 D_01BDDF90[];

void effect_targets_init_battle(void);
void effect_save_screen_color(void);
void effect_task_pool_init(void);
void effect_list_pool_init(void);
void effect_tex_clut_cue_range(void *a0, int a1, int a2);
void effect_sound_cue_range(void *a0, int a1, int a2);
void effect_sound_stream_cue(void *a0, int a1, int a2);

int yojimbo_summon_effect_init(u32 a0)
{
    D_01B0A2F0 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B0FA30);
    effect_tex_clut_cue_range(D_01B0FA30, 0, 0x12);
    effect_sound_cue_range(D_01B0FA30, 0, 0x3E8);
    op_oef2_set2(D_01BDDF90);
    effect_sound_cue_range(D_01BDDF90, 0, 0x3E8);
    op_oef2_set2(D_01BDDF90);
    effect_sound_stream_cue(D_01BDDF90, 3, 0);
    effect_sound_stream_cue(D_01BDDF90, 4, 1);
    D_01B0A2F4 = 0;
    return 0;
}
