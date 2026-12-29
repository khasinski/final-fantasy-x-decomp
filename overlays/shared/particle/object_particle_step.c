#include "particle_step.h"
#include "particle_resource_bindings.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
extern HeapMgr g_particle_heap_mgr;
int particle_step_pobject_alive(Slot80 *pobj) {
    pppSetMatrix(pobj);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(pobj, PARTICLE_STEP_CALLBACKS) == 0;
}
