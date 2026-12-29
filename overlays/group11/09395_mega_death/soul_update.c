#include "shared/battle/effect_types.h"
#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"

extern float g_soul_part_scale;
extern void *g_sound_cue_1;
extern HeapCfg *g_particle_cfg;
extern u8 g_particle_heap_mgr[];
extern Slot80 g_soul_parts[];
extern s32 g_target_count;
extern s32 g_target_death_flags[];
extern P8Vec g_soul_positions[];
extern P8Mtx g_soul_path_spline_tables[];
extern P8Mtx g_soul_path_points[];
extern float g_soul_path_t[];
extern float g_soul_path_step[];
extern const s32 g_flash_frames;

extern void op_spline_xyz(void *, float, void *, void *, s32);
extern void op_oef2_se_3d_move(void *, void *, s32);

s32 mega_death_soul_spline_update(Slot80 *s3)
{
    s32 i;
    float f;

    i = s3 - g_soul_parts;
    if (i > g_target_count - 1) {
        return 0;
    }
    if (g_target_death_flags[i] == 0) {
        return 0;
    }
    {
        float *p11d0 = &g_soul_path_t[i];
        *p11d0 += g_soul_path_step[i];
        if (*p11d0 > 1.0f) {
            *p11d0 = 1.0f;
        }
        op_spline_xyz(&g_soul_positions[i], *p11d0, &g_soul_path_points[i], &g_soul_path_spline_tables[i], 4);
    }
#ifdef FFX_EFFECT_JP
    ((float *)g_soul_positions)[i * 4 + 3] = 1.0f;
#else
    g_soul_positions[i].f[3] = 1.0f;
#endif
    sceVu0CopyVector(&s3->pose.position.x, &g_soul_positions[i]);
    f = g_soul_part_scale;
    s3->pose.scale[2] = s3->pose.scale[1] = s3->pose.scale[0] = f;
    s3->pose.scale[3] = 1.0f;
    if (g_flash_frames != 0) {
        s3->scale[3] = (u16)(s3->scale[3] * 0.80000002f);
    }
    pppSetMatrix(s3);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    {
        void *p9d8 = g_particle_heap_mgr;
        HeapMgr **p6a = &g_PppCurrentHeapMgr;
        *p6a = p9d8;
        if (_pppRunPart(s3, PARTICLE_STEP_CALLBACKS) != 0) {
            *p6a = p9d8;
            _pppAllFreePObject(s3);
            i = 0x1000;
            *p6a = p9d8;
            _pppStartPart(s3, i, PARTICLE_PART(g_particle_cfg->parts, 3), 1);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i > g_target_count - 1) {
            break;
        }
        if (g_target_death_flags[i] != 0 && g_soul_path_t[i] != 1.0f) {
            return 1;
        }
    }
    op_oef2_se_3d_move(g_sound_cue_1, &g_soul_positions[i], 0x100);
    return 0;
}
