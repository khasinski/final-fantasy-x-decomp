#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

extern float D_01B00724;
extern HeapMgr D_01B00768;
extern void *D_01B008B0;
extern int D_01B008BC;
extern float D_01B008C0[4];


extern void mtx_make_scale_uniform(void *, float);
extern void func_01B02A18(void *, float);

int blaster_hit_part_update(Slot80 *arg)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FVECTOR pad;
    (void)pad;

    if (D_01B008BC == 0) {
        return 0;
    }
    arg->pose.scale[0] = D_01B00724;
    arg->pose.scale[1] = D_01B00724;
    arg->pose.scale[2] = D_01B00724;
    arg->pose.scale[3] = 1.0f;
    Ch_GetRootGlobalMatrix(D_01B008B0, m0);
    mtx_make_scale_uniform(m1, 1000.0f);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0CopyVector(m0[3], D_01B008C0);
    func_01B02A18(m0, 10.0f);
    mtx_make_scale_uniform(m1, D_01B00724);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0CopyMatrix(g_pppWorldMatrix, m0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B00768);
    return _pppRunPart(arg, PARTICLE_STEP_CALLBACKS) == 0;
}
