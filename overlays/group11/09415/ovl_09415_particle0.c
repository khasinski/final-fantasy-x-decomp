#include "ffx/particle_step.h"
#include "particle_runtime.h"
#include "ovl_globals.h"
void sceVu0MulMatrix(void *,void *,void *);
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
int effect_debug_log(char *,...);
extern char g_msg_tida_splash_close[];

int sahagin_dive_tidus_splash_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int sahagin_dive_tidus_splash_close(Slot80 *p)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    effect_debug_log(g_msg_tida_splash_close,g_effect_frame);
    return 1;
}
