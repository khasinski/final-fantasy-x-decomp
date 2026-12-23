#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B007B8;
extern float D_01B007BC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00CC0[];
extern int D_01B012C4;
extern int D_01B012C8;

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void lake_build_surface_mtx_bone3(void *, int, float, float);

#define SHARED_FN macalania_spring3_s2_ripple_update
#define SHARED_S1 D_01B00CC0
#include "shared/func_01B02518_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
