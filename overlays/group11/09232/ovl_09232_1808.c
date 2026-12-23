#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern float D_01B00798;
extern float D_01B007A0;
extern float D_01B007A4;
extern HeapMgr D_01B00808;
extern float D_01B009D0[4];
extern float D_01B00A50[4];

extern void mtx_make_scale_uniform(void *, float);
extern void mtx_look_dir(void *, void *);

s32 doom_finger_beam_part0_update(Slot80 *s4) {
    float m1[16];
    float m2[16];
    float v1[4];
    float v2[4];

    sceVu0CopyVector(v1, D_01B009D0);
    v1[1] = D_01B009D0[1] + D_01B007A4 * D_01B00798;
    sceVu0UnitMatrix(m1);
    mtx_make_scale_uniform(m2, D_01B007A0 * D_01B00798);
    sceVu0SubVector(v2, D_01B00A50, D_01B009D0);
    v2[1] = 0.0f;
    mtx_look_dir(m1, v2);
    sceVu0TransMatrix(m1, m1, v1);
    sceVu0MulMatrix(g_pppWorldMatrix, m1, m2);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B00808);
    return _pppRunPart(s4, PARTICLE_STEP_CALLBACKS) == 0;
}
