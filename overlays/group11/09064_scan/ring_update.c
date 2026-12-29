#include "shared/particle/particle_step.h"
#include "shared/particle/particle_resource_bindings.h"
#include "common.h"

#include "shared/battle/resident_api.h"
extern s32 g_scan_ring_part_tt_scene;
extern float g_ring_part_z;
extern float g_ring_part_z_speed;
extern HeapMgr g_particle_heap_mgr;
extern float g_pppWorldMatrix[4][4];
extern float g_pppCameraMatrix[4][4];
extern float g_pppWorldViewMatrix[4][4];
extern float g_pppScreenMatrix[4][4];
extern float g_pppWorldScreenMatrix[4][4];

s32 scan_ring_part_update(Slot80 *part)
{
    float m00[4][4];
    float m40[4][4];
    float m80[4][4];
    float vC0[4];

    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    sceVu0InversMatrix(m40, g_pppCameraMatrix);
    sceVu0CopyMatrix(m00, m40);
    sceVu0UnitMatrix(m80);

    m80[2][2] = 0.13197001f;
    m80[1][1] = 0.13197001f;
    m80[0][0] = 0.13197001f;
    sceVu0MulMatrix(m00, m00, m80);

    if (g_scan_ring_part_tt_scene >= 76) {
        g_ring_part_z -= g_ring_part_z_speed;
        g_ring_part_z_speed += 1.0f;
        part->scale[3] = (u16)((float)part->scale[3] * 0.800000012f);
    }

    vC0[0] = 0.0f;
    vC0[1] = 0.0f;
    vC0[2] = g_ring_part_z;
    vC0[3] = 0.0f;
    sceVu0ApplyMatrix(vC0, m40, vC0);

    m00[3][0] += vC0[0];
    m00[3][1] += vC0[1];
    m00[3][2] += vC0[2];
    sceVu0CopyMatrix(g_pppWorldMatrix, m00);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);

    SelectParticleHeap(&g_particle_heap_mgr);
    if (_pppRunPart(part, PARTICLE_STEP_CALLBACKS) != 0) {
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppAllFreePObject(part);
        return 0;
    }
    return 1;
}
