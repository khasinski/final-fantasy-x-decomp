#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"

#include "ovl_resident.h"
extern s32 D_01B0A7C0;
extern float D_01B003F0;
extern float D_01B003F4;
extern float D_01B003F8;
extern HeapMgr D_01B004F8;
extern Slot80 D_01B00530[];
extern float g_pppWorldMatrix[4][4];
extern float g_pppCameraMatrix[4][4];
extern float g_pppWorldViewMatrix[4][4];
extern float g_pppScreenMatrix[4][4];
extern float g_pppWorldScreenMatrix[4][4];

static __inline__ void set_offset(float *vec, const float *z_offset, u16 alpha, Slot80 *obj)
{
    float z = *z_offset;
    vec[0] = 0.0f;
    obj->scale[3] = alpha;
    vec[1] = 0.0f;
    vec[3] = 0.0f;
    vec[2] = z;
}

s32 scan_reticle_part_update(Slot80 *a0)
{
    float m00[4][4];
    float m40[4][4];
    float m80[4][4];
    float vC0[4];
    int idx = a0 - D_01B00530;

    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    sceVu0InversMatrix(m40, g_pppCameraMatrix);
    sceVu0CopyMatrix(m00, m40);
    sceVu0UnitMatrix(m80);

    m80[2][2] = 0.13197001f;
    m80[1][1] = 0.13197001f;
    m80[0][0] = 0.13197001f;
    sceVu0MulMatrix(m00, m00, m80);

    if (idx == 0) {
        set_offset(vC0, &D_01B003F8, 0x800, a0);
    } else if (idx == 1) {
        if (D_01B0A7C0 >= 116) {
            D_01B003F0 -= D_01B003F4;
            D_01B003F4 += 1.0f;
            a0->scale[3] = (u16)((float)a0->scale[3] * 0.800000012f);
        }
        vC0[0] = 0.0f;
        vC0[1] = 0.0f;
        vC0[3] = 0.0f;
        vC0[2] = D_01B003F0;
    }

    sceVu0ApplyMatrix(vC0, m40, vC0);

    m00[3][0] += vC0[0];
    m00[3][1] += vC0[1];
    m00[3][2] += vC0[2];
    sceVu0CopyMatrix(g_pppWorldMatrix, m00);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);

    SelectParticleHeap(&D_01B004F8);
    if (_pppRunPart(a0, PARTICLE_STEP_CALLBACKS) != 0) {
        SelectParticleHeap(&D_01B004F8);
        _pppAllFreePObject(a0);
        return 0;
    }
    return 1;
}
