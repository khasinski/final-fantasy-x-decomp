#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
extern HeapMgr D_01B007B8;

int particle_step_pobject_alive(Slot80 *a0)
{
    pppSetMatrix(a0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B007B8);
    return _pppRunPart(a0, PARTICLE_STEP_CALLBACKS) == 0;
}
