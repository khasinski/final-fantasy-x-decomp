#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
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
extern void func_01B02A18(void *, float);

int blaster_beam_part_update(Slot80 *arg)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;

    Ch_GetRootGlobalMatrix(g_caster_chr, m0);
    mtx_make_scale_uniform(m1, 1000.0f);
    sceVu0MulMatrix(m0, m0, m1);
    func_01B02A18(m0, 50.0f);
    if (g_caster_motion_variant == 0) {
        v0[0] = 0.0f;
        v0[1] = g_motion_177_beam_offset_y;
        v0[2] = g_motion_177_beam_offset_z;
        v0[3] = 1.0f;
    } else {
        v0[0] = 0.0f;
        v0[1] = g_motion_185_beam_offset_y;
        v0[2] = g_motion_185_beam_offset_z;
        v0[3] = 1.0f;
    }
    sceVu0ApplyMatrix(v1, m0, v0);
    sceVu0CopyVector(m0[3], v1);
    mtx_make_scale_uniform(m1, g_beam_scale);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0CopyMatrix(g_pppWorldMatrix, m0);
    func_01B02A18(g_pppWorldMatrix, 20.0f);
    arg->pose.scale[0] = g_beam_scale;
    arg->pose.scale[1] = g_beam_scale;
    arg->pose.scale[2] = g_beam_scale;
    arg->pose.scale[3] = 1.0f;
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&g_particle_heap_mgr);
    return _pppRunPart(arg, PARTICLE_STEP_CALLBACKS) == 0;
}
