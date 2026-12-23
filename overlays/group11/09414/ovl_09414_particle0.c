#include "ffx/particle_step.h"
#include "particle_runtime.h"
#include "ovl_globals.h"
void sceVu0MulMatrix(void *,void *,void *);
extern HeapMgr D_01B00478;
extern int D_01B00458;
int func_01B01EB0(char *,...);
extern char D_01B02AB0[];

int sahagin_eaten_rock_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00478;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int sahagin_eaten_rock_close(Slot80 *p)
{
    func_01B01EB0(D_01B02AB0,D_01B00458);
    g_PppCurrentHeapMgr = &D_01B00478;
    _pppAllFreePObject(p);
    return 1;
}
