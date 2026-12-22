#include "ffx/particle_step.h"
#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B009C0[4];
extern float D_01B00A40[4];

extern void func_01B02518(void *, float);
extern void func_01B025A8(void *, void *);
struct PppMngFull;
extern int _pppRunPart(struct PppMngFull *, int);

int func_01B017A8(struct PppMngFull *a0)
{
    float m0[4][4];
    float m1[4][4];
    float v0[4];
    float v1[4];

    sceVu0CopyVector(v0, D_01B009C0);
    v0[1] = D_01B009C0[1] + D_01B007A4 * D_01B00798;
    sceVu0UnitMatrix(m0);
    func_01B02518(m1, D_01B007A0 * D_01B00798);
    sceVu0SubVector(v1, D_01B00A40, D_01B009C0);
    v1[1] = 0.0f;
    func_01B025A8(m0, v1);
    sceVu0TransMatrix(m0, m0, v0);
    sceVu0MulMatrix(g_pppWorldMatrix, m0, m1);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = D_01B00800;
    return _pppRunPart(a0, PARTICLE_STEP_CALLBACKS) == 0;
}
