#include "common.h"

#include "ovl_resident.h"
extern float g_reaper_target_distance;
extern float g_reaper_anchor_offset_y;
extern float g_target_thickness_bias;
extern s32 g_caster_id;
extern s32 g_target_id;

extern s32 effect_chr_get_team_side(s32);
extern float doom_get_target_thickness(s32);
extern void MsGetMapCenter(void *);

#define SHARED_FN doom_compute_anchor_pos
#define SHARED_S1 effect_chr_get_team_side
#define SHARED_S2 g_caster_id
#define SHARED_S3 g_target_id
#define SHARED_S4 doom_get_target_thickness
#include "shared/func_01B01038_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
