#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "common.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern int g_doom_inflicted;
extern float g_curse_part_scale;
extern HeapMgr g_particle_heap_mgr;


int doom_target_curse_part1_update(Slot80 *s1)
{
    if (g_doom_inflicted == 0) {
        return 0;
    }
    {
        float f = g_curse_part_scale;
        s1->pose.scale[3] = 1.0f;
        s1->pose.scale[0] = f;
        s1->pose.scale[1] = f;
        s1->pose.scale[2] = f;
    }
    pppSetMatrix(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
