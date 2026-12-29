#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern float g_flash_part_scale;
extern void *g_sound_cue_2;
extern HeapMgr g_particle_heap_mgr;
extern s32 g_target_count;
extern s32 g_target_death_flags[];
extern s32 g_no_target_dies;
extern float g_soul_path_t[];
extern s32 g_flash_frames;
extern s32 g_filter_alpha;

extern int op_oef2_se_on(void *, s32, s32);
extern void Sg_FilterAdd(s32, s32, s32, s32);

s32 mega_death_flash_part4_update(Slot80 *s1) {
    s32 i;
    float f;

    if (g_no_target_dies != 0) {
        return 0;
    }
    f = g_flash_part_scale;
    s1->pose.scale[0] = f;
    s1->pose.scale[1] = f;
    s1->pose.scale[2] = f;
    s1->pose.scale[3] = 1.0f;
    for (i = 0; i < 3; i++) {
        if (i > g_target_count - 1) {
            break;
        }
        if (g_target_death_flags[i] != 0) {
            if (g_soul_path_t[i] < 0.9f) {
                return 1;
            }
        }
    }
    if (g_flash_frames == 0) {
        op_oef2_se_on(g_sound_cue_2, 0x40, 0x100);
    }
    g_flash_frames++;
    if (g_flash_frames >= 41) {
        g_filter_alpha -= 12;
        g_filter_alpha = g_filter_alpha < 0 ? 0 : (g_filter_alpha > 128 ? 128 : g_filter_alpha);
        Sg_FilterAdd(96, 96, 96, g_filter_alpha);
    }
    pppSetMatrix(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
