#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern float D_01B00950;
extern float D_01B00968;
extern float D_01B0096C;
extern HeapMgr D_01B009D8;
extern float D_01B00F70[4];

extern void mtx_make_scale_uniform(void *, float);

s32 mega_death_aura_part0_update(Slot80 *s3) {
    float m0[16];
    float m1[16];
    float v[4];

    sceVu0CopyVector(v, D_01B00F70);
    v[1] = D_01B00F70[1] + D_01B0096C * D_01B00950;
    sceVu0UnitMatrix(m0);
    mtx_make_scale_uniform(m1, D_01B00968 * D_01B00950);
    sceVu0TransMatrix(m0, m0, v);
    sceVu0MulMatrix(g_pppWorldMatrix, m0, m1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B009D8);
    return _pppRunPart(s3, PARTICLE_STEP_CALLBACKS) == 0;
}
