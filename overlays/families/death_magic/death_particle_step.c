#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern float g_reaper_scale;
extern float g_target_part_scale;
extern HeapMgr g_particle_heap_mgr;



int death_fury_ppp_step_part(Slot80 *slot)
{
    float s;

    s = g_reaper_scale * g_target_part_scale;
    slot->pose.scale[2] = slot->pose.scale[1] = slot->pose.scale[0] = s;
    slot->pose.scale[3] = 1.0f;
    pppSetMatrix(slot);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    {
        HeapMgr *h = &g_particle_heap_mgr;
        g_PppCurrentHeapMgr = h;
    }
    return _pppRunPart(slot, PARTICLE_STEP_CALLBACKS) == 0;
}
