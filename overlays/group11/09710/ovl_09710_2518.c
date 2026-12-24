#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float g_yuna_ripple_y;
extern float g_tidus_ripple_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_s2_ripple_parts[];
extern int g_tidus_chr;
extern int g_yuna_chr;

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void lake_build_surface_mtx_bone3(void *, int, float, float);

#define SHARED_FN macalania_spring3_s2_ripple_update
#define SHARED_S1 g_s2_ripple_parts
#include "shared/func_01B02518_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
