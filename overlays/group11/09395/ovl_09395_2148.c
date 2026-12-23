#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
typedef struct {
    float v[4];
} Vec4_2148;

typedef struct {
    float v[16];
} Mat4_2148;

extern float D_01B00958;
extern void *D_01B009C8;
extern HeapCfg *D_01B009D0;
extern u8 D_01B009D8[];
extern Slot80 D_01B00C90[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];
extern Vec4_2148 D_01B01020[];
extern Mat4_2148 D_01B01050[];
extern Mat4_2148 D_01B01110[];
extern float D_01B011D0[];
extern float D_01B011E0[];
extern const s32 D_01B011EC;

extern void op_spline_xyz(void *, void *, void *, s32, float);
extern void op_oef2_se_3d_move(void *, void *, s32);

s32 mega_death_soul_spline_update(Slot80 *s3)
{
    s32 idx;
    s32 i;
    float f;

    idx = s3 - D_01B00C90;
    if (idx > D_01B00F58 - 1) {
        return 0;
    }
    if (D_01B00F60[idx] == 0) {
        return 0;
    }
    i = idx;
    {
        float *p11d0 = &D_01B011D0[idx];
        *p11d0 += D_01B011E0[i];
        if (*p11d0 > 1.0f) {
            *p11d0 = 1.0f;
        }
        op_spline_xyz(&D_01B01020[idx], &D_01B01110[idx], &D_01B01050[i], 4, *p11d0);
    }
    D_01B01020[i].v[3] = 1.0f;
    sceVu0CopyVector(&s3->pose.position.x, &D_01B01020[i]);
    f = D_01B00958;
    s3->pose.scale[2] = s3->pose.scale[1] = s3->pose.scale[0] = f;
    s3->pose.scale[3] = 1.0f;
    if (D_01B011EC != 0) {
        s3->scale[3] = (u16)(s3->scale[3] * 0.80000002f);
    }
    pppSetMatrix(s3);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    {
        void *p9d8 = D_01B009D8;
        HeapMgr **p6a = &g_PppCurrentHeapMgr;
        *p6a = p9d8;
        if (_pppRunPart(s3, PARTICLE_STEP_CALLBACKS) != 0) {
            *p6a = p9d8;
            _pppAllFreePObject(s3);
            idx = 0x1000;
            *p6a = p9d8;
            _pppStartPart(s3, idx, PARTICLE_PART(D_01B009D0->parts, 3), 1);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i > D_01B00F58 - 1) {
            break;
        }
        if (D_01B00F60[i] != 0 && D_01B011D0[i] != 1.0f) {
            return 1;
        }
    }
    op_oef2_se_3d_move(D_01B009C8, &D_01B01020[i], 0x100);
    return 0;
}
