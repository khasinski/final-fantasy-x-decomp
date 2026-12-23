#include "ffx/particle_step.h"
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B00808;
extern int D_01B012C0;
void sceVu0MulMatrix(void *a, void *b, void *c);
int func_01B03970(char *fmt, ...);
extern char D_01B04D18[];

int macalania_spring3_hand_ripple_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00808;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int macalania_spring3_hand_ripple_close(Slot80 *p)
{
    func_01B03970(D_01B04D18, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppAllFreePObject(p);
    return 1;
}
