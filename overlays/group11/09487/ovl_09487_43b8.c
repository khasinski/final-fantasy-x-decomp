#include "particle_runtime.h"
#include "ovl_resident.h"

extern float g_reaper_scale;
extern HeapCfg *particle_data;
extern HeapMgr g_particle_heap_mgr;
extern u8 g_reaper_anchor_pos[];


#define SHARED_FN reaper_portal_part0_init
#include "shared/func_01B042D0_09487.inc.c"
#undef SHARED_FN
