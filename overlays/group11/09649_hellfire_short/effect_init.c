#include "common.h"

#include "shared/battle/resident_api.h"
extern s32 g_effect_id;
extern s32 g_ready_sent;
extern u8 g_effect_oef2_data[];
extern u8 g_se_oef2_data[];

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void hellfire_face_map_center(void);
extern void effect_tex_clut_cue_range(void *, u16, u16);
extern void effect_sound_cue_range(void *, s32, s32);

s32 hellfire_effect_init(s32 effect_id)
{
#include "group11/09351_hellfire/hellfire_effect_init.inc.c"
}
