#include "ffx/particle_step.h"
/* Overlay 9250: particle and scene helpers. */
#include "timed_effect.h"
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr g_particle_heap_mgr;


void sceVu0MulMatrix(void *a, void *b, void *c);

extern int g_effect_frame;
extern char g_msg_s1_hit_close[],g_msg_s1_smoke_close[],g_msg_s1_shield_close[];
int effect_debug_log(char *,...);

int shield_break_shield_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int shield_break_shield_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_shield_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}
