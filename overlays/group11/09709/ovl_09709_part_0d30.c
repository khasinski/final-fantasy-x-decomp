#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "ovl_globals.h"
/* Overlay 09709: particle update and cleanup callbacks. */
extern HeapMgr D_01B00658;
extern int D_01B00A90;
extern char D_01B02520[];
void sceVu0MulMatrix(void *, void *, void *);
int func_01B02170(char *, ...);

int macalania_spring2_hand_splash_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00658;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int macalania_spring2_hand_splash_close(Slot80 *p)
{
    func_01B02170(D_01B02520, D_01B00A90);
    g_PppCurrentHeapMgr = &D_01B00658;
    _pppAllFreePObject(p);
    return 1;
}
