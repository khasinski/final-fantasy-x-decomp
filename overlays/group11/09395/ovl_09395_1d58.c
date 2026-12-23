#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern float D_01B00970;
extern void *D_01B009C4;
extern HeapMgr D_01B009D8;
extern s32 D_01B00F58;
extern s32 D_01B00F60[];
extern s32 D_01B00F6C;
extern float D_01B011D0[];
extern s32 D_01B011EC;
extern s32 D_01B011F0;

extern int op_oef2_se_on(void *, s32, s32);
extern void Sg_FilterAdd(s32, s32, s32, s32);

s32 mega_death_flash_part4_update(Slot80 *s1) {
    s32 i;
    float f;

    if (D_01B00F6C != 0) {
        return 0;
    }
    f = D_01B00970;
    s1->pose.scale[0] = f;
    s1->pose.scale[1] = f;
    s1->pose.scale[2] = f;
    s1->pose.scale[3] = 1.0f;
    for (i = 0; i < 3; i++) {
        if (i > D_01B00F58 - 1) {
            break;
        }
        if (D_01B00F60[i] != 0) {
            if (D_01B011D0[i] < 0.9f) {
                return 1;
            }
        }
    }
    if (D_01B011EC == 0) {
        op_oef2_se_on(D_01B009C4, 0x40, 0x100);
    }
    D_01B011EC++;
    if (D_01B011EC >= 41) {
        D_01B011F0 -= 12;
        D_01B011F0 = D_01B011F0 < 0 ? 0 : (D_01B011F0 > 128 ? 128 : D_01B011F0);
        Sg_FilterAdd(96, 96, 96, D_01B011F0);
    }
    pppSetMatrix(s1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    SelectParticleHeap(&D_01B009D8);
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
