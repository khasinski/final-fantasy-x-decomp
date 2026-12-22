#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
extern HeapMgr D_01B007B8;

int ovl_09730_43a0(Slot80 *a0)
{
    func_002675B0(a0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B007B8);
    return func_00267FA0(a0, PARTICLE_STEP_CALLBACKS) == 0;
}
