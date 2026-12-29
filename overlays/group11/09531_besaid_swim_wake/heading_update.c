#include "ffx/particle_step.h"
/* Battle-effect overlay 09531: byte-exact C helpers and callbacks. */
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_globals.h"

extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s0_heading_close[];


void sceVu0MulMatrix(void *a, void *b, void *c);

int effect_debug_log(char *fmt, ...);

int besaid_swim_part1_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int besaid_swim_part1_end(Slot80 *p)
{
    effect_debug_log(g_msg_s0_heading_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
