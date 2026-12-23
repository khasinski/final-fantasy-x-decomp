#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;
extern u8 D_01B00A30;
extern int D_01B00AA4;
extern float D_01B00AB0[4];

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

extern void func_01B05610(void *, int, int, int, float, float);

#define SHARED_FN reaper_orbit_part3_update
#include "shared/func_01B03E90_09487.inc.c"
#undef SHARED_FN
