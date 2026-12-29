#include "shared/particle/particle_resource_bindings.h"

extern float g_reaper_scale;
extern float g_reaper_part3_scale;
extern HeapCfg *particle_data;
extern HeapMgr g_particle_heap_mgr;
extern float g_reaper_anchor_pos[4];
extern float g_reaper_part3_local_pos[4];

extern void sceVu0CopyVector(void *, void *);

#define SHARED_FN reaper_orbit_part3_init
#include "families/death_magic/reaper_orbit_init.inc.c"
#undef SHARED_FN
