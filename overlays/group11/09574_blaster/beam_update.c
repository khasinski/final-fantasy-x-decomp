#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

extern float g_hit_part_scale;
extern HeapMgr g_particle_heap_mgr;
extern void *g_target_chr;
extern int g_stone_inflicted;


extern void mtx_make_scale_uniform(void *, float);
extern void effect_debug_draw_matrix_axes(void *, float);

int blaster_beam_part_update(Slot80 *arg)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FVECTOR v;

    if (g_stone_inflicted == 0) {
        return 0;
    }
    arg->pose.scale[0] = g_hit_part_scale;
    arg->pose.scale[1] = g_hit_part_scale;
    arg->pose.scale[2] = g_hit_part_scale;
    arg->pose.scale[3] = 1.0f;
    Ch_GetRootGlobalMatrix(g_target_chr, m0);
    mtx_make_scale_uniform(m1, 1000.0f);
    sceVu0MulMatrix(m0, m0, m1);
    Ch_OptposGet(g_target_chr, 0x10, v);
    sceVu0CopyVector(m0[3], v);
    effect_debug_draw_matrix_axes(m0, 10.0f);
    mtx_make_scale_uniform(m1, g_hit_part_scale);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0CopyMatrix(g_pppWorldMatrix, m0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(arg, PARTICLE_STEP_CALLBACKS) == 0;
}
