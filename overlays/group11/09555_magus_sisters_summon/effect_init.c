#include "common.h"

#include "shared/battle/resident_api.h"
#include "scene_resources.h"
extern s32 g_ready_sent;

extern void effect_targets_init_battle(int);
extern void effect_save_screen_color(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void effect_tex_clut_cue_range(void *, u16, u16);
extern void effect_sound_cue_range(void *, s32, s32);

s32 magus_summon_init(s32 effectId)
{
#include "shared/battle/battle_effect_resource_init.inc.c"
}
