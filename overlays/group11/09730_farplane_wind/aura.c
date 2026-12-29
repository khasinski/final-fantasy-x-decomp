#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
extern float g_reaper_scale;
extern float g_aura_scale;
extern float g_aura_offset_y;
extern HeapCfg *particle_data;
extern HeapMgr g_particle_heap_mgr;
extern float g_reaper_anchor_pos[4];
extern int g_hits_done;

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

#define SHARED_FN reaper_aura_part2_update
#include "families/death_magic/reaper_aura_update.inc.c"
#undef SHARED_FN
