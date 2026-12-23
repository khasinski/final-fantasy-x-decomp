#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "common.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern int D_01B009B4;
extern float D_01B007AC;
extern HeapMgr D_01B00800;


int doom_target_curse_part1_update(Slot80 *s1)
{
    if (D_01B009B4 == 0) {
        return 0;
    }
    {
        float f = D_01B007AC;
        s1->pose.scale[3] = 1.0f;
        s1->pose.scale[0] = f;
        s1->pose.scale[1] = f;
        s1->pose.scale[2] = f;
    }
    pppSetMatrix(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00800;
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
