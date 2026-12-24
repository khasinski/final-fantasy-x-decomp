#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "ovl_globals.h"
/* Overlay 09705: particle update and cleanup callbacks. */
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern char g_msg_s1_kirakira2_close[];
void sceVu0MulMatrix(void *, void *, void *);
int effect_debug_log(char *, ...);

int celestial_mirror_sparkle2_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int celestial_mirror_sparkle2_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_kirakira2_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
