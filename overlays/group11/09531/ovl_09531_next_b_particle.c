#include "ffx/particle_step.h"
/* Battle-effect overlay 09531: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B00470;
extern int D_01B00458;
extern char D_01B01518[];


void sceVu0MulMatrix(void *a, void *b, void *c);

int func_01B01190(char *fmt, ...);

int besaid_swim_part1_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00470;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int besaid_swim_part1_end(Slot80 *p)
{
    func_01B01190(D_01B01518, D_01B00458);
    g_PppCurrentHeapMgr = &D_01B00470;
    _pppAllFreePObject(p);
    return 1;
}
