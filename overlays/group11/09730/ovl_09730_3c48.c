#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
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
#include "shared/func_01B03C48_09487.inc.c"
#undef SHARED_FN
