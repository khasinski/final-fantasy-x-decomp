#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"

extern float g_reaper_scale;
extern HeapCfg *particle_data;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_reaper_anchor_pos[];

#include "families/death_magic/reaper_portal_init.inc.c"
