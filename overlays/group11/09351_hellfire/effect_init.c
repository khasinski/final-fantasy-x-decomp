#include "common.h"
#include "shared/battle/resident_api.h"

/* Wait until group11/09351_hellfire/hellfire_effect_init.inc.c passes effect_id to effect_targets_init_battle
 * before including externs.h / shared/battle/effect_api.h here. */
extern unsigned char g_effect_oef2_data[];
extern unsigned char g_se_oef2_data[];
extern s32 g_effect_id;
extern s32 g_ready_sent;

extern void effect_targets_init_battle(void);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void hellfire_face_map_center(void);
extern void effect_tex_clut_cue_range(void *, u16, u16);
extern void effect_sound_cue_range(void *, s32, s32);

s32 hellfire_effect_init(s32 effect_id)
{
#include "hellfire_effect_init.inc.c"
}
