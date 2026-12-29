#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern float g_curse_part_scale;
extern HeapMgr g_particle_heap_mgr;
extern s32 g_doom_inflicted;


s32 doom_target_curse_part1_update(Slot80 *s1) {
    float f;

    if (g_doom_inflicted == 0) {
        return 0;
    }
    f = g_curse_part_scale;
    s1->pose.scale[3] = 1.0f;
    s1->pose.scale[2] = s1->pose.scale[1] = s1->pose.scale[0] = f;
    pppSetMatrix(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
