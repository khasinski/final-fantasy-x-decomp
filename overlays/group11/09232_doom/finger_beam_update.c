#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "shared/battle/effect_api.h"
extern float g_reaper_scale;
extern float g_finger_beam_scale;
extern float g_finger_beam_offset_y;
extern HeapMgr g_particle_heap_mgr;
extern float g_reaper_pos[4];
extern float g_target_root_pos[4];

extern void mtx_look_dir(void *, void *);

s32 doom_finger_beam_part0_update(Slot80 *s4) {
    float m1[16];
    float m2[16];
    float v1[4];
    float v2[4];

    sceVu0CopyVector(v1, g_reaper_pos);
    v1[1] = g_reaper_pos[1] + g_finger_beam_offset_y * g_reaper_scale;
    sceVu0UnitMatrix(m1);
    mtx_make_scale_uniform(m2, g_finger_beam_scale * g_reaper_scale);
    sceVu0SubVector(v2, g_target_root_pos, g_reaper_pos);
    v2[1] = 0.0f;
    mtx_look_dir(m1, v2);
    sceVu0TransMatrix(m1, m1, v1);
    sceVu0MulMatrix(g_pppWorldMatrix, m1, m2);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(s4, PARTICLE_STEP_CALLBACKS) == 0;
}
