#include "ffx/particle_step.h"
/* Battle-effect overlay 09584: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B00928;
extern int D_01B00D60;
extern char D_01B027F8[];


void sceVu0MulMatrix(void *a, void *b, void *c);

int func_01B023F0(char *fmt, ...);

int seymour_pyrefly_seymour_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00928;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int seymour_pyrefly_seymour_close(Slot80 *p)
{
    func_01B023F0(D_01B027F8, D_01B00D60);
    g_PppCurrentHeapMgr = &D_01B00928;
    _pppAllFreePObject(p);
    return 1;
}
