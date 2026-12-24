#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "common.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern int g_doom_inflicted;
extern float g_curse_part_scale;
extern HeapMgr g_particle_heap_mgr;


int doom_target_curse_part1_update(Slot80 *slot)
{
    if (g_doom_inflicted == 0) {
        return 0;
    }
    {
        float f = g_curse_part_scale;
        slot->pose.scale[3] = 1.0f;
        slot->pose.scale[0] = f;
        slot->pose.scale[1] = f;
        slot->pose.scale[2] = f;
    }
    pppSetMatrix(slot);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(slot, PARTICLE_STEP_CALLBACKS) == 0;
}
