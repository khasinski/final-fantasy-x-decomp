#include "ffx/particle_step.h"
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
void sceVu0MulMatrix(void *a, void *b, void *c);
int effect_debug_log(char *fmt, ...);
extern char g_msg_s2_hand_splash_close[];

int macalania_spring3_hand_splash_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int macalania_spring3_hand_splash_close(Slot80 *p)
{
    effect_debug_log(g_msg_s2_hand_splash_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
