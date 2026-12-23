#include "ffx/particle_step.h"
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B003E0;
void sceVu0MulMatrix(void *a, void *b, void *c);
extern char D_01B02300[];
extern int D_01B00490;
int func_01B010B8(char *fmt, ...);

int bevelle_transform_part0_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B003E0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int bevelle_transform_part0_end(Slot80 *p)
{
    func_01B010B8(D_01B02300, D_01B00490);
    g_PppCurrentHeapMgr = &D_01B003E0;
    _pppAllFreePObject(p);
    return 1;
}
