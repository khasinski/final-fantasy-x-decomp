#include "shared/particle_step.h"
#include "shared/particle_runtime.h"
#include "common.h"
#include "shared/resident_api.h"
#include "shared/resident_globals.h"

extern HeapMgr g_particle_heap_mgr;


s32 particle_step_pobject_alive(Slot80 *s1) {
    pppSetMatrix(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
