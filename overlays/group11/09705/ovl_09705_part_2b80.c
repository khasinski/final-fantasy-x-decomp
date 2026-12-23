#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "ovl_globals.h"
/* Overlay 09705: particle update and cleanup callbacks. */
extern HeapMgr D_01B01068;
extern int D_01B012A0;
extern char D_01B03BC8[];
void sceVu0MulMatrix(void *, void *, void *);
int func_01B03748(char *, ...);

int celestial_mirror_sparkle_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B01068;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int celestial_mirror_sparkle_close(Slot80 *p)
{
    func_01B03748(D_01B03BC8, D_01B012A0);
    g_PppCurrentHeapMgr = &D_01B01068;
    _pppAllFreePObject(p);
    return 1;
}
