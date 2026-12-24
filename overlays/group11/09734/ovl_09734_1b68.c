#include "ffx/particle_step.h"
/* Overlay 9250: particle and scene helpers. */
#include "timed_effect.h"
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr g_particle_heap_mgr;


void sceVu0MulMatrix(void *a, void *b, void *c);


int particle_step_pobject_alive(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
