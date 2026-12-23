#include "ffx/particle_step.h"
/* Battle-effect overlay 09533: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B006D0;
extern int D_01B00E60;
extern char D_01B03870[];


void sceVu0MulMatrix(void *a, void *b, void *c);

int func_01B02BC0(char *fmt, ...);

int ss_liki_splash_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B006D0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int ss_liki_splash_close(Slot80 *p)
{
    func_01B02BC0(D_01B03870, D_01B00E60);
    g_PppCurrentHeapMgr = &D_01B006D0;
    _pppAllFreePObject(p);
    return 1;
}
