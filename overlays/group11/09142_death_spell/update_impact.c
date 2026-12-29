#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern void *g_reaper_chr;
extern float g_tracked_impact_offset_z;
extern Oef2SoundCue *g_sound_cue_2;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_impact_parts[];
extern float g_reaper_pos[4];
extern s32 g_flash_alpha;

extern void Sg_FilterAdd(s32, s32, s32, s32);

s32 death_impact_part_update(Slot80 *s1) {
    float v[4];
    s32 idx;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = g_tracked_impact_offset_z * 1000.0f;
    v[3] = 1.0f;
    idx = s1 - g_impact_parts;
    if (idx == 0) {
        Ch_ElemGetPos(g_reaper_chr, 0x2A, v, &s1->pose.position);
    }
    if (idx == 1) {
        if (g_flash_alpha == 0x80) {
            op_oef2_se_3d_on(g_sound_cue_2, g_reaper_pos, 0x100);
        }
        g_flash_alpha -= 12;
        g_flash_alpha = g_flash_alpha < 0 ? 0 : (g_flash_alpha > 0x80 ? 0x80 : g_flash_alpha);
        Sg_FilterAdd(0x60, 0x60, 0x60, g_flash_alpha);
    }
    pppSetMatrix(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
