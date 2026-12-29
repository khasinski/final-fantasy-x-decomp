#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "shared/battle/effect_api.h"
extern float g_reaper_scale;
extern float g_aura_part_scale;
extern float g_aura_part_offset_y;
extern HeapMgr g_particle_heap_mgr;
extern float g_reaper_pos[4];


s32 mega_death_aura_part0_update(Slot80 *s3) {
    float m0[16];
    float m1[16];
    float v[4];

    sceVu0CopyVector(v, g_reaper_pos);
    v[1] = g_reaper_pos[1] + g_aura_part_offset_y * g_reaper_scale;
    sceVu0UnitMatrix(m0);
    mtx_make_scale_uniform(m1, g_aura_part_scale * g_reaper_scale);
    sceVu0TransMatrix(m0, m0, v);
    sceVu0MulMatrix(g_pppWorldMatrix, m0, m1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(s3, PARTICLE_STEP_CALLBACKS) == 0;
}
