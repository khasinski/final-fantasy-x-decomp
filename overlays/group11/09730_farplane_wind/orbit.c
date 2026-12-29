#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
extern HeapCfg *particle_data;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_reaper_anchor_mtx;
extern int g_hits_done;
extern float g_reaper_part3_local_pos[4];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void func_01B05610(void *, int, int, int, float, float);

#define SHARED_FN reaper_orbit_part3_update
#include "families/death_magic/reaper_orbit_update.inc.c"
#undef SHARED_FN
