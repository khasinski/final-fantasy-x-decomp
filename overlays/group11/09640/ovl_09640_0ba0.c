#include "common.h"

#include "ovl_resident.h"
extern void *D_01B087F0;
extern s32 D_01B087F4;
extern u8 D_01B0E0A0[];
extern u8 D_01B64940[];

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, int, int);
extern void effect_sound_cue_range(void *, int, int);
extern void effect_sound_stream_cue(void *, int, int);

int rock_swirl_init(void *a0)
{
    D_01B087F0 = a0;
    effect_targets_init_battle();
    effect_save_screen_color();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(13312, 2048);
    op_oef2_set2(D_01B0E0A0);
    effect_tex_clut_cue_range(D_01B0E0A0, 0, 1000);
    effect_sound_cue_range(D_01B0E0A0, 0, 1000);
    op_oef2_set2(D_01B64940);
    effect_sound_cue_range(D_01B64940, 0, 1000);
    op_oef2_set2(D_01B64940);
    effect_sound_stream_cue(D_01B64940, 0, 0);
    D_01B087F4 = 0;
    return 0;
}
