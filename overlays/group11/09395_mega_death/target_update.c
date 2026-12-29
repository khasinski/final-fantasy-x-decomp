#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern float g_target_part_scale;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_target_parts[];
extern s32 g_target_count;
extern s32 g_target_death_flags[];



int mega_death_target_part2_update(Slot80 *p)
{
    int idx = p - g_target_parts;
    float s;

    if (g_target_count - 1 < idx) {
        return 0;
    }
    if (g_target_death_flags[idx] == 0) {
        return 0;
    }
    s = g_target_part_scale;
    p->pose.scale[3] = 1.0f;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    {
        HeapMgr *h = &g_particle_heap_mgr;
        g_PppCurrentHeapMgr = h;
    }
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
