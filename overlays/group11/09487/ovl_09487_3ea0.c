#include "particle_runtime.h"

extern float g_reaper_scale;
extern float g_reaper_part3_scale;
extern HeapCfg *particle_data;
extern HeapMgr g_particle_heap_mgr;
extern float g_reaper_anchor_pos[4];
extern float g_reaper_part3_local_pos[4];

extern void sceVu0CopyVector(void *, void *);

#define SHARED_FN reaper_orbit_part3_init
#include "shared/func_01B03DB8_09487.inc.c"
#undef SHARED_FN
