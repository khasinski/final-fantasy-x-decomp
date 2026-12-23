#include "ffx/particle_step.h"
/* Battle-effect overlay 09419: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B007E8;
extern int D_01B01058;
extern char D_01B041B0[];


void sceVu0MulMatrix(void *a, void *b, void *c);

int func_01B03408(char *fmt, ...);

int geosgano_escape_s1_ripple_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B007E8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int geosgano_escape_s1_ripple_close(Slot80 *p)
{
    func_01B03408(D_01B041B0, D_01B01058);
    g_PppCurrentHeapMgr = &D_01B007E8;
    _pppAllFreePObject(p);
    return 1;
}
