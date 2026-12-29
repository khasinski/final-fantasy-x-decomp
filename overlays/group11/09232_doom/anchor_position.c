#include "common.h"

#include "shared/battle/resident_api.h"
#include "reaper_state.h"
extern float g_reaper_target_distance;
extern float g_reaper_anchor_offset_y;
extern float g_target_thickness_bias;
extern s32 g_caster_id;
extern s32 g_target_id;

extern float doom_get_target_thickness(s32);
extern void MsGetMapCenter(void *);

#include "doom_anchor_position.inc.c"
