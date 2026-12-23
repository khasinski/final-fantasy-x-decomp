#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern void *D_01B00658;
extern float D_01B0083C;
extern Oef2SoundCue *D_01B0086C;
extern HeapMgr D_01B00878;
extern Slot80 D_01B00930[];
extern float D_01B00AC0[4];
extern s32 D_01B00B84;

extern void Ch_ElemGetPos(void *, s32, void *, void *);
extern void Sg_FilterAdd(s32, s32, s32, s32);

s32 death_impact_part_update(Slot80 *s1) {
    float v[4];
    s32 idx;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = D_01B0083C * 1000.0f;
    v[3] = 1.0f;
    idx = s1 - D_01B00930;
    if (idx == 0) {
        Ch_ElemGetPos(D_01B00658, 0x2A, v, &s1->pose.position);
    }
    if (idx == 1) {
        if (D_01B00B84 == 0x80) {
            op_oef2_se_3d_on(D_01B0086C, D_01B00AC0, 0x100);
        }
        D_01B00B84 -= 12;
        D_01B00B84 = D_01B00B84 < 0 ? 0 : (D_01B00B84 > 0x80 ? 0x80 : D_01B00B84);
        Sg_FilterAdd(0x60, 0x60, 0x60, D_01B00B84);
    }
    pppSetMatrix(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B00878);
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
