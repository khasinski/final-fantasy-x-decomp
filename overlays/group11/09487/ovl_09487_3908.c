#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern float D_01B00748;
extern float D_01B00764;
extern HeapMgr D_01B007B8;



int death_fury_ppp_step_part(Slot80 *p)
{
    float s;

    s = D_01B00748 * D_01B00764;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
    p->pose.scale[3] = 1.0f;
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    {
        HeapMgr *h = &D_01B007B8;
        g_PppCurrentHeapMgr = h;
    }
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
