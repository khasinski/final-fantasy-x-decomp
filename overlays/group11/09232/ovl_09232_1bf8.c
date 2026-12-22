#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern HeapMgr D_01B00808;


s32 func_01B01BF8(Slot80 *s1) {
    func_002675B0(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B00808);
    return func_00267FA0(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
