#include "ffx/particle_step.h"
/* Battle-effect overlay 09420: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B00880;
extern int D_01B01258;
extern char D_01B04568[];


void sceVu0MulMatrix(void *a, void *b, void *c);

int func_01B03858(char *fmt, ...);

int geosgano_distortion_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00880;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int geosgano_distortion_close(Slot80 *p)
{
    func_01B03858(D_01B04568, D_01B01258);
    g_PppCurrentHeapMgr = &D_01B00880;
    _pppAllFreePObject(p);
    return 1;
}
