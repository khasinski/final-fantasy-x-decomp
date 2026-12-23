#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

extern float D_01B00720;
extern float D_01B00728;
extern float D_01B0072C;
extern float D_01B00730;
extern float D_01B00734;
extern HeapMgr D_01B00768;
extern void *D_01B008A8;
extern int D_01B008B4;


extern void mtx_make_scale_uniform(void *, float);
extern void func_01B02A18(void *, float);

int blaster_beam_part_update(Slot80 *arg)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FVECTOR v0;
    sceVu0FVECTOR v1;

    Ch_GetRootGlobalMatrix(D_01B008A8, m0);
    mtx_make_scale_uniform(m1, 1000.0f);
    sceVu0MulMatrix(m0, m0, m1);
    func_01B02A18(m0, 50.0f);
    if (D_01B008B4 == 0) {
        v0[0] = 0.0f;
        v0[1] = D_01B0072C;
        v0[2] = D_01B00728;
        v0[3] = 1.0f;
    } else {
        v0[0] = 0.0f;
        v0[1] = D_01B00734;
        v0[2] = D_01B00730;
        v0[3] = 1.0f;
    }
    sceVu0ApplyMatrix(v1, m0, v0);
    sceVu0CopyVector(m0[3], v1);
    mtx_make_scale_uniform(m1, D_01B00720);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0CopyMatrix(g_pppWorldMatrix, m0);
    func_01B02A18(g_pppWorldMatrix, 20.0f);
    arg->pose.scale[0] = D_01B00720;
    arg->pose.scale[1] = D_01B00720;
    arg->pose.scale[2] = D_01B00720;
    arg->pose.scale[3] = 1.0f;
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B00768);
    return _pppRunPart(arg, PARTICLE_STEP_CALLBACKS) == 0;
}
