#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

extern float D_01B0079C;
extern HeapMgr D_01B007E0;
extern void *D_01B00920;
extern int D_01B00928;


extern void mtx_make_scale_uniform(void *, float);
extern void func_01B02A78(void *, float);

int blaster_beam_part_update(Slot80 *arg)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FVECTOR v;

    if (D_01B00928 == 0) {
        return 0;
    }
    arg->pose.scale[0] = D_01B0079C;
    arg->pose.scale[1] = D_01B0079C;
    arg->pose.scale[2] = D_01B0079C;
    arg->pose.scale[3] = 1.0f;
    Ch_GetRootGlobalMatrix(D_01B00920, m0);
    mtx_make_scale_uniform(m1, 1000.0f);
    sceVu0MulMatrix(m0, m0, m1);
    Ch_OptposGet(D_01B00920, 0x10, v);
    sceVu0CopyVector(m0[3], v);
    func_01B02A78(m0, 10.0f);
    mtx_make_scale_uniform(m1, D_01B0079C);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0CopyMatrix(g_pppWorldMatrix, m0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B007E0);
    return _pppRunPart(arg, PARTICLE_STEP_CALLBACKS) == 0;
}
