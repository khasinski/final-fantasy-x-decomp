#include "common.h"

#include "shared/battle/resident_api.h"
#include "families/death_magic/reaper_target.h"

extern int g_target_count;
extern u8 *g_target_ids;
extern int g_effect_id;
extern int g_hit_target_count;
extern int g_hit_started_count;


#define SHARED_FN reaper_targets_init
#include "families/death_magic/reaper_target_list_init.inc.c"
#undef SHARED_FN
