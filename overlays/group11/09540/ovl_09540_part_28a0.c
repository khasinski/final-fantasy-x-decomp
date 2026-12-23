#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "ovl_globals.h"
/* Overlay 09540: particle update and cleanup callbacks. */
extern HeapMgr D_01B00AF8;
extern int D_01B01EB4;
extern char D_01B033F8[];
void sceVu0MulMatrix(void *, void *, void *);
int func_01B02FE0(char *, ...);

int kilika_port_smoke_fall_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00AF8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int kilika_port_smoke_fall_close(Slot80 *p)
{
    func_01B02FE0(D_01B033F8, D_01B01EB4);
    g_PppCurrentHeapMgr = &D_01B00AF8;
    _pppAllFreePObject(p);
    return 1;
}
