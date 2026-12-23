#include "common.h"

#include "ovl_resident.h"
extern s32 D_01B0AA58;
extern s32 D_01B0AA5C;
extern u8 D_01B10320[];
extern u8 D_01BEC260[];

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, s32, s32);
extern void effect_sound_cue_range(void *, s32, s32);

s32 dark_hellfire_effect_init(s32 a0)
{
#include "shared/func_01B01560_09555_body.inc.c"
}
