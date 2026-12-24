#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
extern HeapMgr g_particle_heap_mgr;

int particle_step_pobject_alive(Slot80 *slot)
{
    pppSetMatrix(slot);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(slot, PARTICLE_STEP_CALLBACKS) == 0;
}
