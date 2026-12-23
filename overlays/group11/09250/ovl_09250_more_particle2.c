#include "ffx/particle_step.h"
/* Overlay 9250: particle and scene helpers. */
#include "timed_effect.h"
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B00560;


void sceVu0MulMatrix(void *a, void *b, void *c);

extern int D_01B00850;
extern char D_01B02AC0[],D_01B02AE8[],D_01B02B18[];
int func_01B01E48(char *,...);

int shield_break_shield_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00560;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int shield_break_shield_close(Slot80 *p)
{
    func_01B01E48(D_01B02B18, D_01B00850);
    g_PppCurrentHeapMgr = &D_01B00560;
    _pppAllFreePObject(p);
    return 1;
}
