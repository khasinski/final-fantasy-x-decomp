#include "common.h"

#include "ovl_resident.h"
extern s32 g_effect_id;
extern s32 g_ready_sent;
extern u8 g_effect_oef2_data[];
extern u8 g_se_oef2_data[];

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
