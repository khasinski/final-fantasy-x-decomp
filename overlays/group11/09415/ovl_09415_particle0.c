#include "ffx/particle_step.h"
#include "particle_runtime.h"
#include "ovl_globals.h"
void sceVu0MulMatrix(void *,void *,void *);
extern HeapMgr D_01B005B8;
extern int D_01B00594;
int func_01B01CA8(char *,...);
extern char D_01B028B0[];

int sahagin_dive_tidus_splash_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B005B8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int sahagin_dive_tidus_splash_close(Slot80 *p)
{
    g_PppCurrentHeapMgr = &D_01B005B8;
    _pppAllFreePObject(p);
    func_01B01CA8(D_01B028B0,D_01B00594);
    return 1;
}
