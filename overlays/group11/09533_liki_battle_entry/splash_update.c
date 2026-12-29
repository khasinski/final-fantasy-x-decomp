#include "ffx/particle_step.h"
/* Battle-effect overlay 09533: byte-exact C helpers and callbacks. */
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_globals.h"

extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s0_splash_close[];


void sceVu0MulMatrix(void *a, void *b, void *c);

int effect_debug_log(char *fmt, ...);

int ss_liki_splash_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int ss_liki_splash_close(Slot80 *p)
{
    effect_debug_log(g_msg_s0_splash_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
