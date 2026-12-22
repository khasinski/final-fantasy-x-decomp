#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern float D_01B00748;
extern float D_01B00764;
extern HeapMgr D_01B007B8;



int func_01B03820(Slot80 *p)
{
    float s;

    s = D_01B00748 * D_01B00764;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
    p->pose.scale[3] = 1.0f;
    func_002675B0(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    {
        HeapMgr *h = &D_01B007B8;
        g_PppCurrentHeapMgr = h;
    }
    return func_00267FA0(p, PARTICLE_STEP_CALLBACKS) == 0;
}
