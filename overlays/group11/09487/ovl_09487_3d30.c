#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B00748;
extern float D_01B00758;
extern float D_01B0075C;
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;
extern float D_01B00A00[4];
extern int D_01B00AA4;

extern u8 g_pppWorldMatrix;
extern u8 g_pppCameraMatrix;
extern u8 g_pppWorldViewMatrix;
extern u8 g_pppScreenMatrix;
extern u8 g_pppWorldScreenMatrix;

#define SHARED_FN reaper_aura_part2_update
#include "shared/func_01B03C48_09487.inc.c"
#undef SHARED_FN
