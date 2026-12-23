#include "common.h"

#include "ovl_resident.h"
extern s32 D_01B0D6B0;
extern s32 D_01B0D6B4;
extern u8 D_01B13FE0[];
extern u8 D_01BE9C10[];

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void func_01B01700(void);
extern void effect_tex_clut_cue_range(void *, s32, s32);
extern void effect_sound_cue_range(void *, s32, s32);

s32 hellfire_effect_init(s32 a0)
{
#include "shared/func_01B01500_09351_body.inc.c"
}
