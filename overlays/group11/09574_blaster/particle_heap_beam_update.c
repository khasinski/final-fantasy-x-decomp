#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

extern float g_beam_scale;
extern float g_motion_177_beam_offset_z;
extern float g_motion_177_beam_offset_y;
extern float g_motion_185_beam_offset_z;
extern float g_motion_185_beam_offset_y;
extern HeapMgr g_particle_heap_mgr;
extern void *g_caster_chr;
extern int g_caster_motion_variant;


extern void mtx_make_scale_uniform(void *, float);
extern void effect_debug_draw_matrix_axes(void *, float);

int blaster_beam_part_update(Slot80 *part)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FVECTOR beam_offset;
    sceVu0FVECTOR beam_pos;

    Ch_GetRootGlobalMatrix(g_caster_chr, m0);
    mtx_make_scale_uniform(m1, 1000.0f);
    sceVu0MulMatrix(m0, m0, m1);
    effect_debug_draw_matrix_axes(m0, 50.0f);
    if (g_caster_motion_variant == 0) {
        beam_offset[0] = 0.0f;
        beam_offset[1] = g_motion_177_beam_offset_y;
        beam_offset[2] = g_motion_177_beam_offset_z;
        beam_offset[3] = 1.0f;
    } else {
        beam_offset[0] = 0.0f;
        beam_offset[1] = g_motion_185_beam_offset_y;
        beam_offset[2] = g_motion_185_beam_offset_z;
        beam_offset[3] = 1.0f;
    }
    sceVu0ApplyMatrix(beam_pos, m0, beam_offset);
    sceVu0CopyVector(m0[3], beam_pos);
    mtx_make_scale_uniform(m1, g_beam_scale);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0CopyMatrix(g_pppWorldMatrix, m0);
    effect_debug_draw_matrix_axes(g_pppWorldMatrix, 20.0f);
    part->pose.scale[0] = g_beam_scale;
    part->pose.scale[1] = g_beam_scale;
    part->pose.scale[2] = g_beam_scale;
    part->pose.scale[3] = 1.0f;
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(part, PARTICLE_STEP_CALLBACKS) == 0;
}
